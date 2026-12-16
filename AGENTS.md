# Arbeitsregeln für MIDI STUDIO FIELD

1. Vor jeder Teilaufgabe den aktuellen Stand von dzwerg/MIDI-STUDIO-FIELD abrufen. Bei abweichendem Stand Änderungen prüfen und die Historie erhalten. Kein Force-Push, keine Branch-Löschung und keine Schreibzugriffe auf Upstreams.
2. AGENTS.md, LASTENHEFT.md, STATUS.md, TODO.md, CHANGELOG.md und KNOWN_ISSUES.md lesen. Letzte Commits und Prüfergebnisse kontrollieren. Die priorisierte nächste Aufgabe im bestehenden Projekt fortführen.
3. Das Ziel ist ein autonomes natives Open-Field-Pack. RUN4 FIELD dient ausschließlich als Architekturvorlage. Vorhandene Konfliktvermeidung beibehalten, keine weiteren RUN4-Kompatibilitätstests. MIDI-Ein- und Ausgabe im eigenständigen Betrieb priorisieren. Keine App-Abhängigkeit, kein Tape-Modus, kein Eintrag als OP-1-Sequencer. Keine MUSS-Anforderung entfernen.
4. Nur belegte Schnittstellen auf dem festgelegten Stand verwenden. Keine Firmwarebestandteile, Disassemblierungen, Gerätedumps, Logs mit Kennungen, fremde Assets, lokale Benutzerpfade, Schlüssel oder Tokens versionieren. Keine Hardwareinstallation durch einen Agenten. Keine kostenpflichtigen Dienste ohne Freigabe.
5. Echtzeitpfade kurz und begrenzt halten. Keine Dateizugriffe, Ausgabe von Protokollen, Wartezeiten oder Speicherallokationen in Eingabe- und Audiopfaden. Auf der Base nur im eigenen Frame außerhalb des Disk-Modus schreiben. Jede gesendete Note braucht eine garantierte Freigabestrategie.
6. Pro Teilaufgabe die zugehörigen Quellen lesen, implementieren, kompilieren, automatisiert testen, Fehler beheben und den Blackfin-Build prüfen. Tests niemals abschwächen. Relevante Fehler und Blockaden als Issues im Zielrepository erfassen.
7. CHANGELOG.md, STATUS.md und TODO.md mit jedem Schritt aktualisieren. Den Commit über seinen eindeutigen Betreff und gegebenenfalls den Vorgänger benennen. Geplant, implementiert, kompiliert, softwareseitig getestet, auf Hardware geprüft und abgenommen separat melden.
8. Jede logische Änderung mit Dokumentation einzeln committen. Vor dem Push Git-Status kontrollieren und nur beabsichtigte Dateien aufnehmen. Auf GitHub übertragen, Remote-Hash prüfen, fortfahren. Experimentelle Pakete als solche markieren. 1.0 erst nach allen Abnahmen einschließlich realer Hardware.

## Dauerhafte Freigabe vom 16.12.2026

Der Auftraggeber hat dzwerg/MIDI-STUDIO-FIELD ausdrücklich als **öffentliches Repository** freigegeben. Bei jedem Push, einschließlich Tags, automatisch testen und bauen. Ausschließlich kostenlose GitHub-Standard-Runner des öffentlichen Repositorys verwenden. Keine kostenpflichtigen Runner oder Zusatzdienste. Den geprüften installierbaren Pack-Build mit Prüfsumme, Anleitungen und Lizenztexten als Actions-Artefakt anbieten. Abgenommene stabile Versionen als GitHub Releases veröffentlichen.

Den Hardwarebericht zu 0.3.0-a1 aus TESTPLAN.md bei neuen Ständen erhalten. Isolierte Recorder-Wiedergabe, vier parallele Spuren und Transportmeldungen bleiben bis zur jeweiligen Rückmeldung offen. Ideen in FUTURE.md sind getrennte Machbarkeitsstudien.

Die einmalige Prüfung der Historie vor dem Sichtbarkeitswechsel ist abgeschlossen. Nur geänderte Inhalte und neue Artefakte anlassbezogen prüfen. Keine Wiederholung bestandener Prüfungen ohne technischen Grund. Dokumentation kurz halten und zusammengehörige Änderungen bündeln. Lizenzhinweise der verwendeten Komponenten erhalten. Diese Freigabe betrifft ausschließlich das eigene Projekt.

## Bedienung ab 0.10.0

Der UI-Auftrag am Ende von LASTENHEFT.md und die ergänzende Belegung des Auftraggebers gelten zusammen. STOP hält an, Shift + STOP löst Panic aus. Die Zahl 2 öffnet den Step-Editor. SEQ und Tape sind seitenunabhängige Freigaben. Bei Änderungen an diesen Wegen die zugehörigen Fälle in tests/engines.inc, tests/interface.inc und TESTPLAN.md berücksichtigen. Den Schnellstart in README.md und die vollständige Anleitung in CONTROLS.md gemeinsam pflegen.
