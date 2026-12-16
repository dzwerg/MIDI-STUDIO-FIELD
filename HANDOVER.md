# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## D1 · Live, Step, Recorder und Arp · 0.10.0-a3

feat: separate play controls from setup and guard replace recording (auf 47164f5). Synth öffnet Setup, Drum führt zurück. Der Step-Editor zeigt bis zu 16 Tonhöhen. Pattern, Timing und CC haben eigene Seiten. Der Recorder unterscheidet automatische und manuelle Spurwahl. REPLACE fragt vor dem Ersetzen belegter Takes nach.

Host, Mido, tests/setup.inc und lokale Display-Simulation erfolgreich. 47164f5 bestand die GCC- und BF707-Jobs. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Phase D2 · Editorwerkzeuge, Akkorddialog und direktes MIDI-Routing. Danach Projektwarnungen, Dokumentation und Abnahme.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
