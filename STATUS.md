# MIDI STUDIO FIELD

Aktuelle Version: 1.0.0-a10 · experimentell

Aktuelle Entwicklungsphase: UI & USABILITY REWORK 1.0 · MIDI-Austausch über den Browser

Letzter dokumentierter Commit: test: cross-read the exported browser files with Mido (auf 63177af)

Letzter erfolgreicher Build: 1.0.0-a10 · BF707 Pack 23 zweimal bytegleich · 234692 Byte · SHA-256 b1b2583cc6f2cc743cd98510f6888eda821e3c8909d1ef5ed6e0d168f5fc1eaf

Letzter automatisierter Test: Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49963511911) bestanden. [Aktuelle Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Mido liest die über SAVE, EXPORT MID und ALL TAKES ausgegebenen Bytes unabhängig vom Studio. Die neue Prüfung ergänzt den direkten Dateiformattest. Das Pack bleibt unverändert bei Version 23.

## Fertiggestellte Funktionen

Die musikalischen Engines für Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export wurden aus 0.10.0 übernommen.

- Modus und Spur · 1, 2, 3, 5 und 6 spielen unmittelbar LIVE, SEQ, REC, ARP und CHORD. 7 kombiniert explizite Spureinstellungen. Moduswechsel geben Noten und HOLD frei. T1–T4 wählen die Spur. Die früheren globalen Schalter haben keine Wirkung.

- Projekt und Bereichsgrenzen · MSFP 7 sichert Aufnahmeart, Taktzahl und Quantisierung je Spur, Umkehrung, Oktave, Transposition und Velocity je Akkord sowie Loop-Positionen je Pattern und Aufnahme. Abspiel- und Aufnahme-Engines verwenden halboffene Bereiche.

- Hauptansichten und Navigation · LIVE, SEQ, REC, ARP, CHORD und PERFORMANCE haben Einzelansichten. REC zeigt offene und abgeschlossene Noten in der Piano Roll. 4, Shift + 4 und Shift + 8 steuern den Kontext. Nur der Mixer zeigt vier Spuren. Gedrücktes Drehen, Synth und Drum als Menütasten sowie Zeitlimits für Bestätigungen entfallen.

- Piano Roll für Aufnahmen · REC EDIT verwendet die Belegung aus §26.4 einschließlich Vorhören, Markierungen, Bereichen, Schere, LIFT, DROP, IN, OUT und LOOP. Die begrenzten Undo-Speicher trennen Spur und Pattern. Die SHIFT-Werkzeuge ändern Raster, Zoom, Transposition und CC.

- Piano Roll für Sequencer-Patterns · SEQ EDIT und REC EDIT nutzen dieselbe Ansicht, Tasten und Werkzeuge. Die Pattern-Bearbeitung in src/pattern_roll.inc schreibt direkt in den aktiven Speicher. Stimmenreihenfolge und Step-Einstellungen bleiben bei Tonhöhen-, Längen- und Velocity-Änderungen erhalten.

- Einzeldateien und MIDI-Konvertierung · Die neue Dateischicht für .seq, .sqb, .chd, .chb, .arp und .ctl verwendet die bestehenden Projektfelder, Typprüfung und CRC. Sie lädt zunächst in den Arbeitsspeicher für Dateien und übernimmt nur die angeforderten Daten. Der MIDI-Renderer kann ein vollständiges Pattern exportieren. Der Import erfasst Einschränkungen bei Zeit, Länge, Stimmen, CC und anderen Daten.

- Sichere Dateioperationen · Die Dateischicht liest den gemeinsamen Ordner nach Endungen, prüft Namenskonflikte und bindet Änderungen an den geprüften Dateiinhalt. Vor Ersetzen erzeugt sie eine geprüfte Sicherung. Umbenennen kopiert zuerst und entfernt das unveränderte Original nach dem Rücklesen.

- Gemeinsamer Dateibrowser · 8 und Shift + 8 öffnen denselben Browser mit passenden Dateien. Namen, Einzelobjekte und Bänke, bestätigte Aktionen, Projektsicherungen, alte A/B-Lesedaten und MIDI-Import mit Verlustanzeige sind angeschlossen. REC speichert eine Aufnahme und exportiert wahlweise alle vier Spuren. Setup trennt MIDI-Dateioptionen von der musikalischen Bedienung.

- DJ und Casio-Modus · In SEQ und REC einschließlich EDIT schaltet ein zweites PLAY in DJ. Jede Taste erhält einen eigenen Akkord mit gespeicherter Velocity. Der Cursor folgt den Anschlägen und überspringt reine Pausen. PLAY setzt phasenrichtig fort. STOP gibt die Stimmen frei und verlässt DJ. Automatik und DJ teilen sich den Positionszeiger.

- Anzeigen und Bedienkontext · Das kleine Raster im Mixer zeigt das aktive Pattern und die Wiedergabeposition. Kanal und Port bleiben in SETUP. Im Recorder folgt die Tonlage dem sichtbaren Zeitbereich. Ein Wechsel aus SEQ EDIT stellt das richtige Zeitraster der Aufnahmespur wieder her.

- MIDI-Austausch über den Browser · Mido liest die über SAVE, EXPORT MID und ALL TAKES ausgegebenen Bytes unabhängig vom Studio. Die neue Prüfung ergänzt den direkten Dateiformattest. Das Pack bleibt unverändert bei Version 23.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

Historischer Nachweis bis 0.10.0 im [Testplan](TESTPLAN.md). Für den neuen Stand sind die Tests dort je Zwischenversion aufgeführt.

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0 und das Rework liegt keine Geräteabnahme vor.

## Offene Aufgaben

Softwareabnahme und Testpaket gemäß [TODO.md](TODO.md). Anschließend Bedienversuch und Geräteabnahme #2–4.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Die Übergabe und den Prüfplan auf das aktuelle Bedienkonzept umstellen. Den Stand als experimentellen Release-Kandidaten für die reale Geräteabnahme verpacken. Keine stabile Freigabe vor Abnahme.
