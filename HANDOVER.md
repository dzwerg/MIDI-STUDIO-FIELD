# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## D3 · Projekte und Bestätigungen · 0.10.0-a5

feat: warn before losing edits and streamline safe saves and recovery (auf bb4f71f). Freie Ziele und neue Exporte benötigen nur einen Klick. Vor Überschreiben, Löschen oder dem Verlust ungesicherter Änderungen nennt das Display die Aktion und das Ziel. RECOVER lädt die intakte Generation abseits des beschädigten Slots. Pattern und Akkordformen erhalten einen Ersetzungsschutz.

Lokale Host-Suite, protectionTests und SMF-Tests mit Mido bestanden. Actions für bb4f71f erfolgreich. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Abgleich der Bedienung und aller §21-Fälle vor Phase E. Dokumentation vereinheitlichen und Phase F samt experimentellem Paket abschließen.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
