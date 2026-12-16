# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0 · experimentell

Aktuelle Entwicklungsphase: UI & USABILITY REWORK 1.0 · Bestandsaufnahme und Festlegung der Bedienung

Letzter dokumentierter Commit: docs: adopt the binding UI rework and verify the shared loop keys (auf cf244e9)

Letzter erfolgreicher Build: 0.10.0 · BF707 Pack 13 zweimal bytegleich · 191204 Byte · SHA-256 7b5b017c49ca905c98c5a28675030049449401486fb5faf8d25e3f977c867817

Letzter automatisierter Test: [cf244e9](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49853499560) nach erneutem Start des zuvor abgebrochenen Downloads grün. Nur Dokumentation in diesem Schritt.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Ausgangsstand 0.10.0, Pack 13. LASTENHEFT.md §§1–26 ersetzt die Bedienvorgaben. Funktionen und Tasten sind in ARCHITECTURE.md zugeordnet. Rework noch in Entwicklung.

## Fertiggestellte Funktionen

Implementiert und kompiliert sind acht Hauptbereiche, global getrennte Pattern- und Take-Wiedergabe, vier Spuren mit eigenen Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export. Die Bedienung ist im [Schnellstart](README.md#schnellstart) und in der [vollständigen Anleitung](CONTROLS.md) beschrieben.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

Alle 15 UI-Regressionsfälle bestanden im Hostmodell. Ubuntu mit ASan/UBSan und Mido sowie Windows mit zwei unabhängigen Blackfin-Builds gegen Base 79 waren erfolgreich. Eingeschlossen sind Layout, Projektschutz, MSFP v6, SMF, 64 Takte bei 300 BPM mit vier Spuren zu je 16 Sequencer-Stimmen, Loop-Overdub und 6144 Clock-Pulsen. Der zusätzliche Gestentest verwendet neue Projekte, zeitweise blockierte Ausgabe und 320 Stopps mit Speicherkontrolle.

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0 und das Rework liegt keine Geräteabnahme vor.

## Offene Aufgaben

Modus-Isolation, Spurwahl, Ansichten, Werkzeuge, Speicher und DJ gemäß [TODO.md](TODO.md). Anschließend Bedienversuch und Geräteabnahme #2–4.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Modus und Unteransicht trennen. T1–T4 und Transport isolieren, Generatorfreigaben explizit ableiten und Regressionen auf geänderte Bedienwege umstellen.
