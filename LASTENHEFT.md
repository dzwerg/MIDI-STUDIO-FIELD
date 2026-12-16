# MIDI STUDIO FIELD
## Entwicklungsauftrag – UI & USABILITY REWORK 1.0

Repository: `dzwerg/MIDI-STUDIO-FIELD`

### 1. Allgemeiner Entwicklungsauftrag

Überarbeite die vorhandene MIDI STUDIO FIELD Software grundlegend hinsichtlich Bedienbarkeit, Benutzeroberfläche, Zustandsverwaltung und Speicherverwaltung.

Die vorhandene Implementierung ist funktional umfangreich, aber unnötig kompliziert zu bedienen. Ziel ist ein intuitiv bedienbares eigenständiges MIDI-Instrument für den OP-1 Field.

- Bestehende musikalische Engines und funktionierende Komponenten erhalten.
- Keine unnötige Neuentwicklung bestehender Funktionen.
- Vorhandenen Quellcode vor Änderungen analysieren.
- Dieses Dokument hat Vorrang gegenüber widersprüchlichen bisherigen Bedienvorgaben.
- LASTENHEFT, CONTROLS, STATUS, TESTPLAN und CHANGELOG entsprechend aktualisieren.
- Keine zusätzlichen Funktionen außerhalb dieses Entwicklungsauftrags erfinden.
- Bei paralleler Arbeit anderer Agents deren Änderungen berücksichtigen und keine fremden Änderungen überschreiben.

### 2. Grundlegendes Bedienkonzept

Das Gerät besteht aus eigenständigen musikalischen Betriebsmodi.

Jeder Betriebsmodus muss unmittelbar nach dem Aufrufen benutzbar sein.

Der Benutzer darf keine zusätzlichen globalen Schalter aktivieren müssen, um die eigentliche Funktion eines Modus verwenden zu können.

Insbesondere dürfen Sequencer, Recorder, Arpeggiator und Akkordgenerator nicht unbeabsichtigt gleichzeitig aktiv sein.

### 3. Belegung der acht Funktionstasten

| Taste | Funktion |
|---|---|
| 1 | LIVE |
| 2 | SEQUENCER |
| 3 | RECORDER |
| 4 | EDIT |
| 5 | ARPEGGIATOR |
| 6 | CHORD |
| 7 | PERFORMANCE |
| 8 | PROJECT |

EDIT ist kein eigenständiger musikalischer Betriebsmodus.

EDIT öffnet den zur aktuellen Funktion gehörenden Editor. Erneutes Drücken führt zur vorherigen Hauptansicht zurück.

PERFORMANCE dient ausschließlich der bewussten Kombination mehrerer musikalischer Quellen.

### 4. Einheitliche Spurverwaltung

Alle musikalischen Funktionen verwenden vier unabhängige Spuren.

Die Hardwaretasten T1–T4 wählen in sämtlichen Betriebsmodi unmittelbar die aktive Spur.

- T1 wählt Spur 1.
- T2 wählt Spur 2.
- T3 wählt Spur 3.
- T4 wählt Spur 4.

Beim Spurwechsel wird der gesamte angezeigte musikalische Inhalt entsprechend gewechselt.

Die aktive Spur bleibt beim Wechsel zwischen den Betriebsmodi erhalten.

Jede Spur besitzt ihre eigenen musikalischen Daten und Einstellungen.

Ein Spurwechsel darf keine Daten verändern oder löschen.

Ausschließlich die Mixer-Ansicht zeigt alle vier Spuren gleichzeitig.

### 5. Vollständige Überarbeitung der Benutzeroberfläche

Die Benutzeroberfläche muss grafisch, übersichtlich und auf die aktuelle musikalische Tätigkeit ausgerichtet sein.

Verbindliche Vorgaben:

- Keine vier permanenten Spurzeilen.
- Keine redundanten Informationen.
- Keine permanenten MIDI-Routing-Informationen.
- Keine unnötigen technischen Statusanzeigen.
- Keine mehrfach dargestellten Parameter.
- Keine dauerhaft sichtbaren Einstellungen, die nur einmal konfiguriert werden.
- Maximale Nutzung der Displayfläche für musikalische Inhalte.
- Farben der Bedienelemente entsprechen den zugehörigen Hardware-Encodern.
- Temporäre Parameteranzeigen bei Änderungen sind zulässig.
- Technische Diagnosen ausschließlich in entsprechenden Einstellungsmenüs.

Die Benutzeroberfläche soll sich an der grafischen und intuitiven Bedienphilosophie des originalen OP-1 Field orientieren.

### 6. Encoder-Bedienung

Die vier Encoder erhalten eine konsistente Bedienlogik:

- Drehen verändert einen Wert oder eine Auswahl.
- Klicken bestätigt, markiert oder schaltet eine Funktion um.
- Shift darf für sinnvolle Sekundärfunktionen verwendet werden.

Vollständig entfernen:

- Encoder gleichzeitig drücken und drehen.
- Encoder halten und gleichzeitig Spurtasten drücken.
- Unnötige Mehrfachkombinationen.
- Mehrfachbelegung identischer Funktionen ohne nachvollziehbaren Grund.

Erweiterte Parameter werden über EDIT oder SETUP zugänglich gemacht.

### 7. Transportsteuerung

PLAY, STOP und REC müssen entsprechend dem aktuell ausgewählten musikalischen Betriebsmodus funktionieren.

| Modus | PLAY |
|---|---|
| LIVE | Keine automatische musikalische Wiedergabe |
| SEQUENCER | Aktuelles Sequencer-Pattern abspielen |
| RECORDER | Aktuelle MIDI-Aufnahme abspielen |
| SEQ EDIT | Bearbeitetes Pattern abspielen |
| REC EDIT | Bearbeitete Aufnahme abspielen |
| ARPEGGIATOR | Für den normalen Betrieb nicht erforderlich |
| CHORD | Für den normalen Betrieb nicht erforderlich |
| PERFORMANCE | Bewusst konfigurierte Quellen abspielen |

Globale SEQ- und TAKE-Freigaben dürfen für den normalen Betrieb der Einzelmodi nicht erforderlich sein.

Beim Verlassen eines musikalischen Modus werden dessen automatische Wiedergabe und Generatorfunktionen beendet, sofern sie nicht ausdrücklich über PERFORMANCE verwendet werden.

Alle gespeicherten musikalischen Daten bleiben erhalten.

STOP beendet laufende Wiedergaben und gehaltene Noten.

Shift + STOP bleibt als MIDI-Panic erhalten.

### 8. LIVE-Modus

LIVE ist ein unmittelbar verwendbares MIDI-Masterkeyboard.

Die Klaviatur spielt normale MIDI-Noten.

Die vier Encoder dienen als frei konfigurierbare MIDI-Controller.

Hauptansicht:

- Grafische Darstellung der vier Controller.
- Aktuelle Controllerwerte.
- Ausgewählte Spur.

EDIT ermöglicht die Bearbeitung der Controller-Zuweisungen und Keyboard-Konfiguration.

MIDI-Kanäle und Ports werden nicht permanent angezeigt oder über die normalen Controller verändert.

Controller-Presets müssen direkt gespeichert und geladen werden können.

### 9. SEQUENCER

Der Sequencer ist ein eigenständiges musikalisches Werkzeug.

Die Hauptansicht zeigt ausschließlich das aktuelle Pattern der ausgewählten Spur.

- Großes grafisches Step-Raster.
- Sichtbare belegte Steps.
- Sichtbare Cursorposition.
- Sichtbare Wiedergabeposition.
- Polyphone Step-Eingabe.
- Acht Pattern-Speicher pro Spur.
- Unmittelbare Pattern-Auswahl.
- Individuelle Pattern- und Loop-Längen.

PLAY startet unmittelbar das aktuelle Pattern.

Die bestehende polyphone Sequencer-Engine einschließlich Velocity, Gate, Microtiming, Probability, Ratchets, Swing und CC-Automation bleibt erhalten.

Erweiterte Parameter gehören in den Editor beziehungsweise die Pattern-Einstellungen.

EDIT öffnet die Piano Roll des aktuellen Patterns.

Die Piano Roll muss das tatsächliche Pattern bearbeiten und darf keine unabhängige Kopie erzeugen, die anschließend manuell synchronisiert werden muss.

### 10. RECORDER

Der Recorder ist ein eigenständiger polyphoner MIDI-Echtzeitrecorder.

Die Hauptansicht ist unmittelbar eine großformatige Piano Roll der ausgewählten Spur.

Keine vier permanenten Spurzeilen.

Bedienablauf:

1. Spur auswählen.
2. REC drücken.
3. Musik einspielen.
4. STOP drücken.
5. PLAY drücken.

PLAY spielt ausschließlich die aktuelle MIDI-Aufnahme ab.

Während der Aufnahme erscheinen die eingespielten Noten unmittelbar in der Piano Roll.

T1–T4 wechseln die dargestellte Aufnahme.

EDIT aktiviert die Bearbeitungsfunktionen innerhalb der Piano Roll.

Die bestehenden Aufnahmefunktionen wie Overdub, Replace, Loop Recording und Quantisierung bleiben erhalten, werden jedoch logisch in die Bedienoberfläche integriert.

### 11. Einheitlicher Piano-Roll-Editor

Der Piano-Roll-Editor wird sowohl für Sequencer-Patterns als auch für MIDI-Aufnahmen verwendet.

Die Datenquelle ergibt sich eindeutig aus dem Betriebsmodus, aus dem EDIT geöffnet wurde.

Die grundlegende Bedienung ist in beiden Editoren identisch.

Unterstützte Funktionen:

- Noten setzen.
- Noten und Akkorde auswählen.
- Zeitbereiche markieren.
- Noten verschieben.
- Tonhöhe ändern.
- Notenlänge ändern.
- Velocity ändern.
- Quantisieren.
- Transponieren.
- Teilen.
- Ausschneiden.
- Kopieren.
- Einfügen.
- Undo und Redo.
- Zoom.
- Loop-Grenzen setzen.

Die Bearbeitung muss unmittelbar auf die jeweilige Datenquelle wirken.

Beim Bearbeiten von Sequencer-Patterns müssen zusätzliche Step-Parameter erhalten bleiben.

### 12. Originale Hardwarefunktionen

Die auf dem OP-1 Field aufgedruckten Hardwarefunktionen haben Vorrang gegenüber erfundenen Tastenbelegungen.

| Hardwarefunktion | Bedeutung |
|---|---|
| Schere | Inhalt an der Cursorposition teilen |
| LIFT | Ausgewählten Inhalt ausschneiden |
| DROP | Inhalt einfügen |
| Shift + LIFT | Inhalt kopieren |
| LOOP | Loop aktivieren/deaktivieren |
| LOOP IN | Loop-Anfang setzen |
| LOOP OUT | Loop-Ende setzen |
| PLAY | Aktuellen Inhalt abspielen |
| STOP | Wiedergabe beenden |
| REC | Aufnahme |
| Mixer | Vier-Spur-Übersicht |
| Metronom | Tempo und Synchronisation |

Diese Funktionen gelten überall dort, wo sie musikalisch sinnvoll anwendbar sind.

Die tatsächlichen Hardwarebeschriftungen und verfügbaren Key-Events sind vor der Implementierung anhand des OP-1 Field und der Open-Field-Schnittstellen zu verifizieren.

Die Schere darf nicht mehr zum Duplizieren von Patterns verwendet werden.

LIFT und DROP dürfen nicht als allgemeine Menü-Navigation zweckentfremdet werden.

Das Löschen kompletter Patterns, Aufnahmen oder Speicherbänke erfolgt über eine eindeutige Löschfunktion mit Bestätigung.

### 13. ARPEGGIATOR

Der Arpeggiator muss unmittelbar nach Aufrufen des Modus spielbereit sein.

- Klaviertaste drücken: Arpeggio beginnt.
- Weitere Klaviertasten drücken: Noten werden ergänzt.
- Klaviertasten loslassen: Arpeggio endet.
- HOLD aktivieren: Arpeggio läuft weiter.
- HOLD deaktivieren: Arpeggio endet, sofern keine Tasten gehalten werden.
- STOP beendet auch gehaltene Arpeggios.
- Verlassen des ARP-Modus beendet den Arpeggiator.

PLAY darf für den normalen Betrieb des Arpeggiators nicht erforderlich sein.

Die interne Arpeggiator-Clock muss unabhängig vom globalen Wiedergabetransport funktionieren.

Externe MIDI-Synchronisation bleibt verfügbar.

Die Hauptansicht zeigt ausschließlich die musikalisch relevanten Parameter der ausgewählten Spur.

EDIT öffnet die erweiterten Arpeggiator-Einstellungen.

Arpeggiator-Presets können direkt gespeichert und geladen werden.

### 14. CHORD

Der Akkordgenerator muss unmittelbar nach Aufrufen des Modus spielbereit sein.

Die Klaviatur triggert die ausgewählte Akkordform.

- Acht Akkordspeicher pro Spur.
- Einfache Akkordauswahl.
- Grafische Darstellung der Akkordnoten.
- Unkompliziertes Einlernen eigener Akkorde.
- Bearbeitung einzelner Akkordnoten.
- Transposition und Umkehrungen.

EDIT öffnet die grafische Akkordbearbeitung.

Beim Verlassen des CHORD-Modus wird die Akkordgenerierung vollständig deaktiviert.

In LIVE, SEQ und REC darf kein versteckt aktiver Akkordgenerator die normale Klaviatureingabe verändern.

Akkorde und Akkord-Bänke müssen direkt gespeichert und geladen werden können.

### 15. MIDI-SETUP

MIDI-Routing ist eine dauerhaft gespeicherte Konfiguration und keine normale musikalische Bedienfunktion.

Pro Spur konfigurierbar:

- MIDI-Eingangskanal.
- MIDI-Ausgangskanal.
- MIDI-Eingangsport.
- MIDI-Ausgangsport.
- MIDI-Thru.
- Keyboard-Split.
- Layer.
- Controller-Zuweisungen.
- Weitere vorhandene Routing-Parameter.

Diese Einstellungen gelten für sämtliche musikalischen Betriebsmodi der entsprechenden Spur.

Sie werden einmal konfiguriert und anschließend gespeichert.

MIDI-Kanäle und Ports dürfen im normalen musikalischen Betrieb keine permanenten Encoderfunktionen oder unnötige Displayfläche beanspruchen.

Die Synth-Taste darf nicht weiterhin als beliebige allgemeine Einstellungstaste zweckentfremdet werden.

### 16. MIXER und PERFORMANCE

Die Mixer-Ansicht ist die zentrale Vier-Spur-Übersicht.

Nur hier werden alle vier Spuren gleichzeitig dargestellt.

PERFORMANCE ermöglicht die bewusste Kombination vorhandener musikalischer Quellen.

Beispielsweise:

- Spur 1: Sequencer.
- Spur 2: Recorder.
- Spur 3: Arpeggiator.
- Spur 4: Live Keyboard.

Die Kombination erfolgt ausschließlich durch ausdrückliche Konfiguration.

Keine versteckten globalen Aktivierungszustände.

Für PERFORMANCE zunächst die vorhandenen Mixer- und Routing-Funktionen wiederverwenden. Keine unnötige neue Performance-Engine entwickeln.

### 17. Speicherverwaltung

Jede musikalische Funktion besitzt eine unmittelbar erreichbare Speicherverwaltung.

Der Benutzer darf nicht gezwungen werden, zum Speichern eines einzelnen Patterns, Akkords oder Recordings den musikalischen Betriebsmodus zu verlassen.

Je nach Datentyp sind folgende Funktionen verfügbar:

- SAVE
- LOAD
- SAVE AS
- RENAME
- COPY
- DELETE
- IMPORT
- EXPORT

Alle Dateibrowser verwenden dieselbe grundlegende Bedienlogik.

Die vorhandenen Speicher-, Import- und Exportfunktionen sind wiederzuverwenden und gegebenenfalls zu erweitern.

### 18. Gemeinsamer Speicherordner und Dateiformate

Alle Dateien werden im bestehenden gemeinsamen Ordner `midistudio` gespeichert.

Keine zusätzlichen Unterordner anlegen.

Unterschiedliche Datentypen müssen anhand ihrer Dateiendung eindeutig erkennbar sein.

Vorgesehene Dateiendungen:

| Endung | Datentyp |
|---|---|
| `.seq` | Einzelnes Sequencer-Pattern |
| `.sqb` | Sequencer-Pattern-Bank |
| `.mid` | Standard-MIDI-Datei beziehungsweise Recording |
| `.arp` | Arpeggiator-Preset |
| `.chd` | Einzelner Akkord |
| `.chb` | Akkord-Bank |
| `.ctl` | Controller-Preset |
| `.prj` | Komplettes Studio-Projekt |

Sequencer-Dateien verwenden auch dann die Endung `.seq`, wenn sie intern auf einem MIDI-Format basieren.

Sequencer-spezifische Informationen müssen vollständig erhalten bleiben.

Expliziter MIDI-Export erzeugt eine standardkonforme `.mid`-Datei.

Die Dateibrowser filtern automatisch nach den für den aktuellen Betriebsmodus relevanten Dateitypen.

Vorhandene Projektdateien müssen weiterhin lesbar bleiben. Bestehende Dateien dürfen nicht automatisch gelöscht oder unkontrolliert umbenannt werden.

### 19. Sequencer-Speicherfunktionen

Der Sequencer unterstützt:

- Einzelne Patterns speichern und laden.
- Pattern-Bänke speichern und laden.
- Patterns kopieren.
- Patterns umbenennen.
- Patterns löschen.
- Patterns als Standard-MIDI-Datei exportieren.
- MIDI-Dateien als Pattern importieren.

Beim Import muss der Benutzer auf nicht darstellbare musikalische Informationen hingewiesen werden.

Einzelne Pattern-Operationen dürfen andere Patterns oder Spuren nicht verändern.

### 20. Recorder-Speicherfunktionen

Der Recorder unterstützt:

- Einzelne Aufnahmen direkt als `.mid` speichern.
- MIDI-Dateien laden.
- Geladene MIDI-Dateien unmittelbar abspielen und bearbeiten.
- Einzelne Spuren exportieren.
- Alle vier Spuren als gemeinsame Multitrack-MIDI-Datei exportieren.
- Aufnahmen umbenennen, kopieren und löschen.

Beim Laden einer einzelnen Aufnahme bleiben alle anderen Spuren unverändert.

Der MIDI-Export muss mit üblichen DAWs und externen MIDI-Geräten kompatibel sein.

### 21. PROJECT

PROJECT speichert den vollständigen Studio-Arbeitszustand.

Dazu gehören:

- Alle vier Spuren.
- Sämtliche Sequencer-Patterns.
- MIDI-Aufnahmen.
- Akkordspeicher.
- Arpeggiator-Presets.
- Controller-Konfigurationen.
- MIDI-Routing.
- Tempo.
- Loop-Grenzen.
- Musikalische Einstellungen.
- Performance-Konfiguration.

Bestehende Projekte müssen weiterhin geladen werden können.

Alte globale Wiedergabeschalter dürfen nach dem Laden eines älteren Projekts nicht unbeabsichtigt die neue Bedienlogik außer Kraft setzen.

### 22. DJ MODE / CASIO MODE

Implementiere den vom keySTEP ONE bekannten manuellen Trigger-Modus für SEQUENCER und RECORDER.

Der Benutzer spielt dabei keine normalen Noten auf der Klaviatur, sondern bestimmt den rhythmischen Ablauf eines gespeicherten musikalischen Inhalts.

Transportzustände:

| Zustand | Verhalten |
|---|---|
| STOP | Normale Klaviatureingabe |
| PLAY | Automatische Wiedergabe |
| PAUSE / DJ | Manuelles Triggern |

Vorgesehene Bedienung:

- PLAY startet die automatische Wiedergabe.
- Erneutes PLAY pausiert an der aktuellen Position.
- Im pausierten Zustand triggert jede beliebige Klaviertaste den nächsten musikalischen Step beziehungsweise das nächste Notenereignis.
- Die Tonhöhe der gedrückten Klaviertaste ist irrelevant.
- Die gespeicherten Tonhöhen werden ausgegeben.
- Polyphone Akkorde werden vollständig ausgegeben.
- Die gespeicherte Velocity bleibt erhalten.
- Beim Loslassen werden die zugehörigen ausgelösten Noten beendet.
- Der Cursor wandert entsprechend weiter.
- PLAY setzt die automatische Wiedergabe an der aktuellen Position fort.
- STOP beendet den Modus und setzt die Wiedergabeposition zurück.

Im Sequencer werden vollständige Steps ausgelöst.

Im Recorder werden gleichzeitig beginnende Noten als zusammengehöriges polyphones Ereignis behandelt.

Pausen und leere Steps müssen sinnvoll behandelt werden, ohne den Benutzer durch nicht erkennbare stumme Trigger zu verwirren. Das konkrete Verhalten ist zu dokumentieren.

Der DJ-Modus muss eindeutig grafisch erkennbar sein.

Beim Wechsel zwischen automatischer und manueller Wiedergabe dürfen keine hängenden MIDI-Noten, doppelten Trigger oder ungewollten Positionssprünge entstehen.

### 23. Technische Qualitätssicherung

Erstelle automatisierte Tests insbesondere für:

- Isolation der Betriebsmodi.
- Kontextabhängige PLAY-Funktion.
- Spurwechsel in sämtlichen Modi.
- Kontextabhängige Editoren.
- Arpeggiator ohne PLAY.
- Automatische Deaktivierung von ARP und CHORD.
- MIDI-Note-Off bei Moduswechsel.
- Loop-Funktionen.
- LIFT, DROP und SPLIT.
- Undo und Redo.
- Dateitypfilter.
- Speichern und Laden sämtlicher Datentypen.
- Abwärtskompatibilität.
- Standard-MIDI-Import und -Export.
- DJ-Modus mit monophonen und polyphonen Inhalten.
- Wechsel zwischen PLAY, PAUSE und STOP.
- Vermeidung hängender MIDI-Noten.

Bestehende funktionierende Tests dürfen nicht entfernt werden, um Fehler zu verdecken.

Hosttests, vorhandene CI-Tests und Blackfin-Firmware-Build müssen erfolgreich abgeschlossen werden.

### 24. Entwicklungsablauf

1. Bestehenden Implementierungsstand analysieren.
2. Dieses Dokument als verbindliche UI- und Usability-Spezifikation im Repository hinterlegen.
3. Widersprüchliche alte Bedienvorgaben korrigieren.
4. Bestehende Funktionen den neuen Anforderungen zuordnen.
5. Zustandsverwaltung und Modus-Isolation überarbeiten.
6. Einheitliche Spurverwaltung implementieren.
7. Display und Encoder-Bedienung überarbeiten.
8. Kontextabhängige Editoren implementieren.
9. Speicherverwaltung integrieren.
10. DJ/CASIO-Modus implementieren.
11. Regressionstests durchführen.
12. Firmware bauen.
13. Bedienungsanleitung vollständig aktualisieren.
14. Installierbares Release-Artefakt bereitstellen.

Arbeite selbstständig in nachvollziehbaren, funktionalen Etappen.

Prüfe vor jedem größeren Arbeitsschritt den aktuellen GitHub-Stand, insbesondere bei paralleler Entwicklung.

Dokumentiere erledigte und offene Arbeiten in STATUS und CHANGELOG.

### 25. Abnahmekriterien

Der Umbau gilt erst dann als softwareseitig abgeschlossen, wenn:

- Jeder musikalische Modus unmittelbar benutzbar ist.
- Keine unbeabsichtigten musikalischen Quellen aktiv sind.
- T1–T4 überall konsistent funktionieren.
- Der Recorder unmittelbar eine Piano Roll zeigt.
- EDIT immer den richtigen musikalischen Inhalt bearbeitet.
- Die Hardwaretasten logisch verwendet werden.
- Keine Encoder gedrückt gedreht werden müssen.
- MIDI-Routing nicht den musikalischen Arbeitsablauf behindert.
- Speichern und Laden direkt in den jeweiligen Funktionen möglich ist.
- Der DJ/CASIO-Modus funktioniert.
- Alle automatisierten Tests und Builds erfolgreich sind.
- Eine konsistente Bedienungsanleitung vorliegt.

Eine erfolgreiche Softwareprüfung ist keine Hardwareabnahme.

Die endgültige Hardwareabnahme erfolgt durch den Benutzer am tatsächlichen OP-1 Field.

### Oberstes Entwicklungsprinzip

Eine Spur. Eine Ansicht. Eine musikalische Aufgabe.

Die Software soll sich wie ein Musikinstrument bedienen lassen und nicht wie ein technisches Konfigurationswerkzeug.

## 26. Abschließende Bedienvorgaben

### 26.1 EDIT, SETUP und Dateibrowser

- Taste 4: EDIT der aktuellen musikalischen Funktion.
- Shift + Taste 4: SETUP der aktuellen Funktion.
- Shift + Taste 8: Dateibrowser der aktuellen Funktion.
- Taste 8: Projektverwaltung.
- Erneutes Drücken der jeweiligen Funktionstaste schließt das zugehörige Untermenü.
- Die ursprüngliche musikalische Ansicht und Cursorposition bleiben erhalten.

Die Synth- und Drum-Tasten dürfen nicht als allgemeine Menü- oder Navigationstasten zweckentfremdet werden.

### 26.2 Einheitliche Dateiendungen

Folgende Dateiendungen sind verbindlich:

- `.seq` – Sequencer-Pattern
- `.sqb` – Sequencer-Bank
- `.mid` – MIDI-Aufnahme
- `.arp` – Arpeggiator-Preset
- `.chd` – Akkord
- `.chb` – Akkord-Bank
- `.ctl` – Controller-Preset
- `.prj` – Studio-Projekt

Alle Dateien befinden sich im gemeinsamen Ordner `midistudio`.

Die Dateibrowser filtern automatisch nach dem aktuellen Betriebsmodus. Die Anzahl dauerhaft speicherbarer Dateien soll nicht künstlich durch die Anzahl der internen Pattern- oder Preset-Slots begrenzt werden.

Bestehende Dateiformate bleiben lesbar.

### 26.3 Einheitlicher Dateibrowser

Encoder-Belegung:

- Blau: Datei auswählen.
- Ocker: Aktion auswählen.
- Grau: Zeichenposition bei Namenseingabe.
- Rot: Zeichen auswählen.
- Roter Klick: Aktion bestätigen.

Nur die im jeweiligen Zustand benötigten Bedienelemente werden angezeigt.

Dateioperationen dürfen keine unbeabsichtigten Auswirkungen auf andere Spuren oder Betriebsmodi haben.

Überschreiben und Löschen erfordern eine eindeutige Bestätigung ohne künstliches Zeitlimit.

### 26.4 Einheitliche Piano-Roll-Bedienung

Für SEQ EDIT und REC EDIT gilt dieselbe Encoder-Belegung:

| Encoder | Drehen | Klicken |
|---|---|---|
| Blau | Zeitposition | Auswahl markieren |
| Ocker | Tonhöhe | Note vorhören |
| Grau | Notenlänge | Raster ein/aus |
| Rot | Velocity | Note setzen |

Bei markierten Noten wirken Änderungen auf die Auswahl. Ohne Auswahl wird der Cursor bewegt beziehungsweise der Wert für die nächste Note eingestellt.

Weitere Funktionen:

- Klaviatur: Noten an der Cursorposition setzen.
- Pfeiltasten: Zeitachse navigieren.
- Schere: Note oder Inhalt teilen.
- LIFT: Ausschneiden.
- DROP: Einfügen.
- Shift + LIFT: Kopieren.
- LOOP: Loop aktivieren oder deaktivieren.
- LOOP IN und LOOP OUT: Loop-Grenzen setzen.
- PLAY: Aktuellen Inhalt abspielen beziehungsweise pausieren.
- STOP: Wiedergabe beenden.

Quantisierung, Zoom, Mehrfachauswahl, Transposition, CC-Bearbeitung, Undo und Redo bleiben über ein übersichtliches Werkzeugmenü verfügbar.

Keine gedrückt gedrehten Encoder.

### 26.5 Encoder der musikalischen Hauptansichten

| Modus | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| LIVE | CC 1 | CC 2 | CC 3 | CC 4 |
| SEQ | Step | Velocity | Gate | Pattern |
| REC | Zeitposition | Aufnahmemodus | Quantisierung | Zoom |
| ARP | Reihenfolge | Geschwindigkeit | Oktaven | Gate |
| CHORD | Akkordspeicher | Umkehrung | Oktave | Velocity |

Erweiterte Einstellungen befinden sich ausschließlich in EDIT oder SETUP.

Die angezeigten Parameter müssen farblich den jeweiligen Encodern entsprechen.

### 26.6 DJ / CASIO MODE

Im pausierten Zustand übernimmt die Klaviatur ausschließlich die manuelle Triggerfunktion.

- Jeder neue Tastendruck triggert das nächste belegte musikalische Ereignis.
- Leere Steps und Pausen werden im manuellen Modus übersprungen.
- Der Benutzer bestimmt den Rhythmus selbst.
- Akkorde werden vollständig ausgelöst.
- Gespeicherte Tonhöhen und Velocity bleiben erhalten.
- Beim Loslassen einer Taste werden ausschließlich die ihr zugeordneten ausgelösten Noten beendet.
- Zwei oder mehr Klaviertasten müssen abwechselnd verwendbar sein.
- Überlappende Tastendrücke dürfen keine hängenden Noten verursachen.
- Aktive Loop-Grenzen werden berücksichtigt.
- Ohne aktiven Loop endet die manuelle Wiedergabe am Ende des Inhalts.
- Mit aktivem Loop beginnt sie erneut am Loop-Anfang.
- PLAY setzt die automatische Wiedergabe an der nächsten noch nicht ausgelösten Position fort.
- STOP beendet sämtliche ausgelösten Noten und verlässt den DJ-Modus.

Die automatische Wiedergabe behält selbstverständlich sämtliche programmierten Pausen und ursprünglichen Zeitabstände.

### 26.7 Verbindliche Einschränkungen für die Agents

Keine zusätzlichen Bedienkonzepte erfinden.

Keine Funktionen mehrfach auf unterschiedlichen Tasten implementieren, sofern dies nicht ausdrücklich vorgesehen ist.

Keine technischen Parameter permanent anzeigen, wenn sie für die aktuelle musikalische Tätigkeit nicht erforderlich sind.

Keine vorhandenen musikalischen Funktionen ersatzlos entfernen.

Vor der Implementierung die tatsächlichen Hardware-Keycodes und Tastenbeschriftungen überprüfen. Falls eine vorgesehene Belegung technisch nicht möglich ist, den Konflikt dokumentieren und keine willkürliche Ersatzbelegung einführen.

Alle bisherigen widersprüchlichen Anforderungen durch diese neue Spezifikation ersetzen.

Das gesamte Bedienkonzept muss abschließend als konsistente Bedienungsanleitung dokumentiert werden.

---

# Ergänzende technische und organisatorische Anforderungen

Die folgenden Abschnitte behalten ihre ursprüngliche Nummerierung. Abschnitte 1–26 oben haben bei Widersprüchen Vorrang. Die bisherige UI-Spezifikation zu 0.10.0 ist aufgehoben. Die Hardwareabnahme bleibt Voraussetzung für eine stabile 1.0.

## 1. Entwicklungsauftrag

Entwickle selbstständig eine vollständige, eigenständige MIDI-Workstation für den Teenage Engineering OP-1 Field auf Basis von Open Field.

**Projektname:** MIDI STUDIO FIELD  
**Entwickler:** DATENZWERG  
**GitHub-Repository:** dzwerg/MIDI-STUDIO-FIELD  
**Hardware:** Teenage Engineering OP-1 Field  
**Softwarebasis:** Open Field  
**Zielversion:** 1.0  
**Entwicklungsmodus:** Autonom und kontinuierlich innerhalb der verfügbaren Ausführungszeit.

Du bist verantwortlich für Recherche, technische Analyse, Softwarearchitektur, Programmierung, Tests, Fehlerbehebung, Dokumentation, Versionsverwaltung und Release-Erstellung.

Der Auftrag endet nicht mit der Erstellung eines Konzeptes, eines Entwicklungsplans oder eines Prototyps. Ziel ist eine tatsächlich funktionierende und installierbare Software.

## 2. ABSOLUTE KERNANFORDERUNG: RUN4-FIELD-ARCHITEKTUR

MIDI STUDIO FIELD MUSS ein vollständig eigenständiger Controller-Modus innerhalb des OP-1 Field werden, nach dem architektonischen Vorbild des bestehenden Tools RUN4 FIELD.

RUN4 FIELD ist die primäre technische Referenz für die Implementierung des eigenständigen Betriebsmodus.

Open Field:
https://lap0573.github.io/open-field/

Die verbindliche Referenz ist der MIT-lizenzierte [RUN4 FIELD-Adapter](https://github.com/ha1dcre/run4-ctl/tree/main/controllers/op1-field) mit seiner [Anleitung](https://github.com/ha1dcre/run4-ctl/blob/main/docs/op1-field/README.md). Übernimm den Mechanismus für Aktivierung, Display-Ausgabe, Eingaben und Rückkehr. RUN4 FIELD wechselt mit Shift + Drop. Die vorhandene Konfliktvermeidung bleibt erhalten. RUN4 FIELD dient ausschließlich als Architekturvorlage. Koexistenz ist keine MUSS-Anforderung. Keine weiteren RUN4-Kompatibilitätstests. Priorität hat die uneingeschränkte MIDI-Ein- und Ausgabe im eigenständigen Betrieb. MIDI STUDIO FIELD läuft vollständig autonom ohne RUN4-iOS-Anwendung, SDK-Sitzung oder extern bereitgestellte Bildschirmdaten.

Analysiere insbesondere:

- Aktivierung des eigenständigen Modus über eine Tastenkombination.
- Übernahme der Hardware-Bedienelemente.
- Eigenständige Display-Ausgabe.
- Verarbeitung der Tastaturereignisse.
- Verarbeitung der Encoder-Ereignisse.
- Verarbeitung der Transporttasten.
- Unterdrückung der normalen OP-1-Funktionen während des Controller-Modus.
- Verwaltung des Betriebszustandes.
- Verlassen des Controller-Modus.
- Wiederherstellung des normalen OP-1-Field-Betriebs.

Verwende möglichst denselben nachweislich funktionierenden technischen Mechanismus wie RUN4 FIELD.

Falls dieser Mechanismus nicht direkt wiederverwendbar ist, entwickle eine technisch gleichwertige Lösung und dokumentiere die Abweichung.

### Ausdrücklich NICHT gewünscht

- Ein gewöhnlicher zusätzlicher OP-1-Sequencer.
- Ein zusätzlicher Tape-Modus.
- Eine Erweiterung eines internen Synthesizers.
- Eine Erweiterung, die ausschließlich über MIDItracks bedient wird.
- Eine Smartphone-Anwendung.
- Eine externe Computeranwendung.
- Eine Abhängigkeit von einem externen Rechner während des normalen Betriebs.
- Eine Benutzeroberfläche, die lediglich einen eigenständigen Controller-Modus simuliert.

MIDI STUDIO FIELD muss direkt und autonom auf dem OP-1 Field laufen.

RUN4 FIELD dient als architektonische Referenz.

MIDItracks dient als technische Referenz für MIDI-Routing, MIDI-Ausgabe, Aufnahme und Spurverwaltung.

Die erste technische Abnahme besteht darin, einen eigenständigen, stummen Controller-Modus nach dem Vorbild von RUN4 FIELD zu implementieren.

Erst auf dieser Grundlage wird die eigentliche MIDI-Workstation aufgebaut.

Diese Anforderung ist nicht verhandelbar.

## 3. Produktvision

Der OP-1 Field soll mittels Tastenkombination zwischen zwei grundsätzlich unterschiedlichen Betriebsarten wechseln können.

### Normalbetrieb

- Originale OP-1-Field-Funktionalität.
- Interne Synthesizer.
- Tape-Recorder.
- Mixer.
- Originale Sequencer.
- Open-Field-Erweiterungen.

### MIDI STUDIO FIELD

- Eigenständiger MIDI-Controller.
- Vier unabhängige MIDI-Spuren.
- Polyphoner Step-Sequencer.
- Echtzeit-MIDI-Recorder.
- Grafischer MIDI-Editor.
- MIDI-Routing.
- MIDI-Clock.
- Projektverwaltung.
- Keine interne Klangerzeugung.

Funktionales Vorbild ist ein Arturia KeyStep Pro, erweitert um einen integrierten MIDI-Recorder, einen Piano-Roll-Editor und eine eigenständige Projektverwaltung.

Der ursprünglich geplante keySTEP PRO FIELD ist damit Bestandteil von MIDI STUDIO FIELD.

## 4. Eigenständiger Controller-Modus

Implementiere:

- Aufruf über eine eigene Tastenkombination.
- Eigenständige Benutzeroberfläche.
- Vollständige Kontrolle über die verfügbaren Bedienelemente innerhalb dieses Modus.
- Keine interne Klangerzeugung.
- Unabhängigkeit von Tape, Mixer und internen Synthesizern.
- Rückkehr zur normalen OP-1-Field-Oberfläche.
- Saubere Freigabe sämtlicher Ressourcen beim Verlassen.
- Schutz vor hängenbleibenden MIDI-Noten.
- Wiederherstellung des ursprünglichen Betriebszustandes.

Die Tastenkombination zur Aktivierung darf selbstständig festgelegt werden, sofern keine bestehenden wichtigen Funktionen überschrieben werden.

## 5. Benutzeroberfläche

Für Bedienung, Transport und Speicher gilt ausschließlich der oben stehende UI-Auftrag einschließlich §26. Gemeinsames Spiel mehrerer Quellen geschieht in PERFORMANCE.

## 6. MIDI-Architektur

Implementiere zunächst vier vollständig unabhängige MIDI-Spuren nach dem Vorbild des Arturia KeyStep Pro.

Jede Spur besitzt:

- Frei einstellbaren MIDI-Kanal 1–16.
- Individuelles MIDI-Routing.
- Unabhängige MIDI-Ausgabe.
- Polyphonen Modus.
- Monophonen Modus.
- Drum-Modus.
- Eigene Patterns.
- Eigene Pattern-Länge.
- Eigene rhythmische Auflösung.
- Velocity.
- Gate.
- Transposition.
- Swing.
- Mute.
- Solo.
- Record Arm.
- Individuelle CC-Zuweisungen.

Unterstütze USB-MIDI und, sofern technisch verfügbar, Bluetooth-MIDI.

Analysiere die tatsächlichen MIDI-Schnittstellen des OP-1 Field und verwende vorhandene Firmware-Funktionen, sofern sinnvoll.

Die Architektur muss eine spätere Erweiterung auf acht beziehungsweise 16 Spuren ermöglichen, ohne den Sequencer vollständig neu entwickeln zu müssen.

Version 1.0 muss zunächst vier vollständig funktionierende Spuren bereitstellen.

## 7. Live Play

Implementiere einen erweiterten eigenständigen MIDI-Controller.

Anforderungen:

- Direkte Auswahl der aktiven MIDI-Spur.
- Direktes Spielen externer Instrumente.
- Schneller Wechsel zwischen vier externen Instrumenten.
- Gleichzeitige Steuerung mehrerer MIDI-Kanäle.
- Keyboard-Splits.
- Keyboard-Layer.
- Oktavverschiebung.
- Transposition.
- Sustain.
- Pitch Bend, soweit technisch möglich.
- Modulation, soweit technisch möglich.
- Frei zuweisbare MIDI-CC-Encoder.
- MIDI-Learn.
- Gleichzeitige Sequencer-Wiedergabe und Live-Performance im Modus PERFORMANCE.

Live Play muss ohne laufenden Sequencer vollständig funktionieren.

Die interne Klangerzeugung bleibt deaktiviert beziehungsweise wird durch den Controller-Modus nicht ausgelöst.

## 8. Polyphoner Step-Sequencer

Implementiere vier gleichzeitig abspielbare, unabhängige Sequencer-Spuren.

### Grundfunktionen

- Pattern-Länge von 1–64 Steps.
- Mindestens 16 speicherbare Noten pro Step.
- Polyphone Akkorde.
- Unterschiedliche Velocity pro Note.
- Individuelle Notenlängen.
- Gate.
- Tie.
- Rest.
- Probability.
- Microtiming.
- Ratchets.
- Swing.
- Transposition.
- MIDI-CC-Automation.
- Einstellbare rhythmische Auflösung.

### Bearbeitung

- Direkte Noteneingabe über die Klaviatur.
- Step-Auswahl.
- Step-Hold zur Bearbeitung.
- Einzelne Noten hinzufügen.
- Einzelne Noten aus Akkorden löschen.
- Komplette Steps löschen.
- Steps kopieren.
- Patterns kopieren.
- Patterns duplizieren.
- Echtzeitbearbeitung während der Wiedergabe.
- Undo und Redo.

### Wiedergabe

- Vier gleichzeitig laufende Sequencer-Spuren.
- Unabhängige Pattern-Längen.
- Visuelle Playhead-Anzeige.
- Start.
- Stop.
- Continue.
- Mute.
- Solo.
- Gleichzeitiges Live Play.
- MIDI Clock Master.
- MIDI Clock Slave.

Keine künstliche Beschränkung auf monophone Sequenzen.

**Ergänzung vom 16.12.2026** · Pro Spur eigene, sichtbare und im Projekt gespeicherte Wiedergabequelle. OFF pausiert die musikalische Ausgabe der Spur, SEQ spielt nur das Pattern, REC nur den Take und BOTH beide gemeinsam. Der Transport bleibt global. Pattern und Take müssen unabhängig voneinander bearbeitbar und löschbar sein. MIDI START, STOP und CONTINUE einschließlich der Kombination mit laufender Clock gesondert prüfen.

## 9. MIDI-Echtzeitrecorder

Implementiere einen eigenständigen Echtzeit-MIDI-Recorder.

Der Recorder darf nicht ausschließlich auf dem Raster des Step-Sequencers basieren.

### Aufzuzeichnende MIDI-Events

- Note On.
- Note Off.
- Velocity.
- Control Change.
- Pitch Bend.
- Aftertouch.
- Program Change.
- Sustain.

Unterstütze sowohl die Aufnahme der eigenen Klaviatur als auch eingehender MIDI-Events, soweit die vorhandenen Schnittstellen dies ermöglichen.

### Aufnahmemodi

- Replace.
- Overdub.
- Loop Recording.
- Step Recording.
- Quantisierte Aufnahme.
- Unquantisierte Aufnahme.

Bei unquantisierten Aufnahmen müssen die tatsächlichen zeitlichen Abstände der MIDI-Events erhalten bleiben.

Die Aufnahme muss auf jeder der vier MIDI-Spuren möglich sein.

Sequencer-Wiedergabe und MIDI-Aufnahme sollen gleichzeitig möglich sein.

## 10. Grafischer MIDI-Editor

Implementiere einen grafischen Piano-Roll- beziehungsweise Event-Editor direkt auf dem Display des OP-1 Field.

Der Benutzer muss MIDI-Aufnahmen ohne externen Computer bearbeiten können.

### Funktionen

- Noten hinzufügen.
- Noten löschen.
- Noten verschieben.
- Noten verlängern.
- Noten verkürzen.
- Velocity bearbeiten.
- Akkorde bearbeiten.
- Einzelne Noten innerhalb eines Akkords bearbeiten.
- Transponieren.
- Quantisieren.
- Mehrfachauswahl.
- Kopieren.
- Ausschneiden.
- Einfügen.
- Pattern-Duplikation.
- MIDI-CC-Automationen bearbeiten.
- Undo.
- Redo.
- Horizontales Scrollen.
- Vertikales Scrollen.
- Zoom.

Nutze die vier Encoder sinnvoll für Navigation und Bearbeitung.

Die konkrete Benutzeroberfläche darf selbstständig entwickelt werden, muss jedoch an die Hardware und Bedienphilosophie des OP-1 Field angepasst sein.

## 11. MIDI-Routing

Implementiere einen zentralen MIDI-Routing-Bereich.

Funktionen:

- MIDI-Eingang pro Spur.
- MIDI-Ausgang pro Spur.
- MIDI-Kanal pro Spur.
- USB-MIDI.
- Bluetooth-MIDI, sofern technisch unterstützt.
- MIDI-Thru.
- MIDI-Channel-Filter.
- Channel-Remapping.
- Keyboard-Splits.
- Keyboard-Layer.
- MIDI-Learn.
- CC-Mapping.
- MIDI-Clock-Routing.
- Transport-Routing.
- Panic beziehungsweise All Notes Off.

Verhindere unbeabsichtigte MIDI-Feedbackschleifen.

MIDI-Clock und Transport müssen unabhängig von musikalischen MIDI-Events konfigurierbar sein.

## 12. Projektverwaltung

Ein Projekt beinhaltet:

- Vier MIDI-Spuren.
- Sämtliche Patterns.
- MIDI-Echtzeitaufnahmen.
- MIDI-Routings.
- Track-Einstellungen.
- Tempo.
- Automationen.
- Controller-Zuweisungen.
- Arpeggiator-Einstellungen.
- Chord-Mode-Einstellungen.

Implementiere:

- Neues Projekt.
- Speichern.
- Laden.
- Umbenennen.
- Duplizieren.
- Löschen.
- Schutz vor beschädigten Projektdateien.
- Versioniertes Dateiformat.
- Rückwärtskompatibilität.
- Wiederherstellung nach unterbrochenen Speichervorgängen.
- Standard-MIDI-Dateiimport.
- Standard-MIDI-Dateiexport.

Falls der MIDI-Dateiimport oder -export aufgrund nachweislicher Plattformbeschränkungen nicht unmittelbar möglich ist, dokumentiere den Blocker und entwickle nach Möglichkeit eine alternative Lösung.

## 13. Arpeggiator und Chord Mode

Implementiere nach Fertigstellung der Kernfunktionen einen Arpeggiator pro Spur.

### Arpeggiator

- Up.
- Down.
- Up/Down.
- Random.
- As Played.
- Oktavbereich.
- Rhythmische Auflösung.
- Gate.
- Swing.
- Hold.

### Chord Mode

- Frei definierbare Akkorde.
- Akkordauslösung über einzelne Tasten.
- Transponierbare Akkordformen.
- Speicherbare Akkordkonfigurationen.
- Aufnahme der erzeugten MIDI-Noten in den Recorder.
- Kompatibilität mit dem Step-Sequencer.

Ableton Link ist optional und nur bei nachgewiesener technischer Machbarkeit umzusetzen.

## 14. GitHub als verbindliche Entwicklungsplattform

Die gesamte Entwicklung MUSS über GitHub erfolgen.

Verwende:

https://github.com/dzwerg/MIDI-STUDIO-FIELD

Prüfe zunächst, ob das Repository bereits existiert.

Falls es nicht existiert, lege es unter dem GitHub-Account dzwerg an, sofern die erforderlichen Berechtigungen vorhanden sind.

GitHub ist die einzige maßgebliche Quelle des aktuellen Entwicklungsstandes.

### Verbindliche Regeln

- Vor jeder Entwicklung aktuellen Repository-Stand abrufen.
- Jede logisch abgeschlossene Änderung erhält einen eigenen Commit.
- Aussagekräftige Commit-Nachrichten.
- Nach jeder abgeschlossenen Teilaufgabe Änderungen auf GitHub übertragen.
- Keine ausschließlich lokalen Entwicklungsstände.
- Keine ungesicherten umfangreichen Änderungen.
- Keine Überschreibung fremder Änderungen.
- Kein Force Push.
- Keine eigenmächtige Löschung bestehender Branches.
- Versionstags für funktionsfähige Zwischenstände.
- GitHub Issues für relevante Fehler und technische Blocker.
- GitHub Releases für installierbare Versionen.
- Einhaltung der Lizenzen verwendeter Open-Source-Komponenten.
- Keine Zugangsdaten, Tokens oder persönlichen Informationen im Repository.

Verwende GitHub Actions für automatisierte Builds und Tests, sofern die Toolchain dies ermöglicht.

Dokumentiere den verwendeten Open-Field-Upstream und die exakten Ausgangs-Commits.

Änderungen an fremden Upstream-Repositories dürfen nicht ohne ausdrückliche Genehmigung durchgeführt werden.

## 15. Verbindliche Projektdokumentation

Lege folgende Dateien an und halte sie während der gesamten Entwicklung aktuell:

    README.md
    LASTENHEFT.md
    CHANGELOG.md
    STATUS.md
    TODO.md
    ARCHITECTURE.md
    KNOWN_ISSUES.md
    AGENTS.md
    BUILD.md
    TESTPLAN.md
    LICENSE

### README.md

Projektbeschreibung, Funktionsumfang, Installation und Bedienung.

### LASTENHEFT.md

Vollständiger Entwicklungsauftrag einschließlich aller MUSS-Anforderungen.

### CHANGELOG.md

Chronologische Dokumentation sämtlicher funktionaler Änderungen.

Jeder relevante Commit muss nachvollziehbar sein.

### STATUS.md

Jederzeit aktueller Entwicklungsstand.

### TODO.md

Konkrete, priorisierte offene Aufgaben.

### ARCHITECTURE.md

Technische Architektur, Schnittstellen, Datenstrukturen und Architekturentscheidungen.

Insbesondere muss die Beziehung zwischen RUN4 FIELD, Open Field, MIDItracks und MIDI STUDIO FIELD dokumentiert werden.

### KNOWN_ISSUES.md

Bekannte Fehler, Einschränkungen und technische Blockaden.

### AGENTS.md

Verbindliche Entwicklungsregeln für sämtliche zukünftigen KI-Agenten.

### BUILD.md

Reproduzierbare Build-Anleitung, Toolchain, Abhängigkeiten und Installationsanleitung.

### TESTPLAN.md

Automatisierte Tests, Integrationstests, Hardwaretests und Abnahmekriterien.

### LICENSE

Rechtlich kompatible Lizenzierung entsprechend den verwendeten Upstream-Komponenten.

## 16. Verbindlicher Inhalt von STATUS.md

Die STATUS.md muss nach jedem abgeschlossenen Entwicklungsschritt aktualisiert werden.

Verwende mindestens folgende Struktur:

    # MIDI STUDIO FIELD

    Aktuelle Version:
    Aktuelle Entwicklungsphase:
    Letzter dokumentierter Commit:
    Letzter erfolgreicher Build:
    Letzter automatisierter Test:
    Letzter tatsächlicher Hardwaretest:

    ## Zusammenfassung

    ## Fertiggestellte Funktionen

    ## Teilweise implementierte Funktionen

    ## Softwareseitig getestete Funktionen

    ## Auf Hardware getestete Funktionen

    ## Offene Aufgaben

    ## Bekannte Fehler

    ## Technische Blockaden

    ## Relevante Architekturentscheidungen

    ## Nächster konkreter Entwicklungsschritt

Die Dokumentation muss zwischen folgenden Zuständen unterscheiden:

- Geplant.
- Implementiert.
- Kompiliert.
- Softwareseitig getestet.
- Auf tatsächlicher Hardware getestet.
- Abgenommen.

Diese Zustände dürfen niemals miteinander verwechselt werden.

## 17. Verbindlicher Entwicklungszyklus

Wiederhole folgenden Zyklus für jede Teilaufgabe:

1. Aktuellen GitHub-Stand abrufen.
2. AGENTS.md lesen.
3. LASTENHEFT.md lesen.
4. STATUS.md lesen.
5. TODO.md lesen.
6. Nächste offene Aufgabe bestimmen.
7. Bestehenden Quellcode analysieren.
8. Lösung implementieren.
9. Kompilieren.
10. Automatisierte Tests durchführen.
11. Fehler selbstständig beheben.
12. CHANGELOG.md aktualisieren.
13. STATUS.md aktualisieren.
14. TODO.md aktualisieren.
15. Gegebenenfalls weitere Dokumentation aktualisieren.
16. Commit erstellen.
17. Änderungen auf GitHub übertragen.
18. Nächste Aufgabe beginnen.

Eine Änderung gilt erst als abgeschlossen, wenn Quellcode, Dokumentation und zugehöriger Commit auf GitHub vorhanden sind.

Wenn eine Ausführungsunterbrechung bevorsteht, sichere nach Möglichkeit auch den aktuellen Zwischenstand und dokumentiere eindeutig, welche Arbeiten noch nicht abgeschlossen sind.

## 18. Autonome Arbeitsweise

Arbeite innerhalb der verfügbaren Laufzeit und Berechtigungen möglichst autonom und kontinuierlich.

Warte nach erfolgreichen Teilaufgaben nicht auf weitere Benutzeranweisungen.

### Selbstständig zu erledigen

- Technische Recherche.
- Quellcodeanalyse.
- Softwarearchitektur.
- Wahl geeigneter Programmiersprachen.
- Auswahl geeigneter Datenstrukturen.
- Benutzeroberfläche.
- Tastenbelegung.
- Implementierung.
- Automatisierte Tests.
- Fehleranalyse.
- Fehlerbehebung.
- Performance-Optimierung.
- Dokumentation.
- GitHub-Commits.
- Build-Konfiguration.
- Release-Erstellung.

### Verbindliche Einschränkungen

- Keine MUSS-Anforderung eigenmächtig streichen.
- Keine Hardwareänderungen voraussetzen.
- Keine originalen OP-1-Funktionen dauerhaft deaktivieren.
- Keine simulierten Funktionen als fertig kennzeichnen.
- Keine Platzhalter als funktionierende Implementierung ausgeben.
- Keine erfundenen Testresultate.
- Keine erfundenen Commits.
- Keine erfundenen Builds.
- Keine erfundenen Hardwaretests.
- Keine ungeprüfte experimentelle Firmware auf Hardware installieren.
- Keine kostenpflichtigen Dienste oder zusätzlichen Käufe ohne Genehmigung auslösen.

Falls eine Funktion aufgrund fehlender Schnittstellen oder Berechtigungen nicht umsetzbar ist, dokumentiere den konkreten Blocker und bearbeite andere Aufgaben weiter.

Benutzerinteraktion ist nur erforderlich, wenn eine Aufgabe ohne zusätzliche Berechtigungen, unverzichtbare Hardwaretests oder eine grundlegende Änderung des Lastenhefts nicht fortgesetzt werden kann.

## 19. Verbindliche Entwicklungsreihenfolge

### Phase 0 – Technische Analyse

- Open-Field-Quellcode identifizieren.
- RUN4 FIELD-Quellcode identifizieren.
- MIDItracks-Quellcode identifizieren.
- Mechanismus des eigenständigen Controller-Modus analysieren.
- Hardware-Event-Verarbeitung analysieren.
- Display-Schnittstellen analysieren.
- MIDI-Schnittstellen analysieren.
- Build-Prozess analysieren.
- Lizenzierung überprüfen.
- GitHub-Repository einrichten.
- Projektdokumentation erstellen.

### Phase 1 – Version 0.1

Eigenständiger Controller-Modus nach Vorbild von RUN4 FIELD.

- Eigene Tastenkombination.
- Eigene Display-Ausgabe.
- Übernahme der Bedienelemente.
- Stummer Betrieb.
- Vier MIDI-Kanäle.
- Live Play.
- Rückkehr zum normalen OP-1-Betrieb.

### Phase 2 – Version 0.2

- Polyphoner 4-Spur-Step-Sequencer.
- Pattern-Verwaltung.
- Playback.
- MIDI-Clock.
- Transport.

### Phase 3 – Version 0.3

- Echtzeit-MIDI-Recorder.
- Overdub.
- Loop Recording.
- Quantisierung.
- Unquantisierte Aufnahme.

### Phase 4 – Version 0.4

- Grafischer MIDI-Editor.
- Piano Roll.
- Event-Bearbeitung.
- Undo und Redo.

### Phase 5 – Version 0.5

- Projektverwaltung.
- Speichern.
- Laden.
- Datenformat.
- Wiederherstellung.

### Phase 6 – Version 0.6

- Erweitertes MIDI-Routing.
- CC-Mapping.
- MIDI-Learn.
- Automation.
- Splits und Layer.

### Phase 7 – Version 0.7

- Arpeggiator.
- Chord Mode.
- Erweiterte Pattern-Funktionen.

### Phase 8 – Version 0.8

- Standard-MIDI-Dateiimport.
- Standard-MIDI-Dateiexport.
- Datenkompatibilität.

### Phase 9 – Version 0.9

- Stabilisierung.
- Performance-Optimierung.
- Bedienungsoptimierung.
- Fehlerbehebung.
- Vollständige Dokumentation.

### Phase 10 – Version 1.0

- Abnahmetests.
- Hardwaretests.
- Reproduzierbarer Build.
- Installationsanleitung.
- Wiederherstellungsanleitung.
- GitHub Release.

Die technische Grundlage des eigenständigen Controller-Modus hat absolute Priorität.

## 20. Build-System und Releases

Richte nach Möglichkeit einen vollständig automatisierten Build-Prozess über GitHub Actions ein.

Anforderungen:

- Reproduzierbare Builds.
- Dokumentierte Toolchain.
- Festgelegte Abhängigkeiten.
- Versionsnummern.
- Automatisierte Softwaretests.
- Build-Logs.
- Installierbare Release-Dateien.
- Prüfsummen der Release-Dateien.
- Changelog pro Release.
- Wiederherstellbare ältere Versionen.
- Dokumentierter Installationsprozess.
- Dokumentierter Deinstallations- beziehungsweise Wiederherstellungsprozess.

Zukünftige Änderungen sollen möglichst vollständig über GitHub entwickelt, kompiliert und bereitgestellt werden können.

Ein lokaler Entwicklungsrechner des Benutzers soll für reguläre Builds möglichst nicht erforderlich sein.

Experimentelle Builds sind eindeutig von stabilen Releases zu unterscheiden.

## 21. Qualitätssicherung

Achte insbesondere auf:

- Möglichst jitterarmes MIDI-Timing.
- Zuverlässige MIDI-Clock-Synchronisation.
- Korrekte Verarbeitung polyphoner MIDI-Events.
- Individuelle Note-Off-Verwaltung.
- Keine hängenbleibenden MIDI-Noten.
- Keine unbeabsichtigten MIDI-Feedbackschleifen.
- Stabile Speicherverwaltung.
- Schutz vor beschädigten Projektdateien.
- Geringe CPU-Auslastung.
- Reaktionsschnelle Benutzeroberfläche.
- Gleichzeitige Wiedergabe und Bearbeitung.
- Gleichzeitige Wiedergabe und Aufnahme.
- Saubere Rückkehr zum normalen OP-1-Field-Modus.
- Keine Beschädigung vorhandener Benutzerdaten.
- Reproduzierbare Builds.
- Wiederherstellbarkeit früherer Versionen.

Entwickle automatisierte Tests für die hardwareunabhängigen Komponenten.

Erstelle konkrete Hardwaretest-Anweisungen für Funktionen, die ohne einen realen OP-1 Field nicht überprüft werden können.

## 22. Wiederaufnahme nach Unterbrechungen

Das GitHub-Repository ist das permanente Projektgedächtnis.

Jeder zukünftige ChatGPT-, Work-, Codex- oder sonstige Entwicklungsagent muss allein anhand des Repositories nahtlos weiterarbeiten können.

Bei Wiederaufnahme:

1. Repository abrufen.
2. AGENTS.md lesen.
3. LASTENHEFT.md lesen.
4. STATUS.md lesen.
5. TODO.md lesen.
6. CHANGELOG.md lesen.
7. Letzte Commits kontrollieren.
8. Letzte Build-Ergebnisse kontrollieren.
9. Bekannte Blockaden berücksichtigen.
10. Mit der nächsten konkreten offenen Aufgabe fortfahren.

Beginne das Projekt bei Wiederaufnahme nicht erneut.

Wiederhole bereits abgeschlossene Arbeiten nicht ohne technischen Grund.

Der Chatverlauf darf niemals die einzige Quelle wichtiger Entwicklungsinformationen sein.

Nach Unterbrechungen, Nutzungslimits oder Sitzungswechseln muss eine erneute Beauftragung zur Fortsetzung ausreichen, ohne dass der Benutzer das Projekt erneut erklären muss.

## 23. Abnahmekriterien

Version 1.0 gilt erst als vollständig, wenn MIDI STUDIO FIELD:

- Als eigenständiger Controller-Modus nach Vorbild von RUN4 FIELD funktioniert.
- Über eine Tastenkombination aktiviert werden kann.
- Über eine eigenständige Benutzeroberfläche verfügt.
- Direkt auf dem OP-1 Field läuft.
- Keinen externen Computer voraussetzt.
- Keine interne Klangerzeugung auslöst.
- Vier externe Instrumente unabhängig ansteuern kann.
- Vier polyphone Sequencer-Spuren gleichzeitig abspielt.
- Live-MIDI während laufender Sequenzen ermöglicht.
- MIDI-Performances in Echtzeit aufzeichnet.
- MIDI-Noten und Events nachträglich bearbeiten kann.
- MIDI-Routing und CC-Mapping ermöglicht.
- Projekte dauerhaft speichert und wiederherstellt.
- Arpeggiator und Chord Mode bereitstellt.
- Zuverlässig MIDI-Clock und Transport verarbeitet.
- Die ursprünglichen OP-1-Field-Funktionen nicht beeinträchtigt.
- Reproduzierbar gebaut werden kann.
- Vollständig auf GitHub dokumentiert ist.
- Als installierbarer Release verfügbar ist.

Nicht durchgeführte Hardwaretests müssen ausdrücklich gekennzeichnet bleiben.

Eine lediglich kompilierbare Version ist nicht automatisch eine vollständig abgenommene Version 1.0.
