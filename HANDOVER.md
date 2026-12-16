# Übergabe · UI & USABILITY REWORK 1.0

Vor jedem Abschnitt main, neue Berichte und Actions prüfen. [AGENTS.md](AGENTS.md), [Auftrag §§1–26](LASTENHEFT.md) und die Zuordnung in [ARCHITECTURE.md](ARCHITECTURE.md) sind verbindlich. Keine Installation durch Agenten. Nur 0.3.0-a1 wurde teilweise am OP-1 Field erprobt. Die Probleme #2–4 bleiben bis zur Gerätemessung offen.

## Stand und Fortsetzung

Basis cf244e9, Pack 13 für Base 79 und OS 1.7.3+0. Der letzte [CI-Lauf](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49853499560) bestand nach einem HTTP-504-Downloadfehler im ersten Anlauf. Builddaten siehe STATUS.md. Die historischen Tests mit anderen Gesten anpassen und ihre musikalischen Aussagen erhalten. Altdaten nur über vorhandene Leser und Testdaten prüfen. Der Auftraggeber besitzt keine alten Projekte.

**Zuletzt** · 1.0.0-a2 · feat: persist per-track recording, chord voicings and loop ranges in MSFP 7. MSFP 7 sichert Aufnahmeart, Taktzahl und Quantisierung je Spur, Umkehrung, Oktave, Transposition und Velocity je Akkord sowie Loop-Positionen je Pattern und Aufnahme. Abspiel- und Aufnahme-Engines verwenden halboffene Bereiche. Der Anschluss an die neuen Ansichten folgt.

Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49934097804) bestanden. Den zugehörigen Lauf für main prüfen. SHA-256 und Größe in STATUS.md.

**Weiter** · Die neue Ansicht und Eingabe in studio.hpp, navigation.inc und display.hpp anschließen. Pattern.in/out sind Step-Indizes, Take.in/out verwenden die Zeitbasis aus take.hpp. Ein OUT von 0 folgt dem Ende. Shape.pitches enthält die Umkehrung. Erst danach die gemeinsame Piano-Roll-Bedienung und den Dateibrowser abschließen.

## Fehlversuche und Abhilfe

- Unter Windows war direkter Netzzugriff in der Sandbox gesperrt. Der GitHub-Connector konnte Bäume vergleichen und main per Fast-Forward aktualisieren. GitHub-CLI mit genehmigtem Netzwerk funktionierte für Tags und das Aktionsarchiv. Beim Abruf aus einem anderen Besitzkontext war eine auf die Arbeitskopie und den Aufruf begrenzte Git-Freigabe erforderlich.
- WSL war nicht verfügbar. Lokales Zig C++ setzte NDEBUG. Mit -UNDEBUG laufen die Assertions, tests/controller.cpp verweigert künftig deaktivierte Assertions. GCC beanstandete eine Typmischung im Mixer. Der Fix in 47164f5 erhielt die Warnstufen. Für Dokumentation unter Windows UTF-8 verwenden.
- In D4 entstand beim Verwerfen einer noch ungesendeten Pedalbetätigung ein überflüssiges CC64=0. Die Queue prüft nun den Treiberzustand. In D5 kollidierten Sustain und negative Oktav- und Transpositionswerte. Der Layouttest deckt die korrigierte Fläche ab. Die Testschrift ersetzt keine Lesbarkeitsprüfung auf dem Gerät.

- 1.0.0-a1 · Alte Testgesten hielten Taste 2 ohne Key-Up oder erwarteten einen Start in LIVE. Die entsprechenden Pfade verwenden vollständige Tastendrücke und wählen zum Test des Schreibschutzes REC. Mixer nach gedrücktem Encoder unterdrückte den Folgeklick wie vorgesehen. Der Mutetest benutzt jetzt den Mixerregler.
