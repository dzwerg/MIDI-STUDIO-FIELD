# Übergabe · MIDI STUDIO FIELD 1.0

1.0.0-a10 auf [66a73dd](https://github.com/dzwerg/MIDI-STUDIO-FIELD/commit/66a73dda9b55f0290f7d142050dcf11dd0de288e) ist die eingefrorene Basis. [CI](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49963846458) erfolgreich. Kein Ausbau des Funktionsumfangs. Änderungen betreffen Abweichungen vom Lastenheft, Fehler, Tests und Dokumentation.

## Stand

1.0.0-a11 · fix: protect armed takes and keep recorder playback on its original track (auf 66a73dd)

BF707 · Pack 24 · 235320 Byte · SHA-256 bea827fa124960b00c832ed5d721789e804275f4f3af494c594f907cefdffaa4

PERFORMANCE prüft Aufnahmeart, Loop-Länge und Ersetzungsbestätigung für jede scharfe Spur vor der ersten Änderung. Beim Spurwechsel in REC bleiben Aufnahme und Wiedergabe an die ursprüngliche Spur gebunden. Die Step-Eingabe folgt der aktiven Spur. Behebt #5.

ASan, UBSan und Mido bestanden. tests/record_session.inc prüft gemischte Aufnahmearten, Abbruch, Loop-Längen 1 und 2, Spurwechsel und Note-Off. Vier simultane Loops über 64 Takte, 96.000 Bedienaktionen und 48.000 Layouts geprüft.

## Fortsetzung

Moduswechsel, Transport, DJ und Bedienkontexte einschließlich Editoren untereinander prüfen.

Vor Änderungen main abgleichen, [Arbeitsregeln](AGENTS.md), [Lastenheft](LASTENHEFT.md), [Status](STATUS.md), [Aufgaben](TODO.md), [Prüfplan](TESTPLAN.md), Änderungen und Einschränkungen lesen. Der UI-Auftrag einschließlich §26 hat Vorrang. Tastenmatrix und geteilte IN/OUT/LOOP-Aufdrucke siehe [Architektur](ARCHITECTURE.md).

Die reale Abnahme ist Sache des Auftraggebers. Nur 0.3.0-a1 wurde teilweise am OP-1 Field erprobt. #2–4 bleiben bis zur Gerätemessung offen. #1 betrifft separat die Verfügbarkeit der MIDItracks-Quelle. Keine Installation oder RUN4-Tests durch Agenten. Keine stabile Veröffentlichung ohne ausdrückliche Freigabe.

[Build](BUILD.md) · [Anleitung](CONTROLS.md) · [Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml). Die CI prüft Assertions mit ASan/UBSan und Mido unter Ubuntu. Windows erzeugt das Pack zweimal für Base 79. Der Firmwarestand ist OS 1.7.3+0. Keine Herstellerfirmware im Paket.
