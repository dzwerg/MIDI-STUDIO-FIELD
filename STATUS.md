# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0-a7 · experimentell

Aktuelle Entwicklungsphase: D5 · Anzeige und Bedienkontext

Letzter dokumentierter Commit: fix: clarify controller state and isolate edit commands with display regression tests (auf 456c271)

Letzter erfolgreicher Build: 0.10.0-a7 · BF707 Pack 12 zweimal bytegleich · 190992 Byte · SHA-256 56e36c1cb7deccd0a3c090ed50bccd0baf8c6df930447e4ee8b6134f72e2776a

Letzter automatisierter Test: Host-Suite und Mido bestanden. Neuer Layouttest reproduzierte eine Kollision von SUS mit OCT -4 TR -48. Nach Anpassung sind die geprüften Textfelder, vier Encoder je Ansicht und die Dialoge im Hostmodell frei von Überlappungen. [Actions für 456c271](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49848578000) bestanden. [Actions zum Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

LIVE zeigt CONTROLLER im passiven Grundzustand. Die Spurfelder berücksichtigen die globalen Schalter. Der Mixer zeigt die gespeicherte Freigabe. PLAY und REC funktionieren auch aus der Hilfe. Shift + Lift und Shift + Drop ändern nur im passenden Editor den Verlauf. Dialoge verdecken den Hintergrund vollständig.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.9.0-a1 · ASan/UBSan und Mido bestanden. Im Host-Modell 64 Takte bei 300 BPM, vier Spuren mit je 16 Sequencer-Stimmen, Loop-Overdub, Bearbeitung und 6144 Clock-Pulsen. Alle 262208 Sequencer-Anschläge freigegeben, keine Queue-Verluste. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0-a7 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. Bedienungsauftrag 0.10.0 gemäß [Übergabe](HANDOVER.md), danach Geräteabnahme.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Phase E mit Schnellstart und vollständiger Bedienungsanleitung. Danach Phase F und die Geräteabnahme vorbereiten.
