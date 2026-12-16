# Übergabe · 16.12.2026

Ausgangspunkt c47ad1d auf main, [beide Jobs erfolgreich](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49802091470). Vor jedem Abschnitt main vergleichen. AGENTS.md und STATUS.md beachten.

## 0.9.3-a1

fix: initialize first continue after boot and project changes. BF707 lokal zweimal bytegleich. In Actions die Jobs native und blackfin zum Commit prüfen. Bei Erfolg ohne Wiederholung mit der Abnahmematrix in TESTPLAN.md fortfahren. Bei Fehler zuerst tests/projects.inc (firstContinue) und src/transport.inc vergleichen. Projektformat und Open-Field-Profil unverändert.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. Host-Compiler lokal nicht im PATH, Sanitizer und Mido über Actions.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
