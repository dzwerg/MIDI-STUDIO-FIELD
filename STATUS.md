# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0-a7 · experimentell

Aktuelle Entwicklungsphase: E · Anleitung und Schnellstart

Letzter dokumentierter Commit: docs: publish 0.10 quick start and complete German operating guide (auf 78eb708)

Letzter erfolgreicher Build: 0.10.0-a7 · BF707 Pack 12 zweimal bytegleich · 190992 Byte · SHA-256 56e36c1cb7deccd0a3c090ed50bccd0baf8c6df930447e4ee8b6134f72e2776a

Letzter automatisierter Test: Kurzanleitung, acht Kapitel, Belegung Shift + STOP, lokale Markdown-Verweise und Tabellen geprüft. [Actions für 78eb708](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49849434242) mit Sanitizern und Doppelbuild bestanden. Keine lokale Neuausführung für reine Dokumentationsänderungen. [Actions zum Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

README enthält den Schnellstart. CONTROLS beschreibt alle acht Bereiche, globale Schalter, Mixer, Clock, Hilfe, Sicherung und Wiederherstellung. Das Actions-Artefakt soll alle Markdown-Verweise auch offline enthalten.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.10.0-a7 · Kompiliert und softwareseitig mit aktiven Assertions, ASan/UBSan und Mido geprüft. Enthalten sind unabhängige Wiedergabe, Controller-Start, STOP und Panic, Anzeige und Navigation, Projektschutz, MSFP v1–6, SMF sowie der Lasttest mit 64 Takten bei 300 BPM, vier Spuren zu je 16 Sequencer-Stimmen, Loop-Overdub und 6144 Clock-Pulsen.

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0-a7 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. Experimentellen 0.10.0-Build verifizieren. Geräteabnahme siehe [TESTPLAN.md](TESTPLAN.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Phase F. Die 15 Softwarekriterien und zwölf Bedienaufgaben zuordnen, 0.10.0 experimentell bauen, vergleichen, verpacken und den Abnahmestand dokumentieren.
