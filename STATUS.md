# MIDI STUDIO FIELD

Aktuelle Version: 0.3.0-a1 · experimentell

Aktuelle Entwicklungsphase: 3 · Recorder

Letzter dokumentierter Commit: feat: record timestamped MIDI takes with overdub, loop and reserved note releases (auf fc3b307)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 3 · 86008 Byte · SHA-256 ea7de4ff7be472230f6309c0e08b54216668d1e8b918f2a4149470c21e12d03d

Letzter automatisierter Test: ASan/UBSan für Controller, Sequencer, Aufnahme, vier Eingangskanäle, 4096er-Grenze und Transpositions-Rundlauf bestanden.

Letzter tatsächlicher Hardwaretest: keiner

## Zusammenfassung

Recorder implementiert, kompiliert und am Host getestet. Keine Hardwareabnahme.

## Fertiggestellte Funktionen

Eigener Controller, Live, vier Sequencer und separate Takes mit Aufnahme aller geforderten Channel-Voice-Typen. FREE, Quantisierung, Replace, Overdub, Loop und Step.

## Teilweise implementierte Funktionen

USB-Geräterolle. Mit RUN4 funktioniert der eigene Eingangs-Hook absichtlich nicht. Audiostille und Jitter am Gerät offen.

## Softwareseitig getestete Funktionen

ASan/UBSan für Controller, Sequencer, Aufnahme, vier Eingangskanäle, 4096er-Grenze und Transpositions-Rundlauf bestanden. Nur kontrollierte Eingaben am Host und Prüfungen des Blackfin-Artefakts. Die CI-Ergebnisse des jeweiligen Commits stehen unter [Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

Keine. Kein Gerät verändert. Keine technische oder endgültige Abnahme erteilt.

## Offene Aufgaben

1. **0.4** Grafischer Event-Editor, Gruppenauswahl, Zwischenablage und Historie. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Bei getrenntem Kabel ist keine garantierte Freigabe am externen Gerät möglich. Kein Zeitnachweis für den physischen MIDI-Port.

## Technische Blockaden

Die reale Abnahme der Tasten, Stille, USB-Verbindung und Zeitmessung benötigt einen OP-1 Field. Weitere Grenzen in [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Zeitbasis 120000 Einheiten pro Viertel. Separate Take-Daten, keine Rundung auf Steps. Noten und Sustain reservieren ihr Ende vor der Aufnahme.

## Nächster konkreter Entwicklungsschritt

Aufgezeichnete Stimmen und CC mit Auswahl und Zoom direkt im Piano Roll bearbeiten.
