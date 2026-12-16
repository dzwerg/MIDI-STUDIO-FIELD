# MIDI STUDIO FIELD

Aktuelle Version: 0.6.0-a1 · experimentell

Aktuelle Entwicklungsphase: 6 · USB-Host und Routing

Letzter dokumentierter Commit: feat: route USB MIDI across device and two host endpoints with independent queues (auf a61a392)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 8 · 107796 Byte · SHA-256 d8790e82433751261e2ec95e63ca46ec10dd596c1a8e2cf60a24f5798b1bda59

Letzter automatisierter Test: ASan/UBSan für beide Host-Ausgänge am nachgebildeten USB-Treiber, alle Channel-Voice-Typen auf Kanal 16, Transport, Rollenwechsel, Rückstau und Projektmigration bestanden.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

USB-Host-Routing implementiert, für den BF707 kompiliert und am Hostmodell geprüft. Hardwareverifikation ausstehend.

## Fertiggestellte Funktionen

Quellenwahl, Live, vier Sequencer und Takes, Editor, Projekte. Thru, Learn, Split, Layer, Clock und Transport. Kanal und USB-Ausgang pro Spur, separate Sendepuffer. MSFP v2 lädt v1.

## Teilweise implementierte Funktionen

USB-MIDI-Host mit zwei Portindizes, am Gerät unbestätigt. OS NOTES nutzt die native Notenroute. Vollständiges BLE-Routing offen.

## Softwareseitig getestete Funktionen

ASan/UBSan für beide Host-Ausgänge am nachgebildeten USB-Treiber, alle Channel-Voice-Typen auf Kanal 16, Transport, Rollenwechsel, Rückstau und Projektmigration bestanden. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.6.0-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.6.1** OS-Eingang ergänzen, Grenzen des BLE-Routings und der Firmwarefilter kennzeichnen. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Transportbeobachtung #4 offen. Weder ein aktiver Ring noch der Softwaretest belegen die physische Übertragung auf dem Field.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

USB-Rolle und aktiven Ring vor Übergabe prüfen. Ausschließlich die vorhandene OS-Funktion für Pakete verwenden. Unabhängige Warteschlangen, Zustellzähler und Note-Off-Ziele pro Bus.

## Nächster konkreter Entwicklungsschritt

Zusätzlichen Eingang aus dem MIDI-Dispatcher für vom OS weitergeleitete Kanalmeldungen anbinden.
