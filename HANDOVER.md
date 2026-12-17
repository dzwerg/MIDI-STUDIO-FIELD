# Übergabe · UI & USABILITY REWORK 1.0

Vor jedem Abschnitt main, neue Berichte und Actions prüfen. [AGENTS.md](AGENTS.md), [Auftrag §§1–26](LASTENHEFT.md) und die Zuordnung in [ARCHITECTURE.md](ARCHITECTURE.md) sind verbindlich. Keine Installation durch Agenten. Nur 0.3.0-a1 wurde teilweise am OP-1 Field erprobt. Die Probleme #2–4 bleiben bis zur Gerätemessung offen.

## Stand und Fortsetzung

Basis cf244e9, Pack 13 für Base 79 und OS 1.7.3+0. Der letzte [CI-Lauf](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49853499560) bestand nach einem HTTP-504-Downloadfehler im ersten Anlauf. Builddaten siehe STATUS.md. Die historischen Tests mit anderen Gesten anpassen und ihre musikalischen Aussagen erhalten. Altdaten nur über vorhandene Leser und Testdaten prüfen. Der Auftraggeber besitzt keine alten Projekte.

**Zuletzt** · 1.0.0-a8 · feat: connect context browsers and named projects to all eight file types. 8 und Shift + 8 öffnen denselben Browser mit passenden Dateien. Namen, Einzelobjekte und Bänke, bestätigte Aktionen, Projektsicherungen, alte A/B-Lesedaten und MIDI-Import mit Verlustanzeige sind angeschlossen. REC speichert eine Aufnahme und exportiert wahlweise alle vier Spuren. Setup trennt MIDI-Dateioptionen von der musikalischen Bedienung.

Lokale Hosttests mit Assertions und Mido sowie zwei bytegleiche Blackfin-Builds gegen Base 79 bestanden. [Actions des Vorgängers](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49960026377) bestanden. Den zugehörigen Lauf für main prüfen. SHA-256 und Größe in STATUS.md.

**Weiter** · DJ-Pause und manuelles Auslösen in SEQ, REC und ihren Editoren integrieren. Lane.index und TakePlayer.next als nächste noch nicht gespielte Position erhalten. Eigentümer je auslösender Klaviertaste und Tests für Pausen, Loop, überlappende Akkorde und blockierte Ausgabe vorsehen.

## Fehlversuche und Abhilfe

- Unter Windows war direkter Netzzugriff in der Sandbox gesperrt. Der GitHub-Connector konnte Bäume vergleichen und main per Fast-Forward aktualisieren. GitHub-CLI mit genehmigtem Netzwerk funktionierte für Tags und das Aktionsarchiv. Beim Abruf aus einem anderen Besitzkontext war eine auf die Arbeitskopie und den Aufruf begrenzte Git-Freigabe erforderlich.
- WSL war nicht verfügbar. Lokales Zig C++ setzte NDEBUG. Mit -UNDEBUG laufen die Assertions, tests/controller.cpp verweigert künftig deaktivierte Assertions. GCC beanstandete eine Typmischung im Mixer. Der Fix in 47164f5 erhielt die Warnstufen. Für Dokumentation unter Windows UTF-8 verwenden.
- In D4 entstand beim Verwerfen einer noch ungesendeten Pedalbetätigung ein überflüssiges CC64=0. Die Queue prüft nun den Treiberzustand. In D5 kollidierten Sustain und negative Oktav- und Transpositionswerte. Der Layouttest deckt die korrigierte Fläche ab. Die Testschrift ersetzt keine Lesbarkeitsprüfung auf dem Gerät.

- 1.0.0-a1 · Alte Testgesten hielten Taste 2 ohne Key-Up oder erwarteten einen Start in LIVE. Die entsprechenden Pfade verwenden vollständige Tastendrücke und wählen zum Test des Schreibschutzes REC. Mixer nach gedrücktem Encoder unterdrückte den Folgeklick wie vorgesehen. Der Mutetest benutzt jetzt den Mixerregler.

- 1.0.0-a3 · Bei der Umstellung des Setup-Tests war ein Drum-Druck irrtümlich durch 4 ersetzt worden. Der echte Test auf inaktives Synth/Drum ist wiederhergestellt. Die erste ARP-Grafik war bei Dreiklängen unnötig schmal. Verfügbare Breite jetzt auf die gespielten Noten verteilen.

- 1.0.0-a8 · Der erste Navigationstest erreichte nach REC SETUP die hinzugekommene Seite MIDI FILES. Der Test prüft nun diese Seite und wechselt anschließend weiter zum unveränderten Kanaltest. Der historische A/B-Schreibtest läuft als Fixture, der neue Browser schreibt ausschließlich benannte Dateien.
