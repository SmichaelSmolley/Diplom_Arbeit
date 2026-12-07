"""Messbericht als einfacher Text (.txt) zu den gerade angezeigten Messungen.

Für den Bondrucker gedacht: nur ASCII, feste Zeilenbreite BREITE, keine Tabellen.
Das Diagramm wird zusätzlich als PNG neben den Bericht gespeichert.

Aufruf aus gui.py (Auswerten-Modus):
    bericht.erstellen(txt_pfad, dateien, ansicht, cfg, i_krit, vorverarbeitung, vergleich)
"""

import math
import textwrap
from datetime import datetime
from pathlib import Path

import messdaten

BREITE = 32          # Zeichen pro Zeile: 58-mm-Bondrucker 32, 80-mm-Bondrucker 48

# Zeichen, die viele Bondrucker nicht kennen -> ASCII
_ERSATZ = {"µ": "u", "Δ": "d", "σ": "s", "…": "...", "–": "-", "—": "-", "−": "-", "→": "->",
           "ä": "ae", "ö": "oe", "ü": "ue", "Ä": "Ae", "Ö": "Oe", "Ü": "Ue", "ß": "ss",
           "≈": "~", "·": "*", "°": " Grad", "×": "x", "±": "+/-", "„": '"', "“": '"'}


def _ascii(text):
    text = str(text)
    for alt, neu in _ERSATZ.items():
        text = text.replace(alt, neu)
    return text.encode("ascii", "replace").decode("ascii")


def _zeile(name, wert=""):
    """'Name: Wert', zu lange Zeilen umbrechen (Folgezeilen eingerückt)."""
    text = _ascii(f"{name}: {wert}" if wert != "" else name)
    return textwrap.wrap(text, BREITE, subsequent_indent="  ", break_long_words=True,
                         break_on_hyphens=False) or [""]


def _linie(z="-"):
    return z * BREITE


# ---------------------------------------------------------------------------
# Hilfen
# ---------------------------------------------------------------------------
def _num(text, unit=""):
    try:
        value = float(text)
    except (TypeError, ValueError):
        return str(text)
    return f"{value:g} {unit}".strip()


def _ms(ms):
    try:
        ms = int(float(ms))
    except (TypeError, ValueError):
        return str(ms)
    s = ms / 1000
    if s < 1:
        return f"{ms} ms"
    if s < 120:
        return f"{s:g} s"
    if s < 7200:
        return f"{s / 60:.1f} min"
    return f"{s / 3600:.2f} h"


def _is_idvg(d):
    return d["attrs"].get("TYPE") in ("IDVG", "MSM_IDVG")


def _parameter(d):
    """Kernparameter einer Datei als Liste (Name, Wert). Nur was vorhanden ist."""
    a, p = d["attrs"], d["params"]
    typ = a.get("TYPE", "?")
    tab = a.get("tab", "")
    out = [("Datei", d["path"].name),
           ("Device", a.get("device") or "-"),
           ("Messart", typ),
           ("Start", str(a.get("start", "-")).replace("T", " ")),
           ("Punkte", a.get("N", len(d["current"])))]
    rng = p.get("SENSE_RANGE", a.get("RANGE"))
    if rng is not None:
        out.append(("Bereich", messdaten.RANGE_TEXT.get(int(rng), str(rng))))
    avg = p.get("SENSE_MODE_AVERAGE", a.get("AVG"))
    if avg is not None:
        out.append(("Mittelungen", avg))
    if "SOURce2_VOLTage" in p:
        out.append(("V_D", _num(p["SOURce2_VOLTage"], "V")))
    if _is_idvg(d) and "SOURce1_Sweep_Start" in p:
        out.append(("Sweep", f"{_num(p['SOURce1_Sweep_Start'])}...{_num(p.get('SOURce1_Sweep_Stop'))} V"
                             f" / {_num(p.get('SOURce1_Sweep_Step'), 'V')}"))
        if "SOURce1_Sweep_TIme" in p:
            out.append(("Einschwingen", _num(p["SOURce1_Sweep_TIme"], "ms")))
    elif "SOURce1_VOLTage" in p:
        out.append(("V_G", _num(p["SOURce1_VOLTage"], "V")))
    if int(a.get("DT_US", 0) or 0) > 0:
        dt = int(a["DT_US"])
        out.append(("Abtastung", f"{dt / 1000:g} ms ({1e6 / dt:.4g} Hz)"))
    if tab in ("Stress", "MSM") and "STRESS_TYPE" in p:
        text = f"{p['STRESS_TYPE']} V_G {_num(p.get('STRESS_VOLTage'), 'V')}"
        if p["STRESS_TYPE"] == "HCD":
            text += f" V_D {_num(p.get('STRESS_DRAIN_VOLTage'), 'V')}"
        out.append(("Stress", text))
    t_stress = int(a.get("T_STRESS_MS", 0) or 0)
    if t_stress == 0 and tab == "Stress" and "STRESS_TIME" in p:
        t_stress = int(float(p["STRESS_TIME"]))
    if t_stress > 0:
        out.append(("Stresszeit", _ms(t_stress)))
    if tab == "MSM" or typ.startswith("MSM"):
        cyc = int(a.get("CYCLE", 0) or 0)
        out.append(("Zyklus", "c00 (Referenz)" if cyc == 0 else f"c{cyc:02d}"))
    return out


def _stats(values):
    n = len(values)
    if n == 0:
        return None
    mean = sum(values) / n
    std = math.sqrt(sum((v - mean) ** 2 for v in values) / (n - 1)) if n > 1 else 0.0
    return mean, std, min(values), max(values)


def _ergebnisse(datas, i_krit):
    """Ergebnisse je Kurve: Liste von Listen (Name, Wert)."""
    out = [[] for _ in datas]
    vths = [messdaten.vth_constant_current(d["x"], d["current"], i_krit) if _is_idvg(d) else None
            for d in datas]
    for i, d in enumerate(datas):
        if _is_idvg(d):
            v = vths[i]
            out[i].append((f"Vth ({i_krit * 1e9:g} nA)", f"{v:.4f} V" if v is not None else "nicht erreicht"))
            if i > 0 and v is not None and vths[0] is not None:
                out[i].append(("dVth zu Kurve 1", f"{(v - vths[0]) * 1e3:+.1f} mV"))
            if d["current"]:
                out[i].append(("I_D max", f"{max(d['current']) * 1e9:.4g} nA"))
        else:
            s = _stats(d["current"])
            if s:
                out[i] += [("I Mittel", f"{s[0] * 1e9:.4g} nA"), ("I Streuung", f"{s[1] * 1e9:.4g} nA"),
                           ("I min", f"{s[2] * 1e9:.4g} nA"), ("I max", f"{s[3] * 1e9:.4g} nA")]
    return out


# ---------------------------------------------------------------------------
# Diagramm (hell) als PNG neben dem Bericht
# ---------------------------------------------------------------------------
UNIT_FACTOR = {"A": 1e-9, "µA": 1e-3, "nA": 1.0, "pA": 1e3}     # von nA umrechnen


def draw(ax, data, cfg):
    """Ansicht 'data' in eine matplotlib-Achse zeichnen (Bericht, Export, Live-Diagramme).

    data: title, xlabel, ylabel, series=[{x, y, label, marker?, raw?, fit?, linestyle?,
          drawstyle?}], optional i_krit_nA, ref_nA, vth, vlines, xlog, ylog.
    Ströme (ylabel beginnt mit '|I') kommen in nA und werden in cfg['unit'] umgerechnet."""
    current = data["ylabel"].startswith("|I")
    factor = UNIT_FACTOR.get(cfg.get("unit", "nA"), 1.0) if current else 1.0
    ylabel = f"|I_D| ({cfg.get('unit', 'nA')})" if current else data["ylabel"]
    for s in data["series"]:
        y = [v * factor for v in s["y"]]
        if s.get("fit"):
            ax.plot(s["x"], y, linestyle="--", linewidth=1.6, color="#2CA02C", label=s["label"])
        elif s.get("raw"):
            ax.plot(s["x"], y, linewidth=0.8, alpha=0.35, color="gray", label=s["label"])
        else:
            ax.plot(s["x"], y, marker=s.get("marker", ""), markersize=3, linewidth=1.2,
                    linestyle=s.get("linestyle", "-"), drawstyle=s.get("drawstyle", "default"),
                    label=s["label"])
    if data.get("i_krit_nA"):
        ax.axhline(data["i_krit_nA"] * factor, color="gray", linestyle="--", linewidth=0.8)
    if data.get("ref_nA"):
        ax.axhline(data["ref_nA"] * factor, color="#D62728", linestyle="--", linewidth=1.2,
                   label="Ausgangszustand (Ref.)")
    if data.get("vth") is not None:
        ax.axvline(data["vth"], color="gray", linestyle=":", linewidth=0.8)
    for v in data.get("vlines") or []:
        ax.axvline(v, color="#D62728", linestyle="--", linewidth=0.9)
    ylog = cfg.get("yscale") == "log" or (cfg.get("yscale", "auto") == "auto" and (
        data.get("ylog") or (current and data["xlabel"].startswith("V_G"))))
    xlog = cfg.get("xscale") == "log" or (cfg.get("xscale", "auto") == "auto" and data.get("xlog"))
    ax.set_yscale("log" if ylog else "linear")
    ax.set_xscale("log" if xlog else "linear")
    ax.set_title(data.get("title", ""), fontsize=10)
    ax.set_xlabel(data["xlabel"])
    ax.set_ylabel(ylabel)
    ax.grid(True, which="both", alpha=0.3)
    if len(data["series"]) > 1 or data.get("ref_nA"):
        ax.legend(fontsize=8)


def plot_png(path, data, cfg):
    """Diagramm wie in der GUI, aber hell, als Datei speichern.
    Das Format folgt der Endung (.png, .pdf, .svg)."""
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg

    fig = Figure(figsize=(7, 4.5), dpi=150)
    FigureCanvasAgg(fig)
    ax = fig.add_subplot(111)
    draw(ax, data, cfg)
    fig.tight_layout()
    fig.savefig(path)


# ---------------------------------------------------------------------------
# Bericht
# ---------------------------------------------------------------------------
def text(files, data, i_krit, vorverarbeitung=None, vergleich=None, analyse=None):
    """Bericht als reiner Text (ASCII, BREITE Zeichen pro Zeile)."""
    datas = [messdaten.load_file(f) for f in files]
    devices = sorted({d["attrs"].get("device") or "unbenannt" for d in datas})
    z = [_linie("="), "MESSBERICHT FETCH".center(BREITE)]
    z += _zeile("Erstellt", f"{datetime.now():%d.%m.%Y %H:%M}")
    z += _zeile("Device", ", ".join(devices))
    z += _zeile("Kurven", len(datas))
    z.append(_linie("="))

    ergebnisse = _ergebnisse(datas, i_krit)
    for i, d in enumerate(datas):
        z.append(f"KURVE {i + 1}")
        for name, wert in _parameter(d):
            z += _zeile(name, wert)
        if ergebnisse[i]:
            z.append("")
            for name, wert in ergebnisse[i]:
                z += _zeile(name, wert)
        z.append(_linie())

    z.append("AUSWERTUNG")
    if any(_is_idvg(d) for d in datas):
        z += _zeile("Vth", f"Konstantstrom {i_krit * 1e9:g} nA, ungefiltert")
    if data.get("ss_text"):
        z += _zeile(data["ss_text"])
    if data.get("ref_nA"):
        z += _zeile("Ausgangszustand", f"{data['ref_nA']:.4g} nA")
    z += _zeile("Filter", ", ".join(vorverarbeitung) if vorverarbeitung else "keine")
    if analyse:
        z += _zeile("Ergebnis", analyse)
    if vergleich:
        z.append(_linie())
        z.append("VERGLEICH MESSUNG/REFERENZ")
        for line in vergleich.strip().splitlines():
            z += _zeile(line) if line.strip() else [""]
    z.append(_linie("="))
    z.append("")
    return "\n".join(z)


def erstellen(txt_path, files, data, cfg, i_krit, vorverarbeitung=None, vergleich=None, analyse=None):
    """Text-Bericht + Diagramm (PNG, gleicher Name) schreiben. Gibt den .txt-Pfad zurück."""
    txt_path = Path(txt_path)
    txt_path.parent.mkdir(parents=True, exist_ok=True)
    plot_png(txt_path.with_suffix(".png"), data, cfg)
    txt_path.write_text(text(files, data, i_krit, vorverarbeitung, vergleich, analyse), encoding="ascii")
    return txt_path
