# MIDI STUDIO FIELD

Aktuelle Version: 0.3.1-a1 · experimentell

Aktuelle Entwicklungsphase: 3 · Eigenständige MIDI-Verbindungen

Letzter dokumentierter Commit: feat: add per-track MIDI routing, learn, splits and optional OS note output (auf b9b2582)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 4 · 82524 Byte · SHA-256 2b29ea61982002e549c05dfc0e382202a5e33621ca5cedf005738046f0339995

Letzter automatisierter Test: ASan/UBSan für Eingangsfilter, CC-Learn, Thru, Echo, Layer, Split, Portwechsel und Freigabe bestanden.

Letzter tatsächlicher Hardwaretest: 0.3.0-a1, OP-1 Field, vom Auftraggeber berichtet.

## Zusammenfassung

Routing implementiert, kompiliert und am Host geprüft. Der Gerätebericht gilt für 0.3.0-a1.

## Fertiggestellte Funktionen

Live, vier Sequencer und Takes. Kanalfilter mit OMNI/OFF, Remapping, CC-Learn, Layer, Split, Thru, MIDI-Monitor und zwei Ausgabewege.

## Teilweise implementierte Funktionen

USB-Geräterolle mit Channel Voice, Clock und Transport. Die OS-Route unterstützt bislang nur Noten. Externe Ziele in der Host-Rolle und BLE sind am Gerät offen.

## Softwareseitig getestete Funktionen

ASan/UBSan für Eingangsfilter, CC-Learn, Thru, Echo, Layer, Split, Portwechsel und Freigabe bestanden. [CI pro Commit](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

**0.3.0-a1 · Rückmeldung des Auftraggebers am 16.12.2026** · Installation, Start, Öffnen der eigenen Oberfläche, Live Play, MIDI-Ausgabe auf Kanal 1 und 4, Kanalwechsel, Polyphonie, CC, individuelle Velocity, polyphoner Step-Sequencer, Pattern-Loop bei 120 BPM, Note-Off, Panic, alle drei Ansichten und Recorder-Ereigniserfassung erfolgreich. Isolierte Take-Wiedergabe und vier Spuren parallel sind noch offen. Clock lief, START/STOP wurden beim getesteten Transport nicht beobachtet. CONTINUE ist separat zu prüfen.

Für 0.3.1-a1 liegt keine Geräteabnahme vor.

## Offene Aufgaben

1. **0.3.2** OFF/SEQ/REC/BOTH, getrenntes Löschen, START/STOP/CONTINUE und vier parallele Spuren. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Clock ohne beobachtetes START/STOP auf 0.3.0-a1. Eine getrennte Verbindung verhindert unmittelbare Freigaben. USB-Jitter ungemessen.

## Technische Blockaden

Portverfügbarkeit, Stille am Gerät und Zeitmessung siehe [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Eingangsquelle und tatsächlich gesendete Zielnote pro Spur getrennt merken. Thru ist voreingestellt aus. Direkte USB-Ausgabe und nativer Notenausgang bleiben getrennt.

## Nächster konkreter Entwicklungsschritt

Wiedergabequelle pro Spur wählen, Pattern und Take getrennt löschen und Transportausgabe prüfen.
