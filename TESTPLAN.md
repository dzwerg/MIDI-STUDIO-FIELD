# Prüfkriterien

## UI & USABILITY REWORK 1.0 · geplanter Nachweis

| Auftrag §23 | Prüfweg |
|---|---|
| 1–7 | Moduswechsel, PLAY und T1–T4 in allen Ansichten, EDIT-Rückkehr, ARP ohne PLAY, Abschalten der Generatoren und Note-Off |
| 8–10 | Beide Datenquellen mit IN, OUT, LOOP, Schere, LIFT, Kopie, DROP sowie Undo/Redo |
| 11–14 | Filter und Rücklesen für acht Endungen, Schutz vor Datenverlust, ältere MSFP-Versionen, unabhängiger MIDI-Parser |
| 15–17 | DJ mit Einzelnoten und Akkorden, überlappende Tasten, Loop/Ende, PLAY/PAUSE/STOP, Freigaben bei Stau |

Die Ausgangsversion cf244e9 ist softwareseitig geprüft. Die nachfolgenden historischen Nachweise gelten für ihre jeweiligen Versionen. Das Rework erfordert eigene Tests. Die physische Abnahme erfolgt ausschließlich durch den Auftraggeber.

## Automatisierte Nachweise

Die zu jeder Phase passenden Tests gehören zum Commit. Sie prüfen echte Produktionsfunktionen mit kontrollierten Eingaben. Für die CI sind native Grenzwerttests, eine zweite unabhängige Pack-Erzeugung, Vergleich der Hashes und eine Prüfung von Header, Symbolen und Hook-Konflikten vorgesehen.

## Gerätetest für die erste Abnahme

Nur auf einem freigegebenen Testgerät mit Sicherung. Ausgangszustand dokumentieren. OS-, Base- und Pack-Version, Prüfsumme, Geräte-Rolle, verwendete MIDI-Verbindung und Messmethode vermerken. Keine Serialnummern oder Rohprotokolle ins Repository übernehmen.

1. Ohne Studio-Sitzung Synth, Drum, Tape, Mixer, Shift, Taster und Drehgeber prüfen. Einen Klang einstellen und dessen Werte merken. Tape stoppen.
2. Shift halten, Blau drücken und halten, Rot klicken. Beide loslassen. Eine einzige eigene Seite muss erscheinen. Der Start muss ohne Rechner, iOS und USB-Partner möglich sein.
3. Alle 24 Tasten von links nach rechts einzeln und zusammen prüfen. Monitor mit externer Aufzeichnung an Ausgang und Kopfhörer anschließen. Lokal darf kein neuer Klang entstehen. Erwartet werden die MIDI-Nummern 53–76 und je ein passendes Ende. Anschlag und Versatz prüfen.
4. T1–T4 wählen und nacheinander vier Empfänger ansprechen. Bei gehaltenen Tönen Spur und Oktave wechseln, anschließend loslassen. Der ursprüngliche Empfänger bekommt das ursprüngliche Ende. Transport, Drehgeber und alle Modustasten dürfen den verdeckten OP-1-Zustand nicht bedienen.
5. Seite bei gehaltenen Tönen und Sustain verlassen. Alle Noten beenden, Pedal und Bend neutralisieren. Erneut spielen. Die vorherige OP-1-Seite und ihre Werte müssen wieder benutzbar sein. Bei abgezogenem Kabel bleibt der externe Empfänger für eine lokale Panic zuständig.
6. Anderes Pack darüberlegen, Disk-Modus und Rückkehr prüfen. Schnell öffnen und schließen, auch unter USB-Last. Keine doppelte Belegung, kein Absturz.
7. Fünf Minuten unter Last USB-Ereignisse und Audioausgang messen. Für Taktabstand, Latenz, Ausreißer, ausgelassene und doppelte Nachrichten die tatsächlichen Werte vermerken. Prüfen, ob die Base einen Zeitüberschreitungsfehler meldet.

## Weitere Abnahmen

Vier verschieden lange Patterns mit gleichzeitig 16 Noten je Step, Live-Spiel und Overdub. Clock-Master und -Slave mit getrenntem Transport testen. Unquantisierte Events gegen die Eingangszeiten vergleichen. Akkorde im Editor teilen, verschieben und wiederherstellen. Projekte nach Neustart wieder laden, beschädigte Kopien nur an Testdaten prüfen. SMF-Rundlauf in einem unabhängigen Reader. ARP, Hold, Mapping, Split und Layer beim Wechsel und beim Stop prüfen. Vor 1.0 alle Punkte aus Abschnitt 23 des Lastenhefts einzeln protokollieren.

## Reale Hardwareprüfungen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Erfolgreiche Punkte bei unverändertem Code übernehmen. Bei neuen Versionen gezielt geänderte Pfade, offene Kriterien und konkrete Regressionen prüfen.

## Automatisch geprüft ab 0.1

`tests/controller.cpp` ruft die produktiven Funktionen msf_input, msf_frame und msf_block mit kontrollierten Base- und USB-Grenzen auf. Geprüft werden abgelehnte und verzögerte Seitenwechsel, fremde Seite, Shift + Drop, Abmeldung, Verlust von Canvas, Disk und Stufe, 24 Tasten, T1–T4, übereinanderliegende Noten, CC-Rastungen, Sustain, Bend, Kabelverlust, Rückstau, Ringüberlauf und unveränderte Samples außerhalb des Modus. Die Tests verifizieren auch die Koordinaten aller gezeichneten Elemente. Die Testgrenze ersetzt weder den physikalischen USB-Treiber noch die echte Base.

## 0.2

Gleichzeitig 4 × 16 Noten, Länge 1/2/3/4 und 64, Gate, Tie, versetzter Einsatz, Wahrscheinlichkeit, Wiederholungen, Automation, Undo/Redo, Weiterlauf, 24 Clock-Pulse je Viertel, Überlauf der Zeitbasis, Eingangsausfall und gemischte USB-Pakete. Am Gerät MIDI-Ein- und Ausgabe ohne weitere Controller-Packs prüfen.

## 0.3

Unregelmäßige Intervalle und Velocity nach Aufnahme und Wiedergabe vergleichen. Polyphonen Overdub, Replace, Quantisierung und Step-Eingabe prüfen. Vier Eingangskanäle mit CC64, Note-Off-Velocity, Pitch Bend, Programmwechsel und beiden Aftertouch-Arten. Loop-Grenze bei gehaltenem Ton, voller Take und vorzeitiges Schließen.

## Eigenständiges MIDI

Ohne weitere Controller-Packs die Kanäle 1, 8 und 16 von einem eigenständigen USB-Host senden, remappen und aufzeichnen. Thru, Echo, Split, Learn und Portwechsel mit hängendem Pedal prüfen. OS NOTES am externen USB-Gerät mit dem Field als Host separat testen. Kanal, Note-On und zugehöriges Note-Off protokollieren. Erkennung des Empfängers und Rückweg bleiben Hardwareaufgaben.

## 0.3.2 · Offene gezielte Hardwaretests

Ab 0.10.0 entspricht die frühere Quelle REC dem Eintrag TAKE. Für die folgenden Wiedergabetests zusätzlich die erforderlichen globalen Quellen SEQ und TAKES einschalten.

1. Unterschiedliche Noten in Pattern und Take auf jeder Spur. T1–4 auf OFF, SEQ, REC, BOTH stellen. Play muss pro Spur genau die gewählten Quellen ausgeben. Im Lauf jede Quelle einzeln ausschalten. Restliche Stimmen müssen weiterklingen.
2. Vier abweichende Takes auf Kanälen 1–4, alle vier auf REC. Ab Anfang spielen, anschließend nur einen Take löschen. Das Pattern der Spur und die anderen Takes müssen erhalten bleiben. Entsprechend mit dem Pattern verfahren.
3. USB wählen. Metronom öffnen, Clock Out ON, Transport Out AUTO ON. Play, Stop, Shift + Play, Stop. Erwartet werden FA, FC, FB, FC und 24 F8 pro Viertel während des Laufs. TX-Anzeige und Empfänger vergleichen. Mit Transport Out OFF nur F8, mit Clock Out OFF und Transport Out ON nur FA/FC/FB/FC.

## 0.4

Akkord einspielen, einen Ton länger machen, Gruppe verschieben, in andere Spur kopieren und rückgängig machen. CC-Werte und Bend anpassen. Cursor und Zoom an den Grenzen prüfen. Währenddessen müssen andere Laufwerke weiterspielen. Die Host-Tests prüfen zusätzlich 4096 Events, den Loopschluss und die Note-Off-Paare.

## 0.5

Zwei unterscheidbare Versionen desselben Slots speichern. Gerät regulär neu starten, LOAD und PREVIOUS vergleichen. Auf T1–4 die Quellen OFF, SEQ, REC, BOTH, unterschiedliche Pattern-Bänke, Takes, BPM und Learn-Ziele prüfen. Nur in einem Testslot mit Sicherung je eine Kopie kürzen, Rückfall prüfen. Keine Stromunterbrechung am Gerät. Schreibfehler und Speichergrenzen werden softwareseitig injiziert.

## 0.6

USB-Peripheriegerät mit dem Field als Host anschließen. H1 prüfen. Noten, CC, Druck, Bend, Program Change, Clock und Transport in beiden Richtungen nachweisen. Nur falls zwei Host-Ports bereitstehen, gleichen Kanal auf H1 und H2 getrennt anspielen. Keine Aussage über USB-Hubs ableiten. Bei Rollenwechsel dürfen offene Pakete nicht an das andere Ziel gehen.

## 0.6.1

Bei gestopptem und nicht aufnahmebereitem Original-Tape direkte USB-Pakete und vom OS zugestellte Noten getrennt beobachten. Bei verfügbarer BLE-Verbindung nur den tatsächlich erreichbaren Empfang und die OS-Notenausgabe protokollieren. Mit identischem Kanal und Tonhöhe beide Quellen halten und nacheinander loslassen.

## 0.7

Je Spur eine andere Arp-Rate und Tonhöhenfolge. Mit Touch, Hold, Swing und gelernter Form aufnehmen. Über REC ohne erneute Harmonisierung abspielen. Die acht Akkordspeicher nach dem Laden vergleichen. Stop muss auch bei gehaltenen Tasten alle Generatoren freigeben.

## 0.8

Im gesicherten Testordner eine SMF-1-Datei mit zwei Tempi und zwei Kanälen öffnen. ALL und einzelnen Kanal getrennt prüfen. MIDI-Monitor und DAW mit TAKES, PATTERN und MIX in SMF 0/1 vergleichen. Vorhandene Dateien müssen unverändert bleiben. Einen fehlgeschlagenen Import ohne Veränderung des aktuellen Projekts prüfen.

## 0.9 · Spurisolation

Vier Kanäle mit unterschiedlichen Motiven spielen. Zwei Spuren mit gehaltenen Noten und Sustain überlagern. Mute, Solo, Enable und OFF/SEQ/REC/BOTH einzeln betätigen. Der Monitor darf keine unbeteiligte Note abbrechen. Bei geteiltem Ziel muss das letzte Loslassen CC64 unter 64 senden. Stop muss alle Ziele freigeben.

## Abnahmematrix für Lastenheft §23

Die Nummern folgen der Reihenfolge im Lastenheft. Die Nachweise in Spalte zwei betreffen Software und Build. Für 0.10.0 sind alle Gerätefelder offen. Der frühere Teilbericht bleibt oben erhalten.

| Nr. und Kriterium | Nachweis | Ausstehende Abnahme |
|---|---|---|
| 1 Eigenständiger Modus | controller.cpp | #2 ohne weitere Controller-Packs |
| 2 Tastenkombination | lifecycle | #2 Schritt 2 und 5 |
| 3 Eigene Oberfläche | Display-Tests | #2 alle Seiten und Encoder |
| 4 Native Ausführung | BF707, Base 79 | #2 Start auf OS 1.7.3 |
| 5 Ohne Rechner | Pack und lokaler Speicher | #2 Kaltstart ohne USB |
| 6 Interne Stille | Audio-Test | #2 Schritte 3 und 7 |
| 7 Vier Instrumente | routing.inc, host.inc | #3 vier getrennte Kanäle abhören |
| 8 Vier polyphone Spuren | sequence.inc, load.inc | 0.9 Spurisolation und Last |
| 9 Live bei Wiedergabe | playback.inc, load.inc | vier Patterns und Live-Akkord |
| 10 Echtzeitaufnahme | recorder.inc | 0.3.2 isolierte Takes |
| 11 Editor | roll.inc | 0.4 Akkorde und CC |
| 12 Routing und Mapping | routing.inc, dispatch.inc | #3 Learn, Filter und Thru |
| 13 Persistenz | projects.inc, smf.inc | 0.5 und 0.8 nach Neustart |
| 14 Arp und Akkorde | harmony.inc | 0.7 einschließlich Hold |
| 15 Clock und Transport | playback.inc, firstContinue | #4 und Zusatzfall unten |
| 16 Normalbetrieb | lifecycle, audio | #2 Schritte 1 und 4–7 |
| 17 Reproduzierbarkeit | build.py --twice | Prüfsumme des Release-Kandidaten festhalten |
| 18 Dokumentation | README und verlinkte Anleitungen | Ergebnisse und bekannte Grenzen nachtragen |
| 19 Installierbarer Release | experimentelles Actions-Artefakt | erst nach Abnahme stabil veröffentlichen |

**Zusatzfall #4** · Bei 120 BPM und Sechzehnteln den ersten Step um +20 % verschieben, Clock Out und AUTO einschalten, speichern und neu laden. Zuerst Shift + Play. FB am Empfänger prüfen. Der erste F8 ist nach einem Puls fällig, der erste Ton nach 48 von 960 Ticks. Gemeinsame USB-Frames und gemessene Zeiten festhalten. Extern 96 Pulse spielen, stoppen, auf intern wechseln, Clock Out aktivieren und fortsetzen. Keine Salve der früheren Pulse. Bei externer Clock und manuellem Transport Out ohne Transport In lokal starten und die Clock unterbrechen. Nach mehr als 750 ms muss STOP folgen.

Je Kriterium Datum, Commit, Pack-SHA, OS und Base, Aufbau, Soll und Ist, Messwerte und Ergebnis dokumentieren. Unbeobachtete Fälle offen lassen. Bei Abweichungen das zugehörige Issue referenzieren.

## 0.10.0 · Abnahme der Bedienung

Die Fälle aus §21 und §22 des UI-Pflichtenhefts gelten zusätzlich zur Matrix für 1.0. Zuerst globales Schalten mit laufendem Transport, Live-Noten, Take, Arp und blockiertem Ausgang prüfen. Am Gerät Menütasten und echte Schaltgesten getrennt beobachten. Für 0.10.0 liegt noch kein Hardwaretest vor.

## 0.10.0-a1 · B · Engine-Isolation

Host-Suite mit aktiven Assertions und Mido bestanden, einschließlich tests/engines.inc für §21 und MSFP 4/5.

Am Gerät SEQ während eines Akkords mit Ratchets und CC abschalten. Take, Live und Arp müssen weiterlaufen. Bei STOP auf Freigaben ohne CC 120/123 achten. Shift + STOP muss beide Controller an benutzten USB-Kanälen senden. T3 wählen, REC, spielen, STOP, PLAY ohne Pattern prüfen.

## 0.10.0-a2 · C · Status und Navigation

Host- und Mido-Tests einschließlich tests/navigation.inc bestanden. Beide Jobs für a78f997 waren grün.

Am Field alle acht Bereiche mit laufendem Take öffnen. Kanal, Port, Arm, beide Schalter, Tempo und Transport müssen sichtbar bleiben. Mixer, T1–4, Drum und Hilfe prüfen. Navigieren allein darf keinen Stern erzeugen.

## 0.10.0-a3 · D1 · Live, Step, Recorder und Arp

Host, Mido, tests/setup.inc und lokale Display-Simulation erfolgreich. 47164f5 bestand die GCC- und BF707-Jobs.

Mit einem Test-Take REPLACE auswählen und einmal REC drücken. Abbrechen, Timeout und danach Bestätigung prüfen. Am Gerät 16 Tonhöhen im Step, Encoderbeschriftung mit Shift, CC-Eingabe, Tie und das Ausbleiben eines zusätzlichen Klicks nach gedrücktem Drehen prüfen.

## 0.10.0-a4 · D2 · Editor, Akkorde und Routing

Host und Mido einschließlich toolTests, Übergang MSFP 4/5/6 und lokaler Sichtprüfung der Zeichenbefehle bestanden. Beide Jobs für 883aa2d waren grün.

Im Editor ein ganzes Akkordereignis markieren, transponieren, ausschneiden, einsetzen, rückgängig machen. Eine neue Form lernen, abbrechen und danach mit Rot bestätigen. Nach Laden müssen die Notennamen stimmen. Auf Seite 7 Eingang, Kanal, Thru und Port direkt ändern.

## 0.10.0-a5 · D3 · Projekte und Bestätigungen

Lokale Host-Suite, protectionTests und SMF-Tests mit Mido bestanden. Actions für bb4f71f erfolgreich.

Nur mit gesicherten Testdaten arbeiten. Leeren Slot einmal speichern. Einen Regler ändern, LOAD wählen, Warnung mit Drum abbrechen und Stern kontrollieren. DELETE und IMPORT ebenfalls abbrechen. Bei einem beschädigten Testslot RECOVER und anschließend COPY in einen freien Slot testen.

## 0.10.0-a6 · D4 · USB-Stau und Clock-Wechsel

Host-Suite und Mido bestanden. Neuer Test playbackBackpressure reproduzierte zuerst ein verwaistes CC64=0. Nach Korrektur sind auch gemeinsam belegte Tonhöhen, einzelne Spuren, Bend-Rückstellung, STOP und Clock-Wechsel grün. [Actions für 13ffd98](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49846394342) bestanden.

Gerät offen. Bei gehaltenen Live- und Take-Noten SEQ abschalten. Bereits gesendete Pedalwerte freigeben, gemeinsam gehaltene Noten bis zur letzten Freigabe weiterklingen lassen. Während PLAY zwischen interner und einer anliegenden externen Clock wechseln. Ein Ausfall externer Pulse muss weiterhin den Watchdog auslösen.

## 0.10.0-a7 · D5 · Anzeige und Bedienkontext

Host-Suite und Mido bestanden. Neuer Layouttest reproduzierte eine Kollision von SUS mit OCT -4 TR -48. Nach Anpassung sind die geprüften Textfelder, vier Encoder je Ansicht und die Dialoge im Hostmodell frei von Überlappungen. [Actions für 456c271](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49848578000) bestanden.

Hardware offen. Legenden und Lesbarkeit auf dem echten Display beurteilen. Alle acht Bereiche bei laufenden Takes und abgeschaltetem SEQ besuchen. STOP mit geöffneter Hilfe prüfen. Bei Shift + STOP auf PANIC achten.

## 0.10.0-a7 · E · Anleitung und Schnellstart

Kurzanleitung, acht Kapitel, Belegung Shift + STOP, lokale Markdown-Verweise und Tabellen geprüft. [Actions für 78eb708](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49849434242) mit Sanitizern und Doppelbuild bestanden. Keine lokale Neuausführung für reine Dokumentationsänderungen.

Anleitung mit den angezeigten Drehfunktionen und Shortcuts abgeglichen. Der Bedienversuch ohne Anleitung bleibt am Gerät offen. Die letzte Version mit einer tatsächlichen Rückmeldung ist 0.3.0-a1.

## 0.10.0 · F · Softwareprüfung und Testpaket

Alle 15 Softwarefälle aus §21, die Host-Suite einschließlich panelSession, die Layoutprüfungen und der unabhängige Mido-Rundlauf bestanden. BF707-Doppelbuild identisch, CRC und Produktprüfung bestanden. [Actions für 91f1a86](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49850608420) erfolgreich.

### UI-Pflichtenheft §21 · Automatisierte Regression

Alle 15 Fälle wurden im lokalen Hostmodell mit aktiven Assertions bestanden. Die Testnamen verweisen auf Funktionen unter tests/. Für den Sanitizer-Lauf und den BF707-Abgleich siehe [STATUS.md](STATUS.md).

| Nr. | Prüffall | Nachweis und erwartetes Ergebnis |
|---|---|---|
| 1 | SEQ im Lauf aus | globalSwitch beendet alle vier Pattern-Spuren und Ratchets. |
| 2 | Live-Taste halten | pendingSteps und panelSession erhalten die eigene Stimme auch bei gemeinsam belegtem Ton. |
| 3 | Take spielt weiter | globalSwitch und panelSession prüfen die verbliebenen Noten. |
| 4 | Arp läuft weiter | independentArp prüft den nächsten Puls, panelSession die Kombination mit CHORD. |
| 5 | REC bei SEQ OFF | controllerDefault nimmt auf T3 auf, ohne ein Pattern zu starten. |
| 6 | Take bei SEQ OFF | controllerDefault überprüft die MIDI-Bytes und die Zeit zwischen Note-On und Note-Off. |
| 7 | Live ohne Transport | controllerDefault, keyboard und routing prüfen die direkte Ausgabe. |
| 8 | Keine Ausgabe durch Navigation | panelSession friert die Framezeit ein und verlangt eine leere Ausgabeliste. |
| 9 | Schalter bei Navigation erhalten | navigationTests, interfaceTests und globalSwitch prüfen Status, Hilfe, Setups und Seiten. |
| 10 | Gleichzeitig aktive Quellen | panelSession kombiniert T1 Pattern, T2 Take, T3 CHORD und ARP sowie T4 Live. |
| 11 | Keine hängenden Noten | fourTrackLoad vergleicht 262208 Anschläge und Freigaben. panelSession prüft STOP getrennt von Shift + STOP. |
| 12 | Keine unerwünschten CC | pendingSteps und playbackBackpressure prüfen Automation, blockierten USB-Ausgang, Sustain und Bend. |
| 13 | Unabhängige Clock | transportTests, globalSwitch und switchClockWhilePlaying prüfen 24 PPQN, Transportfilter und Quellenwechsel. |
| 14 | Einstellungen wiederherstellen | engineFiles, panelSession, toolTests und protectionTests prüfen Speichern, erneutes Öffnen, Warnungen und Sicherungskopien. |
| 15 | Sicher schließen | lifecycle, audio, failures und independentArp prüfen Sichtverlust, Stille im Modell, Freigaben und Rückkehr. |

### UI-Pflichtenheft §22 · Bedienversuch auf dem OP-1 Field

**Alle zwölf Fälle sind offen.** Zuerst die Aufgaben ohne Anleitung vorlegen. Die Spalte mit dem erwarteten Ergebnis dient der beobachtenden Person. Pro Aufgabe benötigte Handgriffe, Rückfragen, Fehlbedienungen und Ist-Ergebnis festhalten. Keine Seriennummern oder persönlichen Daten übernehmen.

| Nr. | Aufgabe | Beobachtung am Gerät |
|---|---|---|
| 1 | Studio öffnen | Shift und Blau halten, Rot klicken. Genau eine eigene Seite, kein hörbarer interner Ton. |
| 2 | Extern spielen | T1, Kanal 1, beide Wiedergabequellen aus. Tasten und vier CC am Empfänger prüfen. |
| 3 | Kanal ändern | Auf LIVE mit Shift + Blau wechseln. Eine zuvor gehaltene Taste am ursprünglichen Kanal beenden. |
| 4 | SEQ ganz ausschalten | Bei vier laufenden Patterns mit CC und Ratchets SEQ einmal drücken. Live, Take und Arp bleiben hörbar. |
| 5 | Recorder allein benutzen | SEQ OFF belassen. T3 wählen und REC starten. Kein Pattern-Paket am Empfänger. |
| 6 | Step setzen | 2 öffnen, Step mit Blau auswählen, Note hinzufügen und entfernen. Öffnen bleibt stumm. |
| 7 | Take aufnehmen | Im neuen Projekt REC, spielen, STOP. TAKES ON und Ereignisse auf der gewählten Spur. |
| 8 | Take hören | PLAY. Anschläge, Zeitabstände und Enden mit der Aufnahme vergleichen. |
| 9 | ARP aktivieren | 5, Blau klicken, Akkord greifen. Ohne SEQ eine Folge hören, mit STOP beenden. |
| 10 | Akkord lernen | 6, Rot, Grundton und weitere Töne, Rot. Form versetzt spielen. Abbruch mit Drum separat prüfen. |
| 11 | Speichern | STOP, 8, freier Slot, SAVE, Rot. Nach SAVE VERIFIED erneut laden. Überschreiben abbrechen und Inhalt kontrollieren. |
| 12 | Zum OP-1 zurück | Bei gehaltenen Noten und Pedal die Öffnungsgeste wiederholen. Keine hängenden Töne, vorherige Seite und Parameter wieder nutzbar. |

**Zusatzmessung für STOP** · Im normalen Betrieb am USB-Empfänger Note-Offs und erforderliche Freigaben erwarten. Bei aktiviertem Transportausgang während PLAY genau ein FC. Kein pauschales CC 120 oder 123. Dann Shift + STOP drücken. Auf benutzten USB-Kanälen CC 120 und 123 sowie die Bend-Rückstellung erfassen. Beim Test andere Klangerzeuger auf diesen Kanälen berücksichtigen.

### Zusatztest mit neuen Projekten

tests/session.inc simuliert mit 16 festen Startwerten 96000 Bedienaktionen in 48000 regulären Intervallen. Der USB-Empfänger ist zeitweise blockiert. Ein unabhängiger Zähler erfasst die tatsächlich im Testtreiber eingegangenen Noten und Pedalzustände. Nach je 150 Intervallen folgen STOP und das Kodieren und Dekodieren des Projekts im Arbeitsspeicher. Jeder Kontrollpunkt fordert eine leere Queue und freigegebene Stimmen und Pedale. Die 320 Kontrollpunkte bestanden lokal mit insgesamt 1850 Note-Ons. Physische Taster, USB-Latenz und Speichermedium bleiben Gegenstand der Geräteabnahme.

**Referenz für den Produktcode** · [Actions 49851930144](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49851930144) bestanden. Das Archiv mit ID 17025372141 enthielt das lokal bytegleiche Pack und alle 20 erwarteten Dateien. Die SHA-256 des Packs steht in [STATUS.md](STATUS.md).

## 1.0.0-a1 · Modus und Spur

tests/engines.inc prüft alte Schalterwerte, Moduswechsel, PLAY, HOLD, Quellenbesitz und T1–T4. 96.000 Bedienaktionen mit 1.558 Anschlägen und 320 geprüften STOP- und Speicherpunkten bestanden. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49933171665) bestanden.

## 1.0.0-a2 · Projekt und Bereichsgrenzen

tests/ranges.inc prüft Bereichswiedergabe, einmaligen Durchlauf, Aufnahme über die Grenze, Umkehrung, Rücklesen und Ablehnung ungültiger Grenzen. Ältere MSFP-Leser übernehmen die Aufnahmewerte für alle vier Spuren. Der v6-Test prüft die frühere Dateilänge separat. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49934097804) bestanden.

## 1.0.0-a3 · Hauptansichten und Navigation

Hostprüfung mit 3.003 Anschlägen in 96.000 Bedienaktionen. tests/interface.inc prüft Grenzen, Kollisionen und sichtbare Regler, tests/navigation.inc Rückkehr, T1–T4 und Akkordumkehrungen. Zwei lokale Übersichtsbilder aus den Zeichenaufrufen mit Ersatzschrift gesichtet. Kein Gerätebild. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49934651252) bestanden.

## 1.0.0-a4 · Piano Roll für Aufnahmen

tests/roll.inc und tests/ranges.inc prüfen unter anderem Split in Note-Off und neuen Anschlag am selben Zeitpunkt, Gruppentransposition, 4.096 Events, Stimmenende nach 180 ms, Spurwechsel, Loop und unveränderte Daten bei unmarkierter Cursorfahrt. 3.016 Anschläge und 320 STOP-Kontrollen im gemischten Bedienversuch. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49936442396) bestanden.

## 1.0.0-a5 · Piano Roll für Sequencer-Patterns

tests/roll.inc prüft direkte Wiedergabe, atomare Zurückweisung einer Kollision, Akkord und Bereich, Teilen, CC, Loop, Undo je Bank und unveränderte Aufnahme. 3.033 Anschläge im gemischten Bedienversuch. Die Abnahme am Gerät bleibt offen. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49937102953) bestanden.

## 1.0.0-a6 · Einzeldateien und MIDI-Konvertierung

tests/objects.inc prüft sechs Dateitypen, falsche Typen, Prüfsummen, Wertebereiche, Spur- und Bankgrenzen sowie SMF mit Akkord und CC in beiden Richtungen. Der Fehlertest deckt auch zu lange und ungenau darstellbare Inhalte ab. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49937882755) bestanden.

## 1.0.0-a7 · Sichere Dateioperationen

tests/named.inc prüft 163 passende MIDI-Dateien, Pfadgrenzen, Doppelnamen, Fehler beim Lesen, Schreiben, Rücklesen und Löschen sowie Zugriff auf eine intakte Sicherung. Geprüft wurde die simulierte Schnittstelle. Das Dateisystem am Gerät ist offen. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49938969083) bestanden.

## 1.0.0-a8 · Gemeinsamer Dateibrowser

tests/browser.inc prüft die acht Endungen über simulierte Tasten und Encoder. Hinzu kommen A/B-Rettung, Format 0 und 1, Spurisolation, direkte Wiedergabe und Bearbeitung, Projektvorgänger, Fehlerschutz und Layout. Der Blackfin-Build enthält jetzt den Browser. Kein Gerätetest. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49960026377) bestanden.

## 1.0.0-a9 · DJ und Casio-Modus

tests/dj.inc prüft Pausen, Ratchets, Notenüberlappungen, Velocity, 24 Tasten mit je 128 Tonhöhen, kurze Tastenfolgen, Bereichsgrenzen, Enden, USB-Stau, FC, FB, F8 und Rückkehr zu normaler Eingabe. Gemessen wurde ausschließlich im Hostmodell. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49961218218) bestanden.

## 1.0.0-a10 · Anzeigen und Bedienkontext

tests/session.inc prüft bei 96.000 Bedienaktionen auch 48.000 Layouts auf Textüberlappung. 2.996 Anschläge und 320 STOP- und Speicherkontrollen bestanden im Hostmodell. tests/interface.inc und tests/navigation.inc prüfen C2 bis C8, die Mixerbeschriftungen und den Rasterwechsel. Der DJ-Build des Vorgängers bestand beide Actions-Jobs. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49962420216) bestanden.

## 1.0.0-a10 · MIDI-Austausch über den Browser

tests/browser.inc und tools/interop.py prüfen den untransponierten Take, den Einzel-Export mit Transposition, vier Spuren mit Tempotrack und einen vollständigen Pattern-Durchlauf trotz engerer Loop-Grenzen. Noten, Note-Off-Velocity, CC, Kanäle, Zeitpunkte und Dateilänge stimmen überein. Nach Neustart liest das Studio den eigenen Mehrspurexport. Host und Mido sind lokal bestanden. Den erfolgreichen Doppelbuild von 63177af ohne Quelländerung weiterverwenden. Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49963511911) bestanden.

## 1.0.0-a11 · Aufnahmeschutz

ASan, UBSan und Mido bestanden. tests/record_session.inc prüft gemischte Aufnahmearten, Abbruch, Loop-Längen 1 und 2, Spurwechsel und Note-Off. Vier simultane Loops über 64 Takte, 96.000 Bedienaktionen und 48.000 Layouts geprüft. Geprüft im Hostmodell.

## 1.0.0-a12 · Transport und Navigation

ASan, UBSan und Mido bestanden. tests/transitions.inc prüft 336 Navigationswege, 1344 unterdrückte Druck-Dreh-Klick-Folgen, 120 Moduswechsel, sechs Wiederholungsfälle und die Aufnahme mit FA, F8 und FC. Die Wechselmatrix deckt jede Richtung zwischen den sechs musikalischen Modi auf allen vier Spuren ab. Für Note-Off prüft sie CONTINUE, Quellenwechsel, LOOP IN, Mute, DJ und Mono.

## 1.0.0-a13 · REC EDIT und Mehrfachauswahl

ASan, UBSan und Mido bestanden. tests/roll.inc prüft CC 60 und Note 60, gemischte Auswahl, drei Rückwege nach Aufnahme, LIFT, Undo und erneute MSFP-Kodierung. BF707 gegen Base 79 kompiliert. Keine Geräteprüfung.
