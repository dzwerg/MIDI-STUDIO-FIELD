# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## E · Anleitung und Schnellstart · 0.10.0-a7

docs: publish 0.10 quick start and complete German operating guide (auf 78eb708). README enthält den Schnellstart. CONTROLS beschreibt alle acht Bereiche, globale Schalter, Mixer, Clock, Hilfe, Sicherung und Wiederherstellung. Das Actions-Artefakt soll alle Markdown-Verweise auch offline enthalten.

Kurzanleitung, acht Kapitel, Belegung Shift + STOP, lokale Markdown-Verweise und Tabellen geprüft. [Actions für 78eb708](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49849434242) mit Sanitizern und Doppelbuild bestanden. Keine lokale Neuausführung für reine Dokumentationsänderungen. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Phase F. Die 15 Softwarekriterien und zwölf Bedienaufgaben zuordnen, 0.10.0 experimentell bauen, vergleichen, verpacken und den Abnahmestand dokumentieren.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.

Nachtrag E. GitHub-CLI kann mit erlaubtem Netzwerk die Versions-Tags auflisten. Vor dem Anlegen eines experimentellen Tags den SHA von main und beide Actions-Jobs prüfen. Ein direkter Zugriff aus der Netzwerk-Sandbox auf den Tags-Endpunkt scheiterte. Bis 78eb708 bestehen die Tags v0.1.0-alpha.1 und v0.5.0-alpha.1.
