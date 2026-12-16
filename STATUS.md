# MIDI STUDIO FIELD

Aktuelle Version: 0.6.1-a1 · experimentell

Aktuelle Entwicklungsphase: 6 · Zweiter Empfangsweg

Letzter dokumentierter Commit: feat: capture OS-dispatched channel messages alongside direct USB input (auf 1714fc2)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 9 · 110248 Byte · SHA-256 6ad8fe13f01006fea6eb31d296a48a949f3f3b38f66c75015ec38053be206f68

Letzter automatisierter Test: ASan/UBSan für Quellfilter, parallel gehaltene Noten gleicher Tonhöhe, Durchleitung im Normalbetrieb, Recorder und Projekt-Rundlauf bestanden.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Zusätzlicher Eingang für Kanalmeldungen des OS integriert, kompiliert und am Host getestet. Die OS-Kanalfilter bleiben wirksam.

## Fertiggestellte Funktionen

Vier Spuren, Sequencer, Recorder, Editor, Projekte. USB-Gerät und Host-Busse A/B, OS-Notenausgang, Empfangsfilter ALL, USB oder OS je Spur. MSFP v3 liest ältere Projekte.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

ASan/UBSan für Quellfilter, parallel gehaltene Noten gleicher Tonhöhe, Durchleitung im Normalbetrieb, Recorder und Projekt-Rundlauf bestanden. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.6.1-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.7** Arpeggiator pro Spur, Chord Mode, Step-Eingabe und Aufnahme generierter Noten. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

USB verarbeitet direkte Pakete zuerst. Der zusätzliche OS-Eingang erhält nur die verbleibenden Channel-Voice-Meldungen. Quellwege besitzen getrennte Notenfreigaben.

## Nächster konkreter Entwicklungsschritt

Arpeggiator und speicherbare Akkordformen mit Aufnahme der erzeugten Noten ergänzen.
