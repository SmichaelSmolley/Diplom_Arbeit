# Begriffsdefinition

**ADC** – Analog-to-Digital Converter

**BTI** – Bias Temperature Instability

**DAC** – Digital-to-Analog Converter

**DUT** – Device Under Test

**FET** – Field-Effect Transistor

**GIDL** – Gate-Induced Drain Leakage

**HC** – Hot Carrier

**IDVG** – Drain Current over Gate Voltage

**MOS** – Metal-Oxide-Semiconductor

**MOSCAP** – MOS Capacitor

**MOSFET** – MOS Field-Effect Transistor

**MSM** – Measure-Stress-Measure

**OPV** – Operational Amplifier

**PSD** – Power Spectral Density

**RAM** – Random Access Memory

**RDS** – Resistance between Drain and Source

**RTN** – Random Telegraph Noise

**RTS** – Random Telegraph Signal

**SILC** – Stress-Induced Leakage Current

**SNR** – Signal-to-Noise Ratio

**SPICE** – Simulation Program with Integrated Circuit Emphasis

**VTH** – Threshold Voltage

\pagebreak

# Ausgangslage

Seiten: Tselios (20.500.12708_195047.pdf) S. 2–5; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 242

In der modernen Elektronik werden Schalter meist mit Feldeffekttransistoren realisiert. Diese sind geeignet für hohe Schaltfrequenzen, können kleiner hergestellt und zuverlässiger designt werden. Diese nutzen das Prinzip der elektrischen Felder. Durch das Anlegen einer Spannung am Gate des Transistors wird die Breite des leitfähigen Kanals zwischen den Drain- und Source-Anschlüssen moduliert. Durch diese Gegebenheit sind die Feldeffekttransistoren geeignet, als elektrische Schalter verwendet zu werden.

**VERMERK: fachlich noch nicht ganz korrekt** – Das Modulieren der Kanalbreite beschreibt einen JFET. Beim MOSFET steuert die Gate-Spannung die Ladungsträgerdichte im Kanal (Inversionsschicht), nicht dessen Breite (Hu Kap. 5–6).

Doch auch rein elektrische Schalter wie MOSFETs können mit der Verwendung immer unzuverlässiger werden, allerdings können sich auch die Eigenschaften wie der RDS mit der Alterung der Bauteile ändern. Ursache für diese Änderung mit dem Alter können Defekte in der Kristallstruktur des Bauteiles sein.

**VERMERK: fachlich noch nicht ganz korrekt** – Die Ursache sind hauptsächlich Defekte an der Grenzfläche Si/SiO₂ und im Gate-Oxid, nicht in der Kristallstruktur des Siliziums. Die wichtigste Änderung ist die Drift von V_th, nicht R_DS (Waltl S. 242). Der erste Satz ist außerdem logisch unklar ("unzuverlässiger ..., allerdings ...").

Da immer neue Verfahren zur Herstellung von MOSFETs entstehen und die entstehenden Produkte auf die Zuverlässigkeit und die MTTF untersucht werden. Effekte, die verstärkt mit zunehmendem Alter auftreten, sind Drifts der Vth und die Zunahme des GIDL. Neben diesen zeitlich langsamen Veränderungen können Defekte auch zu zeitlich veränderlichen elektrischen Signalen führen.

**VERMERK: fachlich noch nicht ganz korrekt** – Für die Zunahme des GIDL mit dem Alter gibt es noch keine Quelle. Belegt sind die V_th-Drift durch BTI, neue Grenzflächenzustände durch HCD und ein höherer Gate-Leckstrom durch SILC (Tselios S. 4–5). Der erste Satz des Absatzes ist unvollständig.

Diese Änderungen der Eigenschaften können Rückschlüsse auf die MTTF als auch die Ageing Rate erlauben. Weiters kann durch die Untersuchung solcher Effekte die Auswirkung von Defekten auf das Verhalten eines MOSFETs genauer charakterisiert werden.

# Aufgabenstellung

Seiten: Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 247; SCPI-99 Vol. 1 (ivifoundation.org/downloads/SCPI/scpi-99.pdf)

Wir wollen ein Messgerät entwerfen, nicht nur Hardware, sondern auch Software selber entwickeln, um die Degradation von elektrischen Bauteilen nachzuweisen. Das Gerät soll die notwendigen Parameter sourcen und die entstehenden Größen vermessen. Es soll möglich sein, das zu erstellende Gerät mittels SCPI (Standard Communication Programmable Instruments) zu programmieren und die Messparameter zu bestimmen.

**VERMERK: fachlich noch nicht ganz korrekt** – SCPI heißt Standard Commands for Programmable Instruments (SCPI-99).

# Theoretische Grundlagen

Seiten: Tselios (20.500.12708_195047.pdf) S. 11–18; Hu (Chenming-Hu_ch7.pdf) S. 270–272

**VORSCHLAG (Stichpunkte, selbst ausformulieren) – nur Überblick mit Verweisen:**

- Einleitungssatz: Dieses Kapitel gibt einen kurzen Überblick, die Details stehen in den folgenden Kapiteln
- MOSFET: Gate-Spannung steuert die Ladungsträgerdichte im Kanal und damit den Strom → Kapitel „Aufbau und Funktionsweise des MOSFET“
- Unterhalb von V_th fließt ein kleiner, exponentiell steigender Strom; dort ist die Messung besonders empfindlich → Kapitel „Kennlinie im Subthreshold-Betrieb“
- Defekte an der Grenzfläche Si/SiO₂ und im Gate-Oxid können Ladungsträger einfangen und abgeben → Kapitel „Defekte im MOSFET“
- Dadurch ändern sich Eigenschaften wie V_th, Subthreshold Swing und Beweglichkeit mit der Zeit (Degradation); Mechanismen BTI, HCD, SILC, TDDB → Kapitel „Degradation“
- Ein Teil der Veränderung bildet sich zurück, ein Teil bleibt dauerhaft → Kapitel „Measure-Stress-Measure“
- Umladen einzelner Defekte zeigt sich als Rauschen bzw. Stufen im Strom → Kapitel „RTN und 1/f Rauschen“, „Einzeldefekt-Spektroskopie“
- Wie die Änderungen gemessen und in ΔV_th umgerechnet werden → Kapitel „Messmethoden“

Hinweis: Die bisherigen Absätze dieses Kapitels (mit den Vermerken) können dann weg bzw. ihr Inhalt gehört nach „Defekte im MOSFET“ und „Degradation“.

Während der Herstellung von Halbleitern werden verschiedene Schichten von verschieden dotiertem Silizium aufgetragen. Auch bei diesem Auftragen der Schichten können an den Grenzflächen zwischen Schichten Defekte auftreten, in Form von nicht verbundenen Atombindungen. Auch innerhalb einer Schicht können z. B. Einschlüsse von O (Sauerstoff-)Atomen oder fehlende Verbindungen zu Defekten in der Kristallstruktur des Siliziums führen.

**VERMERK: fachlich noch nicht ganz korrekt** – Das Gate-Oxid wird thermisch gewachsen. Es werden keine dotierten Si-Schichten aufgetragen. Die Grenzflächendefekte (P_b-Zentren, offene Si-Bindungen) entstehen, weil kristallines Si und amorphes SiO₂ nicht zusammenpassen (Tselios S. 11–12). Sauerstoffeinschlüsse im Si sind nicht der relevante Mechanismus. Gemeint sind wohl Defekte im SiO₂.

Die Defekte an der Verbindungsstelle zwischen dem Isolator des MOSFETs und der Siliziumschicht, in der sich der leitfähige Kanal bildet, sind die Defekte, welche den größten Einfluss auf die Degradation haben. Dadurch, dass diese Defekte Ladungsträger aufnehmen oder abgeben können, sind geringere Energien der Ladungsträger notwendig. Da diese Ladungsträger auch leichter wieder abgeben können, sind diese Defekte eher für kurzfristige Effekte verantwortlich.

**VERMERK: fachlich noch nicht ganz korrekt** – Für "geringere Energien nötig" gibt es keine Quelle. Laut Tselios S. 13 tauschen Grenzflächendefekte Ladung schneller aus. Oxiddefekte sind langsamer (räumlicher Abstand, strukturelle Relaxation), hängen stark von der Gate-Spannung ab und sind für BTI und RTN verantwortlich.

Defekte im Isolator sind stabiler und können Ladungsträger über längere Zeit speichern. Durch das Auf- und Abgeben von Ladungsträgern können sich Defekte im Isolator verändern und zur weiteren Degradation beitragen.

Degradation bedeutet, dass Defekte im MOSFET ihren Zustand ändern, dadurch, dass sie Ladungsträger aufnehmen. Durch das Abgeben und Aufnehmen von Ladungsträgern können Defekte aktiviert, verändert oder erzeugt werden.

**VERMERK: fachlich noch nicht ganz korrekt** – Die Definition vermischt das Umladen bestehender Defekte (reversibel) mit dem Entstehen neuer Defekte. Besser: Degradation ist die Änderung elektrischer Parameter (V_th, Subthreshold Slope, Beweglichkeit, On-Widerstand) unter Belastung über die Zeit (Waltl S. 242).

Die relevantesten Eigenschaften, die sich durch die Degradation verändern, sind unter anderem die Ladungsträgermobilität im Leitungskanal und damit der RDS. Bei den in dieser Arbeit hauptsächlich behandelten N-Kanal-MOSFETs kann eine zunehmende Anzahl von Defekten und eingefangenen Ladungsträgern zu einer Verringerung der Ladungsträgermobilität führen. Dadurch kann der RDS zunehmen.

**VERMERK: fachlich noch nicht ganz korrekt** – Die relevanteste Änderung ist die V_th-Drift (Waltl S. 242), und genau die misst ihr auch. Die Beweglichkeit bzw. R_DS ist zweitrangig. Die Beweglichkeit sinkt durch Coulomb-Streuung an geladenen Defekten (Tselios S. 12).

# Technische Grundlagen

## Aufbau und Funktionsweise des MOSFET

Seiten: Hu (Chenming-Hu_ch5-1.pdf) S. 157–178; Hu (Chenming-Hu_ch6-1.pdf) S. 195–213

Quelle: Hu Kap. 5–6

## Kennlinie im Subthreshold-Betrieb

Seiten: Hu (Chenming-Hu_ch7.pdf) S. 263–265; Tselios (20.500.12708_195047.pdf) S. 45–46

Quelle: Hu S. 263-265.
Unterhalb der Schwellspannung ($V_{GS} < V_{th}$) ist ein MOSFET nicht vollständig gesperrt. Zwischen Drain und Source fließt weiterhin ein kleiner Strom, der Subthreshold-Strom. Er ist der Hauptanteil des Sperrstroms $I_{off}$, der bei $V_{GS} = 0$ gemessen wird (vgl. Hu S. 263).

Der Strom steigt in diesem Bereich exponentiell mit der Gate-Spannung an. Die physikalische Herleitung über die Ladungsträgerdichte im Kanal ist bei Hu (S. 263–265, Gl. 7.2.1–7.2.6, Abb. 7-2) ausführlich beschrieben und wird hier nicht wiederholt. In halblogarithmischer Darstellung ($\log I_{DS}$ über $V_{GS}$) ist die Kennlinie unterhalb von $V_{th}$ daher eine Gerade (vgl. Hu S. 263). Ihre Steilheit wird durch den Subthreshold Swing $S$ beschrieben. Er gibt an, um wie viel die Gate-Spannung steigen muss, damit sich der Strom verzehnfacht, und wird in mV/dec angegeben (vgl. Hu S. 265).

Hu definiert $V_{th}$ als die Gate-Spannung, bei der $I_{DS} = 100\,\text{nA} \cdot W/L$ fließt (vgl. Hu S. 263). Das ist dieselbe Definition, die in dieser Arbeit zur Bestimmung von $V_{th}$ verwendet wird (siehe Kapitel ID(VG)-Kennlinie; vgl. Tselios S. 46).

Für die Untersuchung der Degradation ist der Subthreshold-Bereich wichtig. Erstens verschieben geladene Defekte die Kennlinie entlang der V_GS-Achse, und durch neu entstandene Grenzflächenzustände wird der Subthreshold Swing nach elektrischem Stress größer, die Kennlinie also flacher (vgl. Hu S. 265; Waltl S. 242). Zweitens führt eine kleine Verschiebung wegen des exponentiellen Verlaufs zu einer großen relativen Stromänderung. Bei $S = 100$ mV/dec ändert eine Verschiebung von 10 mV den Strom bereits um etwa 26 %. Messungen im Subthreshold-Bereich sind daher sehr empfindlich für $\Delta V_{th}$.

Für das Messgerät folgt daraus, dass die zu messenden Ströme im nA-Bereich liegen (Referenzstrom typisch 1–200 nA, vgl. Tselios S. 46) und sich über mehrere Dekaden ändern. Deshalb werden ein Transimpedanzverstärker mit großem Rückkopplungswiderstand (10 MΩ) und eine Messbereichsumschaltung (100 kΩ / 10 MΩ) benötigt.

## Defekte im MOSFET

Seiten: Tselios (20.500.12708_195047.pdf) S. 11–18

Quelle: Tu kp2

Defekte in der Struktur eines MOSFET, besonders an der Grenzfläche zwischen Oxid und Halbleiter als auch Defekte im Oxid, verursachen BTI, HCD und RTN (vgl. Tselios S. 11). BTI und HCD sind im Kapitel Degradation BTI HCD SILC Oxid-Durchbruch und RTN wird im Kapitel RTN und 1/f Rauschen erläutert. Trotz verbesserter Herstellungsmethoden lässt sich die Entstehung bei der Herstellung nicht vermeiden, Defekte entstehen auch bei dem Betrieb der Bauteile (vgl. Tselios S. 11). 

### Grenzflächendefekte

Diese Defekte entstehen bei der Herstellung, da die Strukturen von Halbleiter und Isolator nicht zusammenpassen, denn 
Si-Kristallstrukturen verbinden sich nicht vollständig mit den SiO2-Oxid-Atomen (vgl. Tselios S. 11). Die offenen Verbindungen, die bei einer teilweisen Verbindung zwischen Si und SiO2 entstehen, werden "dangling bonds" genannt, diese befinden sich an der Grenzfläche der beiden Schichten (vgl. Tselios S. 12). Details zu den P\_b-Zentren sind bei Tselios (S. 12–13, Abb. 2.1) beschrieben.
Bei der Herstellung werden dangling bonds, die zwangsmäßig entstehen, mittels Wasserstoff abgesättigt (passiviert), dadurch sinkt die Defektdichte an der Grenzfläche stark ab (vgl. Tselios S. 11–12). Durch Stress (z. B. HCD) kann diese Passivierung gelöst werden und es entstehen mehr aktive Grenzflächendefekte (vgl. Tselios S. 12). Die Wirkung von geladenen Grenzflächendefekten ist, dass durch sie das Oberflächenpotential gestört wird, sie senken die Beweglichkeit der Ladungsträger und führen zu langzeitiger Degradation (vgl. Tselios S. 12).

### Oxiddefekte

Diese Defekte sitzen direkt im Oxid und entstehen beim Wachstum durch Verunreinigungen und nicht sauber verbundene Bindungen (vgl. Tselios S. 13). Diese Defekte tauschen Ladungsträger mit dem Kanal und Gate aus, diese sind allerdings langsamer als die Grenzflächendefekte, da diese einen größeren räumlichen Abstand haben und durch die strukturelle Relaxation (vgl. Tselios S. 13). Das Einfangen und Abgeben der Ladungsträger der Defekte hängt stark von der Gatespannung ab (vgl. Tselios S. 13). Die geladenen Oxiddefekte senken lokal die Ladungsträgerdichte, folglich verschiebt sich die V_th und die Beweglichkeit ändert sich (Coulomb-Streuung) (vgl. Tselios S. 13). Wegen der amorphen SiO2-Bindungen kommt es zu großer Streuung der Eigenschaften von Defekten, daraus folgt eine große Bandbreite an Zeitkonstanten für Einfang und Emission der Ladungsträger (vgl. Tselios S. 15).

Welche Defekte im SiO₂ konkret dafür verantwortlich sind, vor allem wasserstoffhaltige Defekte wie die Wasserstoffbrücke und das Hydroxyl-E′-Zentrum, ist bei Tselios (S. 14–15, Abb. 2.2 und 2.3) beschrieben. Defekte in anderen Oxidmaterialien wie SiON und HfO₂ werden in dieser Arbeit nicht behandelt, sie sind bei Tselios (S. 15–17) beschrieben.

In Bezug auf diese Arbeit ist die Größe der Bauteile relevant, bei kleineren Device-Größen haben Einzeldefekte einen größeren Einfluss, damit sind bei der Recovery die Einzelstufen (einzelne Defektaktivitäten) sichtbar, bei größeren Devices wie dem BS170 sind Einzeldefekte nicht sichtbar, nur noch der Mittelwert vieler Defekte, eher kein stufenweises Verhalten, sondern eher ein kontinuierliches Ändern von ΔV_th (vgl. Tselios S. 13–14, 52).
Wie es zum Umladen von Defekten kommt, wird in dieser Arbeit nicht erklärt, für weitere Informationen siehe Tselios Kap. 3 (S. 19–28).

## Degradation BTI HCD SILC Oxid-Durchbruch

Seiten: Tselios (20.500.12708_195047.pdf) S. 4–5; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 242; Hu (Chenming-Hu_ch7.pdf) S. 270–272

Degradation eines MOSFET kann durch elektrische Belastung, Temperatur, durch Strahlung und durch mechanische Belastungen zunehmen (vgl. Tselios S. 4). In dieser Arbeit wird hauptsächlich die Degradation durch elektrische Belastung untersucht, das Stressen mittels Temperatur, Strahlung oder mechanischer Belastung ist nicht vorgesehen. Die Ursache für die Degradation sind Defekte im FET, welche Ladungsträger auf- und wieder abgeben können (vgl. Tselios S. 4). Welcher Degradationseffekt überwiegt, hängt von der angelegten V_G und V_D ab (vgl. Tselios S. 4, Abb. 1.1).

// Bild einfügen

Der physikalische Hintergrund, warum Ladungsträger von Defekten aufgenommen und wieder abgegeben werden, wird in Tselios Kap. 2–3 (S. 11–28) erläutert.

### BTI

Bei einer angelegten Gate-Spannung kommt es zum Ladungseinfang von Ladungsträgern, durch das Einfangen oder Abgeben von Ladungsträgern im Gate-Oxid kommt es zur Änderung der V_th und der Beweglichkeit der Ladungsträger in der Kanalzone des MOSFET (vgl. Tselios S. 4). 
Der Vorgang kann beschleunigt werden durch Erhöhung der Bauteiltemperatur, dies wird in dieser Arbeit nicht genutzt, da eine Temperaturregelung nicht eingeplant wurde. Weiters kann der Vorgang durch eine erhöhte Gate-Spannung beschleunigt werden, beim Anlegen einer geringeren Gate-Spannung kommt es zu einer teilweisen Rückbildung (vgl. Tselios S. 4).
Je nach Vorzeichen der Gate-Spannung wird zwischen positiver BTI (PBTI) und negativer BTI (NBTI) unterschieden. Beide können sowohl bei nMOS als auch bei pMOS auftreten. Üblicherweise wird NBTI bei pMOS und PBTI bei nMOS untersucht, da diese Kombinationen der üblichen Verwendungsweise entsprechen (vgl. Tselios S. 4). Beim Testobjekt BS170 handelt es sich um einen nMOS, der mit positiver Gate-Spannung gestresst wird, daher wird in dieser Arbeit PBTI untersucht.

### HCD

Für HCD werden hohe Gate- als auch Drainspannungen gebraucht, während Strom durch den Kanal fließt. Durch das Anlegen einer hohen Spannung zwischen Drain und Source entsteht entlang des Kanals ein starkes elektrisches Feld, dieses ist am stärksten genau beim Drain (vgl. Hu S. 243).
Die Elektronen im Kanal werden aufgrund des elektrischen Felds beschleunigt und einige werden so schnell, dass sie "heiß" sind. Diese hochenergetischen Elektronen können an der Grenzfläche zwischen Silizium und dem Oxid Bindungen aufbrechen oder werden im Oxid eingefangen (vgl. Tselios S. 5; Hu S. 243).
Durch dieses Aufbrechen von Bindungen entstehen neue Grenzflächendefekte. Sie wirken auf den Kanalstrom ähnlich wie BTI-Defekte. Dies passiert auch im normalen Betrieb, dadurch kann sich über jahrelange Verwendung die V\_th bzw. die Kennlinie verschieben (vgl. Hu S. 243).
In dieser Arbeit liegt der Fokus auf BTI-Analysen, dabei wird der Drain beim Stressen auf 0 V gelegt. Das Messgerät ermöglicht über eine zusätzliche Drain-Stressspannung zwar auch HCD-Stress, dieser wird hier jedoch nicht schwerpunktmäßig untersucht.

### SILC

Durch Defekte im Gate-Oxid können Ladungsträger durch den Tunneleffekt vom Kanal zum Gate oder andersherum tunneln, dies erhöht den Gate-Leckstrom (vgl. Tselios S. 5). Diese Defekte entstehen durch die Belastung am Gate (vgl. Hu S. 272). Durch einen erhöhten Leckstrom können Messungen des Source-Stroms verfälscht werden, da in dieser Arbeit der Source-Strom vermessen wird und dieser sich aus I_D + I_G = I_S zusammensetzt. Dieser Anstieg kann fälschlicherweise für ein ΔV_th gehalten werden.

### TDDB

TDDB steht für Time Dependent Dielectric Breakdown, also einen zeitabhängigen Durchbruch des Gate-Oxids. Wird das elektrische Feld zwischen Gate und Kanal zu groß, verliert das Oxid die isolierenden Eigenschaften und es kommt zu einem plötzlichen Anstieg des Stromes zwischen Gate und Kanal (vgl. Tselios S. 4; Hu S. 270).
Bei hoher Feldstärke beginnen wie bei SILC Ladungsträger durch das Gate-Oxid zu tunneln. Dadurch brechen Si-O-Bindungen auf und es entstehen neue Defekte im Oxid (vgl. Hu S. 272). Daraus folgt, dass SILC und TDDB auf demselben Vorgang beruhen (vgl. Tselios S. 5; Hu S. 272). Meist ist das Bauteil nach einem Durchbruch zerstört (vgl. Hu S. 270). Es ist zeitabhängig, da nicht eine feste Spannung nötig ist, sondern ein 10 nm dickes SiO2 bricht bereits bei einem Puls von 1 s bei 15 MV/cm durch, also bei rund 15 V. Bei einer Belastung von einer Stunde sind weit niedrigere Spannungen nötig (vgl. Hu S. 271). Defekte entstehen nach und nach, es kommt zum Durchbruch, wenn an einer Stelle eine kritische Defektdichte erreicht wurde (vgl. Hu S. 272). Um die zu untersuchenden Bauteile nicht zu beschädigen, muss die Stressspannung unter dem maximalen V\_GS des BS170 bleiben.

## RTN und 1/f Rauschen

Seiten: Hu (Chenming-Hu_ch6-1.pdf) S. 235; Tselios (20.500.12708_195047.pdf) S. 5, 52; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 243–244

quelle: Hu S. 235 Tu S.52

Zu Random Telegraph Noise kommt es, wenn ein Defekt zufällig Ladungsträger einfängt und wieder abgibt (vgl. Tselios S. 5). Da die Änderung des Ladungszustandes eines Defekts eine Änderung in der Anzahl und Beweglichkeit der Ladungsträger verursacht, springt der Kanalstrom aufgrund der diskreten Niveaus zwischen zwei Niveaus hin und her, Defekt leer oder besetzt, dies ähnelt einem Telegrafensignal (vgl. Hu S. 235; Tselios S. 52). Dieser Wechsel der Zustände tritt auf, wenn der Defekt energetisch passend zum Arbeitspunkt liegt, dann wechselt er in vernünftiger Messzeit den Zustand, der physikalische Hintergrund ist bei Tselios (S. 5, 52) nachzulesen.

Der Unterschied zu BTI besteht darin, dass RTN ein Gleichgewicht ist, Defekte wechseln dauernd hin und her, bei BTI wird das System mittels Stress aus dem Gleichgewicht gebracht und kehrt danach zum Gleichgewicht zurück (vgl. Tselios S. 5). Für BTI und RTN sind dieselben Defekte verantwortlich (vgl. Tselios S. 5). 

Bei großen Bauteilen wie dem BS170 sind viele Defekte gleichzeitig aktiv, deren Auswirkungen und Signale überlagern sich (vgl. Tselios S. 52; Hu S. 235). Bei kleinen Devices, bei denen ein einzelner Defekt dominiert, kommt es zu einem Lorentz-Spektrum, dieses ist flach bis zur Grenzfrequenz, ab dieser mit einem Abfall mit f^-2, wenn viele Defekte sich mit verschiedenen Grenzfrequenzen überlagern, ergibt sich ein 1/f-Spektrum (vgl. Tselios S. 52, Abb. 6.7), genauere Details zum Spektrum sind bei Tselios (S. 5, 52) nachzulesen.

Bei der Untersuchung von kleinen Device-Größen ist es möglich, einzelne Defekte zu untersuchen, da beim Recovern als auch beim RTN einzelne Stufen messbar sind (vgl. Tselios S. 50–52; Waltl S. 243–244). Je kleiner der Transistor, desto größer ist die Auswirkung der Defekte (vgl. Tselios S. 5).

In dieser Arbeit wird hauptsächlich der BS170 untersucht, bei diesem wird kein RTN mit Einzelstufen erwartet, sondern 1/f-Rauschen, trotzdem ist das Messgerät für diskretes RTN ausgelegt, um für spätere Messungen auf Wafer-Bauteilen Messungen anzustellen.

**VERMERK: noch zu verbessern**

- optional: im letzten Absatz Verweis, dass die Auflösung im Kapitel Messergebnisse/Verifikation gezeigt wird; handelsübliche Geräte nur ca. 5 nA bei 1 kHz (vgl. Waltl S. 247)

**VORSCHLAG (Stichpunkte, selbst ausformulieren):**

- Messung (kurz, Verweis auf Messmethoden)
  - Gate-Spannung konstant, Strom gleichmäßig abgetastet, über Referenz-I_D(V_G) in V_th umgerechnet (vgl. Tselios S. 52)

## Einzeldefekt-Spektroskopie

Seiten: Tselios (20.500.12708_195047.pdf) S. 6–7; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 243–245

quelle: tu S.7, Waltl S 243-245

**VORSCHLAG (Stichpunkte, selbst ausformulieren):**

- Was ist Einzeldefekt-Spektroskopie
  - Messverfahren, das das Verhalten einzelner Defekte untersucht statt den Mittelwert vieler (vgl. Tselios S. 6)
  - Wichtig, um zeitabhängige Variabilität und die Statistik der Defekte in kleinen Technologien zu beschreiben (vgl. Tselios S. 6)
- Was man über einen einzelnen Defekt herausfindet (vgl. Tselios S. 7) → kurz aufzählen
  - Einfang- und Emissionsverhalten (Zeitkonstanten)
  - Energieniveau
  - räumliche Lage → Rückschluss auf Herkunft und Vermeidung bei der Herstellung
  - zeitliches Verhalten: Stabilität, Lebensdauer
- Voraussetzung: kleine Bauteile
  - Große Bauteile: Summe vieler Defekte → kontinuierliche V_th-Drift; kleine Bauteile: wenige Defekte, jeder als diskrete Stufe sichtbar (vgl. Waltl S. 243–244, Fig. 2)
  - Einfluss eines Defekts nimmt umgekehrt zur Gate-Fläche zu (vgl. Waltl S. 244)
  - Verweis auf Kapitel „RTN und 1/f Rauschen“ und „Measure-Stress-Measure“
- Methoden (nur kurz, Rest Verweis)
  - TDDS: Stress-/Recovery-Zyklen vielfach wiederholen, Stufen in der Recovery statistisch auswerten (vgl. Tselios S. 50–51; Waltl S. 248)
  - RTN-Messung bei konstanter Gate-Spannung (Verweis auf Kapitel RTN)
- Anforderungen an das Messgerät (Überleitung zu eurem Gerät)
  - Stufen messen ist eine große Herausforderung für Auflösung und Rauschen (vgl. Waltl S. 244)
  - Handelsübliche Messgeräte (SMUs) schaffen ca. 5 nA Auflösung → Einzeldefekte nur bei sehr kleinen Bauteilen messbar (vgl. Waltl S. 244, Fig. 3; S. 247)
  - Höchste Auflösung mit eigens entwickelten Messgeräten (vgl. Waltl S. 244)
  - → Begründung für das eigene Messgerät; Verweis auf Kapitel „Anforderungen an das Messgerät“
- Bezug zur Arbeit
  - BS170 ist zu groß für Einzeldefekte, Messgerät aber für spätere kleinere Bauteile bzw. Messungen am Wafer ausgelegt

# Messmethoden

## ID(VG) Kennlinie und Bestimmung von Vth

Seiten: Tselios (20.500.12708_195047.pdf) S. 45–46; Hu (Chenming-Hu_ch7.pdf) S. 263–265

Es ist notwendig, bei der Vermessung der Kennlinie I_D vs. V_G möglichst schnell zu messen, da beim langen Anlegen erhöhter Gate-Spannungen das Oxid belastet wird und sich Defekte umladen, durch das Minimieren der Sweep-Time wird der Einfluss von Defekten mit kürzeren Einfang- und Abgabezeiten als die Messdauer minimiert. Weiters wird bei eben kürzeren Sweeps der Ausgangszustand des Devices erhalten (vgl. Tselios S. 46).

Die Bestimmung der V_th wird in dieser Arbeit über das Konstantstromkriterium definiert. V_th wird bestimmt, indem vermessen wird, welche Gatespannung angelegt werden muss bei einem Device, um den Strom I_D zu erhalten.

I_D = I_ref · W/L mit I_ref 1–200 nA (vgl. Tselios S. 46, Gl. 6.1, Abb. 6.1)

In Tselios S. 46, Gl. 6.1, Abb. 6.1 wird eine Range für die I_ref angegeben, in dieser Range wurde der Wert 100 nA für diese Arbeit verwendet. Bei den Messungen des BS170 wird ein fester Faktor angenommen für W/L, da keine Herstellerangaben für dieses Bauteil zu finden waren und auch auf Anfrage nicht zur Verfügung gestellt wurden. Der für den BS170 angenommene Wert wurde mit 1 angenommen, da sich 100 nA beim BS170 im Subthreshold-Bereich befinden, wie in eigener Messung bestätigt wurde, weiters wurde in Tselios Abb. 6.1 ebenfalls 100 nA verwendet, und da für die Verstärkerstufe ein Feedback-Widerstand von 10 MΩ eingebaut wird, ergibt sich bei 100 nA etwa 1 V am TIA-Ausgang. ("Messung noch hinzufügen").

Es wird das Konstantstrom-Kriterium verwendet, da dieses einfacher ist als andere Bestimmungsmethoden wie g_m-Extrapolation, weiters ist es gut geeignet für die Bestimmung von ΔV_th über die Zeit (vgl. Tselios S. 46–47). Während eines Sweeps wird V_D auf einem festen Wert gehalten (vgl. Tselios S. 46). Am Messgerät ist V_D zwischen 0 und 2,5 V einstellbar, standardmäßig werden 0,1 V verwendet.

**VERMERK: noch offen** – (1) In der Auswertesoftware (Software/py/FETCH_FETCHER/Auswertung_Vth.md) ist der Standardwert für I_krit 50 nA, im Text steht 100 nA. Einheitlich machen; (2) eigene BS170-Messung (Subthreshold bei 100 nA bzw. 50 nA) einfügen; (3) V_D-Bereich 0–2,5 V und Standardwert 0,1 V aus der GUI übernommen, bitte prüfen.

## Delta Vth Bestimmung

Seiten: Tselios (20.500.12708_195047.pdf) S. 46, 52; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 247

Um bei Defektabsorption oder -emission ΔV_th zu bestimmen, gibt es entweder die Methode über eine konstante Gate-Spannung oder über einen konstanten Drainstrom. In dieser Arbeit wird die Methode der konstanten Gate-Spannung verwendet, wobei der Sourcestrom vermessen wird. Da in dieser Arbeit nur der Sourcestrom vermessen wird, müssen Änderungen dieses in ein ΔV_th umgerechnet werden, mittels einer Referenz-IDVG, welche zuerst aufgezeichnet werden muss.

$$\Delta V\_{th} = V\_{G,\text{angelegt}} - V\_G^{\text{Ref}}(I\_{S,\text{neu}})$$ $$\Delta V\_{th} \approx -\frac{\Delta I\_S}{g\_m}, \qquad g\_m = \frac{dI\_S}{dV\_G}\bigg|\_{\text{Arbeitspunkt}}$$ $$\Delta V\_{th} = -SS \cdot \log\_{10}\left(\frac{I\_{S,\text{neu}}}{I\_{S,\text{alt}}}\right)$$

In dieser Arbeit wird hauptsächlich die erste Formel verwendet. Dabei wird der neu gemessene Strom in der Referenzkennlinie nachgeschlagen, ohne Näherung und unabhängig davon, in welchem Bereich der Kennlinie gemessen wird. Die zweite Formel gilt nur für kleine Stromänderungen, die dritte nur im Subthreshold-Bereich bei konstantem SS.

## Measure-Stress-Measure MSM

Seiten: Tselios (20.500.12708_195047.pdf) S. 49–52; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 244, 248

quelle: Tselios S. 52

Das Prinzip MSM wird verwendet, um die Änderung in der Vth zu vermessen. Zuerst wird die Referenz-IDVG vermessen, um ΔVth zu bestimmen. Nach dem erstmaligen Vermessen wird alternierend eine Stressspannung und eine Recovery-Spannung an das Gate des MOSFETs angelegt. Während dem Recovern wird der Sourcestrom vermessen.

quelle: Waltl S.244

Beim MSM wird ganz bewusst eine Stressspannung angelegt, um Defekte zu laden. In der folgenden Recovery-Time entladen einige Defekte wieder, dies gilt nur für den wiederherstellbaren Anteil, ein Teil bleibt dauerhaft. Die Recovery-Time wird so lange gewählt, dass die dynamischen Defekte größtenteils wieder abklingen und nur noch der dauerhafte Anteil vermessen werden kann. 

Das Stressen kann definiert werden über die Bedienung über dem Betriebsbereich, damit Degradation beschleunigt wird, da es in einem Messaufbau so in vernünftiger Zeit messbar wird und da in einem Aufbau jahrelange Verwendung nicht zielführend ist (vgl. Tselios S. 49).

Die drei Phasen des MSM sind das Messen des Ausgangszustands, das bewusste Stressen des Devices, das Nachmessen, um die Auswirkung des Stressens zu vermessen (vgl. Tselios S. 49). Bei steigenden Stress- und Recovery-Zeiten wird in dieser Arbeit logarithmisch abgetastet, da sowohl der ms-Bereich nach dem Stressen als auch der Stundenbereich interessante Datenpunkte enthält, muss logarithmisch abgetastet werden, um zu große Datensätze zu vermeiden, welche durch lineares Abtasten entstehen würden (vgl. Tselios S. 50, Abb. 6.5). Beim Recovern wird eine niedrige Lese-Gate-Spannung und kleine Drain-Spannung angelegt, um den Zustand zu behalten und möglichst nicht den gestressten Zustand zu ändern. Das Umrechnen des gemessenen Stroms in der Recovery-Phase wird mittels einer anfänglich vermessenen Referenz-ID(V_G)-Kennlinie ermöglicht, dies wird im Kapitel Delta Vth weiterführend erläutert. In der Recovery-Phase ist bei Devices mit relativ großer Device-Fläche oder Multidevice-Geräten ein langsamer kontinuierlicher Drift der V_th zu erkennen, bei kleineren Single-Devices ist ΔV_th in diskreten Stufen zu erkennen (vgl. Tselios S. 50–51 (Abb. 6.4)). Beim BS170 wird daher, da es sich um ein mDecive ic handelt, eine kontinuierliche Recovery erwartet.

quelle:  S. 49–50 (Abb. 6.3)

Bei kleinen Device-Sizes gibt es, da einzelne Defekte erkennbar sind, diskrete Steps beim Recovern, bei größeren Devices sind es eher kontinuierliche Änderungen.

**VERMERK: fast fertig** – (1) Recovery-Zeit: Sie wird so lang gewählt, dass der wiederherstellbare Anteil größtenteils abgeklungen ist, bevor der nächste Stress beginnt. Gemessen wird dabei der Verlauf der Recovery selbst, nicht nur der dauerhafte Anteil. Quelle dazu fehlt (Tselios S. 50). (2) "Multidevice-Geräte" streichen: Kontinuierliche Drift tritt bei großflächigen Bauteilen auf. "Multiple devices" bei Tselios meint die statistische Messung vieler Bauteile, nicht die Ursache der Drift. (3) Beim BS170-Satz ist "mDecive ic" unklar, gemeint ist wohl "großflächiges, diskretes Bauteil". Optional Waltl S. 243–244 dazu zitieren. (4) Beim Satz zur Lese-Gate- und Drain-Spannung fehlt die Quelle (Tselios S. 50). Optional ergänzen, dass Drain beim Stress auf Masse liegt (S. 50). (5) Aufräumen: "quelle: Tselios S. 52" oben (richtig wäre S. 49–50) und "quelle: S. 49–50 (Abb. 6.3)" ohne Dokumentname entfernen oder einarbeiten; "Watl" in Waltl ändern; der alte letzte Absatz "bei kleinen Divce sizes ..." ist jetzt doppelt und kann weg.

## Konstante Gate-Spannung oder konstanter Drainstrom

Seiten: Tselios (20.500.12708_195047.pdf) S. 53–54

Quelle: Tu S. 53-54, Waltl

Die Ermittlung von ΔV_th kann über zwei Messmethoden geschehen: über eine konstante Gatespannung, bei der der Strom vermessen und in eine Spannung umgewandelt wird, oder die andere Methode, bei der mittels einer Regelung, entweder analog oder digital, ein konstanter Drainstrom eingestellt wird und die resultierende V_G vermessen wird (vgl. Tselios S. 46, 53–54).
Vorteile der Methode mit der konstanten V_G sind die Einfachheit und Stabilität des Systems, allerdings muss die Umrechnung von einem ΔI_S zu einem ΔV_th aus einer Referenzmessung berechnet werden (vgl. Tselios S. 53). Da bei dieser Methode von einer parallelen Verschiebung der Kennlinien ausgegangen wird, können Fehler durch eine Änderung der Steilheit g_m als auch im Subthreshold Swing entstehen, laut Tselios (S. 53) sind diese Fehler allerdings gering.
Bei der Methode mit konstantem Strom wird die Änderung der Steilheit g_m und der Kennlinienformen automatisch berücksichtigt, es ist weiters keine Nachberechnung der Daten notwendig (vgl. Tselios S. 54).
Allerdings werden für den Regelkreis, wenn dieser analog aufgebaut wird, zusätzliche Bauteile benötigt, um die Stabilität zu erhöhen (vgl. Tselios S. 49). Der in dieser Arbeit verwendete Mikrocontroller STM32F103 (Cortex-M3) hat keine FPU eingebaut, es wurde angenommen, dass er aus diesem Grund nicht leistungsstark genug ist, um die Kommunikation zwischen ADC und DAC sowie einen digitalen Regler zu berechnen, deswegen wird von einem digitalen Regler abgesehen. Aus diesen Gründen wurde der Konstantspannungsansatz verwendet, und ΔV_th wird nachträglich bei der Auswertung berechnet aus einer Referenzmessung, eine genauere Aufgliederung, wie diese bestimmt wird, ist im Kapitel Delta Vth nachzulesen.

**VERMERK: noch offen** – (1) Stärkstes Argument gegen den digitalen Regler fehlt: ADS8866 und AD5689 hängen am selben SPI-Bus (SPI1), jeder Regelschritt braucht ADC lesen + DAC schreiben nacheinander → begrenzte Regelrate (wenn möglich Zahl angeben). (2) Quelle für „keine FPU“ fehlt (Datenblatt STM32F103).

# Anforderungen an das Messgerät

Seiten: Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 243–244, 247–248

# Systemkonzept

Seiten: Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 245; Tselios (20.500.12708_195047.pdf) S. 53–56

# Hardware

## Spannungsversorgung und Referenzen

## DAC und Gate- bzw. Drain-Ansteuerung

## Transimpedanzverstärker und Messbereichsumschaltung

Seiten: Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 246–247; Tselios (20.500.12708_195047.pdf) S. 56

## ADC-Treiber und ADC

## Digitalteil: MCU, SPI, USB-Isolator, Temperatursensor, LEDs

Seiten: Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 245

## Backplane: Verpolungsschutz, LVDS

## Layout: Guarding, AGND/DGND (Kester S. 9.53 ff., MT-031)

## Gehäuse

