# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0-a4 · experimentell

Aktuelle Entwicklungsphase: D2 · Editor, Akkorde und Routing

Letzter dokumentierter Commit: feat: expose edit tools, chord learning and channel routing directly (auf 883aa2d)

Letzter erfolgreicher Build: 0.10.0-a4 · BF707 Pack 12 zweimal bytegleich · 185020 Byte · SHA-256 49fd1e866d697b8d18cc2c4ecb206ef8cc11948bb0b98079c4e12b5b70a96768

Letzter automatisierter Test: Host und Mido einschließlich toolTests, Übergang MSFP 4/5/6 und lokaler Sichtprüfung der Zeichenbefehle bestanden. Beide Jobs für 883aa2d waren grün. [Actions zum Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

EDIT TOOLS bündelt Auswahl, CC, Raster, Zoom, Zwischenablage und Verlauf. LEARN zeigt Grundton und gespeicherte Noten. MSFP v6 sichert je Form den Referenzton. MIDI öffnet immer mit Eingangs- und Ausgangskanal, Thru und Port.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.9.0-a1 · ASan/UBSan und Mido bestanden. Im Host-Modell 64 Takte bei 300 BPM, vier Spuren mit je 16 Sequencer-Stimmen, Loop-Overdub, Bearbeitung und 6144 Clock-Pulsen. Alle 262208 Sequencer-Anschläge freigegeben, keine Queue-Verluste. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0-a4 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. Bedienungsauftrag 0.10.0 gemäß [Übergabe](HANDOVER.md), danach Geräteabnahme.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Phase D3 · Projekte, Warnung bei ungesicherten Änderungen und eindeutige Bestätigung vor Datenverlust. Danach Anleitung und Abnahme.
