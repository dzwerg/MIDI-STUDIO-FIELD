# MIDI STUDIO FIELD

Aktuelle Version: 1.0.0-a13 · experimentell

Aktuelle Entwicklungsphase: Feature Freeze 1.0 · REC EDIT und Mehrfachauswahl

Letzter dokumentierter Commit: fix: preserve note selection and MIDI data in recorder edits (auf 645b922)

Letzter erfolgreicher Build: BF707 · Pack 26 · 235048 Byte · SHA-256 278568735c60c5aee37bcea6f950b245f25a223fb0c39a23f52982143811a370

Letzter automatisierter Test: ASan, UBSan und Mido bestanden. tests/roll.inc prüft CC 60 und Note 60, gemischte Auswahl, drei Rückwege nach Aufnahme, LIFT, Undo und erneute MSFP-Kodierung.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Bei gleichem Zeitpunkt erhält die passende Note Vorrang vor anderen Ereignissen. Die Änderung von Notenlänge oder Velocity lässt Controller und Program Change in gemischten Auswahlen unverändert. Nach einer Aufnahme hinter Mixer, Clock oder Dateibrowser wird die Auswahl verworfen und die Zuordnung von Anschlag und Ende erneuert. Korrektur zu #7.

## Fertiggestellte Funktionen

Spuren, LIVE, SEQ, REC, gemeinsame Piano Roll, ARP, CHORD, PERFORMANCE, DJ/CASIO, Clock, Routing, Dateibrowser, Projekte und SMF sind implementiert und kompiliert.

## Teilweise implementierte Funktionen

OS NOTES unterstützt nur Noten. Eine vollständige BLE-Route einschließlich Clock ist nicht belegt.

## Softwareseitig getestete Funktionen

[Prüfplan](TESTPLAN.md) und [Actions pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml). [Vorgänger 645b922](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/50053584448) bestanden. Den Actions-Lauf des Pausenstands bei Fortsetzung prüfen.

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 1.0.0-a13 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **P0** Nach der Pause CI für 1.0.0-a13 und #7 prüfen. Undo bei vollem Speicher über mehrere Spuren, Wechsel zwischen Noten- und CC-Zwischenablage, ausstehende USB-Ereignisse und Schutz der Browserdateien abschließend prüfen. Weitere Aufgaben unter [TODO.md](TODO.md).

## Bekannte Fehler

Die Transportbeobachtung [#4](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/4) bleibt offen. Der OS-Eingang liegt hinter der Kanalfilterung und möglicher Tape-Steuerung. Weitere Grenzen in [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Technische Blockaden

Geräteabnahme offen. USB-Rollen und Zeitverhalten, BLE-Wege, interne Stille, Rückkehr und Datenträger müssen am echten System geprüft werden.

## Relevante Architekturentscheidungen

Der Editor behält die FIFO-Zuordnung für wiederholte Tonhöhen bei und erneuert sie bei Änderungen im Hintergrund. Das Projektformat bleibt MSFP 7.

## Nächster konkreter Entwicklungsschritt

Auf Wunsch des Auftraggebers nach diesem Commit pausiert. Bei Fortsetzung zuerst den zugehörigen CI-Lauf und #7 prüfen, dann die ausstehenden Regressionen und den RC1-Abschluss bearbeiten.
