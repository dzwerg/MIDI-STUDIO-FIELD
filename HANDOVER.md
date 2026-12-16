# Übergabe · MIDI STUDIO FIELD 0.10.0

## Verbindlicher Stand

Vor jedem Arbeitsabschnitt GitHub-main prüfen. [AGENTS.md](AGENTS.md) und den UI-Auftrag am Ende von [LASTENHEFT.md](LASTENHEFT.md) lesen. Neu hinzugekommene Commits und Geräteberichte zuerst integrieren. Kein Force-Push. Geprüfte unveränderte Pfade übernehmen.

- **Produktcode** · [0957b29](https://github.com/dzwerg/MIDI-STUDIO-FIELD/commit/0957b2912a5f66355c0638e4336c283e26dd31c7), 0.10.0, Pack-Version 13, Interface 1, freigegebene Open-Field-Base 79 für OS 1.7.3. Rezept, Eingabe- und Audioprofil bleiben zum Gerät kompatibel nach den statischen Buildprüfungen. Nachweis am Gerät ausstehend.
- **Letzter Schritt** · test: stress STOP and project saves across 96000 panel actions auf 0957b29. Nur Tests und Dokumentation. Keine weiteren Änderungen am Pack. Unter [Actions](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml) den zugehörigen Lauf und den experimentellen Tag prüfen. Das Artefakt enthält alle Markdown-Dateien, Lizenzen, build/MIDI STUDIO FIELD.pack und build/SHA256SUMS. Verfügbarkeit sieben Tage.
- **Prüfstand** · [Actions 49851930144](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49851930144) mit ASan/UBSan, Mido, Windows-Doppelbuild, CRC, Symbol- und Profilprüfung grün. Lokal zweimal bytegleich. Das heruntergeladene Actions-Archiv enthält 20 geprüfte Dateien. Das Pack hat 191204 Byte und SHA-256 **7b5b017c49ca905c98c5a28675030049449401486fb5faf8d25e3f977c867817**. Die Archiv-Prüfsumme unterscheidet sich von der Pack-Prüfsumme.
- **Abdeckung** · 15 automatisierte UI-Fälle in [TESTPLAN.md](TESTPLAN.md). Der zusätzliche deterministische Test in tests/session.inc bestand lokal mit 96000 Bedienaktionen in 16 neuen Projekten. 1850 Note-Ons und passende Enden, 320 reguläre STOP-Kontrollpunkte mit Rücklesen im Speicher.

## Bedienvertrag und Quellen

1–8 öffnen Seiten. **2** öffnet den Sequencer. **SEQ** und **Tape** schalten global Patterns und Takes. Neue Projekte beginnen auf LIVE ohne automatische Wiedergabe. REC folgt T1–T4. STOP beendet Transport, Aufnahme und gehaltene Noten. **Shift + STOP** löst zusätzlich Panic aus. Der Sicherheitsweg bei Sichtverlust, Abbruch oder Überlauf bleibt bestehen. [Schnellstart](README.md#schnellstart) und [Bedienung](CONTROLS.md) sind die Benutzeranleitungen.

Eingabe und Lebenszyklus liegen in src/adapter.cpp und src/studio.hpp. Navigation und Ansichten liegen in src/navigation.inc, src/display.hpp und den zugehörigen View-Dateien. Die Freigaben stehen in src/transport.inc, die Herkunftsprüfung vor dem Treiber in src/midi.hpp und die automatische Aufnahmespur in src/record.inc. MSFP v6 speichert Schalter, ARM-Verhalten und Akkordreferenzen. Der Auftraggeber nutzt neue Projekte. Zusätzliche Altprojektversuche auslassen und den vorhandenen Leser samt Regressionen erhalten.

## Als Nächstes

1. Neue Berichte in #2, #3, #4 und den letzten Actions-Lauf mit [STATUS.md](STATUS.md) abgleichen. Nur 0.3.0-a1 wurde teilweise am Gerät erprobt. Keine Installation durch Agenten.
2. Bei vorhandenen Messungen zuerst #2 und #4 nach [TODO.md](TODO.md) bearbeiten. TX START, CONT und STOP belegen die Treiberübergabe. Den externen MIDI-Monitor getrennt auswerten. Vorherigen Hardwarebericht in TESTPLAN.md stehen lassen.
3. Die zwölf UI-Aufgaben und 19 ursprünglichen Kriterien am realen Gerät abnehmen. Erst danach stabile Freigabe. Ohne neue Befunde bleiben die Geräteaufgaben offen.

## Fehlversuche und Abhilfe

- Unter Windows war direkter Netzzugriff in der Sandbox gesperrt. Der GitHub-Connector konnte Bäume vergleichen und main per Fast-Forward aktualisieren. GitHub-CLI mit genehmigtem Netzwerk funktionierte für Tags und das Aktionsarchiv. Beim Abruf aus einem anderen Besitzkontext war eine auf die Arbeitskopie und den Aufruf begrenzte Git-Freigabe erforderlich.
- WSL war nicht verfügbar. Lokales Zig C++ setzte NDEBUG. Mit -UNDEBUG laufen die Assertions, tests/controller.cpp verweigert künftig deaktivierte Assertions. GCC beanstandete eine Typmischung im Mixer. Der Fix in 47164f5 erhielt die Warnstufen. Für Dokumentation unter Windows UTF-8 verwenden.
- In D4 entstand beim Verwerfen einer noch ungesendeten Pedalbetätigung ein überflüssiges CC64=0. Die Queue prüft nun den Treiberzustand. In D5 kollidierten Sustain und negative Oktav- und Transpositionswerte. Der Layouttest deckt die korrigierte Fläche ab. Die Testschrift ersetzt keine Lesbarkeitsprüfung auf dem Gerät.
