# Übergabe · MIDI STUDIO FIELD 1.0

1.0.0-a10 auf [66a73dd](https://github.com/dzwerg/MIDI-STUDIO-FIELD/commit/66a73dda9b55f0290f7d142050dcf11dd0de288e) ist die eingefrorene Basis. [CI](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49963846458) erfolgreich. Kein Ausbau des Funktionsumfangs. Änderungen betreffen Abweichungen vom Lastenheft, Fehler, Tests und Dokumentation.

## Stand

1.0.0-a12 · fix: preserve note ownership on transport changes and external record start (auf 4feb09b)

BF707 · Pack 25 · 234000 Byte · SHA-256 278fc814e9196942852ce5c73c82c40c10d1b18751bf337f205beac34f31e44d

Alte Note-Offs verkürzen wiederholte Töne nach einem Wiedereinstieg nicht mehr. Ein empfangenes START unmittelbar nach REC vor dem ersten externen Puls erhält die Aufnahme. T1–T4 beenden bei laufender Step-Eingabe die bisherige automatische Wiedergabe. Behebt #6.

ASan, UBSan und Mido bestanden. tests/transitions.inc prüft 336 Navigationswege, 1344 unterdrückte Druck-Dreh-Klick-Folgen, 120 Moduswechsel, sechs Wiederholungsfälle und die Aufnahme mit FA, F8 und FC.

## Fortsetzung

Piano-Roll-Fokus, Mehrfachauswahl, Step-Einstellungen, Undo und Datenintegrität prüfen.

Vor Änderungen main abgleichen, [Arbeitsregeln](AGENTS.md), [Lastenheft](LASTENHEFT.md), [Status](STATUS.md), [Aufgaben](TODO.md), [Prüfplan](TESTPLAN.md), Änderungen und Einschränkungen lesen. Der UI-Auftrag einschließlich §26 hat Vorrang. Tastenmatrix und geteilte IN/OUT/LOOP-Aufdrucke siehe [Architektur](ARCHITECTURE.md).

Die reale Abnahme ist Sache des Auftraggebers. Nur 0.3.0-a1 wurde teilweise am OP-1 Field erprobt. #2–4 bleiben bis zur Gerätemessung offen. #1 betrifft separat die Verfügbarkeit der MIDItracks-Quelle. Keine Installation oder RUN4-Tests durch Agenten. Keine stabile Veröffentlichung ohne ausdrückliche Freigabe.

[Build](BUILD.md) · [Anleitung](CONTROLS.md) · [Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml). Die CI prüft Assertions mit ASan/UBSan und Mido unter Ubuntu. Windows erzeugt das Pack zweimal für Base 79. Der Firmwarestand ist OS 1.7.3+0. Keine Herstellerfirmware im Paket.
