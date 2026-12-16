# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0-a3 · experimentell

Aktuelle Entwicklungsphase: D1 · Live, Step, Recorder und Arp

Letzter dokumentierter Commit: feat: separate play controls from setup and guard replace recording (auf 47164f5)

Letzter erfolgreicher Build: 0.10.0-a3 · BF707 Pack 12 zweimal bytegleich · 177452 Byte · SHA-256 21e06a25524550e5e497ea3cf55ddd59979d7cb349760ec79a868fb9c26d3b70

Letzter automatisierter Test: Host, Mido, tests/setup.inc und lokale Display-Simulation erfolgreich. 47164f5 bestand die GCC- und BF707-Jobs. [Actions zum Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Synth öffnet Setup, Drum führt zurück. Der Step-Editor zeigt bis zu 16 Tonhöhen. Pattern, Timing und CC haben eigene Seiten. Der Recorder unterscheidet automatische und manuelle Spurwahl. REPLACE fragt vor dem Ersetzen belegter Takes nach.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.9.0-a1 · ASan/UBSan und Mido bestanden. Im Host-Modell 64 Takte bei 300 BPM, vier Spuren mit je 16 Sequencer-Stimmen, Loop-Overdub, Bearbeitung und 6144 Clock-Pulsen. Alle 262208 Sequencer-Anschläge freigegeben, keine Queue-Verluste. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0-a3 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. Bedienungsauftrag 0.10.0 gemäß [Übergabe](HANDOVER.md), danach Geräteabnahme.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Phase D2 · Editorwerkzeuge, Akkorddialog und direktes MIDI-Routing. Danach Projektwarnungen, Dokumentation und Abnahme.
