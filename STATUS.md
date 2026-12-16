# MIDI STUDIO FIELD

Aktuelle Version: 0.1.0-a1 · experimentell

Aktuelle Entwicklungsphase: 1 · autonomer Live-Controller

Letzter dokumentierter Commit: feat: own the Field page, play four MIDI channels and verify native packs on every push (auf 3e49248)

Letzter erfolgreicher Build: 2026-12-16 · zwei identische BF707-Packs, Pack 1, 18 908 Byte, SHA-256 14501dbeaf64f1e90e7d727fa4681d66367a282318b880cb8f732b47cbe27c5d

Letzter automatisierter Test: Controller-Suite mit g++ 13.3, ASan und UBSan erfolgreich. Base 79 und Importliste geprüft.

Letzter tatsächlicher Hardwaretest: keiner

## Zusammenfassung

Implementiert, kompiliert und softwareseitig geprüft. Die Abnahme auf einem realen Gerät bleibt offen.

## Fertiggestellte Funktionen

Eigener Kartenmodus nach RUN4 FIELD, Eingabe- und Displayübernahme, Stummschaltung, 24 Tasten, vier Spuren, Mute, Solo, Arm, Poly, Mono, Drum, CC, Bend, Sustain und Freigabe. Öffentlicher Build-Workflow und Lizenzprüfung.

## Teilweise implementierte Funktionen

Ausgabe als USB-Gerät. Weitere Ausgänge, Eingang, Synchronisation und die Phasen 2–10 sind offen.

## Softwareseitig getestete Funktionen

Controller-Suite mit g++ 13.3, ASan und UBSan erfolgreich. Base 79 und Importliste geprüft. Nur kontrollierte Eingaben am Host und Prüfungen des Blackfin-Artefakts. Die CI-Ergebnisse des jeweiligen Commits stehen unter [Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions).

## Auf Hardware getestete Funktionen

Keine. Kein Gerät verändert. Keine technische oder endgültige Abnahme erteilt.

## Offene Aufgaben

1. **P0 · 0.2** Vier polyphone Spuren, Step-Eingabe, Patterns, Transport und Clock implementieren. Weitere Aufgaben unter [TODO](TODO.md).

## Bekannte Fehler

Auf USB-Verlust kann der Empfänger keine neuen Note-Offs erhalten. Die Software bereinigt belegte Kanäle bei Wiederverbindung. Keine Aussage über bei Testbeginn laufende Bandaufnahmen.

## Technische Blockaden

Die reale Abnahme der Tasten, Stille, USB-Verbindung und Zeitmessung benötigt einen OP-1 Field. Weitere Grenzen in [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

## Relevante Architekturentscheidungen

Shift + Blau halten + Rot klicken. Keine Kopplung an RUN4, keine Registrierung eines Sequencers, keine Firmware-Patchstelle in Pack 1. Audio-Blockzeit und Darstellung sind getrennt.

## Nächster konkreter Entwicklungsschritt

Den Vier-Spur-Transport mit eigenem Zeitgeber, Pattern-Speicher und begrenzten, einzeln freigegebenen Stimmen implementieren.
