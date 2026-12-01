# Zitierstil der Diplomarbeit

Grundlage: Diplomarbeit „Digitale Audio Effektbox“ (Gritsch, Donner, HTBL Hollabrunn 2025),
Datei `DA_Audio_Effekt_Box_Donner_Gritsch_Final.pdf`, Kapitel 13 „Quellen“ und 14 „Verzeichnis der Abbildungen“.
Abschnitte mit **(übernommen)** stehen so in der alten Arbeit, Abschnitte mit **(Ergänzung)** fehlen dort und sind für unsere Arbeit dazugekommen.

---

## 1. Kürzel (übernommen)

- Aufbau: **3 Buchstaben + 2-stellige Jahreszahl**, in eckigen Klammern: `[TSE25]`
- Mehrere Quellen mit gleichem Kürzel und Jahr: **a, b, c …** anhängen: `[TI25a]`, `[TI25b]`
- In der alten Arbeit sind die Buchstaben meist die Website bzw. der Herausgeber (MOU = Mouser, TI = Texas Instruments, YOU = YouTube), bei gedruckten Quellen der Titel (GLA = GLADOS).
- Für unsere Arbeit **(Ergänzung)**: Bei Büchern, Papers und Dissertationen den **Nachnamen des Autors** nehmen (`TSE`, `HU`, `WAL`), bei Datenblättern und Webseiten den Hersteller bzw. die Seite (`ONS`, `IVI`).
- Jahr: bei gedruckten Quellen das Erscheinungsjahr, bei Online-Quellen das Jahr des Aufrufs (in der alten Arbeit überall 25).

## 2. Zitat im Text (übernommen)

- Das Kürzel steht am **Ende des Satzes bzw. Absatzes nach dem Punkt**:
  > … auch eine 1,8V Versorgung verwendet werden. [TI25a]
- Mehrere Quellen: `[YOU25a], [YOU25b] und [YOU25c]`
- Seitenzahlen **(Ergänzung)**: Die alte Arbeit zitiert fast nur Webseiten und Datenblätter, deshalb ohne Seiten. Bei Büchern, Papers und Dissertationen immer die **gedruckte Seite** dazuschreiben: `[TSE25, S. 46]`, `[HU10, S. 263–265]`, `[WAL20, S. 247, Abb. 11]`

### Regel: wo das Kürzel steht (Ergänzung)
- **Nach dem Punkt**: Die Quelle gilt für den ganzen Absatz bzw. mehrere Sätze davor.
- **Vor dem Punkt**: Die Quelle gilt nur für diesen einen Satz: `… im Subthreshold-Bereich [TSE25, S. 46].`

## 3. Wörtliche und sinngemäße Zitate (Ergänzung)

### Sinngemäßes (indirektes) Zitat: der Normalfall
Den Inhalt der Quelle **in eigenen Worten** wiedergeben und mit **„vgl.“** („vergleiche“) kennzeichnen:
> Ein schneller Sweep hält das Bauteil im Ausgangszustand [vgl. TSE25, S. 46].

- Die alte Arbeit lässt „vgl.“ weg. Beides ist möglich, aber **in der ganzen Arbeit einheitlich**. Empfehlung: „vgl.“ verwenden, dann ist für Leser und Betreuer klar, dass es kein wörtliches Zitat ist.
- Gilt auch für übersetzte Inhalte aus englischen Quellen (Tselios, Waltl, Hu): Eine Übersetzung ist immer sinngemäß.

### Wörtliches (direktes) Zitat: nur sparsam
Text **unverändert** in Anführungszeichen „…“, **ohne „vgl.“**, immer mit Seite:
> „Typically, it is recommended to perform a fast sweep of the gate bias“ [TSE25, S. 46]

- Nur, wenn genau der Wortlaut wichtig ist (z. B. eine Definition).
- Englisch im Original lassen, nicht übersetzen.
- Auslassungen mit `[…]`, eigene Ergänzungen mit `[Anm.: …]`.
- Längere Zitate (über ca. 3 Zeilen) als eingerückten Block.

### Eigene Inhalte
Eigene Messungen, Berechnungen, Schaltungen und Überlegungen bekommen **kein Kürzel**.

## 4. Abbildungen und Tabellen (übernommen)

- Bildunterschrift: `Abbildung N: Beschreibung [KÜRZEL]`
  > Abbildung 6: Musterschaltung aus dem Datenblatt des TLV320AIC32 [TI25b]
- Eigene Abbildungen ohne Kürzel: `Abbildung 7: Schaltung der Trennung von digital und analog`
- **(Ergänzung)** Abbildung aus einer Quelle nachgezeichnet oder verändert: `[nach TSE25, Abb. 6.5]`
- Alle Abbildungen kommen ins „Verzeichnis der Abbildungen“, mit Kürzel.

## 5. Quellenverzeichnis (übernommen)

Kapitel „Quellen“, unterteilt in **„Gedruckte Medien“** und **„Online“**. Jeder Eintrag: Kürzel links, daneben:

**Gedruckt:**
```
[GLA25]           Schaltung der Audioplatine V4
                  GLADOS – Guided Low Altitude Detection and Observation System
                  Von Benedikt Kneissl, Felix Peterka, Julian Kandlhofer
                  Veröffentlicht am 03.04.2020 im Archiv der HTL Hollabrunn
```
**Online:**
```
[TI25b]           Datenblatt des TLV320AIC32
                  https://www.ti.com/lit/ds/symlink/tlv320aic32.pdf
                  (Letzter Aufruf: 08.03.2025)
```
- Erste Zeile: wofür die Quelle verwendet wurde bzw. was sie ist
- Online immer mit **„(Letzter Aufruf: TT.MM.JJJJ)“**
- **(Ergänzung)** Bei Büchern, Papers und Dissertationen zusätzlich: Autor, Titel, Verlag bzw. Zeitschrift bzw. Universität, Jahr, ggf. DOI

---

## 6. Unsere Quellen im Stil (Vorschlag)

### Gedruckte Medien
```
[HU10]            Grundlagen MOSFET, Subthreshold-Betrieb, Degradation
                  C. Hu: Modern Semiconductor Devices for Integrated Circuits
                  Pearson/Prentice Hall, 2010, Kap. 5–7

[TSE25]           Defekte, Degradation, Messmethoden (I_D(V_G), MSM, RTN)
                  K. Tselios: Statistical Analysis of Reliability and Variability Effects
                  in CMOS Technologies Based on Single-Defect Spectroscopy
                  Dissertation, Technische Universität Wien, 2025

[WAL20]           Aufbau eines rauscharmen Messgeräts für Einzeldefekte
                  M. Waltl: Ultra-Low Noise Defect Probing Instrument for Defect
                  Spectroscopy of MOS Transistors
                  IEEE Transactions on Device and Materials Reliability, Bd. 20, Nr. 2,
                  S. 242–250, 2020, DOI: 10.1109/TDMR.2020.2988650
```

### Online
```
[IVI26]           SCPI-Standard (Befehlssprache des Messgeräts)
                  https://www.ivifoundation.org/downloads/SCPI/scpi-99.pdf
                  (Letzter Aufruf: TT.MM.2026)

[ONS26]           Datenblatt des BS170
                  https://www.onsemi.com/pdf/datasheet/bs170-d.pdf
                  (Letzter Aufruf: TT.MM.2026)
```
Das Datum des letzten Aufrufs bitte selbst eintragen.
