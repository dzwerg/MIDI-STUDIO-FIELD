# MIDI STUDIO FIELD

Aktuelle Version: 0.9.3-a1 · experimentell

Aktuelle Entwicklungsphase: 9 · Übergang zur Geräteabnahme

Letzter dokumentierter Commit: fix: initialize first continue after boot and project changes (auf c47ad1d)

Letzter erfolgreicher Build: 0.9.3-a1 · BF707 Pack 12 zweimal bytegleich · 146996 Byte · SHA-256 986b7ecb7afb097dcdf47f987e4746d4075fc855a93683f600af4a3fcc042245

Letzter automatisierter Test: [0.9.2-a1 erfolgreich](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49802091470), einschließlich der Dateitests. [Aktueller Lauf nach Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml) enthält zusätzlich firstContinue.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Erstes CONTINUE berücksichtigt Step-Versatz und Clock-Phase. SAVE und DELETE erkennen auch geänderte beschädigte Kopien. MIDI-Export berücksichtigt belegte Namen außerhalb der sichtbaren Liste. Externe Pulse halten den internen Clock-Termin aktuell. Timeout und Überlauf beim Panic berücksichtigen ausgehendes STOP.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.9.0-a1 · ASan/UBSan und Mido bestanden. Im Host-Modell 64 Takte bei 300 BPM, vier Spuren mit je 16 Sequencer-Stimmen, Loop-Overdub, Bearbeitung und 6144 Clock-Pulsen. Alle 262208 Sequencer-Anschläge freigegeben, keine Queue-Verluste. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.9.3-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.9.3** Actions und Abnahme nach [TESTPLAN.md](TESTPLAN.md). Siehe [Übergabe](HANDOVER.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Bei grünem Build am Gerät zunächst #2 prüfen, danach #3 und #4. Messwerte und Versionsangaben je Kriterium erfassen.
