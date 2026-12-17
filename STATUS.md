# MIDI STUDIO FIELD

Aktuelle Version: 1.0.0-a5 · experimentell

Aktuelle Entwicklungsphase: UI & USABILITY REWORK 1.0 · Piano Roll für Sequencer-Patterns

Letzter dokumentierter Commit: feat: edit sequencer voices directly in the shared piano roll (auf 23bf985)

Letzter erfolgreicher Build: 1.0.0-a5 · BF707 Pack 18 zweimal bytegleich · 202516 Byte · SHA-256 6d217216cf18d601d7b8b9c7656113e69e1a458b427e0e0058ed2be93ca93faf

Letzter automatisierter Test: Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49937102953) bestanden. [Aktuelle Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

SEQ EDIT und REC EDIT nutzen dieselbe Ansicht, Tasten und Werkzeuge. Die Pattern-Bearbeitung in src/pattern_roll.inc schreibt direkt in den aktiven Speicher. Stimmenreihenfolge und Step-Einstellungen bleiben bei Tonhöhen-, Längen- und Velocity-Änderungen erhalten.

## Fertiggestellte Funktionen

Die musikalischen Engines für Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export wurden aus 0.10.0 übernommen.

- Modus und Spur · 1, 2, 3, 5 und 6 spielen unmittelbar LIVE, SEQ, REC, ARP und CHORD. 7 kombiniert explizite Spureinstellungen. Moduswechsel geben Noten und HOLD frei. T1–T4 wählen die Spur. Die früheren globalen Schalter haben keine Wirkung.

- Projekt und Bereichsgrenzen · MSFP 7 sichert Aufnahmeart, Taktzahl und Quantisierung je Spur, Umkehrung, Oktave, Transposition und Velocity je Akkord sowie Loop-Positionen je Pattern und Aufnahme. Abspiel- und Aufnahme-Engines verwenden halboffene Bereiche. Der Anschluss an die neuen Ansichten folgt.

- Hauptansichten und Navigation · LIVE, SEQ, REC, ARP, CHORD und PERFORMANCE haben Einzelansichten. REC zeigt offene und abgeschlossene Noten in der Piano Roll. 4, Shift + 4 und Shift + 8 steuern den Kontext. Nur der Mixer zeigt vier Spuren. Gedrücktes Drehen, Synth und Drum als Menütasten sowie Zeitlimits für Bestätigungen entfallen.

- Piano Roll für Aufnahmen · REC EDIT verwendet die Belegung aus §26.4 einschließlich Vorhören, Markierungen, Bereichen, Schere, LIFT, DROP, IN, OUT und LOOP. Die begrenzten Undo-Speicher trennen Spur und Pattern. Die SHIFT-Werkzeuge ändern Raster, Zoom, Transposition und CC.

- Piano Roll für Sequencer-Patterns · SEQ EDIT und REC EDIT nutzen dieselbe Ansicht, Tasten und Werkzeuge. Die Pattern-Bearbeitung in src/pattern_roll.inc schreibt direkt in den aktiven Speicher. Stimmenreihenfolge und Step-Einstellungen bleiben bei Tonhöhen-, Längen- und Velocity-Änderungen erhalten.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

Historischer Nachweis bis 0.10.0 im [Testplan](TESTPLAN.md). Für den neuen Stand sind die Tests dort je Zwischenversion aufgeführt.

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0 und das Rework liegt keine Geräteabnahme vor.

## Offene Aufgaben

Ansichten, Werkzeuge, Speicher und DJ gemäß [TODO.md](TODO.md). Anschließend Bedienversuch und Geräteabnahme #2–4.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Die Dateien über Shift + 8 beziehungsweise 8 vereinheitlichen. In src/files.hpp und storage.hpp MSFP und A/B-Rettung erhalten. Base 79 listet Namen bis 39 Zeichen mit op1f_list, maximal 1 MiB pro Schreibvorgang. Datenzugriffe im Frame außerhalb der Wiedergabe. Danach DJ.
