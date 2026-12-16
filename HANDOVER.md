# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## D4 · USB-Stau und Clock-Wechsel · 0.10.0-a6

fix: retire queued playback by track and preserve independent clock and releases (auf 13ffd98). Bei einer blockierten Verbindung verwirft das Abschalten jetzt auch pro Spur vorgemerkte Pattern- und Take-Ereignisse. Maßgeblich für die Freigabe von Sustain und Pitch Bend sind bereits übermittelte Werte. STOP entfernt ungesendete Anschläge. Der Wechsel zwischen interner und externer Clock erhält Transportposition und aktive Stimmen.

Host-Suite und Mido bestanden. Neuer Test playbackBackpressure reproduzierte zuerst ein verwaistes CC64=0. Nach Korrektur sind auch gemeinsam belegte Tonhöhen, einzelne Spuren, Bend-Rückstellung, STOP und Clock-Wechsel grün. [Actions für 13ffd98](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49846394342) bestanden. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Letzter Bedienabgleich mit Layout- und Navigationsprüfungen, danach Anleitung und Abnahmepaket.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
