# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0-a1 · experimentell

Aktuelle Entwicklungsphase: B · Engine-Isolation

Letzter dokumentierter Commit: feat: isolate global sequencer and take playback with controller defaults (auf e7bce01)

Letzter erfolgreicher Build: 0.10.0-a1 · BF707 Pack 12 zweimal bytegleich · 149964 Byte · SHA-256 6e4021da84375e7c9965dde798f85659e20d461a9f8e07473f080ff8428c60bd

Letzter automatisierter Test: Host-Suite mit aktiven Assertions und Mido bestanden, einschließlich tests/engines.inc für §21 und MSFP 4/5. [Actions zum Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Neue Projekte öffnen als Controller. SEQ und Tape schalten Wiedergabe unabhängig von der Seite. Das Ausschalten verwirft ausstehende Anschläge und erhält gemeinsam gehaltene Noten. STOP beendet den Transport, Shift + STOP löst Panic aus. MSFP v5 speichert beide Schalter und die automatische oder manuelle Spurwahl. v1–4 behalten beide globalen Quellen und ihre manuellen Aufnahmespuren.

## Fertiggestellte Funktionen

Vier Spuren mit getrennten Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.9.0-a1 · ASan/UBSan und Mido bestanden. Im Host-Modell 64 Takte bei 300 BPM, vier Spuren mit je 16 Sequencer-Stimmen, Loop-Overdub, Bearbeitung und 6144 Clock-Pulsen. Alle 262208 Sequencer-Anschläge freigegeben, keine Queue-Verluste. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. Bedienungsauftrag 0.10.0 gemäß [Übergabe](HANDOVER.md), danach Geräteabnahme.

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Phase C · Status, Änderungen am Projekt, Mixer-Spuransicht, Setup, Zurück und kontextbezogene Hilfe implementieren.
