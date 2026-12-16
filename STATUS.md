# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0-a6 · experimentell

Aktuelle Entwicklungsphase: D4 · USB-Stau und Clock-Wechsel

Letzter dokumentierter Commit: fix: retire queued playback by track and preserve independent clock and releases (auf 13ffd98)

Letzter erfolgreicher Build: 0.10.0-a6 · BF707 Pack 12 zweimal bytegleich · 189480 Byte · SHA-256 aed1371ca6f72b914836126bca52827f715b268864480d18a96ceed82a6dca59

Letzter automatisierter Test: Host-Suite und Mido bestanden. Neuer Test playbackBackpressure reproduzierte zuerst ein verwaistes CC64=0. Nach Korrektur sind auch gemeinsam belegte Tonhöhen, einzelne Spuren, Bend-Rückstellung, STOP und Clock-Wechsel grün. [Actions für 13ffd98](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49846394342) bestanden. [Actions zum Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Bei einer blockierten Verbindung verwirft das Abschalten jetzt auch pro Spur vorgemerkte Pattern- und Take-Ereignisse. Maßgeblich für die Freigabe von Sustain und Pitch Bend sind bereits übermittelte Werte. STOP entfernt ungesendete Anschläge. Der Wechsel zwischen interner und externer Clock erhält Transportposition und aktive Stimmen.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.9.0-a1 · ASan/UBSan und Mido bestanden. Im Host-Modell 64 Takte bei 300 BPM, vier Spuren mit je 16 Sequencer-Stimmen, Loop-Overdub, Bearbeitung und 6144 Clock-Pulsen. Alle 262208 Sequencer-Anschläge freigegeben, keine Queue-Verluste. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0-a6 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. Bedienungsauftrag 0.10.0 gemäß [Übergabe](HANDOVER.md), danach Geräteabnahme.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Letzter Bedienabgleich mit Layout- und Navigationsprüfungen, danach Anleitung und Abnahmepaket.
