# MIDI STUDIO FIELD

Aktuelle Version: 0.9.2-a1 · experimentell

Aktuelle Entwicklungsphase: 9 · Projektverwaltung und MIDI-Dateien

Letzter dokumentierter Commit: fix: recheck damaged project copies and reserve hidden MIDI filenames (auf 4aefcd0)

Letzter erfolgreicher Build: 0.9.2-a1 · BF707 Pack 12 zweimal bytegleich · 146948 Byte · SHA-256 2e6ba470a7393675b6d15dad478ed199fa2e7111278be1ea7fa73cbbbc41ab0a

Letzter automatisierter Test: [0.9.1-a1 erfolgreich](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49801638500), einschließlich Timeout, CONTINUE und STOP nach Queue-Überlauf. Neue Dateitests im aktuellen Push prüfen.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

SAVE und DELETE erkennen auch geänderte beschädigte Kopien. MIDI-Export berücksichtigt belegte Namen außerhalb der sichtbaren Liste. Externe Pulse halten den internen Clock-Termin aktuell. Timeout und Überlauf beim Panic berücksichtigen ausgehendes STOP.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.9.0-a1 · ASan/UBSan und Mido bestanden. Im Host-Modell 64 Takte bei 300 BPM, vier Spuren mit je 16 Sequencer-Stimmen, Loop-Overdub, Bearbeitung und 6144 Clock-Pulsen. Alle 262208 Sequencer-Anschläge freigegeben, keine Queue-Verluste. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.9.2-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.9** Dateitests und Abnahmevorbereitung. Siehe [Übergabe](HANDOVER.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Actions für 0.9.2 prüfen und ausstehende Geräteabnahmen zuordnen.
