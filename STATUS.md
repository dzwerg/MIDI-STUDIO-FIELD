# MIDI STUDIO FIELD

Aktuelle Version: 0.3.2-a1 · experimentell

Aktuelle Entwicklungsphase: 3 · Quellen und Transport

Letzter dokumentierter Commit: feat: switch pattern and take playback independently and follow clock for transport by default (auf f8a1cb6)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 5 · 82812 Byte · SHA-256 27a1f99bd1ba71977b3f5b55ee9875daf47df35e4e8cd8d57cb80d266b7b21b6

Letzter automatisierter Test: ASan/UBSan für OFF/SEQ/REC/BOTH, vier isolierte Takes, Wechsel, Löschen, FA/FB/FC, 24 PPQN und USB-Rückstau bestanden.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Quellenwahl und Transport implementiert, kompiliert und softwareseitig geprüft. Gerätemessung von FA/FB/FC steht aus.

## Fertiggestellte Funktionen

Live, Routing, vier Sequencer und Takes. Zwei getrennte Wiedergabeschalter je Spur, gemeinsamer Transport, unabhängig löschbare Daten, Transportanzeige und AUTO.

## Teilweise implementierte Funktionen

Quellenwahl im internen Projekt. Persistenz folgt in 0.5. USB-Geräterolle mit Channel Voice und Realtime. OS-Ausgang nur Noten, Host und BLE offen.

## Softwareseitig getestete Funktionen

ASan/UBSan für OFF/SEQ/REC/BOTH, vier isolierte Takes, Wechsel, Löschen, FA/FB/FC, 24 PPQN und USB-Rückstau bestanden. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.3.2-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.4** Piano Roll, Einzel- und Gruppenbearbeitung, CC, Zwischenablage, Zoom und Historie. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

START/STOP am Empfänger von 0.3.0-a1 nicht beobachtet. Damals war Transport Out ab Werk aus. Die konkrete Hardwareursache ist offen.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Zwei Bits je Spur. Laufwerke folgen auch stumm dem Transport. Quellenwechsel lösen nur die betroffenen Stimmen. AUTO folgt Clock Out, manueller Transport bleibt unabhängig.

## Nächster konkreter Entwicklungsschritt

Grafischen Piano-Roll- und Event-Editor direkt auf dem Field implementieren.
