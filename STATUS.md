# MIDI STUDIO FIELD

Aktuelle Version: 0.4.0-a1 · experimentell

Aktuelle Entwicklungsphase: 4 · Piano Roll

Letzter dokumentierter Commit: feat: edit recorded notes and automation with a native piano roll and take history (auf 294eca8)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 6 · 90740 Byte · SHA-256 f9916911b08a4d30100713dbf655d8970a07e1582f7d55892e60cd298ff4e219

Letzter automatisierter Test: ASan/UBSan für Akkorde, Notenpaare, Mehrfachauswahl, CC, Bend, Zwischenablage, Zoom, Undo/Redo und volle Takes bestanden.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Grafischer Take-Editor implementiert, kompiliert und am Host getestet. Die Bedienung auf dem Field ist noch zu bestätigen.

## Fertiggestellte Funktionen

Vier Spuren mit Quellenwahl, Live, Sequencer, Recorder, Routing und Piano Roll. Zeit, Länge, Velocity, Tonhöhe und Controller einzeln oder gruppenweise ändern. Getrennte Historien für Takes und Patterns.

## Teilweise implementierte Funktionen

Quellenwahl im internen Projekt. Persistenz folgt in 0.5. USB-Geräterolle mit Channel Voice und Realtime. OS-Ausgang nur Noten, Host und BLE offen.

## Softwareseitig getestete Funktionen

ASan/UBSan für Akkorde, Notenpaare, Mehrfachauswahl, CC, Bend, Zwischenablage, Zoom, Undo/Redo und volle Takes bestanden. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.4.0-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.5** Projektverwaltung einschließlich Wiedergabequellen und Controller-Mappings, Prüfsummen, Wiederherstellung. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

START/STOP am Empfänger von 0.3.0-a1 nicht beobachtet. Damals war Transport Out ab Werk aus. Die konkrete Hardwareursache ist offen.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Note-Off-Zuordnung je Tonhöhe in Eingangsreihenfolge. Stabile Sortierung ohne Rekursion, acht Take-Snapshots und separate Zwischenablage. Bearbeitung zwischen Aufnahmevorgängen, auch bei laufendem Transport.

## Nächster konkreter Entwicklungsschritt

Versionierte Projektdateien mit zwei Generationen und Wiederherstellung im eigenen Pack-Ordner implementieren.
