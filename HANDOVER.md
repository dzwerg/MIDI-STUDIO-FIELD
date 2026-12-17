# Übergabe · UI & USABILITY REWORK 1.0

Vor jedem Abschnitt main, neue Berichte und Actions prüfen. [AGENTS.md](AGENTS.md), [Auftrag §§1–26](LASTENHEFT.md) und die Zuordnung in [ARCHITECTURE.md](ARCHITECTURE.md) sind verbindlich. Keine Installation durch Agenten. Nur 0.3.0-a1 wurde teilweise am OP-1 Field erprobt. Die Probleme #2–4 bleiben bis zur Gerätemessung offen.

## Stand und Fortsetzung

Basis cf244e9, Pack 13 für Base 79 und OS 1.7.3+0. Der letzte [CI-Lauf](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49853499560) bestand nach einem HTTP-504-Downloadfehler im ersten Anlauf. Builddaten siehe STATUS.md. Die historischen Tests mit anderen Gesten anpassen und ihre musikalischen Aussagen erhalten. Altdaten nur über vorhandene Leser und Testdaten prüfen. Der Auftraggeber besitzt keine alten Projekte.

**Zuletzt** · 1.0.0-a10 · fix: follow the visible take and show pattern activity in the mixer. Das kleine Raster im Mixer zeigt das aktive Pattern und die Wiedergabeposition. Kanal und Port bleiben in SETUP. Im Recorder folgt die Tonlage dem sichtbaren Zeitbereich. Ein Wechsel aus SEQ EDIT stellt das richtige Zeitraster der Aufnahmespur wieder her.

Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49962420216) bestanden. Den zugehörigen Lauf für main prüfen. SHA-256 und Größe in STATUS.md.

**Weiter** · Dateisicherheit und Bedienung in Grenzfällen prüfen. Anschließend die Spezifikation und die Anleitung mit den gemessenen Ergebnissen abgleichen und den experimentellen Kandidaten erstellen.

## Fehlversuche und Abhilfe

- Unter Windows war direkter Netzzugriff in der Sandbox gesperrt. Der GitHub-Connector konnte Bäume vergleichen und main per Fast-Forward aktualisieren. GitHub-CLI mit genehmigtem Netzwerk funktionierte für Tags und das Aktionsarchiv. Beim Abruf aus einem anderen Besitzkontext war eine auf die Arbeitskopie und den Aufruf begrenzte Git-Freigabe erforderlich.
- WSL war nicht verfügbar. Lokales Zig C++ setzte NDEBUG. Mit -UNDEBUG laufen die Assertions, tests/controller.cpp verweigert künftig deaktivierte Assertions. GCC beanstandete eine Typmischung im Mixer. Der Fix in 47164f5 erhielt die Warnstufen. Für Dokumentation unter Windows UTF-8 verwenden.
- In D4 entstand beim Verwerfen einer noch ungesendeten Pedalbetätigung ein überflüssiges CC64=0. Die Queue prüft nun den Treiberzustand. In D5 kollidierten Sustain und negative Oktav- und Transpositionswerte. Der Layouttest deckt die korrigierte Fläche ab. Die Testschrift ersetzt keine Lesbarkeitsprüfung auf dem Gerät.

- 1.0.0-a1 · Alte Testgesten hielten Taste 2 ohne Key-Up oder erwarteten einen Start in LIVE. Die entsprechenden Pfade verwenden vollständige Tastendrücke und wählen zum Test des Schreibschutzes REC. Mixer nach gedrücktem Encoder unterdrückte den Folgeklick wie vorgesehen. Der Mutetest benutzt jetzt den Mixerregler.

- 1.0.0-a3 · Bei der Umstellung des Setup-Tests war ein Drum-Druck irrtümlich durch 4 ersetzt worden. Der echte Test auf inaktives Synth/Drum ist wiederhergestellt. Die erste ARP-Grafik war bei Dreiklängen unnötig schmal. Verfügbare Breite jetzt auf die gespielten Noten verteilen.

- 1.0.0-a8 · Der erste Navigationstest erreichte nach REC SETUP die hinzugekommene Seite MIDI FILES. Der Test prüft nun diese Seite und wechselt anschließend weiter zum unveränderten Kanaltest. Der historische A/B-Schreibtest läuft als Fixture, der neue Browser schreibt ausschließlich benannte Dateien.

- 1.0.0-a9 · Beim ersten Fortsetzungstest entfernte der reguläre Start die ausstehenden Ratchets. PLAY ohne manuellen Anschlag behält sie jetzt. Ein Test für den Moduswechsel musste zunächst 4 zum Schließen des Editors drücken, da 1 dort IN ist. Das natürliche Ende bewahrt schnelle On/Off-Paare desselben Frames.

- 1.0.0-a10 · Bei der Sichtprüfung konnte ein weit entfernter letzter Ton den ersten Ton der Aufnahme außerhalb des sichtbaren Bereichs halten. Das Raster war nach dem Wechsel aus SEQ EDIT nicht immer das der REC-Spur. Beide Fälle sind korrigiert und getestet. Bei der Display-Simulation öffnete der vorbereitende Ablauf zunächst zweimal die Werkzeuge. Pro Aufruf nur einmal Shift + 4 senden.
