# DATENZWERG MIDI STUDIO FIELD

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

Implementiere folgende eigenständige Funktionsbereiche:

    MIDI STUDIO FIELD
    |
    +-- LIVE PLAY
    +-- SEQUENCER
    +-- RECORDER
    +-- MIDI EDITOR
    +-- ARPEGGIATOR
    +-- CHORD MODE
    +-- MIDI ROUTING
    +-- PROJECTS
    +-- SETTINGS

Die Gestaltung orientiert sich an der Bedienphilosophie und dem Design des OP-1 Field.

Anforderungen:

- Sinnvolle Nutzung der vier farbigen Encoder.
- Kontextabhängige Encoder-Zuweisungen.
- Übersichtliche grafische Darstellung.
- Möglichst wenige Menüebenen.
- Schneller Wechsel zwischen den vier MIDI-Spuren.
- Sichtbare MIDI-Kanäle.
- Sichtbarer Transportstatus.
- Sichtbare Aufnahmebereitschaft.
- Anzeige des aktuellen Tempos.
- Anzeige der aktuellen Softwareversion.
- Bedienbarkeit ohne externes Display oder Computer.

Entwickle ein konsistentes Bedienkonzept für sämtliche Funktionsbereiche.

Dokumentiere die vollständige Tastenbelegung.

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
- Gleichzeitige Sequencer-Wiedergabe und Live-Performance.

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
- Kein Force Push ohne ausdrückliche Genehmigung.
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

## 24. START DES ENTWICKLUNGSAUFTRAGS

Beginne unmittelbar mit Phase 0.

Identifiziere zuerst den tatsächlichen technischen Mechanismus von RUN4 FIELD zur Realisierung seines eigenständigen Controller-Modus.

Erstelle nicht lediglich einen weiteren Entwicklungsplan, sondern führe die Entwicklung tatsächlich durch.

Nutze alle verfügbaren und autorisierten GitHub-, Browser-, Terminal-, Compiler- und Entwicklungstools.

Arbeite nach jeder abgeschlossenen Teilaufgabe selbstständig an der nächsten weiter.

Sichere jeden relevanten Fortschritt auf GitHub.

Aktualisiere CHANGELOG.md, STATUS.md und TODO.md kontinuierlich.

Dokumentiere technische Blockaden und setze nach Möglichkeit andere Aufgaben fort.

Beende deine Arbeit nicht freiwillig nach dem ersten Prototyp oder dem ersten erfolgreichen Build.

Nutze die verfügbare Ausführungszeit für den größtmöglichen tatsächlichen Entwicklungsfortschritt.

Das Ziel ist eine vollständig funktionierende MIDI STUDIO FIELD Version 1.0.

# END OF MASTER PROMPT

# MIDI STUDIO FIELD
## Pflichtenheft – UI & USABILITY
**Zielversion: 0.10.0**

Repository: https://github.com/dzwerg/MIDI-STUDIO-FIELD

### 1. Entwicklungsziel

Die vorhandene Funktionalität von MIDI STUDIO FIELD ist umfangreich, aber die Bedienung ist derzeit zu kompliziert.

Ziel ist eine intuitive MIDI-Workstation, deren Grundfunktionen ohne Bedienungsanleitung verständlich und unmittelbar nutzbar sind.

Die vorhandene MIDI-Engine soll grundsätzlich erhalten bleiben. Der Schwerpunkt dieser Entwicklungsphase liegt auf Bedienung, Navigation, Betriebszuständen und Benutzeroberfläche.

Als Orientierung dienen die Bedienphilosophie des OP-1 Field und die unmittelbare Bedienbarkeit des Arturia KeyStep Pro.

### 2. Grundregeln der Benutzeroberfläche

- Jede Hauptfunktion muss unmittelbar erreichbar sein.
- Häufig benötigte Funktionen dürfen keine komplizierten Tastenkombinationen erfordern.
- Maximal eine Modifikatortaste für regelmäßig verwendete Funktionen.
- Erweiterte Einstellungen gehören in verständlich bezeichnete Untermenüs.
- Alle vier Encoder müssen entsprechend ihrer aktuellen Funktion im Display beschriftet werden.
- Gleiche Funktionen sollen möglichst immer denselben Encoder verwenden.
- Keine unnötigen Abkürzungen.
- Keine versteckten Betriebszustände.
- Keine mehrdeutigen Tastenbelegungen.
- Jede ausgeführte Aktion muss visuell nachvollziehbar sein.

Die bisherige Bedienung darf grundlegend überarbeitet werden.

### 3. Globaler Sequencer-Schalter

**MUSS-ANFORDERUNG**

Der gesamte Step-Sequencer muss unabhängig vom gewählten Menü vollständig aktivierbar und deaktivierbar sein.

Ein Wechsel zu Live Play, Recorder, Piano Roll, Arpeggiator oder Chord Mode darf einen deaktivierten Sequencer nicht automatisch starten.

Bei deaktiviertem Sequencer:

- Keine Pattern-Wiedergabe auf sämtlichen vier Spuren.
- Keine Step-basierten MIDI-Noten.
- Keine Step-basierten MIDI-CC-Automationen.
- Keine Ratchets.
- Keine ausstehenden Sequencer-Note-On-Ereignisse.
- Bereits klingende Sequencer-Noten korrekt beenden.
- Alle Patterns und Einstellungen erhalten.
- Live Play bleibt vollständig funktionsfähig.
- Der Recorder bleibt unabhängig nutzbar.
- Arpeggiator und Chord Mode bleiben unabhängig nutzbar.
- MIDI-Clock bleibt unabhängig konfigurierbar.

Der Zustand muss jederzeit eindeutig auf dem Display erkennbar sein.

Das Wechseln der Benutzeroberfläche darf nicht mit dem Aktivieren einer Wiedergabe-Engine verwechselt werden.

### 4. Unabhängige Wiedergabe-Engines

Folgende Funktionen müssen unabhängig voneinander aktivierbar sein:

- Step-Sequencer.
- Recorder-Playback.
- Live Play.
- Arpeggiator.
- Chord Mode.
- MIDI-Clock.
- MIDI-Transport.

Das Abschalten einer Engine darf nicht die Ausgabe anderer Engines unterbrechen.

Insbesondere dürfen beim Abschalten des Sequencers keine Live-Noten oder Recorder-Noten unbeteiligter Quellen beendet werden.

### 5. Reiner Controller-Modus

MIDI STUDIO FIELD muss als gewöhnliches Vier-Kanal-MIDI-Masterkeyboard verwendet werden können.

In diesem Betriebszustand:

- Kein Sequencer-Playback.
- Kein Recorder-Playback.
- Keine automatisch erzeugten MIDI-Noten.
- Kein automatisch gestarteter Transport.
- Keine interne Klangerzeugung.
- Direkte Klaviaturausgabe.
- Direkte CC-Steuerung.
- Oktavwechsel.
- Spur- und Kanalwechsel.
- Sustain.
- Pitch Bend.

Beim erstmaligen Öffnen eines neuen Projekts soll dieser Zustand voreingestellt sein.

### 6. Vereinfachung der Transportsteuerung

Die Transporttasten müssen eine konsistente Bedeutung erhalten.

**PLAY:** Startet ausschließlich die ausdrücklich aktivierten Wiedergabe-Engines.

**STOP:** Stoppt die musikalische Wiedergabe und beendet erzeugte Noten zuverlässig.

**REC:** Startet oder beendet die Aufnahme.

**SHIFT + PLAY:** Continue.

Der Benutzer darf nicht gezwungen sein, den Step-Sequencer mitlaufen zu lassen, um den Recorder nutzen zu können.

Ein Wechsel zwischen den Menüs darf weder automatisch eine Aufnahme noch eine Wiedergabe starten.

Eine separate Panic-Funktion ist vorzusehen.

### 7. Globale Statusleiste

Jede Hauptansicht soll eine einheitliche Statusanzeige besitzen.

Anzuzeigen sind:

- Aktuelle Spur.
- MIDI-Ausgangskanal.
- MIDI-Verbindungsstatus.
- Sequencer ON/OFF.
- Recorder-Playback ON/OFF.
- Aufnahmezustand.
- Transportzustand.
- Tempo.
- Clock-Modus.
- Ungespeicherte Projektänderungen.

Vorrang haben gute Lesbarkeit und Übersichtlichkeit. Nicht sämtliche Informationen müssen permanent in voller Textlänge dargestellt werden.

### 8. Einheitliches Hauptmenü

Die bestehenden acht Hauptbereiche sollen grundsätzlich erhalten bleiben:

1. LIVE
2. SEQ
3. REC
4. EDIT
5. ARP
6. CHORD
7. MIDI
8. PROJECT

Jeder Bereich muss eindeutig bezeichnet werden.

Der Benutzer muss jederzeit erkennen können, in welchem Bereich er sich befindet.

Das Öffnen eines Bereichs verändert nicht automatisch dessen Aktivierungszustand.

### 9. Vereinfachung der Spursteuerung

T1 bis T4 dienen primär der Auswahl der jeweiligen Spur.

Folgende Einstellungen müssen über eine übersichtliche Spuransicht erreichbar sein:

- MIDI-Kanal.
- MIDI-Port.
- Mute.
- Solo.
- Aufnahmebereitschaft.
- Sequencer-Wiedergabe.
- Recorder-Wiedergabe.
- Arpeggiator.
- Chord Mode.

Die bisherige Vielzahl an Kombinationen aus Encoder-Halten und Spurtasten ist auf ihre Notwendigkeit zu überprüfen.

Eine grafische Spurübersicht mit vier Zeilen oder vier Spalten ist zu bevorzugen, sofern sie auf dem Display ausreichend lesbar ist.

### 10. Live-Play-Oberfläche

Die Live-Ansicht muss besonders einfach sein.

Unmittelbar sichtbar:

- Gewählte Spur.
- MIDI-Kanal.
- Oktave.
- Keyboard-Modus.
- Vier zugewiesene CC-Controller.
- Status der automatischen Wiedergabe.

Die vier Encoder dienen standardmäßig der direkten MIDI-CC-Steuerung.

Weitere Einstellungen sind in einer separaten Setup-Ansicht unterzubringen.

### 11. Vereinfachung des Step-Sequencers

Die Hauptansicht des Sequencers muss sich auf das musikalische Programmieren konzentrieren.

Unmittelbar sichtbar:

- Aktuelles Pattern.
- Gewählter Step.
- Belegte Steps.
- Playhead.
- Enthaltene Noten.
- Pattern-Länge.
- Aktivierungszustand des Sequencers.

Grundfunktionen:

- Step auswählen.
- Note hinzufügen.
- Note entfernen.
- Akkord eingeben.
- Velocity bearbeiten.
- Gate beziehungsweise Notenlänge bearbeiten.
- Step löschen.
- Pattern wechseln.
- Sequencer aktivieren oder deaktivieren.

Erweiterte Funktionen werden in einem separaten Step-Parameter-Menü zusammengefasst:

- Probability.
- Microtiming.
- Ratchets.
- Tie.
- CC-Automation.
- Swing.
- Transposition.

Die normale Noteneingabe darf nicht durch diese erweiterten Parameter unnötig kompliziert werden.

### 12. Vereinfachung des Recorders

Der Recorder soll sich wie ein gewöhnlicher MIDI-Recorder bedienen lassen.

Ein einfacher Aufnahmevorgang muss möglich sein:

1. Spur wählen.
2. REC drücken.
3. Spielen.
4. STOP drücken.
5. PLAY drücken.

Für diesen Standardvorgang sollen keine zusätzlichen komplizierten Einstellungen notwendig sein.

Die Aktivierung der gewählten Aufnahmespur und das anschließende Abspielen des Takes müssen intuitiv erfolgen.

Erweiterte Einstellungen:

- Replace.
- Overdub.
- Loop Recording.
- Quantisierung.
- Eingangsfilter.
- Aufnahmelänge.

Diese gehören in ein übersichtliches Recorder-Setup.

Replace darf keine unbeabsichtigte Löschung bestehender Takes verursachen.

### 13. Vereinfachung des Piano-Roll-Editors

Der Editor soll sich auf vier grundlegende Bearbeitungsfunktionen konzentrieren:

- Note auswählen.
- Position verändern.
- Notenlänge verändern.
- Velocity verändern.

Erweiterte Funktionen müssen über ein separates Bearbeitungsmenü erreichbar sein:

- Transposition.
- Quantisierung.
- Mehrfachauswahl.
- Kopieren.
- Ausschneiden.
- Einfügen.
- CC-Events.
- Zoom.
- Raster.
- Undo und Redo.

Der aktuelle Bearbeitungsmodus muss jederzeit eindeutig sichtbar sein.

### 14. Vereinfachung des Arpeggiators

Die Hauptansicht bietet direkten Zugriff auf:

- ON/OFF.
- Reihenfolge.
- Geschwindigkeit.
- Oktavbereich.
- Gate.
- Hold.

Weitere Parameter werden in ein Setup-Menü ausgelagert.

Der Arpeggiator darf nicht die Aktivierung des Step-Sequencers voraussetzen.

### 15. Vereinfachung des Chord Mode

Die Hauptansicht bietet:

- ON/OFF.
- Akkordauswahl.
- Anzeige der gespeicherten Akkordnoten.
- Eine klar bezeichnete Learn-Funktion.
- Transposition.

Akkorde sollen durch eine verständliche Abfolge aus Lernen, Spielen und Bestätigen gespeichert werden.

### 16. MIDI-Routing

Die wichtigsten Routing-Einstellungen müssen ohne Wechsel durch mehrere Untermenüs erreichbar sein:

- Eingang.
- Ausgang.
- MIDI-Kanal.
- MIDI-Port.
- Thru.

Erweiterte Einstellungen:

- CC-Mapping.
- MIDI-Learn.
- Keyboard-Split.
- Keyboard-Layer.
- Channel-Remapping.
- Clock-Routing.
- Transport-Routing.

Diese werden in logisch gruppierten Untermenüs dargestellt.

### 17. Projektverwaltung

Die Projektverwaltung erhält eine verständliche Hauptansicht.

Grundfunktionen:

- NEW.
- SAVE.
- LOAD.
- RENAME.
- COPY.
- DELETE.

Weitere Funktionen:

- PREVIOUS.
- MIDI IMPORT.
- MIDI EXPORT.
- RECOVERY.

Vor dem Verlust ungespeicherter Änderungen muss gewarnt werden.

Destruktive Aktionen benötigen eine eindeutige Bestätigung.

Normale Navigation und ungefährliche Aktionen sollen dagegen nicht ständig mehrfach bestätigt werden müssen.

### 18. Kontextbezogene Hilfe

Die Sprechblasentaste öffnet eine Hilfe für das aktuell sichtbare Menü.

Diese zeigt:

- Funktion der vier Encoder.
- Wichtigste Tasten.
- Verfügbare Untermenüs.
- Relevante Modifikatortasten.

Keine vollständige Bedienungsanleitung auf einer einzelnen Hilfeseite darstellen.

Die Hilfe muss während der Bedienung leicht verständlich sein.

### 19. Einheitliche Navigationslogik

Für sämtliche Menüs ist eine konsistente Logik festzulegen:

- Hauptbereich öffnen.
- Untermenü öffnen.
- Einstellung auswählen.
- Wert ändern.
- Bestätigen.
- Zurück.
- Abbrechen.

Ein Bedienelement darf nicht ohne sichtbare Kennzeichnung zwischen widersprüchlichen Funktionen wechseln.

Die konkrete Zuordnung zu den OP-1-Field-Tasten ist anhand der vorhandenen Hardware und Firmware zu entwickeln.

### 20. Schutz bestehender Funktionalität

Folgende Funktionen dürfen durch die Bedienungsoptimierung nicht verloren gehen:

- Vier unabhängige MIDI-Spuren.
- Acht Patterns je Spur.
- Bis zu 64 Steps.
- Bis zu 16 Noten je Step.
- Echtzeitaufnahme.
- Polyphone Wiedergabe.
- Individuelles MIDI-Routing.
- Projektverwaltung.
- MIDI-Dateiimport und -export.
- Arpeggiator.
- Chord Mode.
- Undo und Redo.
- Open-Field-Kompatibilität.

Bestehende Projektdateien müssen weiterhin geladen werden können.

Falls eine Dateiformaterweiterung für neue Betriebszustände erforderlich ist, muss diese versioniert und rückwärtskompatibel implementiert werden.

### 21. Verbindliche Regressionstests

Automatisiert prüfen:

- Sequencer deaktivieren während der Wiedergabe.
- Sequencer deaktivieren bei gehaltenen Live-Noten.
- Sequencer deaktivieren während Recorder-Playback.
- Sequencer deaktivieren bei laufendem Arpeggiator.
- Recorder starten bei deaktiviertem Sequencer.
- Recorder abspielen bei deaktiviertem Sequencer.
- Live Play ohne laufenden Transport.
- Menüwechsel ohne unbeabsichtigte MIDI-Ausgabe.
- Menüwechsel ohne Änderung der Engine-Zustände.
- Gleichzeitige Wiedergabe mehrerer ausdrücklich aktivierter Engines.
- Keine hängenden Noten.
- Keine unerwünschten CC-Events.
- MIDI-Clock unabhängig vom Sequencer.
- Speichern und Wiederherstellen der neuen Einstellungen.
- Sicheres Verlassen von MIDI STUDIO FIELD.

Vorhandene Tests sind weiterhin zu berücksichtigen.

### 22. Bedienbarkeits-Abnahme

Folgende Aufgaben müssen ohne Nachschlagen komplizierter Tastenkombinationen ausführbar sein:

| Aufgabe | Ziel |
|---|---|
| MIDI STUDIO FIELD öffnen | Direkter Einstieg |
| Externes Instrument spielen | Sofort möglich |
| MIDI-Kanal wechseln | Wenige Bedienhandlungen |
| Sequencer vollständig abschalten | Eine direkt erreichbare Aktion |
| Recorder ohne Sequencer verwenden | Unabhängig möglich |
| Step programmieren | Spur, Step, Note |
| Aufnahme erstellen | REC, Spielen, STOP |
| Aufnahme abspielen | PLAY |
| Arpeggiator aktivieren | Direkt erreichbar |
| Akkord lernen | Verständlicher Dialog |
| Projekt speichern | Eindeutiger Vorgang |
| Zum normalen OP-1 zurückkehren | Zuverlässig und ohne hängende Noten |

### 23. Entwicklungsreihenfolge

**Phase A – Bestandsaufnahme**

Vorhandene Tastenbelegung und Benutzeroberfläche analysieren. Bedienkonflikte identifizieren. Neue konsistente Bedienmatrix erstellen.

**Phase B – Engine-Isolation**

Globalen Sequencer-Schalter und unabhängige Betriebszustände implementieren. Regressionstests durchführen.

**Phase C – Navigation**

Einheitliche Hauptmenüs, Untermenüs und Statusanzeigen implementieren.

**Phase D – Vereinfachung**

Live Play, Sequencer, Recorder, Editor, Arpeggiator, Chord Mode, Routing und Projektverwaltung überarbeiten.

**Phase E – Dokumentation**

CONTROLS.md vollständig aktualisieren. Eine kurze Schnellstartanleitung und eine vollständige Bedienungsanleitung erstellen.

**Phase F – Build und Abnahme**

Automatisierte Tests, reproduzierbarer Blackfin-Build, experimentelles Pack und Hardware-Testplan.

### 24. Agentenübergabe und Speicherung

Die bestehenden Entwicklungsregeln bleiben verbindlich.

- Aktuellen GitHub-Stand prüfen.
- Vorhandene Implementierungen übernehmen.
- Änderungen regelmäßig committen und pushen.
- STATUS.md aktualisieren.
- TODO.md aktualisieren.
- HANDOVER.md aktualisieren.
- CHANGELOG.md aktualisieren.
- CONTROLS.md aktualisieren.
- TESTPLAN.md aktualisieren.
- Keine ausschließlich lokalen Entwicklungsstände.
- Keine Force-Pushes.
- Keine unnötigen Wiederholungsprüfungen.
- Keine eigenständige Installation auf dem physischen OP-1 Field.

Die Entwicklung muss jederzeit durch einen zweiten Codex-Agenten fortgesetzt werden können.

### 25. Verbindlicher Entwicklungsauftrag

Beginne unmittelbar mit der Bestandsaufnahme und der Implementierung des globalen Sequencer-Schalters.

Priorität hat die unabhängige Nutzung der einzelnen musikalischen Funktionen.

Überarbeite anschließend das Bedienkonzept vollständig.

Entwickle keine weiteren musikalischen Zusatzfunktionen, solange die vorhandenen Funktionen nicht intuitiv bedienbar sind.

Arbeite autonom bis zur vollständigen softwareseitigen Umsetzung oder bis zur Erschöpfung des verfügbaren Nutzungskontingents.

**Leitprinzip: Die Software soll ein Musikinstrument sein, kein Konfigurationsprogramm.**
