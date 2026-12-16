# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0-a5 · experimentell

Aktuelle Entwicklungsphase: D3 · Projekte und Bestätigungen

Letzter dokumentierter Commit: feat: warn before losing edits and streamline safe saves and recovery (auf bb4f71f)

Letzter erfolgreicher Build: 0.10.0-a5 · BF707 Pack 12 zweimal bytegleich · 188404 Byte · SHA-256 e83a7b1adf74ecce450123b09fced0651a3101a3dc37eb68b605f13cf0fe0c18

Letzter automatisierter Test: Lokale Host-Suite, protectionTests und SMF-Tests mit Mido bestanden. Actions für bb4f71f erfolgreich. [Actions zum Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Freie Ziele und neue Exporte benötigen nur einen Klick. Vor Überschreiben, Löschen oder dem Verlust ungesicherter Änderungen nennt das Display die Aktion und das Ziel. RECOVER lädt die intakte Generation abseits des beschädigten Slots. Pattern und Akkordformen erhalten einen Ersetzungsschutz.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.9.0-a1 · ASan/UBSan und Mido bestanden. Im Host-Modell 64 Takte bei 300 BPM, vier Spuren mit je 16 Sequencer-Stimmen, Loop-Overdub, Bearbeitung und 6144 Clock-Pulsen. Alle 262208 Sequencer-Anschläge freigegeben, keine Queue-Verluste. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0-a5 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. Bedienungsauftrag 0.10.0 gemäß [Übergabe](HANDOVER.md), danach Geräteabnahme.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Abgleich der Bedienung und aller §21-Fälle vor Phase E. Dokumentation vereinheitlichen und Phase F samt experimentellem Paket abschließen.
