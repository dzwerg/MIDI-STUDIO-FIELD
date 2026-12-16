# Übergabe · 16.12.2026

Quellstand 2bb4165 auf main. Der nachfolgende Commit ändert nur die Dokumentation. Vor jedem Abschnitt main vergleichen. AGENTS.md und STATUS.md beachten.

## 0.9.3-a1

[Actions 49802639879](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49802639879) erfolgreich. Native Tests einschließlich firstContinue, ASan/UBSan, Mido und BF707-Doppelbuild bestanden. 146996 Byte, SHA-256 siehe STATUS.md. Die geprüften Quellen ohne relevante Änderungen nicht erneut testen. Projektformat und Open-Field-Profil unverändert.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. Host-Compiler lokal nicht im PATH, Sanitizer und Mido über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
