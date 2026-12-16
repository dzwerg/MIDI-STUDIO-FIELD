# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## D5 · Anzeige und Bedienkontext · 0.10.0-a7

fix: clarify controller state and isolate edit commands with display regression tests (auf 456c271). LIVE zeigt CONTROLLER im passiven Grundzustand. Die Spurfelder berücksichtigen die globalen Schalter. Der Mixer zeigt die gespeicherte Freigabe. PLAY und REC funktionieren auch aus der Hilfe. Shift + Lift und Shift + Drop ändern nur im passenden Editor den Verlauf. Dialoge verdecken den Hintergrund vollständig.

Host-Suite und Mido bestanden. Neuer Layouttest reproduzierte eine Kollision von SUS mit OCT -4 TR -48. Nach Anpassung sind die geprüften Textfelder, vier Encoder je Ansicht und die Dialoge im Hostmodell frei von Überlappungen. [Actions für 456c271](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49848578000) bestanden. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Phase E mit Schnellstart und vollständiger Bedienungsanleitung. Danach Phase F und die Geräteabnahme vorbereiten.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
