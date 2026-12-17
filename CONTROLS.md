# MIDI STUDIO FIELD · Bedienung des UI-Reworks

**Experimenteller Zwischenstand** · Die neue Dateiverwaltung und die manuelle Wiedergabe sind noch in Arbeit. Die [Anleitung zu 0.10.0](https://github.com/dzwerg/MIDI-STUDIO-FIELD/blob/cf244e92eaf2f042bbf4de52ac3521632ca5901d/CONTROLS.md) bleibt für das frühere Pack verfügbar.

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

OVERDUB ergänzt vorhandene Noten. REPLACE fragt bei einer belegten Aufnahme nach einem weiteren REC. Mit Shift + REC kannst du stattdessen ergänzen. Unter **Shift + 4** bestimmt Blau die Anzahl der Takte für LOOP. Rot leert nach Bestätigung die Aufnahme. REC während einer Aufnahme beendet nur die Aufnahme.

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

Mit **Shift + 4** öffnest du die Werkzeuge. Blau wählt Akkord, Bereich, alle Ereignisse, Auswahl aufheben, Quantisierung, CC-Ansicht, Undo oder Redo. Rot klicken führt aus. Für einen Bereich setzt du erst den Anfang, bewegst den Cursor und wählst das Bereichsende. Ocker transponiert die markierte Gruppe, Grau bestimmt die Rasterteilung und Rot den Zoom. Shift + 4 schließt das Menü. In der CC-Ansicht wählt Ocker den Controller und Rot seinen Wert. Rückgängig und Wiederholen bleiben bei der aktuellen Quelle.

## 5 · ARPEGGIATOR

Drücke eine Klaviertaste. Ergänze weitere Töne. Beim Loslassen endet das Spiel. Ein Klick auf Rot schaltet HOLD um. STOP oder ein anderer musikalischer Modus beendet auch gehaltene Arpeggios. Blau bestimmt die Reihenfolge, Ocker die Teilung, Grau den Oktavumfang und Rot das Gate. Unter 4 findest du Swing, Tempo, Transposition und Velocity. Ocker klicken startet die Folge neu.

## 6 · CHORD

Blau wählt einen der acht Akkorde, Ocker die Umkehrung, Grau die Oktave und Rot die Anschlagstärke. Mit 4 öffnest du die Bearbeitung. Rot klicken beginnt das Lernen. Spiele zuerst den Grundton und dann weitere Töne. Rot klicken speichert, 4 verwirft den Entwurf.

Ocker wählt eine Stimme, Grau ändert ihr Intervall und Rot transponiert den Akkord. Grau klicken ergänzt eine Stimme, Ocker klicken entfernt sie. Der Grundton bleibt erhalten. Blau klicken setzt die Form nach Bestätigung zurück. Shift + LIFT kopiert, LIFT schneidet aus und DROP fügt ein.

## 7 · PERFORMANCE und Mixer

Kombiniere nur hier mehrere Quellen. Mit Grau wählst du pro Spur OFF, SEQ, TAKE oder BOTH. Rot wählt die Generatoren OFF, ARP, CHORD oder BOTH. Ein Beispiel ist T1 mit SEQ, T2 mit TAKE, T3 mit ARP und T4 als freies Keyboard. Spiele die aktive Spur oder richte Layer in SETUP ein. Mit **4** bearbeitest du die Tastatur der aktuellen Spur.

Blau schaltet Mute, Ocker Solo. Ein Klick auf Grau legt manuell fest, welche Spuren REC in PERFORMANCE aufnimmt. Ein Klick auf Rot lässt REC wieder der aktiven Spur folgen. Die Mixer-Taste zeigt die vollständige Zuordnung. In den Einzelmodi bleiben die Kombinationen inaktiv.

## 8 · PROJECT und Dateien

Drücke STOP und dann 8. Blau wählt den Speicherplatz, Ocker die Aktion. Grau wählt die Zeichenposition und Rot das Zeichen. Rot klicken bestätigt. Dauerhafte Dateien liegen im Ordner midistudio. Für die neuen benannten Dateien ist die Integration noch offen.

## SETUP und MIDI

**Shift + 4** öffnet die Einstellungen der aktuellen Funktion. Mit den Pfeilen wechselst du zwischen den Seiten. Die MIDI-Einstellungen gelten für die gewählte Spur in allen Modi. Speichere sie mit dem Projekt.

- **CHANNEL** · Blau wählt den Eingangskanal, OMNI oder OFF. Klicke Blau zum Lernen. Ocker wählt den Ausgangskanal. Klicke Ocker für den Eingang ALL, USB oder OS. Grau schaltet Thru. Rot wählt A oder B, Rot klicken schaltet die Spurausgabe.
- **CC MAP** · Wähle mit Blau den Regler und mit Ocker den eingehenden CC. Grau ordnet den ausgehenden CC zu. Rot sendet den Wert. Klicke zum Lernen den gewünschten Regler und sende einen CC.
- **KEYS** · LOCAL gibt die eigene Klaviatur frei. LAYER spielt diese Spur auch bei anderer Auswahl. Grau und Rot begrenzen den Tastenbereich.
- **PORTS** · USB führt volle MIDI-Daten, OS NOTES nur Noten. A ist USB Device oder Host 1, B ist Host 2. Grau routet Clock und Transport auf A, B oder beide. Klicke Rot, um die Zähler zurückzusetzen.

**Metronom** öffnet Tempo und Synchronisation. Shift halten und drehen verändert das Tempo. Die vier Regler schalten Clock In, Clock Out, Transport In und Transport Out. Shift + roter Klick koppelt den Transportausgang wieder automatisch an Clock Out. Shift + PLAY sendet bei aktiviertem Transport CONTINUE. Externer Takt benötigt ankommende MIDI-Clock. Technische Grenzen stehen in [KNOWN_ISSUES.md](KNOWN_ISSUES.md).
