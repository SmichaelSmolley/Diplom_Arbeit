"""Vorverarbeitung für die Anzeige.

Reihenfolge: Zeitbereich -> Offset -> Dezimierung -> Drift -> (gefiltert:) 50-Hz-Notch
             -> Medianfilter -> Tiefpass.
Die gespeicherten .h5-Dateien werden NICHT verändert, nur die Anzeige.
"""

import numpy as np


def crop(x, y, start_pct, end_pct, xlog=False):
    """Nur den Bereich start_pct … end_pct (0–100 %) der x-Achse behalten.
    Bei log-Achse in Dekaden gerechnet (10 % = erstes Zehntel der Dekaden)."""
    x, y = np.asarray(x, float), np.asarray(y, float)
    if len(x) < 2 or (start_pct <= 0 and end_pct >= 100):
        return x, y
    lo, hi = sorted((start_pct, end_pct))
    if xlog and np.all(x > 0):
        u = np.log10(x)
    else:
        u = x
    u0, u1 = u.min(), u.max()
    a, b = u0 + (u1 - u0) * lo / 100, u0 + (u1 - u0) * hi / 100
    keep = (u >= a) & (u <= b)
    return x[keep], y[keep]


def median(y, width):
    """Gleitender Median über 'width' Punkte (ungerade), Ränder mit Randwert aufgefüllt."""
    y = np.asarray(y, float)
    width = int(width) | 1
    if width < 3 or len(y) < width:
        return y
    half = width // 2
    padded = np.pad(y, half, mode="edge")
    windows = np.lib.stride_tricks.sliding_window_view(padded, width)
    return np.median(windows, axis=1)


def uniform_fs(x, tol=0.01):
    """Abtastrate in Hz, wenn die Zeitachse gleichmäßig ist (±1 %), sonst None."""
    x = np.asarray(x, float)
    if len(x) < 3:
        return None
    dx = np.diff(x)
    if np.any(dx <= 0):
        return None
    mean = dx.mean()
    if (dx.max() - dx.min()) / mean > tol:
        return None
    return 1.0 / mean


def lowpass(y, fs, fc, kind="Bessel", order=4, zero_phase=True):
    """IIR-Tiefpass (scipy.signal, SOS-Form). Gibt (y_gefiltert, Hinweis) zurück."""
    try:
        from scipy import signal
    except ImportError:
        return y, "Tiefpass: scipy fehlt (pip install -r requirements.txt)"
    y = np.asarray(y, float)
    nyq = fs / 2
    if fc >= nyq:
        return y, f"Tiefpass: f_g = {fc:.3g} Hz ≥ f_s/2 = {nyq:.3g} Hz – nicht gefiltert"
    order = int(round(order))
    if kind == "Butterworth":
        sos = signal.butter(order, fc, btype="low", fs=fs, output="sos")
    else:
        # norm="mag": −3 dB genau bei f_g (wie bei Butterworth vergleichbar)
        sos = signal.bessel(order, fc, btype="low", fs=fs, output="sos", norm="mag")
    if zero_phase:
        try:
            return signal.sosfiltfilt(sos, y), None
        except ValueError:            # zu wenige Punkte für die Randauffüllung
            return signal.sosfiltfilt(sos, y, padlen=len(y) - 1), None
    return signal.sosfilt(sos, y), None


def decimate(x, y, factor):
    """Blockweise mitteln: je 'factor' Punkte -> 1 Punkt (Rest am Ende fällt weg)."""
    x, y = np.asarray(x, float), np.asarray(y, float)
    k = int(factor)
    if k <= 1 or len(y) < 2 * k:
        return x, y
    n = len(y) // k * k
    return x[:n].reshape(-1, k).mean(axis=1), y[:n].reshape(-1, k).mean(axis=1)


DRIFT_DEGREE = {"Linear": 1, "Polynom 2": 2, "Polynom 3": 3}


def detrend(x, y, mode):
    """Langsame Drift abziehen (Polynom über die Zeit). Der Mittelwert bleibt erhalten."""
    deg = DRIFT_DEGREE.get(mode)
    x, y = np.asarray(x, float), np.asarray(y, float)
    if not deg or len(y) <= deg + 1:
        return y
    u = (x - x.mean()) / (np.ptp(x) or 1.0)          # numerisch stabil
    coef = np.polyfit(u, y, deg)
    return y - np.polyval(coef, u) + y.mean()


def _biquad(y, b, a):
    """Direktform-II-transponiert, ein Biquad (b, a je 3 Koeffizienten, a[0] = 1)."""
    out = np.empty_like(y)
    z1 = z2 = 0.0
    b0, b1, b2 = b
    _, a1, a2 = a
    for i, v in enumerate(y):
        o = b0 * v + z1
        z1 = b1 * v - a1 * o + z2
        z2 = b2 * v - a2 * o
        out[i] = o
    return out


def notch(y, fs, f0=50.0, q=30.0, harmonics=True):
    """Kerbfilter bei 50 Hz (+ Oberwellen bis f_s/2), vorwärts + rückwärts (phasenfrei).

    Koeffizienten nach R. Bristow-Johnson, „Audio EQ Cookbook“ (Notch).
    Gibt (y, Hinweis oder None) zurück."""
    y = np.asarray(y, float)
    nyq = fs / 2
    freqs = [k * f0 for k in range(1, 50 if harmonics else 2) if k * f0 < 0.98 * nyq]
    if not freqs:
        return y, (f"50-Hz-Notch: f_s = {fs:.3g} Hz zu klein (50 Hz liegt über f_s/2) – "
                   "Brumm ist hier nur als Alias sichtbar, Abtastabstand auf Vielfaches von 20 ms stellen")
    mean = y.mean()
    out = y - mean
    for f in freqs:
        w0 = 2 * np.pi * f / fs
        alpha = np.sin(w0) / (2 * q)
        a0 = 1 + alpha
        b = (1 / a0, -2 * np.cos(w0) / a0, 1 / a0)
        a = (1.0, -2 * np.cos(w0) / a0, (1 - alpha) / a0)
        out = _biquad(out, b, a)
        out = _biquad(out[::-1], b, a)[::-1]
    return out + mean, None


def apply(x, y, cfg, is_time, xlog):
    """cfg: dict t_start, t_end (%), med_on, med_w, lp_on, fc, kind, order, zero_phase,
    optional offset_nA, decim, drift, notch_on.
    Gibt (x, y_roh, y_gefiltert oder None, [Hinweise]) zurück."""
    notes = []
    x, y = crop(x, y, cfg["t_start"], cfg["t_end"], xlog)
    offset = cfg.get("offset_nA") or 0.0
    if offset:
        y = y - offset
    if is_time and int(cfg.get("decim", 1) or 1) > 1:
        x, y = decimate(x, y, cfg["decim"])
    if is_time and cfg.get("drift", "Aus") != "Aus":
        y = detrend(x, y, cfg["drift"])
    filtered = None
    if cfg.get("notch_on"):
        fs = uniform_fs(x) if is_time else None
        if fs is None:
            notes.append("50-Hz-Notch nur bei Zeitsignalen mit gleichmäßiger Abtastung")
        else:
            filtered, note = notch(y, fs)
            if note:
                notes.append(note)
                filtered = None
    if cfg["med_on"] and len(y) >= 3:
        filtered = median(filtered if filtered is not None else y, cfg["med_w"])
    if cfg["lp_on"]:
        if not is_time:
            notes.append("Tiefpass nur bei Zeitsignalen (nicht bei ID-VG)")
        else:
            fs = uniform_fs(x)
            if fs is None:
                notes.append("Tiefpass übersprungen: Zeitachse nicht gleichmäßig (log. Abstände)")
            elif len(y) < 4:
                notes.append("Tiefpass: zu wenige Punkte")
            else:
                out, note = lowpass(filtered if filtered is not None else y, fs,
                                    cfg["fc"], cfg["kind"], cfg["order"], cfg["zero_phase"])
                if note:
                    notes.append(note)        # nicht gefiltert -> nichts vortäuschen
                else:
                    filtered = out
    return x, y, filtered, notes
