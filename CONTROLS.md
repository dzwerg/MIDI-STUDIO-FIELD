# MIDI STUDIO FIELD · Bedienung des UI-Reworks

**Experimentelles Pack** · Die Geräteabnahme steht aus. Die [Anleitung zu 0.10.0](https://github.com/dzwerg/MIDI-STUDIO-FIELD/blob/cf244e92eaf2f042bbf4de52ac3521632ca5901d/CONTROLS.md) bleibt für das frühere Pack verfügbar.

## Öffnen und zurückkehren

Schließe ein externes MIDI-Instrument an. Beende die Tape-Wiedergabe und Aufnahmebereitschaft am OP-1. Halte Shift und den blauen Encoder, klicke den roten Encoder und lasse los. Die gleiche Geste schließt das Studio. Der OP-1 erzeugt im Studio keinen eigenen Klang. Sichere dein Projekt vor dem Ausschalten.

T1–T4 wählen überall die Spur. Neu angelegte Spuren senden auf Kanal 1–4. Die farbige Spurnummer steht links oben. Ein Stern zeigt ungesicherte Änderungen. Beim Wechsel des musikalischen Modus enden laufende Quellen. Das Umschalten einer Ansicht lässt die musikalische Quelle bestehen.

| Taste | Bedienung |
|---|---|
| 1 / 2 / 3 | LIVE / SEQ / REC |
| 4 | EDIT des aktuellen Modus öffnen und schließen |
| Shift + 4 | SETUP, in der Piano Roll Werkzeuge |
| 5 / 6 / 7 | ARP / CHORD / PERFORMANCE |
| 8 | Projekt öffnen und schließen |
| Shift + 8 | Dateien öffnen und schließen |
| Mixer | Vier Spuren anzeigen, erneut drücken zum Zurückkehren |
| Metronom | Tempo und Synchronisation |
| Sprechblase | Hilfe zur aktuellen Ansicht ein- oder ausblenden |
| STOP | Aufnahme und Transport beenden, Noten loslassen, Bestätigung abbrechen |
| Shift + STOP | Zusätzlich Panic auf den benutzten MIDI-Kanälen |
| Mikrofontaste | Sustain halten |

Drehe die Regler einzeln. Klicken löst die angezeigte Zusatzfunktion aus. Synth, Drum, SEQ und Tape haben im Studio keine Menü- oder Freigabefunktion. Bestätigungen bleiben offen, bis du bestätigst oder abbrichst.

## 1 · LIVE

Spiele die Klaviatur. Die Pfeile verschieben die Oktave. Die vier farbigen Regler senden CC-Werte. Halte Shift und drehe Rot für Pitch Bend. Lasse Shift los, um zur Mitte zurückzukehren.

Mit **4** weist du den vier Reglern CC-Nummern zu. Die Pfeile wechseln in die Keyboard-Einstellungen. Blau wählt Poly, Mono oder Drum. Ocker stellt die Anschlagstärke ein. Null entspricht TOUCH. Grau transponiert, Rot verschiebt die Oktave. PLAY startet in LIVE keine musikalische Quelle. REC wechselt zum Recorder.

## 2 · SEQUENCER

Blau wählt den Step, Ocker die Velocity der markierten Stimme, Grau das Gate und Rot eines von acht Patterns pro Spur. Die Klaviatur setzt Noten oder entfernt dieselbe Tonhöhe. Ocker klicken wechselt die Stimme. Blau klicken wechselt zwischen Eingabe und Live-Spiel, Grau klicken setzt das Gate auf die Spurvorgabe. REC startet die schrittweise Eingabe. Lasse alle Akkordtasten los, um weiterzugehen.

LIFT schneidet den Step aus. Shift + LIFT kopiert. DROP setzt ihn am Cursor ein. **Shift + 4** öffnet die Pattern-Einstellungen mit Länge, Rate und Swing. Rot wählt Kopieren zum nächsten Pattern oder Leeren. Klicke Rot zum Ausführen. Zwei weitere Seiten rechts enthalten Microtiming, Wahrscheinlichkeit, Ratchets und Bindung sowie Transposition, CC und Notenlänge. Die Beschriftungen über den Reglern folgen der Seite.

## 3 · RECORDER

Wähle die Spur und drücke REC. Spiele, drücke STOP und höre mit PLAY ab. Gehaltene Noten wachsen im Bild. Blau bewegt die Zeitposition. Ocker wählt OVERDUB, REPLACE oder LOOP. Grau quantisiert die Aufnahme, FREE erhält das Timing. Rot zoomt.

OVERDUB ergänzt vorhandene Noten. REPLACE fragt bei einer belegten Aufnahme nach einem weiteren REC. Mit Shift + REC kannst du stattdessen ergänzen. Unter **Shift + 4** bestimmt Blau die Anzahl der Takte für LOOP. Rot leert nach Bestätigung die Aufnahme. Bei derselben Spur beendet ein zweites REC nur die Aufnahme. T1–T4 wechseln während einer Echtzeitaufnahme die Ansicht. Die Aufnahme bleibt auf dem ursprünglichen Ziel. Bei abweichender Anzeige nennt der Kopf die aufnehmende Spur. Ein zweites REC auf einer anderen Spur stoppt auch die Wiedergabe. Bei der Step-Eingabe folgt REC der angezeigten Spur. Läuft das Pattern dabei, hält der Spurwechsel die Automatik an.

## DJ / Casio in SEQ und REC

1. Starte mit PLAY. Drücke PLAY erneut. Der goldene Schriftzug **DJ** mit Pausezeichen erscheint. Die Automatik hält an und laufende Stimmen enden.
2. Tippe auf eine beliebige Klaviertaste. Du hörst den nächsten belegten Step oder alle gleichzeitig beginnenden Noten der Aufnahme. Das funktioniert auch in SEQ EDIT und REC EDIT. Die Klaviatur löst in der Pause ausschließlich den gespeicherten Inhalt aus.
3. Halte die Taste für die gewünschte Länge. Wechsle zwischen zwei oder mehr Fingern. Jeder Finger kann seinen eigenen Akkord halten. Gemeinsame Tonhöhen erhalten einen neuen Anschlag und enden erst mit der letzten zugehörigen Taste.
4. Drücke PLAY für automatische Wiedergabe oder STOP zum Beenden. STOP gibt alle Töne frei und die nächste normale Wiedergabe beginnt wieder am Anfang. Shift + STOP sendet zusätzlich Panic.

Die gedrückte Taste und ihre Anschlagstärke ändern die gespeicherten Tonhöhen und Velocity nicht. Die Transposition der Spur gilt weiterhin. Ein manuell gespielter Step gibt alle Stimmen und seinen CC aus. Finger ersetzen im DJ-Modus Gate, Bindung und Ratchets. Auch Steps mit reduzierter Wahrscheinlichkeit lassen sich gezielt spielen.

Nur Anschläge zählen. Reine CC-Steps, Note-Offs und Pausen kosten keinen Tastendruck. Ein aktiver Loop springt am Ende zum gesetzten Anfang. Ohne Loop endet DJ nach dem letzten Loslassen. PLAY ohne zwischenzeitlichen Tastendruck setzt an der eingefrorenen Position fort. Nach manuellem Spiel läuft die Zeit vom zuletzt ausgelösten Ereignis weiter. Die nächste Note folgt im programmierten Abstand. Beim Fortsetzen werden keine MIDI-Clock-Pulse nachgeholt.

## 4 · EDIT

EDIT gehört zum aktuellen Modus. Erneutes Drücken von 4 schließt den Editor. SEQ EDIT arbeitet direkt im aktuellen Pattern. REC EDIT verändert die Aufnahme. Für beide gilt dieselbe Belegung.

| Regler | Drehen | Klicken |
|---|---|---|
| Blau | Zeit | Markierung am Cursor umschalten |
| Ocker | Tonhöhe | Note kurz vorhören |
| Grau | Länge | Raster ein oder aus |
| Rot | Velocity | Note setzen |

Ohne Markierung verändern die Regler den Cursor und die Vorgaben für eine neue Note. Spiele eine oder mehrere Klaviertasten zum Einfügen. Mit Markierung wirken die Regler auf die ausgewählten Noten. Halte Shift beim Bewegen des Cursors, um weitere Noten zu markieren. Die Pfeile verschieben die Zeitposition. Shift + Pfeile springen zum nächsten oder vorherigen Ereignis.

**Schere** teilt Noten, die über den Cursor hinausreichen. Im Pattern erfolgt der Schnitt an einer Step-Grenze. Eine einzelne Step-Stimme kann nur einmal pro Tonhöhe beginnen. Bei einer Kollision bleibt die gesamte Gruppe unverändert. Die Zeitposition im Pattern folgt dem Step-Raster. Mit ausgeschaltetem Raster ändert Blau bei einer Auswahl das Microtiming des zugehörigen Steps.

**LIFT** schneidet aus, **Shift + LIFT** kopiert, **DROP** fügt am Cursor ein. Alle drei Operationen berücksichtigen die Auswahl. Die aufgedruckten Tasten **1 IN**, **2 OUT** und **3 LOOP** setzen den Anfang, die erste Position nach dem Bereich und den Loop-Schalter. Schließe EDIT mit 4, um mit 1, 2 oder 3 wieder den Modus zu wechseln.

Mit **Shift + 4** öffnest du die Werkzeuge. Blau wählt Akkord, Bereich, alle Ereignisse, Auswahl aufheben, Quantisierung, CC-Ansicht, Undo oder Redo. Rot klicken führt aus. Für einen Bereich setzt du erst den Anfang, bewegst den Cursor und wählst das Bereichsende. Ocker transponiert die markierte Gruppe, Grau bestimmt die Rasterteilung und Rot den Zoom. Shift + 4 schließt das Menü. In der CC-Ansicht wählt Ocker den Controller und Rot seinen Wert. In REC EDIT hat bei gleichzeitigem Beginn die passende Note Vorrang vor Controllerdaten. Über Shift + Pfeile erreichst du auch einzelne Controller-, Programm-, Druck- und Bend-Ereignisse. Enthält eine Auswahl Noten und weitere Ereignisse, ändern Grau und Rot nur Länge und Velocity der Noten. Nach einer Aufnahme über ein geöffnetes Untermenü wird die alte Markierung aufgehoben. Rückgängig und Wiederholen bleiben bei der aktuellen Quelle.

## 5 · ARPEGGIATOR

Drücke eine Klaviertaste. Ergänze weitere Töne. Beim Loslassen endet das Spiel. Ein Klick auf Rot schaltet HOLD um. STOP oder ein anderer musikalischer Modus beendet auch gehaltene Arpeggios. Blau bestimmt die Reihenfolge, Ocker die Teilung, Grau den Oktavumfang und Rot das Gate. Unter 4 findest du Swing, Tempo, Transposition und Velocity. Ocker klicken startet die Folge neu.

## 6 · CHORD

Blau wählt einen der acht Akkorde, Ocker die Umkehrung, Grau die Oktave und Rot die Anschlagstärke. Mit 4 öffnest du die Bearbeitung. Rot klicken beginnt das Lernen. Spiele zuerst den Grundton und dann weitere Töne. Rot klicken speichert, 4 verwirft den Entwurf.

Ocker wählt eine Stimme, Grau ändert ihr Intervall und Rot transponiert den Akkord. Grau klicken ergänzt eine Stimme, Ocker klicken entfernt sie. Der Grundton bleibt erhalten. Blau klicken setzt die Form nach Bestätigung zurück. Shift + LIFT kopiert, LIFT schneidet aus und DROP fügt ein.

## 7 · PERFORMANCE und Mixer

Kombiniere nur hier mehrere Quellen. Mit Grau wählst du pro Spur OFF, SEQ, TAKE oder BOTH. Rot wählt die Generatoren OFF, ARP, CHORD oder BOTH. Ein Beispiel ist T1 mit SEQ, T2 mit TAKE, T3 mit ARP und T4 als freies Keyboard. Spiele die aktive Spur oder richte Layer in SETUP ein. Mit **4** bearbeitest du die Tastatur der aktuellen Spur.

Blau schaltet Mute, Ocker Solo. Ein Klick auf Grau legt manuell fest, welche Spuren REC in PERFORMANCE aufnimmt. Ein Klick auf Rot lässt REC wieder der aktiven Spur folgen. Jede scharfe Spur verwendet die eigene Aufnahmeart, Taktzahl und Quantisierung. Die REPLACE-Rückfrage nennt nur die betroffenen belegten Spuren. Eine zu kurze Loop-Länge bricht den gesamten Start ab. Shift + REC ergänzt alle scharfen Spuren und stellt die angezeigte scharfe Spur auf OVERDUB. Die Mixer-Taste zeigt die vollständige Zuordnung. Das kleine Raster neben der Pattern-Nummer zeigt belegte Steps und die laufende Position. Kanal und Port findest du in SETUP. In den Einzelmodi bleiben die Kombinationen inaktiv.

## 8 · PROJECT und Dateien

Drücke STOP. Mit **8** öffnest du die Projektverwaltung. **Shift + 8** öffnet die Dateien der aktuellen Funktion. Dieselbe Taste mit demselben Shift-Zustand bringt dich zurück. Eine Datei für ein einzelnes Instrument kannst du so auch direkt aus EDIT speichern.

| Regler | Funktion |
|---|---|
| Blau | Datei bei LOAD, COPY, RENAME, DELETE oder IMPORT wählen |
| Ocker | Aktion wählen |
| Grau | Bei der Namenseingabe eine der 35 Zeichenpositionen wählen |
| Rot | Zeichen wählen, zum Ausführen klicken |

**SAVE** verwendet den vorgeschlagenen oder zuletzt für diese Spur und diesen Speicher verwendeten Namen. **SAVE AS** lässt dich den Namen bearbeiten. Die Endung wird angefügt. **COPY** legt eine Kopie der markierten Datei an. **RENAME** verlangt einen freien Namen. **DELETE** entfernt nur die gewählte Datei. Die Musik im Arbeitsspeicher bleibt erhalten. Bei einer Rückfrage bestätigst du nochmals mit Rot. **STOP** oder Drehen bricht ab. Eine offene Rückfrage läuft nicht ab.

| Aufruf von Shift + 8 | Dateitypen und Aktionen |
|---|---|
| LIVE | .ctl für die vier Controller, Werte und CC-Zuordnungen |
| SEQ | .seq für das aktuelle Pattern, SAVE BANK für alle acht in .sqb. LOAD zeigt beide Typen. EXPORT MID rendert einmal das ganze Pattern. IMPORT MID liest eine MIDI-Datei auf das Pattern-Raster. |
| REC | .mid für den Take. SAVE schreibt die aufgenommenen Tonhöhen. EXPORT MID berücksichtigt die Transposition. ALL TAKES schreibt vier MIDI-Spuren plus Tempospur in SMF 1. |
| ARP | .arp mit Reihenfolge, Geschwindigkeit, Oktaven, Gate, Swing und HOLD |
| CHORD | .chd für die gewählte Form samt Umkehrung, Oktave, Transposition und Velocity. SAVE BANK speichert alle acht Formen in .chb. |
| PERFORMANCE | .prj und die MIDI-Aktionen von PROJECT |

**8** speichert alle Spuren und musikalischen Einstellungen als .prj. Der Stern verschwindet nach verifiziertem Projektspeichern. **NEW** lädt die leere LIVE-Grundeinstellung. **IMPORT MID** in PROJECT übernimmt bis zu vier MIDI-Parts als neues Projekt. **ALL TAKES**, **PATTERNS** und **MIX** exportieren die Aufnahmen, die vier aktiven Patterns oder die im Mixer gewählten Quellen. In PERFORMANCE wählst du mit Shift + 4 und Pfeil links das SMF-Format 0 oder 1 und für PATTERNS und MIX die Länge in Takten.

**Eine Aufnahme laden** · Wähle REC, die Zielspur und Shift + 8. Wähle LOAD, die Datei und drücke Rot. Schließe mit Shift + 8 und drücke PLAY oder 4. Bei mehreren Parts liest REC wie SEQ den ersten belegten Part. In beiden Modi öffnet Shift + 4 aus der Hauptansicht die Einstellungen. Pfeil rechts führt zum Kanalfilter für MIDI-Dateien. ALL liest den ersten Part, 1–16 isoliert einen Kanal. Die anderen Spuren, das Projekttempo und das Routing bleiben erhalten.

**Importhinweise** · Prüfe vor dem Bestätigen die Anzeige LOSS. PARTS bedeutet weitere Parts, LENGTH abweichende Länge oder die Grenze von 64 Steps, TIME verschobene Zeiten, NOTES nicht übernehmbare Stimmen, CC zusätzliche Controller und MIDI weitere nicht darstellbare Daten oder reparierte Notenenden. Wähle STOP, wenn du lieber das Original behalten möchtest. Die Quelldatei bleibt erhalten. Für exakte Step-Details verwende .seq oder .sqb, für Aufnahme-Loopgrenzen .prj.

**Datensicherung** · Alle Dateien liegen direkt im Ordner midistudio. Ein Projektvorgänger mit ~ und einer Nummer ist separat über LOAD erreichbar. Alte .msf-Dateien sind lesbar. Ist eine alte A/B-Kopie beschädigt, kann LOAD die geprüfte Gegenkopie anbieten. Speichere anschließend als .prj. Der USB-Disk-Modus von Base 79 zeigt bis zu 64 Dateien pro Ordner. Der Browser im Studio verarbeitet auch größere Listen. Sichere Daten vor dem Gerätetest extern.

## SETUP und MIDI

**Shift + 4** öffnet die Einstellungen der aktuellen Funktion. Mit den Pfeilen wechselst du zwischen den Seiten. Die MIDI-Einstellungen gelten für die gewählte Spur in allen Modi. Speichere sie mit dem Projekt.

- **CHANNEL** · Blau wählt den Eingangskanal, OMNI oder OFF. Klicke Blau zum Lernen. Ocker wählt den Ausgangskanal. Klicke Ocker für den Eingang ALL, USB oder OS. Grau schaltet Thru. Rot wählt A oder B, Rot klicken schaltet die Spurausgabe.
- **CC MAP** · Wähle mit Blau den Regler und mit Ocker den eingehenden CC. Grau ordnet den ausgehenden CC zu. Rot sendet den Wert. Klicke zum Lernen den gewünschten Regler und sende einen CC.
- **KEYS** · LOCAL gibt die eigene Klaviatur frei. LAYER spielt diese Spur auch bei anderer Auswahl. Grau und Rot begrenzen den Tastenbereich.
- **PORTS** · USB führt volle MIDI-Daten, OS NOTES nur Noten. A ist USB Device oder Host 1, B ist Host 2. Grau routet Clock und Transport auf A, B oder beide. Klicke Rot, um die Zähler zurückzusetzen.

**Metronom** öffnet Tempo und Synchronisation. Shift halten und drehen verändert das Tempo. Die vier Regler schalten Clock In, Clock Out, Transport In und Transport Out. Shift + roter Klick koppelt den Transportausgang wieder automatisch an Clock Out. Shift + PLAY sendet bei aktiviertem Transport CONTINUE. Externer Takt benötigt ankommende MIDI-Clock. Bei aktivem Clock In und Transport In bleibt eine bereits gestartete Aufnahme beim ersten START vor dem ersten Taktpuls erhalten. Nach mehr als 750 ms ohne Clock hält der Transport an. Technische Grenzen stehen in [KNOWN_ISSUES.md](KNOWN_ISSUES.md).
