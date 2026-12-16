# Prüfkriterien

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
