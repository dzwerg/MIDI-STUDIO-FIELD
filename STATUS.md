# MIDI STUDIO FIELD

Aktuelle Version: 0.7.0-a1 · experimentell

Aktuelle Entwicklungsphase: 7 · Arpeggiator und Chord Mode

Letzter dokumentierter Commit: feat: add four arpeggiators and recordable chord shapes to live and step entry (auf bb125a0)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 10 · 127204 Byte · SHA-256 c54213c990cafc0265bfc4ca414c97ccdec740b083fdca14e3d422a9718fe6fd

Letzter automatisierter Test: ASan/UBSan für fünf Reihenfolgen, vier unabhängige Raten, Swing, Hold, Gate, Akkordlernen, Step-Eingabe und Aufnahme generierter Noten bestanden.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Arpeggiator und Chord Mode implementiert, kompiliert und am Host getestet. Alle neun Ansichten erreichbar.

## Fertiggestellte Funktionen

Arpeggiator pro Spur mit fünf Reihenfolgen, vier Oktaven, Gate, Swing und Hold. Acht Formen mit je bis zu 16 Tönen, Step- und Recorder-Integration, Zuordnung externer Thru-Noten. MSFP v4 liest v1–3.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

ASan/UBSan für fünf Reihenfolgen, vier unabhängige Raten, Swing, Hold, Gate, Akkordlernen, Step-Eingabe und Aufnahme generierter Noten bestanden. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.7.0-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.8** SMF 0 und 1, Datei-Auswahl, polyphoner Import, Export und Gegenprobe mit einem unabhängigen Reader. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Eingabetasten behalten die beim Anschlag erzeugten Noten. Generierte Noten werden vor der Spurtransposition gespeichert. Transportunabhängiger Live-Takt und positionsgenaue Aufnahme der erzeugten Pulse.

## Nächster konkreter Entwicklungsschritt

Standard-MIDI-Dateien ins Projekt importieren und Takes sowie Pattern als MIDI-Dateien exportieren.
