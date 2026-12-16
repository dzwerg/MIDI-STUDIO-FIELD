# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## B · Engine-Isolation · 0.10.0-a1

feat: isolate global sequencer and take playback with controller defaults (auf e7bce01). Neue Projekte öffnen als Controller. SEQ und Tape schalten Wiedergabe unabhängig von der Seite. Das Ausschalten verwirft ausstehende Anschläge und erhält gemeinsam gehaltene Noten. STOP beendet den Transport, Shift + STOP löst Panic aus. MSFP v5 speichert beide Schalter und die automatische oder manuelle Spurwahl. v1–4 behalten beide globalen Quellen und ihre manuellen Aufnahmespuren.

Host-Suite mit aktiven Assertions und Mido bestanden, einschließlich tests/engines.inc für §21 und MSFP 4/5. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Phase C · Status, Änderungen am Projekt, Mixer-Spuransicht, Setup, Zurück und kontextbezogene Hilfe implementieren.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
