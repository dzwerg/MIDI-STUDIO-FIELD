# MIDI STUDIO FIELD

Aktuelle Version: 0.5.0-a1 · experimentell

Aktuelle Entwicklungsphase: 5 · Projektverwaltung

Letzter dokumentierter Commit: feat: persist complete four-track projects with versioned A/B recovery and verified saves (auf 277af3e)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 7 · 105112 Byte · SHA-256 07f3dbfedf0a0162cf0f63460725dc8408e66565bf09102be91c30d083c87510

Letzter automatisierter Test: ASan/UBSan für alle 32 Patterns, 4 × 4096 Events, Quellen, Mappings, Neustart im Test, Schreibabbruch, CRC, Versionen und Slot-Wechsel bestanden.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

16 Projektspeicher mit Vorgängerversion implementiert und für den BF707 gebaut. Tests mit kontrolliertem Dateisystem. Kein physischer Speichertest.

## Fertiggestellte Funktionen

Live, Sequencer, Recorder, Editor, MIDI-Routing und Projekte. OFF/SEQ/REC/BOTH, Mappings, Tempo und Transportoptionen im Projektformat. Neu, Laden, Speichern, Benennen, Kopieren, Löschen und Rückgriff auf vorherige Generation.

## Teilweise implementierte Funktionen

USB-Geräterolle mit Channel Voice und Realtime. OS-Ausgang nur Noten, Host und BLE offen. Weitere Projektfelder folgen mit Arp und Akkorden.

## Softwareseitig getestete Funktionen

ASan/UBSan für alle 32 Patterns, 4 × 4096 Events, Quellen, Mappings, Neustart im Test, Schreibabbruch, CRC, Versionen und Slot-Wechsel bestanden. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.5.0-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.6** MIDI-Ein- und Ausgabe vertiefen, Host-Port, Thru, Learn und Rückkopplungen. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Ein beschädigter Speicherplatz ohne gültige Generation wird gegen Überschreiben gesperrt.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Zwei unabhängig geprüfte Dateien je Slot. Schreiben nur im Frame bei gestopptem Transport, nie im Disk-Modus. Kein Laden vor vollständiger Prüfung im separaten Arbeitsspeicher.

## Nächster konkreter Entwicklungsschritt

Eigenständige MIDI-Routen erweitern, Mehrkanal- und Rückkopplungsfälle absichern und verfügbare Host-Übertragung prüfen.
