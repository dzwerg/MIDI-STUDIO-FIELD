# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## D2 · Editor, Akkorde und Routing · 0.10.0-a4

feat: expose edit tools, chord learning and channel routing directly (auf 883aa2d). EDIT TOOLS bündelt Auswahl, CC, Raster, Zoom, Zwischenablage und Verlauf. LEARN zeigt Grundton und gespeicherte Noten. MSFP v6 sichert je Form den Referenzton. MIDI öffnet immer mit Eingangs- und Ausgangskanal, Thru und Port.

Host und Mido einschließlich toolTests, Übergang MSFP 4/5/6 und lokaler Sichtprüfung der Zeichenbefehle bestanden. Beide Jobs für 883aa2d waren grün. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Phase D3 · Projekte, Warnung bei ungesicherten Änderungen und eindeutige Bestätigung vor Datenverlust. Danach Anleitung und Abnahme.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
