# MIDI STUDIO FIELD

Aktuelle Version: 0.8.0-a1 · experimentell

Aktuelle Entwicklungsphase: 8 · Standard-MIDI-Dateien

Letzter dokumentierter Commit: feat: import and render standard MIDI files with independent interoperability tests (auf 278f707)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 11 · 144828 Byte · SHA-256 7d8bf3a09ea6b11a02dbdf10d99be9556ef902ca03bf3b9473d125e95892325f

Letzter automatisierter Test: ASan/UBSan für SMF 0/1, PPQN, SMPTE, Running Status, Tempowechsel, beschädigte Dateien und vierstimmigen Mix bestanden. Mido bestätigt Ereignisbytes und Zeiten für zwei Kanäle und zwei Tempi in beiden Exportformaten.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Dateiaustausch im Projektmenü implementiert, für den BF707 kompiliert und am Host geprüft.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

ASan/UBSan für SMF 0/1, PPQN, SMPTE, Running Status, Tempowechsel, beschädigte Dateien und vierstimmigen Mix bestanden. Mido bestätigt Ereignisbytes und Zeiten für zwei Kanäle und zwei Tempi in beiden Exportformaten. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.8.0-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.9** Vier-Spur-Lasttests, Notenfreigabe, Timing, Bedienung und Datensicherheit. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Import zunächst im Arbeitsbereich. Export rendert über eigene Stimmen und Queues. Dateinamen werden vor dem Schreiben auf Existenz geprüft und neue Dateien per CRC zurückgelesen.

## Nächster konkreter Entwicklungsschritt

Unter Last gleichzeitige Wiedergabe, Aufnahme, Bearbeitung, Synchronisation und Freigabe auf vier Spuren prüfen und stabilisieren.
