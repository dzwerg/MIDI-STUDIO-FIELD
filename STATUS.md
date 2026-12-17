# MIDI STUDIO FIELD

Aktuelle Version: 1.0.0-a12 · experimentell

Aktuelle Entwicklungsphase: Feature Freeze 1.0 · Transport und Navigation

Letzter dokumentierter Commit: fix: preserve note ownership on transport changes and external record start (auf 4feb09b)

Letzter erfolgreicher Build: BF707 · Pack 25 · 234000 Byte · SHA-256 278fc814e9196942852ce5c73c82c40c10d1b18751bf337f205beac34f31e44d

Letzter automatisierter Test: ASan, UBSan und Mido bestanden. tests/transitions.inc prüft 336 Navigationswege, 1344 unterdrückte Druck-Dreh-Klick-Folgen, 120 Moduswechsel, sechs Wiederholungsfälle und die Aufnahme mit FA, F8 und FC.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Alte Note-Offs verkürzen wiederholte Töne nach einem Wiedereinstieg nicht mehr. Ein empfangenes START unmittelbar nach REC vor dem ersten externen Puls erhält die Aufnahme. T1–T4 beenden bei laufender Step-Eingabe die bisherige automatische Wiedergabe. Behebt #6.

## Fertiggestellte Funktionen

Spuren, LIVE, SEQ, REC, gemeinsame Piano Roll, ARP, CHORD, PERFORMANCE, DJ/CASIO, Clock, Routing, Dateibrowser, Projekte und SMF sind implementiert und kompiliert.

## Teilweise implementierte Funktionen

OS NOTES unterstützt nur Noten. Eine vollständige BLE-Route einschließlich Clock ist nicht belegt.

## Softwareseitig getestete Funktionen

[Prüfplan](TESTPLAN.md) und [Actions pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml). [Aufnahmeschutz](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/50052511813) erfolgreich.

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 1.0.0-a12 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **P0** Piano Roll, MIDI-Routing und Dateisicherheit abschließen. Weitere Aufgaben unter [TODO.md](TODO.md).

## Bekannte Fehler

Die Transportbeobachtung [#4](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/4) bleibt offen. Der OS-Eingang liegt hinter der Kanalfilterung und möglicher Tape-Steuerung. Weitere Grenzen in [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Technische Blockaden

Geräteabnahme offen. USB-Rollen und Zeitverhalten, BLE-Wege, interne Stille, Rückkehr und Datenträger müssen am echten System geprüft werden.

## Relevante Architekturentscheidungen

Der Player ordnet nach einer Unterbrechung noch offene frühere Notenenden in FIFO-Reihenfolge zu. Gerätezeit und USB-Zeitverhalten bleiben separat zu messen.

## Nächster konkreter Entwicklungsschritt

Piano-Roll-Fokus, Mehrfachauswahl, Step-Einstellungen, Undo und Datenintegrität prüfen.
