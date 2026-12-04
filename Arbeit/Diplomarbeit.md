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

Doch auch rein elektrische Schalter wie MOSFETs können mit der Verwendung immer unzuverlässlicher werden, allerdings können sich auch die Eigenschaften wie der RDS mit der Alterung der Bauteile ändern. Ursache für diese Änderung mit dem Alter können Defekte in der Kristallstruktur des Bauteiles sein.

**VERMERK: fachlich noch nicht ganz korrekt** – Die Ursache sind hauptsächlich Defekte an der Grenzfläche Si/SiO₂ und im Gate-Oxid, nicht in der Kristallstruktur des Siliziums. Die wichtigste Änderung ist die Drift von V_th, nicht R_DS (Waltl S. 242). Der erste Satz ist außerdem logisch unklar ("unzuverlässiger ..., allerdings ...").

Da immer neue Verfahren zur Herstellung von MOSFETs entstehen und die entstehenden Produkte auf die Zuverlässigkeit und den MTTF untersucht werden. Effekte, die verstärkt mit zunehmendem Alter auftreten, sind Drifts der Vth und die Zunahme des GIDL. Neben diesen zeitlich langsamen Veränderungen können Defekte auch zu zeitlich veränderlichen elektrischen Signalen führen.

**VERMERK: fachlich noch nicht ganz korrekt** – Für die Zunahme des GIDL mit dem Alter gibt es noch keine Quelle. Belegt sind die V_th-Drift durch BTI, neue Grenzflächenzustände durch HCD und ein höherer Gate-Leckstrom durch SILC (Tselios S. 4–5). Der erste Satz des Absatzes ist unvollständig.

Diese Änderungen der Eigenschaften können Rückschlüsse auf die MTTF als auch die Ageing Rate erlauben. Weiters kann durch die Untersuchung solcher Effekte die Auswirkung von Defekten auf das Verhalten eines MOSFETs genauer charakterisiert werden.

# Aufgabenstellung

Seiten: Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 247; SCPI-99 Vol. 1 (ivifoundation.org/downloads/SCPI/scpi-99.pdf)

Wir wollen  wien messgerät entwerfen nicht nur hadware auls auch software selber entwikeln um die degradation von elektrischen bauteilen nachzuweisen. das gerät soll die notwendigen parameter zu sorcen und die einstehenden größen zu vermessen. Es soll möglich sein das zu erstellt gerät mittels SCPI (Standart Communication programmable instroments) programmier bar sein und die messparameter bestimmbar.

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

Hu definiert $V_{th}$ das die Gate-Spannung, bei der $I_{DS} = 100\,\text{nA} \cdot W/L$ fließt (vgl. Hu S. 263). Das ist dieselbe Definition, die in dieser Arbeit zur Bestimmung von $V_{th}$ verwendet wird (siehe Kapitel ID(VG)-Kennlinie; vgl. Tselios S. 46).

Für die Untersuchung der Degradation ist der Subthreshold-Bereich wichtig. Erstens verschieben geladene Defekte die Kennlinie entlang der V_gs Achse, und durch neu entstandene Grenzflächenzustände wird der Subthreshold Swing nach elektrischem Stress größer, die Kennlinie also flacher (vgl. Hu S. 265; Waltl S. 242). Zweitens führt eine kleine Verschiebung wegen des exponentiellen Verlaufs zu einer großen relativen Stromänderung. Bei $S = 100$ mV/dec ändert eine Verschiebung von 10 mV den Strom bereits um etwa 26 %. Messungen im Subthreshold-Bereich sind daher sehr empfindlich für $\Delta V_{th}$.

Für das Messgerät folgt daraus, dass die zu messenden Ströme im nA-Bereich liegen (Referenzstrom typisch 1–200 nA, vgl. Tselios S. 46) und sich über mehrere Dekaden ändern. Deshalb werden ein Transimpedanzverstärker mit großem Rückkopplungswiderstand (10 MΩ) und eine Messbereichsumschaltung (100 kΩ / 10 MΩ) benötigt.

## Defekte im MOSFET

Seiten: Tselios (20.500.12708_195047.pdf) S. 11–18

Quelle: Tu kp2

Defekte in der Struktur eines Mosfet besonders an der Grenzfläche zwischen Oxid und Halbleiter als auch Defekte im Oxid verursachen BTI, HCD und RTN (vgl. Tselios S. 11). BTI und HCD sind im Kapitel Degradation BTI HCD SILC Oxid-Durchbruch und RTN wird im Kapitel RTN und 1/f Rauschen erleutert. Trotz verbesserter Herstellungsmethoden lassen sich die Enstehung bei der Herstellung nicht vermeiden, Defekte enstehen auch bei dem Betrieb der Bauteile (vgl. Tselios S. 11). 

### Grenzflächendefekte

Diese Defekte enstehen bei der Herstellung, da die Strukturen von Halbleiter und Isolator nicht zusammen passen, denn 
Si-Kristallstrukturen verbinden sich nicht vollständig mit dem SiO2 Oxid Atomen (vgl. Tselios S. 11). Die offenen Verbindungen, die bei einer teilweisen Verbindung zwischen Si und SiO2 enstehen, werden "dangiling bonds" genannt, diese befinden sich an der Grenzfläche der beiden Schichten (vgl. Tselios S. 12). Details zu den P\_b-Zentren sind bei Tselios (S. 12–13, Abb. 2.1) beschrieben.
Bei der Hestellung werden dangling bonds die zwangsmäßig enstehen mittels Wasserstoff abgesätigt (passiviert), dadurch sinkt die Defektdichte an der Grenzfläche stark ab(vgl. Tselios S. 11–12). Durch Stress (z.b. HCD) kann diese Persivierung gelöst werden und es enstehen mehr aktive grenzflächen defekte(vgl. Tselios S. 12). Die Wirkung von geladenen Grenzflächen defekten ist, das durch sie das Oberflächenpotential gestört wird, sie senken die Beweglichkeit der Ladungsträger, und führen zu langzeit Degradation(vgl. Tselios S. 12).

### Oxiddefekte

Diese Defekte sitzen direkt im Oxid und estehen beim Wachstum, durch verunreinugungen under nicht sauber verbundene bindungen (vgl. Tselios S. 13). Diese defekte tauchen ladungsträger mit dem Kanal und Gate aus, diese sind allerdings langsamer als die Grenzflächjendefekte da diese einen größeren Raumlichen abstand ahben un durch die strukturelle Relaxation (vgl. Tselios S. 13). Das einfacngen und abgeben der Ladnungs träger der Defekte hängt sdatrk von der Gatespannung ab (vgl. Tselios S. 13). Die geladnen Qxiddefekte senken lokal die Ladnungsträger dichte folglich verschibt sich die V_th und die beweglichekti ändert sich (Coulomb streuung) (vgl. Tselios S. 13). Wegen der ampophem SiO2 bindungen kommt es zur großen streuung der Eigenschaften von defekten, daraus folgt eine große bandbreite an zeitkonstanten für Einfang und Emission der ladungsträger (vgl. Tselios S. 15).

Welche Defekte im SiO₂ konkret dafür verantwortlich sind, vor allem wasserstoffhaltige Defekte wie die Wasserstoffbrücke und das Hydroxyl-E′-Zentrum, ist bei Tselios (S. 14–15, Abb. 2.2 und 2.3) beschrieben. Defekte in anderen Oxidmaterialien wie SiON und HfO₂ werden in dieser Arbeit nicht behandelt, sie sind bei Tselios (S. 15–17) beschrieben.

Im bezug zu dieser Arbeit ist die größe der Bauteile relevant, bei kleineren device Größen haben Einzeldefekte einen größeren Einfluss, damit sind bei der Recovery die Einzelstufen (einzelne Defekt-aktivitäten) sichtbar, bei größeren devices wie der BS170 sind Einzeldefekte nicht sichtbar nur noch der Mittelwert vieler Defekte, eher kein stufenweises Verhalten sondern eher ein kontinuirliches ändern von delta V_th. (vgl. Tselios S. 13–14, 52)
Wie es zum umladen von Defekten kommt wird in dieser Arbeit nicht erklärt, für weitere inforamtionen einen Verweis auf Tselios Kap. 3(S.19-28).

## Degradation BTI HCD SILC Oxid-Durchbruch

Seiten: Tselios (20.500.12708_195047.pdf) S. 4–5; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 242; Hu (Chenming-Hu_ch7.pdf) S. 270–272

Degradation eines MOSFET kann durch elektrishce Belastung, Temperatur, durch Strrahlung und durhc mechanische belastungen zunehmen (vgl. Tselios S. 4). In iderer Arbeit wird hauptlächlich die Degradation durch elektrishce belastung untersucht, das Stressen mittels Temperatur, strahung oder mechanishcer Belastung ist nicht vorgesehen. Die ursache für die Degradation sind Defekte im FET welche Ladungsträger auf und wieder abgeben können (vgl. Tselios S. 4). Welcher Degradation effect überwigt hängt von der angelegten, V_G und V_D ab. (vgl. Tselios S. 4, Abb. 1.1)

// Bild einfügen

Der Physikalische hintergrund warum Ladungsträger von defekten aufgenommen und wieder abgegeben werden wird in Tselios Kap. 2–3 (S. 11–28) erläutert.

### BTI

Bei einer Angelegten Gate-Spannung kommt es zum Ladungseifang von Ladungsträgern, durch das einfangen oder abgeben von Ladungsträgern im Gate-Oxid kommt es zur änderung der V_th und der Beweglichkeit der Ladungsträger in der Kanal zone des MOSFET (vgl. Tselios S. 4). 
der vorgang der kann bescheunigt werden durch ehöhung der Bauteiltemperatur, dies wird in dieser arbiet nicht genutzt da eine Temperatur regelung nicht eingeplant wurde. Wieters kann der vorgang durch eine erhäte gate spannung beschleunigt werden, beim anlegen einer gereingeren Gate spannung kommt es zu einer teilweisen rückbildung.(vgl. Tselios S. 4)
Je nach Vorzeichen der Gate-Spannung wird zwischen positiver BTI (PBTI) und negativer BTI (NBTI) unterschieden. Beide können sowohl bei nMOS als auch bei pMOS auftreten. Üblicherweise wird NBTI bei pMOS und PBTI bei nMOS untersucht, da diese Kombinationen der üblichen Verwendungsweise entsprechen (vgl. Tselios S. 4). Beim Testobjekt BS170 handelt es sich um einen nMOS, der mit positiver Gate-Spannung gestresst wird, daher wird in dieser Arbeit PBTI untersucht.

### HCD

Für HDC werden Hohe gate als auch drainspanungen gebraucht, wärend Strom durch den Kanal fließt. Durch das ablegen einer hohen spannug zwischen Drain und Source, ensteht entlang des Kanals ein starkes elektrisches Feld, dieses ist am sterkesten genau beim Drain (vgl. Hu S. 243).
Die elektronen im kanal werden aufgrund des elektrischen felds beschleinigt und einige werden so schnell, das sie "heiß"sind. durch diese hoch enegetischen elektronen können sie an der grenz fläche zwischen Silizium und dem Oxid bindungen aufbrechen oder werden im Oxid eingefangen. (vgl. Tselios S. 5; Hu S. 243).
Durch dieses aufbrechen von Bidnungen entstehen neue Grenzflächen defekte. Sie wirken auf den kanalstrom ähnlich wie BTI-Defekte. Dies passiert auch im Normalen betrieb dadurch kann sich über jehrelange verwendeung die V\_th bzw. die Kennlinie. (vgl. Hu S. 243)
In dieser Arbeit liegt der Fokus auf BTI-Analysen, dabei wird der Drain beim Stressen auf 0 V gelegt. Das Messgerät ermöglicht über eine zusätzliche Drain-Stressspannung zwar auch HCD-Stress, dieser wird hier jedoch nicht schwerpunktmäßig untersucht.

### SILC

Durch defekte im Gate oxid können sich durch den tunneleffekt ladungsträger von Kanal zu Gate oder andersherum tunneln, dies ehrät den Gate-Leckstrom (vgl. Tselios S. 5). Diese Defekte entstehen durch die Belastung am gate (vgl. Hu S. 272). Durch einen erhöten leckstrom können messungen des Source-Stomes verfälscht werden, da in dieser abriet der Source strom vermessen wird und dieser sich I_D + I_G = I_S zusammensetzt. Dieser anstieg kann für fälischerweise eine delta V_th gehalten werden.

### TDDB

TDDB steht für time dependent Dielectric brakdown, also einen zeitabhänigen Durchbruch des Gat-Oxids. Wird das elektrische feld zwischen Gate und kanal zu groß verliert es die isolierenden eigenschaften und es kommt zu einem poötzlichen antieg des Stromes zwischen Gate und Kanal (vgl. Tselios S. 4; Hu S. 270).
Bei hoher Fäldstärke beginnen wie bei SILC ladungsträger durch das Gate Oxid zu tunneln. dadurch brechen Si-O bindungen auf und es enstehen neue defekte im Oxid (vgl. Hu S. 272). Daraus folgt, dass SILC und TDDB auf demselben Vorgang beruhen (vgl. Tselios S. 5; Hu S. 272). meist ist das Bauteil nach einem durchbruch zerstört(vgl. Hu S. 270). es ist zeitabhängig da nicht eine feste spannung nötig ist sondern wenn bei einerm 10nm dicken Sio2 bricht bereicht bei ein em puls von 1 s bei 15MV/CM durch, also bei rund 15V. bei iener belastung von einer stuinde sind weit niedrigere spannungen nötig (vgl. Hu S. 271). Defekte enstehen nach und nach, es kommt zum durchbruch wenn an einer stelle iene kritischen defekt dichte erreicht wurde (vgl. Hu S. 272). Um die zu untersuchenden beuteile nicht zu beschädigen muss die Stressspannung unter dem maximalen V\_GS des BS170 bleiben.

## RTN und 1/f Rauschen

Seiten: Hu (Chenming-Hu_ch6-1.pdf) S. 235; Tselios (20.500.12708_195047.pdf) S. 5, 52; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 243–244

quelle: Hu S. 235 Tu S.52

zu Random Telegraph Noise kommt es wenn ein Defekt zufällig ladungsträger einfängt und wieder abgibt (vgl. Tselios S. 5). Da die änderung des ladungzustandes eines defekt eine änderung in der anazhl und beweglichkeit der Ladungsträgerverursacht spring der Kanalstrom aufgurnd der diskreten nivos zwischen zwie nivos hin und her, defekt leer oder besetzt, dies ähnelt einem Telegrafensignal (vgl. Hu S. 235; Tselios S. 52). Dieser wechsel der zustände trit auf wenn sich der defekt energetisch passend zum arbeitpunk liegt, dann wechselt er in vernünftiger messzeit den zustand, der Physikalische hintergrund ist bei Tselios (S. 5, 52) nachzulesen.

der Unterschid zu bti besetht darin das RTN ein gelichgewicht ist defekte wechseln dauernd hin und her, be BTI wird mittels stress aus dem gleichgewicht gebracuht und kerrt das zum gleichgewicht zurück (vgl. Tselios S. 5). für BTI und RTN sind die selben defekte verandwortlich (vgl. Tselios S. 5). 

Bei Großen Bauteilen wie dem BS170 sind viele defekte gelichzeitig aktiv, diere auswirkungn und signale üeberlagern sich(vgl. Tselios S. 52; Hu S. 235). Bei kleinen decives bei denen ein einzelner defekt dominiert kommt es zu einem lorenz spektrum, dieses ist flach bis zur grenfrequenz ab dieser mit einem Abfall mit F^-2, wenn viele defekte sich mit verschiedenen grenzfrquenzen überlagern ergibt sich ein 1/f Spektrum(vgl. Tselios S. 52, Abb. 6.7), genauere details zum Spektrum sind bei Tselios (S. 5, 52) nachzulesenn.

Bei der untersuchung von kleinen device größen ist es möglich einzelne Defekte zuuntersuchen da beim recovern als auch beim RTN einzelne stufen messbar sind (vgl. Tselios S. 50–52; Waltl S. 243–244). jekleiner der Transistor desto größer ist die auswirkung der defekte(vgl. Tselios S. 5).

In dieser Arbeit wird hauptsächlich der BS170 untersucuht beidiesem wird kein rtn mit einselkstufen erweartet sondern 1/f Rauschen, totzdem ist das messgerät für diskretes RNT ausgelegt um für spätere messungen auf wafer bauteilen Messungen anzustellen.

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

Es ist notwendig bei der vermessung der Kennline Id vs Vg möglichst schnell zu messen da bei langen anlegen erhöter Gate spannungen das Oxid belastet wird und sich defekte umladen, durch das minimieren der sweep time wird der einfluss von defecten mit kürzerer einfang und abgebe zeiten als die messdauer minimiert. Weiters wird bei eben kürzeren sweeps der ausgangszustand des devices erhalten (vgl. Tselios S. 46).

Die bestimmung der V_th wird in dieser arbeit über das Konstantsrom kriterium definiert. V_th wird bestimmt indem vermessen wird welche Gatespannung angelegt werden muss bei einem device um den strom I_D zu erhalten.

I_D = I_ref · W/L mit I_ref 1–200 nA (vgl. Tselios S. 46, Gl. 6.1, Abb. 6.1)

In Tselios S. 46, Gl. 6.1, Abb. 6.1 wird eine range für die I_ref angegeben, in dieser Range wurde der wert 100nA für diese Arbeit verwednet. Bei den Messungen des BS170 wird ein fester Faktor angenommen für W/L da keine Hersteller angeben für dieses Bauteil zu finden waren, und auch auf anfrage nit zur verfügung gestellt wurden. Der für den BS170 angenommenen wert wurde mit 1 angenommen, da sich 100nA beim BS170 im Subthreshold bereich befinden wie in eigener messung bestätigt wurde, weiters wurde in Tselios Abb6.1 ebenfalls 100nA verwendet und da für die Verstärkerstufe ein Feadback wiederstand von 10MΩ eingebautet wird ergibt sich bei 100nA etwa 1V bei TIA-Ausgang. ("Messung noch hinzufügen").

Es wird das Konstatstrom-Kriterium verwendet da diese einfacher ist als andere bestimmungs methoden wie g_m-Extrapolation, weiters ist sie gut geignet für die bestimmung von ΔV_th über die Zeit (vgl. Tselios S. 46–47). Während eines Sweeps wird V_D auf einem festen Wert gehalten (vgl. Tselios S. 46). Am Messgerät ist V_D zwischen 0 und 2,5 V einstellbar, standardmäßig werden 0,1 V verwendet.

**VERMERK: noch offen** – (1) In der Auswertesoftware (Software/py/FETCH_FETCHER/Auswertung_Vth.md) ist der Standardwert für I_krit 50 nA, im Text steht 100 nA. Einheitlich machen; (2) eigene BS170-Messung (Subthreshold bei 100 nA bzw. 50 nA) einfügen; (3) V_D-Bereich 0–2,5 V und Standardwert 0,1 V aus der GUI übernommen, bitte prüfen.

## Delta Vth bestimmung

Seiten: Tselios (20.500.12708_195047.pdf) S. 46, 52; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 247

um bei defekt absobrtion oder emmission delta vth zu bestimmen gibt entweder über die methode einer Konstanten Gate-Spannung oder über einen Konstanten Drainstrom. In dieser Arbeit wird die methode der Konstanten  gatespannung verwendet, wobei der Sourcestrom vermessenwird. da in Dieser arbeit nur der Source strom vermessen wird müssen änderungen dieses in eine delta Vth üngerenet werden, miteles einer referenz IDVG welche zuerst aufgezeichnet werden muss.

$$\Delta V\_{th} = V\_{G,\text{angelegt}} - V\_G^{\text{Ref}}(I\_{S,\text{neu}})$$ $$\Delta V\_{th} \approx -\frac{\Delta I\_S}{g\_m}, \qquad g\_m = \frac{dI\_S}{dV\_G}\bigg|\_{\text{Arbeitspunkt}}$$ $$\Delta V\_{th} = -SS \cdot \log\_{10}\left(\frac{I\_{S,\text{neu}}}{I\_{S,\text{alt}}}\right)$$

In dieser Arbeit wird hauptsächlich die erste Formel verwendet. Dabei wird der neu gemessene Strom in der Referenzkennlinie nachgeschlagen, ohne Näherung und unabhängig davon, in welchem Bereich der Kennlinie gemessen wird. Die zweite Formel gilt nur für kleine Stromänderungen, die dritte nur im Subthreshold-Bereich bei konstantem SS.

## Measure-Stress-Measure MSM

Seiten: Tselios (20.500.12708_195047.pdf) S. 49–52; Waltl (ep4P4PrcGnjnrCY_us.pdf) S. 244, 248

quelle: Tselios S. 52

Das prinzip MSM wird verwendet um die enderung in der Vth zu vermessen. zuerst wird die referenz IDVGvermessen werden um delta Vth zu bestimmen. Nach dem erstmaligen vermessei wird alternierend eine stress spannung und eine recoveryx spannung an das Gate des MOSFETs angelegt.Wärend dem recovern wird der Source stroms vermessen.

quelle: Watl S.244

Beim MSM wird ganz bewust eine stresspannung angelegt um defekte zu laden. in der folgenden recovery time entladen einige defekte wieder dies gilt nur für den wiederherstellbaren Anteil, ein Reil bleibt dauerhaft. Die recovery time wird so lange gewählt um die dynamischen defekte größeteil wieder abklingen, und nur noch der dauerhafte anteil vermessen werden kann. 

Das stressen kann defineirt werden uber die bediehnung über dem Betriebsbereich, damit Degradation beschleunignt wird, da in einem messaufbau so in vernünftiger Zeit messbar wird und da in einem aufbau nicht Jahrerlange verwendeung nicht ziehlführend. (vgl. Tselios S. 49)

Die drei phasen des MSM sind das messen des ausgangzusatndes, das bewuste stressen des devices, das nachmessen um die auswirkung des stressen zu vermessen. (vgl. Tselios S. 49). bei steigender Stress und recovery zeiten wird in dieser abeit logarytmsich abgetastet werden, da sowol der ms bereich nach dem stressen als auch der stunden bereich interresante daten punkte enthällt muss logarytmsich abgetastet werden um zu große daten sätze zu verrmeden welche durch lineares abtesten entstehen würden. (vgl. Tselios S. 50, Abb. 6.5). Bei Recovern wird eine nigrige Lese-Gate.Spannung und kleine Drain-Spannung angelegt um den zustand zu behalten und möglichst nicht den gestresseen zusatnd zu ändern. Das Umrechenn des gemessenen stroms in der recovery phase wird mittels einer anfänglich vermessende Reverence ID(V_G)-Kennline ermöglicht, dies wird in Kapietel Delta Vth weitführender erleuter. In der Recovery phase bei Decives mit relativ großer device fälche oder Multidevice geräten ist ein langsamer kontinuirlicher drift der V_th zu erkennen, bei kelienren singel devices ist deltaa v_th in deskreten stufen zu erkennen. (vgl. Tselios S. 50–51 (Abb. 6.4)). Beim BS170 werden daher da es sich um ein mDecive ic handelt eine kontinuirliche recovery erwartet.

quelle:  S. 49–50 (Abb. 6.3)

bei kleinen Divce sizes ist da einzele defecte erkenn bar sind discrete steps beim recovern, bei größeren devices sind es eher kontnuiliche änderungen.

**VERMERK: fast fertig** – (1) Recovery-Zeit: Sie wird so lang gewählt, dass der wiederherstellbare Anteil größtenteils abgeklungen ist, bevor der nächste Stress beginnt. Gemessen wird dabei der Verlauf der Recovery selbst, nicht nur der dauerhafte Anteil. Quelle dazu fehlt (Tselios S. 50). (2) "Multidevice-Geräte" streichen: Kontinuierliche Drift tritt bei großflächigen Bauteilen auf. "Multiple devices" bei Tselios meint die statistische Messung vieler Bauteile, nicht die Ursache der Drift. (3) Beim BS170-Satz ist "mDecive ic" unklar, gemeint ist wohl "großflächiges, diskretes Bauteil". Optional Waltl S. 243–244 dazu zitieren. (4) Beim Satz zur Lese-Gate- und Drain-Spannung fehlt die Quelle (Tselios S. 50). Optional ergänzen, dass Drain beim Stress auf Masse liegt (S. 50). (5) Aufräumen: "quelle: Tselios S. 52" oben (richtig wäre S. 49–50) und "quelle: S. 49–50 (Abb. 6.3)" ohne Dokumentname entfernen oder einarbeiten; "Watl" in Waltl ändern; der alte letzte Absatz "bei kleinen Divce sizes ..." ist jetzt doppelt und kann weg.

## Konstante Gate-Spannung oder konstanter Drainstrom

Seiten: Tselios (20.500.12708_195047.pdf) S. 53–54

Quelle: Tu S. 53-54, Wathl

Die zwei Messmethoden für die ermittelung von Delta v_th kann über eine Konstante gatespannung gesehen, bei der der strom vermessen wird und in eine spannung umgewandelt wird, anere methode ist mittels einer regelung entweder analog oder digital ein konstanter Drainstrom eingestellt wird und die resultirende V_G vermessen wird. (vgl. Tselios S. 46, 53–54).
Vorteile der methode mit der Konstanten V_G ist die einfachkeit und stabilität des systems, allerdings muss die umrechnung von einem delta I_S zu einem delta V_th aus einer referenz messung berechnet werden (vgl. Tselios S. 53). da bei dieser methode von einer prarlellen verschiebung der kennlinen ausgegangen wird können fehler durch eine änderung der Steilheit g_m entstehen als auch in dem SUbthreshold swing entstehen, laut Tselios (S. 53) halten sich idese Feheler allerding gering.
Bei der Methode mit Konstantem strom wird die änderung der steilheit g_m und von den Kennlinenformen automatisch berücksichtigt, es ist weiters keine nach berechnung der daten notwendig. (vgl. Tselios S. 54).
Allerdings wird für den Regelkreis wenn dieser Anlalog aufgebaut wird zusätzliche bauteile benötigt um die stabilität zu ehröhen (vgl. Tselios S. 49). der in dieser Arbeit verwendete Mikrocontroller STM32F103 (Cortex-M3) hat keine FPU eingebaut, es wurde angenommen das er aus diesem grund nicht leistungs stag ist um die Kommunikation zwishcen ADC, DAC und einen digital regler zu berechnen, deswegen wird von einem digital regler abgesehen. Aus diesen Gründen wurde der konstant spannungs anatz verwendet, und delta v_th wird nachträglich bei der auwertung berechnet aus einer referenz messung, genauere aufgleiderung wie diese bestimmt wird ist im Kapitel Delta Vth nachzulesen.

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

