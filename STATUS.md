# MIDI STUDIO FIELD

Aktuelle Version: 0.10.0 · experimentell

Aktuelle Entwicklungsphase: F · Softwareprüfung und Testpaket

Letzter dokumentierter Commit: feat: finish 0.10.0 controller workflow and verify a four-track panel session (auf 91f1a86)

Letzter erfolgreicher Build: 0.10.0 · BF707 Pack 13 zweimal bytegleich · 191204 Byte · SHA-256 7b5b017c49ca905c98c5a28675030049449401486fb5faf8d25e3f977c867817

Letzter automatisierter Test: Alle 15 Softwarefälle aus §21, die Host-Suite einschließlich panelSession, die Layoutprüfungen und der unabhängige Mido-Rundlauf bestanden. BF707-Doppelbuild identisch, CRC und Produktprüfung bestanden. [Actions für 91f1a86](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49850608420) erfolgreich. [Actions zum Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Pack 13 startet nach NEW unmittelbar in LIVE. Der Eingangskanal bleibt bei fehlendem MIDI-Eingang sichtbar. In der CC-Ansicht kann die Akkordauswahl keine ausgeblendeten Noten mehr markieren. Der neue Vier-Spur-Test bedient Tasten und Encoder über die Karten-Callbacks.

## Fertiggestellte Funktionen

Implementiert und kompiliert sind acht Hauptbereiche, global getrennte Pattern- und Take-Wiedergabe, vier Spuren mit eigenen Quellen, Live Play, Step, Recorder, Piano Roll, Arpeggiator, Chord Mode, Routing, Projekte und SMF-Import/-Export. Die Bedienung ist im [Schnellstart](README.md#schnellstart) und in der [vollständigen Anleitung](CONTROLS.md) beschrieben.

## Teilweise implementierte Funktionen

BLE kann über die vom OS registrierten Wege erreichbar sein. Keine Bestätigung auf Hardware, keine separate BLE-Clock. OS IN liegt hinter dem Firmware-Kanalfilter.

## Softwareseitig getestete Funktionen

0.10.0 · Lokales Hostmodell mit aktiven Assertions und Mido. Die [Softwarematrix](TESTPLAN.md) ordnet alle 15 Prüffälle zu. Enthalten sind unabhängige Wiedergabe, Controller-Start, STOP und Panic, Anzeige und Navigation, Projektschutz, MSFP v6, SMF und der Lasttest mit 64 Takten bei 300 BPM, vier Spuren zu je 16 Sequencer-Stimmen, Loop-Overdub und 6144 Clock-Pulsen.

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.10.0 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. Experimentellen 0.10.0-Build verifizieren. Geräteabnahme siehe [TESTPLAN.md](TESTPLAN.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Beim OS-Empfang kann die Firmware Tape-Transport bereits vor dem Dispatcher verarbeiten.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Sustain wird pro Quelle und MIDI-Ziel gezählt. Thru durchsucht bei Freigabe nur genutzte Quellkanäle. Der Lasttest simuliert einen aufnahmebereiten USB-Treiber.

## Nächster konkreter Entwicklungsschritt

Actions für Pack 13 verfolgen, Prüfsummen vergleichen, das experimentelle Artefakt und den Versions-Tag prüfen. Hardwarefälle separat offen lassen.
