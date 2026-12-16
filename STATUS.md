# MIDI STUDIO FIELD

Aktuelle Version: 0.2.0-a1 · experimentell

Aktuelle Entwicklungsphase: 2 · Sequencer und Transport

Letzter dokumentierter Commit: feat: sequence four polyphonic tracks and route USB clock alongside RUN4 FIELD (auf 0ee1f6e)

Letzter erfolgreicher Build: 2026-12-16 · BF707 Pack 2 · 50 160 Byte · SHA-256 001c37aa240dc3ae0e1590f61a5fdc465c37a65b93dff4aaac1738fa81c2bdcd

Letzter automatisierter Test: g++ 13.3 ASan/UBSan erfolgreich für Controller, 4 × 16 Stimmen, unabhängige Loops, Step-Bearbeitung, Clock, Zeitüberlauf und USB-Filter.

Letzter tatsächlicher Hardwaretest: keiner

## Zusammenfassung

Implementiert, kompiliert und am Host geprüft. GitHub Actions für 0.1 einschließlich Pack-Artefakt erfolgreich.

## Fertiggestellte Funktionen

RUN4-artige Seite, Live, 4 × 8 Patterns mit 1–64 Steps und 16 Tönen, Note-Off-Besitz, Step-Editor, 12 Undo-Stufen, Transport, interne und externe Clock.

## Teilweise implementierte Funktionen

USB-Geräterolle. Mit RUN4 funktioniert der eigene Eingangs-Hook absichtlich nicht. Audiostille und Jitter am Gerät offen.

## Softwareseitig getestete Funktionen

g++ 13.3 ASan/UBSan erfolgreich für Controller, 4 × 16 Stimmen, unabhängige Loops, Step-Bearbeitung, Clock, Zeitüberlauf und USB-Filter. Nur kontrollierte Eingaben am Host und Prüfungen des Blackfin-Artefakts. Die CI-Ergebnisse des jeweiligen Commits stehen unter [Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

Keine. Kein Gerät verändert. Keine technische oder endgültige Abnahme erteilt.

## Offene Aufgaben

1. **0.3** Freier Event-Recorder und parallele Wiedergabe. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Bei getrenntem Kabel ist keine garantierte Freigabe am externen Gerät möglich. Kein Zeitnachweis für den physischen MIDI-Port.

## Technische Blockaden

Die reale Abnahme der Tasten, Stille, USB-Verbindung und Zeitmessung benötigt einen OP-1 Field. Weitere Grenzen in [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

960 Ticks je Viertel. Bedingter Eingangsfilter über Open-Field-Marke für RUN4. Ereignisaufzeichnung folgt separat vom Pattern-Modell.

## Nächster konkreter Entwicklungsschritt

Freien MIDI-Event-Recorder mit echten Abständen, Overdub, Loop, Aufnahmeabschluss und Wiedergabe implementieren.
