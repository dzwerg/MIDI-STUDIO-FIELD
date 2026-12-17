# MIDI STUDIO FIELD

Aktuelle Version: 1.0.0-a11 · experimentell

Aktuelle Entwicklungsphase: Feature Freeze 1.0 · Aufnahmeschutz

Letzter dokumentierter Commit: fix: protect armed takes and keep recorder playback on its original track (auf 66a73dd)

Letzter erfolgreicher Build: BF707 · Pack 24 · 235320 Byte · SHA-256 bea827fa124960b00c832ed5d721789e804275f4f3af494c594f907cefdffaa4

Letzter automatisierter Test: ASan, UBSan und Mido bestanden. tests/record_session.inc prüft gemischte Aufnahmearten, Abbruch, Loop-Längen 1 und 2, Spurwechsel und Note-Off. Vier simultane Loops über 64 Takte, 96.000 Bedienaktionen und 48.000 Layouts geprüft.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

PERFORMANCE prüft Aufnahmeart, Loop-Länge und Ersetzungsbestätigung für jede scharfe Spur vor der ersten Änderung. Beim Spurwechsel in REC bleiben Aufnahme und Wiedergabe an die ursprüngliche Spur gebunden. Die Step-Eingabe folgt der aktiven Spur. Behebt #5.

## Fertiggestellte Funktionen

Spuren, LIVE, SEQ, REC, gemeinsame Piano Roll, ARP, CHORD, PERFORMANCE, DJ/CASIO, Clock, Routing, Dateibrowser, Projekte und SMF sind implementiert und kompiliert.

## Teilweise implementierte Funktionen

OS NOTES unterstützt nur Noten. Eine vollständige BLE-Route einschließlich Clock ist nicht belegt.

## Softwareseitig getestete Funktionen

[Prüfplan](TESTPLAN.md) und [Actions pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 1.0.0-a11 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **P0** Übergänge, MIDI-Freigaben, Editor- und Dateisicherheit gegen §§1–26 prüfen. Weitere Aufgaben unter [TODO.md](TODO.md).

## Bekannte Fehler

Die Transportbeobachtung [#4](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/4) bleibt offen. Der OS-Eingang liegt hinter der Kanalfilterung und möglicher Tape-Steuerung. Weitere Grenzen in [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Technische Blockaden

Geräteabnahme offen. USB-Rollen und Zeitverhalten, BLE-Wege, interne Stille, Rückkehr und Datenträger müssen am echten System geprüft werden.

## Relevante Architekturentscheidungen

Der Recorder bindet die Eingänge beim Aufnahmestart. Erst nach gültiger Vorprüfung werden die Undo-Kopien geschrieben. Keine Formatänderung.

## Nächster konkreter Entwicklungsschritt

Moduswechsel, Transport, DJ und Bedienkontexte einschließlich Editoren untereinander prüfen.
