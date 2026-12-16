# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## C · Status und Navigation · 0.10.0-a2

feat: show global status, track matrix, contextual controls and unsaved edits (auf a78f997). Gemeinsame Kopfzeile mit Port, Clock, Transport, Quellen, Arm und Änderungsstern. Mixer öffnet vier Spurzeilen, Drum kehrt zurück. Die Sprechblase erklärt die aktuelle Ansicht einschließlich der MIDI-Unterseiten.

Host- und Mido-Tests einschließlich tests/navigation.inc bestanden. Beide Jobs für a78f997 waren grün. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Phase D · Setup-Seiten und direkte Bedienung der acht Bereiche. Zuerst Live, Sequencer, Recorder und Replace-Schutz, dann Editor, Arp, Chord, MIDI und Projekte.

[Lauf 49842471889](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49842471889) scheiterte unter GCC an Ink gemischt mit unsigned in status_view.inc. Farbwert als Ink belassen, keine Warnungen abschalten.

Beim ersten Statusentwurf fehlten die nicht gewählten Quellen. Die Kopfzeile zeigt wieder alle vier. Im Navigationstest das Testlaufwerk vor der Vorschau leeren. Ein Löschen danach löst absichtlich SLOT CHANGED aus.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.
