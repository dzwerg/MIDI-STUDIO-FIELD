# Übergabe · 16.12.2026

Ausgangspunkt 7c06af4 auf main, [CI erfolgreich](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49774277183). Vor jedem Abschnitt main vergleichen. AGENTS.md und STATUS.md beachten.

## 0.9.1-a1

fix: preserve clock phase and recover transport stop after queue saturation. Lokaler BF707-Doppelbuild erfolgreich. In Actions die neuen Fälle in transportTests prüfen (96 externe Pulse, Timeout, CONTINUE und volle Queue während Panic). Danach Projektwechsel und Schreibschutz in src/projects.inc und tests/projects.inc prüfen.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. Host-Compiler lokal nicht im PATH, Sanitizer und Mido über Actions.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
