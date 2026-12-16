# Übergabe · 16.12.2026

Ausgangspunkt 4aefcd0 auf main, [beide Jobs erfolgreich](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49801638500). Vor jedem Abschnitt main vergleichen. AGENTS.md und STATUS.md beachten.

## 0.9.2-a1

fix: recheck damaged project copies and reserve hidden MIDI filenames. BF707 lokal zweimal bytegleich. Actions für tests/projects.inc und tests/smf.inc kontrollieren. Danach Lastenheft §23 mit TESTPLAN.md abgleichen. Sync und Queue seit 4aefcd0 softwareseitig geprüft.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. Host-Compiler lokal nicht im PATH, Sanitizer und Mido über Actions.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
