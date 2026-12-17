# Übergabe · MIDI STUDIO FIELD 1.0

1.0.0-a10 auf [66a73dd](https://github.com/dzwerg/MIDI-STUDIO-FIELD/commit/66a73dda9b55f0290f7d142050dcf11dd0de288e) ist die eingefrorene Basis. [CI](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49963846458) erfolgreich. Kein Ausbau des Funktionsumfangs. Änderungen betreffen Abweichungen vom Lastenheft, Fehler, Tests und Dokumentation.

## Stand

1.0.0-a13 · fix: preserve note selection and MIDI data in recorder edits (auf 645b922)

BF707 · Pack 26 · 235048 Byte · SHA-256 278568735c60c5aee37bcea6f950b245f25a223fb0c39a23f52982143811a370

Bei gleichem Zeitpunkt erhält die passende Note Vorrang vor anderen Ereignissen. Die Änderung von Notenlänge oder Velocity lässt Controller und Program Change in gemischten Auswahlen unverändert. Nach einer Aufnahme hinter Mixer, Clock oder Dateibrowser wird die Auswahl verworfen und die Zuordnung von Anschlag und Ende erneuert. Korrektur zu #7.

ASan, UBSan und Mido bestanden. tests/roll.inc prüft CC 60 und Note 60, gemischte Auswahl, drei Rückwege nach Aufnahme, LIFT, Undo und erneute MSFP-Kodierung.

## Fortsetzung

Auf Wunsch des Auftraggebers nach diesem Commit pausiert. Bei Fortsetzung zuerst den zugehörigen CI-Lauf und #7 prüfen, dann die ausstehenden Regressionen und den RC1-Abschluss bearbeiten.

Vor Änderungen main abgleichen, [Arbeitsregeln](AGENTS.md), [Lastenheft](LASTENHEFT.md), [Status](STATUS.md), [Aufgaben](TODO.md), [Prüfplan](TESTPLAN.md), Änderungen und Einschränkungen lesen. Der UI-Auftrag einschließlich §26 hat Vorrang. Tastenmatrix und geteilte IN/OUT/LOOP-Aufdrucke siehe [Architektur](ARCHITECTURE.md).

Die reale Abnahme ist Sache des Auftraggebers. Nur 0.3.0-a1 wurde teilweise am OP-1 Field erprobt. #2–4 bleiben bis zur Gerätemessung offen. #1 betrifft separat die Verfügbarkeit der MIDItracks-Quelle. Keine Installation oder RUN4-Tests durch Agenten. Keine stabile Veröffentlichung ohne ausdrückliche Freigabe.

[Build](BUILD.md) · [Anleitung](CONTROLS.md) · [Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml). Die CI prüft Assertions mit ASan/UBSan und Mido unter Ubuntu. Windows erzeugt das Pack zweimal für Base 79. Der Firmwarestand ist OS 1.7.3+0. Keine Herstellerfirmware im Paket.
