# MIDI STUDIO FIELD · Bedienungsanleitung 0.10.0

> **Rework 1.0, Zwischenstand a1** · 1 LIVE, 2 SEQ, 3 REC, 5 ARP, 6 CHORD, 7 PERFORMANCE. PLAY folgt dem Modus und der aktiven Spur. T1–T4 wählen ausschließlich die Spur. Nur unter 7 kombiniert man Quellen. Grau wählt die Wiedergabe und Rot die Generatoren. Blau und Ocker schalten Mute und Solo. Shift + 4 öffnet die MIDI-Konfiguration. Der folgende Text beschreibt die historische Version 0.10.0. Die neuen Ansichten und Editoren folgen in den nächsten Schritten.

Diese Anleitung gilt für das experimentelle Pack auf dem OP-1 Field. Der [Schnellstart](README.md#schnellstart) führt von der ersten Note bis zum gespeicherten Projekt.

## Öffnen, spielen und zurückkehren

Am OP-1 Tape stoppen, die Aufnahmebereitschaft ausschalten und eine andere geöffnete Pack-Seite schließen. **Shift halten, den blauen Encoder gedrückt halten und den roten Encoder klicken.** Blau und Shift loslassen. Mit derselben Geste kehrst du zur vorherigen OP-1-Seite zurück. Das Studio beendet dabei seine Noten und die Aufnahme. Die Sitzung bleibt im Arbeitsspeicher, solange das Pack geladen bleibt. Vor einem Neustart speichern.

Ein neues Projekt öffnet **LIVE PLAY**. Die Klaviatur sendet an ein externes MIDI-Instrument. Es gibt keinen internen Studio-Klang. Der Eingang am Empfänger muss zum angezeigten Ausgangskanal passen. In einem neuen Projekt sind Patterns, Takes, Arpeggiator, Akkorde, Thru, externe Clock und Transportmeldungen ausgeschaltet.

| Taste | Funktion im Studio |
|---|---|
| 1–8 | LIVE, SEQ, REC, EDIT, ARP, CHORD, MIDI, PROJECT aufrufen |
| T1–T4 | Spur auswählen |
| Mixer | Alle vier Spuren zeigen, erneut drücken zum Zurückkehren |
| Synth | Setup oder Werkzeugmenü. Bei CHORD beginnt Lernen, bei MIDI öffnet sich CC MAP, bei PROJECT der MIDI-Browser. |
| Drum | Dialog abbrechen, Hilfe oder Untermenü verlassen, von einer Hauptseite zurück zu LIVE |
| Sprechblase | Hilfe zur aktuellen Seite öffnen und schließen |
| Metronom | Clock und Transport einstellen |
| SEQ | Alle Pattern-Spuren global freigeben oder sperren |
| Tape | Alle Recorder-Takes global freigeben oder sperren |
| PLAY | Am Anfang starten und nur die freigegebenen Quellen spielen |
| Shift + PLAY | An der letzten Position fortsetzen. Ohne Position beginnt CONTINUE am Anfang. |
| REC | Aufnahme beginnen oder bei laufendem Transport abschließen |
| **STOP** | Aufnahme abschließen, Wiedergabe anhalten und gehaltene Noten freigeben |
| **Shift + STOP** | Zusätzlich Panic auf den verwendeten Kanälen auslösen |

**Taste 2 öffnet die Ansicht. SEQ schaltet die Wiedergabe.** Beide globalen Schalter arbeiten auch bei geöffneter Hilfe. PLAY und REC schließen die Hilfe. Die untere Bildschirmzeile zeigt die Drehfunktionen in der Reihenfolge **Blau, Ocker, Grau, Rot**. Ein Klick ist kurzes Drücken und Loslassen. Beim Drücken und Drehen bleibt der Encoder gedrückt.

### Anzeige und Quellen

Die erste Zeile zeigt Seite, Spur, Ausgangskanal, Verbindung, Transport und BPM. Ein Stern bedeutet ungespeicherte Projektänderungen. Nach Undo kann er bis zum nächsten SAVE sichtbar bleiben. In der zweiten Zeile stehen die globalen Schalter, ARM oder REC sowie Clock und Transport. Die vier kleinen Spurfelder nennen die nach den globalen Schaltern wirksamen Quellen. R steht für Aufnahmebereitschaft, M für Mute, S für Solo und ein Strich für gesperrte Ausgabe.

**Mixer** zeigt pro Zeile die gespeicherten Einstellungen der Spur. Grau dargestellte ON-Felder bei SEQ oder TAKE warten auf den zugehörigen globalen Schalter. In älteren Versionen hieß TAKE noch REC. OFF sperrt beide Wiedergabequellen der Spur. Die Klaviatur kann weiter spielen.

| Mixer | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| Drehen | Ausgangskanal 1–16 | Port A oder B | OFF, SEQ, TAKE, BOTH | OFF, ARP, CHORD, BOTH |
| Klicken | Mute | Solo | Manuelles ARM ein/aus | REC folgt wieder der ausgewählten Spur |

Bei Solo hörst du nur die freigeschalteten Solo-Spuren. Mute und deaktivierte Ausgänge sperren auch die lokale Ausgabe der betreffenden Spur. Bereits gehaltene Klaviertöne behalten beim Spurwechsel ihr ursprüngliches Ziel.

Direktzugriff mit einer Spurtaste T1–T4 funktioniert ebenfalls. Shift schaltet Mute. Halte alternativ Blau für Solo, Ocker für Pattern, Grau für ARM oder Rot für Take und drücke die Spurtaste.

**PLAY bei SEQ OFF und TAKES OFF** startet nur den Transport. So kannst du eine Clock ausgeben oder aufnehmen, ohne dass ein gespeichertes Pattern oder ein Take erklingt. Schaltest du eine Quelle bei laufendem Transport wieder ein, folgen die nächsten Ereignisse der aktuellen Position. PLAY startet wieder am Anfang.

## 1 · LIVE

CONTROLLER kennzeichnet den Grundzustand ohne laufenden Transport, automatische Wiedergabe, Generatoren oder externe Synchronisation. Die Tastatur reicht im Normalbereich von F3 bis E5. Links und rechts ändern die Oktave um bis zu vier Stufen. Die Mikrofontaste hält Sustain über CC 64. Blau gedrückt halten und Rot drehen für Pitch Bend. Blau loslassen zentriert den Bend.

| Geste | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| Drehen | CC 74 | CC 71 | CC 1 | CC 7 |
| Shift + Drehen oder Synth und drehen | Kanal | Velocity | Transposition | Tempo |
| Im Setup klicken | Port A/B | Tastaturmodus | Lokale Tasten an/aus | Zurück |

Jeder Regler sendet den angezeigten CC-Wert. Zum Ändern der Standardbelegung den betreffenden Regler drücken und drehen, Bereich 0–119. Ocker klicken wechselt zwischen POLY, MONO und DRUM. DRUM beginnt bei MIDI 36. TOUCH folgt dem Anschlag, feste Velocity reicht von 1 bis 127. Die Spurtransposition reicht von −48 bis +48 Halbtönen. Das Tempo gilt für alle Spuren und reicht von 30 bis 300 BPM.

## 2 · SEQ

Jede Spur besitzt acht Patterns mit 1–64 Steps und bis zu 16 Noten je Step. Der helle Rahmen zeigt die Auswahl, die grüne Linie die Laufposition. Balken zeigen belegte Steps, ein roter Punkt die CC-Automation und Gold die Bindung. Unter dem Raster stehen die enthaltenen Notennamen. Der markierte Ton ist das Ziel für Velocity und Länge.

1. Spur wählen. Blau drehen, um einen Step zu wählen.
2. In NOTE ENTRY eine Taste drücken, um einen Ton hinzuzufügen. Dieselbe Taste entfernt ihn wieder. Mehrere Tasten ergeben einen Akkord. Für einzelne Korrekturen bei aktivem Chord Mode diesen mit **6** und einem blauen Klick ausschalten.
3. Mit Ocker oder Grau klicken, um in einem Akkord zur vorigen oder nächsten Note zu wechseln. Die Werte darunter mit den Reglern ändern.
4. **SEQ** einschalten und **PLAY** drücken. Zum freien Mitspielen Blau klicken, bis LIVE INPUT erscheint.

| Geste | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| Drehen | Step | Velocity | Länge in Ticks | Gate in Prozent |
| Klicken | NOTE ENTRY / LIVE INPUT | Vorige Note | Nächste Note | Nächstes Pattern |
| Shift + Drehen | Pattern-Länge | Raster | Swing | Pattern |
| Drücken und drehen | Microtiming | Wahrscheinlichkeit | Ratchets | Spurtransposition |

Eine Viertelnote hat 960 Ticks. Bei Länge 0 gilt GATE. Der Standardwert dafür beträgt 80 %. Shift + Rot klicken wählt das vorherige Pattern. Mit gehaltener 2 schaltet eine weitere Ziffer zum entsprechenden Step der aktuellen Achtergruppe. In LIVE INPUT erlaubt gehaltene 2 die Step-Eingabe.

**Synth** öffnet die drei Einstellseiten. Lift und Drop blättern, Drum führt zurück.

| Seite | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| PATTERN | Länge | Raster 1/4 bis 1/64 mit Triolen | Swing 0–50 % | Pattern |
| STEP TIMING | Versatz ±24 % eines Steps, Klick für TIE | Probability 0–100 % | 1–8 Anschläge | Transposition |
| STEP CC | Step | CC-Nummer | CC-Wert | Gate, Klick für CC an/aus |

Das Ändern der CC-Nummer oder des Wertes aktiviert die Automation. TIE bindet die vorherigen Noten. Eine leere Zelle ohne Bindung und ohne CC ist eine Pause für neue Anschläge.

- **Schere** leert den Step. **Lift** kopiert ihn, **Drop** fügt ihn am Cursor ein.
- Mit gedrückter **2** wirken Lift und Drop auf das ganze Pattern. Zum Leeren des Patterns die 2 halten und die Schere zweimal drücken.
- **Shift + Schere** dupliziert ins folgende Pattern. Bei einem belegten Ziel die angezeigte Aktion innerhalb von 2,5 Sekunden wiederholen oder mit Drum abbrechen.
- **Shift + Lift** macht eine Pattern-Änderung rückgängig. **Shift + Drop** stellt sie wieder her. Der Verlauf umfasst zwölf Einträge über alle Spuren.

## 3 · REC

**Spur wählen → REC → spielen → STOP → PLAY.** In einem neuen Projekt folgt ARM der ausgewählten Spur. Bei der Aufnahme bleibt die Zuordnung fest. Nach einer Aufnahme mit Ereignissen wird TAKES eingeschaltet. Wenn du Tape während der Aufnahme selbst umschaltest, bleibt deine Wahl erhalten. Die gespeicherten Freigaben pro Spur bleiben wirksam.

| Geste | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| Drehen | Spur | Ausgangskanal | ARM | Take dieser Spur |
| Klicken | Setup | Automatische Spurwahl | ARM umschalten | Take umschalten |
| Im Setup drehen | Aufnahmemodus | Loop-Länge 1–128 Takte | FREE oder Quantisierung | Eingangskanal / OMNI / OFF |

Im Setup wechselt ein roter Klick zwischen ALL, USB und OS als Eingangsquelle. Die Eingangsfilter betreffen externe Daten. Für mehrere Aufnahmespuren mit T1–T4 die Zeile wählen und Grau klicken. Die erste manuelle Änderung übernimmt die aktuelle ARM-Auswahl. Für eine Aufnahme auf T1 und T2 zuerst T1 wählen, dann Grau halten und T2 drücken. Ocker klicken schaltet wieder auf automatische Auswahl.

- **OVERDUB** ergänzt den Take. Shift + REC wählt direkt Overdub und startet die Aufnahme.
- **REPLACE** ersetzt die aufnahmebereiten Takes. Bei vorhandenen Ereignissen zeigt das Display die betroffenen Spuren. Innerhalb von 3,5 Sekunden erneut REC drücken oder mit Drum abbrechen.
- **LOOP** schichtet Aufnahmen über die eingestellte Taktzahl. Ein vorhandener Take muss in die gewählte Länge passen. Für das Abhören der vorigen Runde TAKES und die Spurfreigabe einschalten.
- **STEP** öffnet den Sequencer. Nach Loslassen der letzten Taste rückt der Cursor einen Step weiter. Hier schreibst du ins Pattern.

Ein zweites REC beendet die Aufnahme und lässt den Transport laufen. STOP schließt die Aufnahme und hält an. Bei FREE bleiben die Zeitabstände im Rahmen der Zeitauflösung erhalten. Pro Spur stehen 4096 MIDI-Ereignisse zur Verfügung, einschließlich Notenenden. Zweimal Schere innerhalb von 2,5 Sekunden leert den ausgewählten Take bei beendeter Aufnahme. Shift + Lift und Shift + Drop verwenden hier den Take-Verlauf.

## 4 · EDIT

Beende die Aufnahme, wähle die Spur und drücke **4**. Die Piano Roll zeigt den Take. Gold markiert den Cursor, Grün die Transportposition und Weiß das aktuelle Ereignis. Ein roter Rand kennzeichnet markierte Noten. SEL zählt die Auswahl und die Ereignisse. Ohne Markierung bearbeitest du das aktuelle Ereignis.

| Geste | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| Drehen | Ereignis wählen | Anfang verschieben | Notenlänge oder CC-Nummer | Velocity oder Ereigniswert |
| Klicken | Markieren oder lösen | CC-Ansicht wechseln | Quantisieren | Note oder CC einsetzen |
| Shift + Drehen | Zeitcursor | Tonhöhe des Cursors | Noten transponieren | Zoom |
| Drücken und drehen | Raster | Anfang in Ticks | Länge in Ticks | Pitch Bend fein |
| Shift + Klick | Alle markieren oder Auswahl lösen | CC-Ansicht | Quantisieren | Akkord am Cursor markieren |

Die Pfeile scrollen um eine halbe Ansicht. Mit Shift + Blau oder Ocker lässt sich der Cursor frei positionieren. Ein Druck auf eine Klaviertaste fügt dort eine Note ein. Bei leerem Cursor bestimmen Grau und Rot Tonhöhe und Velocity. Klicke Rot, um den Eintrag zu setzen. In **CC EDIT** stehen Grau und Rot für CC-Nummer und Wert. Hier fügt nur Rot einen neuen Eintrag ein. Die normale Ereignisfolge enthält auch Program Change, Druck und Bend.

**Synth** öffnet EDIT TOOLS. Blau dreht durch die zehn Werkzeuge, ein roter Klick führt das ausgewählte aus. MARK markiert einen Eintrag, CHORD in der Notenansicht die Töne mit gleichem Start, ALL setzt oder löst die Gesamtauswahl. QUANTIZE richtet die Starts am Raster aus. COPY, CUT und PASTE kopieren, schneiden aus und fügen ab dem Cursor ein. CC VIEW oder NOTES wechselt die Ansicht. UNDO und REDO wechseln den Bearbeitungsstand.

Im Werkzeugmenü transponiert Ocker, Grau ändert das Raster und Rot den Zoom von 4 bis 64 Rastereinheiten. Blau klicken wechselt die Ansicht, Ocker und Grau klicken für Undo und Redo. Drum führt zurück.

**Direkt in der Piano Roll** kopiert Lift, die Schere löscht, Shift + Schere schneidet aus, Drop fügt ein. Shift + Lift und Shift + Drop nutzen den achtstufigen Take-Verlauf. Änderungen können die zuletzt bearbeitete Spur wieder auswählen. Bei laufender Wiedergabe endet der momentan klingende Take der bearbeiteten Spur. Die nächsten Ereignisse folgen dem Transport.

## 5 · ARP

Blau klicken und mehrere Tasten spielen. Mit interner Clock spielt der Arpeggiator auch bei stehendem Transport und ausgeschaltetem SEQ. Rot klicken für HOLD. Die Folge läuft nach dem Loslassen weiter, bis du neue Töne spielst oder STOP drückst.

| Geste | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| Drehen | Reihenfolge | Raster | 1–4 Oktaven | Gate 1–100 % |
| Klicken | ARP an/aus | Folge neu beginnen | Nächste Reihenfolge | HOLD an/aus |
| Im Setup oder mit Shift drehen | Swing | Tempo | Spurtransposition | Velocity |

UP steigt auf, DOWN steigt ab, UP/DOWN wechselt die Richtung, RANDOM wählt zufällig und PLAYED folgt der Eingabereihenfolge. Synth öffnet das Setup. Drum oder ein roter Klick im Setup führt zurück. Der Recorder zeichnet die erzeugten Noten auf.

## 6 · CHORD

1. Blau drehen, um einen der acht Akkordspeicher der Spur zu wählen.
2. **Rot klicken** für LEARN. Zuerst den Grundton, danach bis zu 15 weitere Töne spielen. Die Anzeige zeigt Ton und Abstand zum Grundton. Während des Lernens sind Drehungen gesperrt.
3. **Rot klicken** speichert die Form in der Spur und aktiviert sie. **Drum** oder Schere bricht das Lernen ab. Mit **8** und SAVE sicherst du sie dauerhaft im Projekt.

| Geste | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| Drehen | Akkordspeicher | Stimme | Intervall ±48 Halbtöne | Spurtransposition |
| Klicken | CHORD an/aus | Zusatzstimme entfernen | Stimme hinzufügen | Lernen oder bestätigen |

Der Grundton bleibt bei Intervall 0. Die gespielte Taste versetzt die gesamte Form. Für polyphones Spiel POLY wählen. Lift kopiert die Form, Drop fügt sie ein, die Schere setzt auf den Grundton zurück. Bei vorhandenen Zusatzstimmen innerhalb von 2,5 Sekunden wiederholen oder mit Drum abbrechen. Ein aktiver Arpeggiator zerlegt den Akkord. Die Step-Eingabe übernimmt seine Einzeltöne.

## 7 · MIDI

T1–T4 wählen die Spur. **Lift und Drop** wechseln die vier Seiten. Synth wechselt zwischen CHANNEL und CC MAP. Drum bricht Learn ab oder führt zu CHANNEL zurück.

| Seite | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| CHANNEL | Eingang 1–16, OMNI oder OFF | Ausgangskanal 1–16 | Thru an/aus | Port A/B |
| CC MAP | Reglerplatz | Eingangs-CC oder OFF | Ziel-CC | Wert senden |
| KEYS | Lokale Tasten an/aus | Layer an/aus | Erste Taste | Letzte Taste |
| PORTS | USB oder OS NOTES | Port A/B der Spur | Clock und Transport nach A, B oder A+B | Klick setzt Zähler zurück |

**Eingang und Ausgang.** Auf CHANNEL lernt ein blauer Klick den nächsten eingehenden Kanal. Ocker klicken wechselt die Eingangsquelle ALL, USB oder OS. Grau klicken schaltet Thru, Rot klicken die gesamte Spurausgabe. IN CH / OFFLINE zeigt bei fehlendem Eingang den eingestellten Filter. Bei THRU ON gehen passende eingehende Meldungen über den eingestellten Ausgangskanal weiter. Zur Aufnahme externer Daten genügt ein passender Eingangsfilter und ARM. Thru ist anfangs aus.

**Beispiel für Kanalumsetzung.** T2 wählen, Eingang 1 und Ausgang 9 einstellen. Am externen Instrument den Rückweg deaktivieren. Grau klicken, um Thru einzuschalten. Eingehende Noten von Kanal 1 spielen jetzt auf Kanal 9. Ein auf 48 ms begrenzter Echofilter kann identische Rückmeldungen verwerfen. Vermeide geschlossene MIDI-Schleifen.

**MIDI-Learn.** In CC MAP den gewünschten Regler klicken und extern einen CC von 0 bis 119 senden. Der empfangene CC steuert jetzt die Zielnummer des Reglers. Erneut klicken oder Drum bricht ab.

**Split und Layer.** In KEYS für T1 die Tasten 1–12 und für T2 die Tasten 13–24 einstellen. Bei beiden LOCAL und LAYER einschalten. Eine überlappende Zone spielt beide Spuren. LOCAL OFF sperrt die lokale Klaviatur für diese Spur.

**Ports.** A verwendet je nach USB-Rolle den Geräteausgang USB oder den ersten Host-Ausgang H1. B verwendet ausschließlich den zweiten Host-Ausgang H2. Ein nicht bereiter Ausgang zeigt OFF. Bei gleichem Kanal bleiben A und B getrennt. Für Clock und Transport ist A voreingestellt. Vor einem Wechsel der Systemausgabe oder des Sync-Ziels STOP drücken.

**OS NOTES** ist ein experimenteller Notenausgang über die im OP-1 eingestellte MIDI-Route. Hier stehen CC, Bend, Clock und Transport am Ausgang nicht zur Verfügung. OS zeigt die Verfügbarkeit des Routers an. Die tatsächliche Verbindung zum Ziel musst du am Empfänger prüfen. Der USB-Eingang verarbeitet Kabel 0. OS IN ergänzt vom Gerät bereits gefilterte Kanalmeldungen. PORTS zeigt letzte Meldungen, Zähler und verfügbare Eingänge. Die BLE-Erreichbarkeit ist offen.

### Metronom · Clock und Transport

Drehen oder klicken schaltet von links nach rechts **CLOCK IN**, **CLOCK OUT**, **TRANSPORT IN** und **TRANSPORT OUT**. Shift + Drehen ändert das Tempo. TX START, TX CONT und TX STOP zeigen das letzte an den USB-Treiber übergebene Transportpaket. Für den Nachweis der Übertragung den Empfänger beobachten. In AUTO hat eingeschaltetes TRANSPORT IN Vorrang.

- **Nur Clock senden.** CLOCK OUT einschalten, TRANSPORT OUT mit Rot ausdrücklich auf OFF stellen. Bei laufendem Transport werden 24 Clock-Pulse je Viertel ausgegeben.
- **Nur Start und Stop senden.** CLOCK OUT ausschalten und TRANSPORT OUT auf ON stellen. PLAY sendet Start, Shift + PLAY Continue und STOP beim Anhalten Stop.
- **Beides senden.** CLOCK OUT aktivieren. Shift + Rot klicken setzt AUTO. Der Transportausgang folgt dann der Clock-Ausgabe, sofern TRANSPORT IN aus ist.
- **Extern folgen.** Direkten USB-Eingang bereitstellen. CLOCK IN folgt den Pulsen, TRANSPORT IN separat den Start-, Continue- und Stop-Befehlen. Eingang und Ausgang desselben Typs schließen einander aus. Die Clock-Quelle kann bei laufendem Transport wechseln. Fallen externe Pulse länger als 750 ms aus, hält das Studio an.

## 8 · PROJECT

**STOP** drücken, **8** öffnen. RAM bezeichnet das aktuelle Projekt, DISK den gewählten der 16 Speicherplätze. Der Name hat bis zu zwölf Zeichen. Es gibt keine automatische Speicherung.

| Geste | Blau | Ocker | Grau | Rot |
|---|---|---|---|---|
| Drehen | Speicherplatz | Aktion | Zeichenposition | Zeichen |
| Klicken | Gespeicherten Namen übernehmen | RAM-Namen übernehmen | Nächste Position | Ausführen oder bestätigen |

| Aktion | Ergebnis |
|---|---|
| SAVE | RAM-Projekt unter dem angezeigten Namen speichern. SAVE VERIFIED bestätigt das Rücklesen. |
| LOAD | Neueste gültige Kopie in den Arbeitsspeicher laden |
| NEW | Ein leeres Controller-Projekt beginnen und direkt zu LIVE zurückkehren. Vorhandene Dateien bleiben erhalten. |
| RENAME | Gespeichertes Projekt umbenennen. Ungespeicherte Noten im RAM bleiben erhalten. |
| COPY | RAM-Projekt in einen freien Slot kopieren. Der aktive Slot bleibt unverändert. |
| DELETE | Beide Dateien des Slots löschen. Das aktuelle RAM-Projekt bleibt erhalten. |
| PREVIOUS | Vorherige Generation laden, sofern beide gültig sind |
| RECOVER | Die intakte Kopie eines beschädigten Slots in den RAM holen. Anschließend einen freien Slot wählen und COPY ausführen. |

Ein freier Speicherplatz benötigt einen roten Klick. Vor Überschreiben, Umbenennen, Löschen oder dem Verwerfen ungespeicherter Änderungen erscheint eine Warnung. Innerhalb von **2,5 Sekunden** erneut Rot klicken oder mit **Drum** abbrechen. Bei SLOT CHANGED die Anzeige erneut prüfen. Bei einem Schreibfehler die gültige Kopie sichern.

MSFP v6 speichert unter anderem die Wiedergabeschalter, das Aufnahmeverhalten und die Referenznoten der Akkorde. Das Studio liest v1–5. Bei v1–4 sind zur Erhaltung des bisherigen Verhaltens beide globalen Quellen und die manuelle ARM-Auswahl aktiv. Ältere Akkordformen erscheinen ab C4. Vor dem ersten Speichern einer älteren Datei eine Kopie behalten.

### MIDI-Dateien

Bei gestopptem Transport **Synth** auf Seite 8 drücken. Alternativ mit Lift oder Drop zwischen Projekten und MIDI-Dateien wechseln. Blau wählt eine .mid- oder .midi-Datei aus dem Ordner **midistudio**. Ein blauer Klick liest den Ordner neu. Ocker wählt die Aktion. Rot klicken führt sie aus. Bei einer Warnung wie bei PROJECT bestätigen oder abbrechen.

| Aktion | Inhalt |
|---|---|
| IMPORT mit Grau auf ALL | Ersetzt das RAM-Projekt durch bis zu vier Kombinationen aus Dateispur und Kanal |
| IMPORT mit Grau auf CH 1–16 | Übernimmt den Quellkanal als Take auf der gewählten Spur. Projekttempo, Pattern und Routing bleiben erhalten. Die Spur wechselt auf TAKE. |
| TAKES | Exportiert alle Takes je einmal unabhängig von Mute und Wiedergabequelle |
| PATTERN | Exportiert die gewählten Pattern-Bänke aller Spuren |
| MIX | Exportiert die im Mixer gespeicherten Quellen mit Enable, Mute und Solo. Die globalen Schalter betreffen die Echtzeitwiedergabe. |

Nach einem Import mit SAVE sichern. ENDS REPAIRED meldet reparierte Notenenden oder Pedale. Für den Export wählt Grau SMF 0 mit gemeinsamer Spur oder SMF 1 mit Tempo und vier Einzelspuren. Rot bestimmt bei PATTERN und MIX 1–128 Takte. Das Studio berücksichtigt die Transposition, schreibt eine neue Datei ab **studio001.mid** und liest sie zur Kontrolle zurück. Die [Formatgrenzen](KNOWN_ISSUES.md) gelten auch beim Austausch mit einer DAW.

## Wenn etwas stumm bleibt

1. Ausgang und MIDI-Kanal oben prüfen. Bei OFF die Verbindung und Portwahl kontrollieren. Für CC und Bend USB wählen.
2. Im Mixer Mute, Solo und Quellen prüfen. Auf Seite 7 OUTPUT und LOCAL kontrollieren. Für einen Split die Tastengrenzen prüfen.
3. Für gespeicherte Noten die globale Freigabe und das passende Spurenfeld prüfen. Bei CLOCK IN müssen externe Pulse anliegen.
4. Zum Anhalten **STOP** drücken. Bei hängenden Stimmen **Shift + STOP** verwenden. Panic kann alle Stimmen auf einem benutzten externen Kanal beenden. Ist das Kabel getrennt, muss der Empfänger selbst die Töne beenden.
