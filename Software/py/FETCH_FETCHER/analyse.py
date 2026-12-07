"""Auswertungen für den Auswerte-Modus (nur numpy, kein scipy nötig).

  vth_gm        V_th aus der maximalen Steilheit (ELR-Methode, Schroder Kap. 4)
  rtn           Niveaus, ΔI und Verweilzeiten eines RTN-Signals
  psd           Leistungsdichtespektrum nach Welch
  fit_lorentz   Lorentz-Spektrum  S(f) = S0 / (1 + (f/f_c)²) + weißes Rauschen (+ opt. 1/f)
  fit_power     Potenzgesetz      y = A · x^n  (1/f-Steigung, ΔV_th ∝ t^n)

Ströme werden in A übergeben, Zeiten in s, Spannungen in V.
"""

import numpy as np


# ---------------------------------------------------------------------------
# ID-VG: V_th über maximale Steilheit
# ---------------------------------------------------------------------------
def _smooth(y, n):
    n = int(n)
    if n <= 1 or len(y) < n:
        return np.asarray(y, float)
    k = np.ones(n) / n
    pad = n // 2
    yp = np.pad(np.asarray(y, float), pad, mode="edge")
    return np.convolve(yp, k, mode="valid")[: len(y)]


def vth_gm(vg, i_d, vd=None, smooth=5):
    """Lineare Extrapolation im Punkt maximaler Steilheit g_m = dI_D/dV_G.

    V_th = V_G,max − I_D,max / g_m,max  (− V_D/2, wenn V_D bekannt: ELR im linearen Bereich).
    Gibt dict(vth, gm_max, vg_at, id_at, tangente=(x, y)) oder None zurück."""
    vg = np.asarray(vg, float)
    i_d = np.asarray(i_d, float)
    if len(vg) < 4:
        return None
    order = np.argsort(vg)
    vg, i_d = vg[order], _smooth(i_d[order], smooth)
    gm = np.gradient(i_d, vg)
    k = int(np.argmax(gm))
    if gm[k] <= 0:
        return None
    v0 = vg[k] - i_d[k] / gm[k]
    corr = (vd / 2.0) if vd else 0.0
    xt = np.array([v0, vg[k] + 0.3 * (vg[-1] - vg[k])])
    yt = i_d[k] + gm[k] * (xt - vg[k])
    return {"vth": float(v0 - corr), "gm_max": float(gm[k]), "vg_at": float(vg[k]),
            "id_at": float(i_d[k]), "vd_korr": corr, "tangente": (xt, yt)}


# ---------------------------------------------------------------------------
# RTN
# ---------------------------------------------------------------------------
def levels_kmeans(y, n, iters=50):
    """1-D k-means: n Stromniveaus (aufsteigend). Gibt (Mittelwerte, Zuordnung) zurück."""
    y = np.asarray(y, float)
    centers = np.percentile(y, np.linspace(100 / (2 * n), 100 - 100 / (2 * n), n))
    for _ in range(iters):
        lab = np.argmin(np.abs(y[:, None] - centers[None, :]), axis=1)
        new = np.array([y[lab == j].mean() if np.any(lab == j) else centers[j] for j in range(n)])
        if np.allclose(new, centers):
            break
        centers = new
    order = np.argsort(centers)
    remap = np.empty(n, int)
    remap[order] = np.arange(n)
    return centers[order], remap[lab]


def dwell_times(states, t):
    """Mittlere Verweilzeit je Zustand (nur vollständige Abschnitte, nicht Anfang/Ende).
    Gibt (dict zustand -> Liste Dauern, Anzahl Wechsel) zurück."""
    states = np.asarray(states)
    t = np.asarray(t, float)
    change = np.nonzero(np.diff(states))[0] + 1
    bounds = np.concatenate(([0], change, [len(states)]))
    out = {}
    for a, b in zip(bounds[1:-2], bounds[2:-1]):     # erster/letzter Abschnitt ist abgeschnitten
        out.setdefault(int(states[a]), []).append(t[b] - t[a])
    return out, len(change)


def rtn(t, y, n_levels=2, threshold=None):
    """RTN-Auswertung. threshold (A) nur bei 2 Niveaus: feste Schwelle statt k-means.

    Gibt dict(levels, states, schwellen, delta_i, tau{zustand: mittel}, n_tau, wechsel) zurück."""
    y = np.asarray(y, float)
    t = np.asarray(t, float)
    if threshold is not None and n_levels == 2:
        states = (y > threshold).astype(int)
        levels = np.array([y[states == j].mean() if np.any(states == j) else np.nan for j in (0, 1)])
        cuts = [threshold]
    else:
        levels, states = levels_kmeans(y, n_levels)
        cuts = list((levels[1:] + levels[:-1]) / 2)
    dw, n_change = dwell_times(states, t)
    tau = {k: float(np.mean(v)) for k, v in dw.items() if v}
    n_tau = {k: len(v) for k, v in dw.items()}
    return {"levels": levels, "states": states, "schwellen": cuts,
            "delta_i": float(levels[-1] - levels[0]), "tau": tau, "n_tau": n_tau,
            "wechsel": n_change}


# ---------------------------------------------------------------------------
# Spektrum
# ---------------------------------------------------------------------------
WINDOWS = {"Hann": np.hanning, "Hamming": np.hamming, "Blackman": np.blackman,
           "Rechteck": np.ones}


def psd(y, fs, nperseg=4096, window="Hann"):
    """Einseitiges Leistungsdichtespektrum nach Welch (50 % Überlappung, Mittelwert abgezogen).
    Einheit: [y]²/Hz. Gibt (f, S, Anzahl Segmente) zurück (f ohne 0 Hz)."""
    y = np.asarray(y, float)
    n = int(min(nperseg, len(y)))
    if n < 8:
        return None
    w = WINDOWS.get(window, np.hanning)(n)
    step = n // 2
    segs = [y[i:i + n] for i in range(0, len(y) - n + 1, step)]
    acc = np.zeros(n // 2 + 1)
    for s in segs:
        s = (s - s.mean()) * w
        acc += np.abs(np.fft.rfft(s)) ** 2
    S = acc / len(segs) / (fs * np.sum(w ** 2))
    S[1:-1] *= 2                                      # einseitig
    f = np.fft.rfftfreq(n, 1 / fs)
    return f[1:], S[1:], len(segs)


def fit_power(x, y):
    """y = A · x^n per Gerade in log-log (nur x, y > 0). Gibt (A, n) oder None zurück."""
    x, y = np.asarray(x, float), np.asarray(y, float)
    ok = (x > 0) & (y > 0) & np.isfinite(x) & np.isfinite(y)
    if ok.sum() < 2:
        return None
    n, lnA = np.polyfit(np.log(x[ok]), np.log(y[ok]), 1)
    return float(np.exp(lnA)), float(n)


def fit_lorentz(f, S, with_1f=False):
    """S(f) = S0/(1+(f/fc)²) + W [+ K/f]. Gitter über f_c, die Amplituden S0, W (und K)
    per kleinsten Quadraten (relative Fehler). Gibt dict(fc, tau, S0, W, K) oder None zurück.
    W = weißer Rauschboden (Messrauschen), sonst verschiebt er f_c nach oben."""
    f, S = np.asarray(f, float), np.asarray(S, float)
    ok = (f > 0) & (S > 0)
    f, S = f[ok], S[ok]
    if len(f) < 5:
        return None
    best = None
    for fc in np.logspace(np.log10(f[0] / 3), np.log10(f[-1] * 3), 300):
        L = 1.0 / (1.0 + (f / fc) ** 2)
        cols = [L, np.ones_like(f)] + ([1.0 / f] if with_1f else [])
        A = np.vstack(cols).T / S[:, None]             # relative Fehler gewichten
        coef, *_ = np.linalg.lstsq(A, np.ones_like(S), rcond=None)
        if coef[0] <= 0 or np.any(coef[1:] < 0):
            continue
        model = A @ coef
        err = np.sum(np.log(model) ** 2)
        if best is None or err < best[0]:
            best = (err, fc, coef)
    if best is None:
        return None
    _, fc, coef = best
    return {"fc": float(fc), "tau": float(1 / (2 * np.pi * fc)), "S0": float(coef[0]),
            "W": float(coef[1]), "K": float(coef[2]) if with_1f else 0.0}


def lorentz_curve(f, fit):
    f = np.asarray(f, float)
    return fit["S0"] / (1 + (f / fit["fc"]) ** 2) + fit["W"] + fit["K"] / f
