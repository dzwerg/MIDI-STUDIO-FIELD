# Bedienung

## Bedienmatrix für 0.10.0

| Taste | Vorgesehene Funktion |
|---|---|
| 1–8 | LIVE, SEQ, REC, EDIT, ARP, CHORD, MIDI, PROJECT öffnen. Eine Seite startet keine Wiedergabe. |
| SEQ / Tape | Pattern bzw. Takes global an oder aus. Das aktuelle Menü bleibt offen. |
| Mixer | Vier Spuren im Überblick. T1–T4 wählen die Zeile. |
| Synth / Drum | Setup öffnen bzw. zurück oder abbrechen |
| Metronom | Clock und Transport |
| Play / Shift + Play | Aktivierte Quellen starten bzw. fortsetzen |
| Stop / Shift + Stop | Anhalten bzw. Panic |
| REC | Aufnahme der gewählten Spur starten oder beenden. Manuelle Mehrspurauswahl bleibt möglich. |
| Sprechblase | Hilfe zur aktuellen Seite |
| Farbige Encoder | Drehen ändert den angezeigten Wert. Rot bestätigt Dialoge, Drum bricht ab. |

Synth öffnet auf LIVE, SEQ, REC und ARP das Setup. Drum kehrt zurück. Die Sprechblase erklärt die aktuelle Seite.

## Bedienung ab 0.10.0-a4

**Shift halten, den blauen Encoder drücken und halten, dann den roten Encoder klicken.** Blau und Shift loslassen. Dieselbe Geste schließt die Seite. Beim Öffnen darf keine andere Pack-Seite oben liegen.

## Status und Spuren

Oben stehen Bereich, Spur, Ausgangskanal, Port, Transport und BPM. Der Stern meldet ungespeicherte Änderungen. SEQ und TAKES sind globale Schalter. Rechts daneben stehen die nach den globalen Schaltern wirksamen Quellen OFF, SEQ, TAKE und BOTH für T1–4. R zeigt Aufnahmebereitschaft, M Mute, S Solo. Ein ausgeschalteter globaler Schalter hat Vorrang.

**Mixer** zeigt alle vier Spuren und die gespeicherten Freigaben. Grau bedeutet global abgeschaltet. T1–4 wählt die Zeile. Drehen stellt Kanal, Port, Wiedergabequellen und Arp/Akkord ein. Klicken schaltet Mute, Solo und Aufnahmebereitschaft. Rot klicken setzt die automatische Aufnahmespur zurück. Drum oder Mixer kehrt zurück. Die Sprechblase zeigt die aktuelle Belegung.

## Live Play

CONTROLLER zeigt den Grundzustand ohne laufenden Transport, Wiedergabequellen, Generatoren oder externe Synchronisation. PLAY bei SEQ OFF und TAKES OFF startet nur den Transport. PLAY und REC schließen die Hilfe. STOP bleibt überall verfügbar.

| Bedienung | Wirkung |
| --- | --- |
| T1 bis T4 | Spur wählen. Bereits gehaltene Töne behalten ihren Kanal und ihre Tonhöhe. |
| Shift + T | Mute umschalten |
| Blau halten + T | Solo umschalten |
| Grau halten + T | Aufnahmebereitschaft umschalten |
| Ocker halten + T | Pattern-Wiedergabe dieser Spur umschalten |
| Rot halten + T | Take-Wiedergabe dieser Spur umschalten |
| Klaviatur | F3 bis E5 ab MIDI 53. Drum-Belegung ab MIDI 36. |
| Pfeil links / rechts | Oktave um eine Stufe bis ±4 ändern |
| Mikrofontaste halten | Sustain, CC 64 |
| Ocker klicken | Poly, Mono oder Drum |
| Blau halten und Rot drehen | Pitch Bend. Blau loslassen zentriert die Tonhöhe. |
| Vier Encoder | Je einen CC-Wert senden. Werkseinstellung 74, 71, 1 für Modulation und 7. |
| Encoder drücken und drehen | CC-Nummer 0–119 zuweisen |
| Shift + Blau / Ocker / Grau / Rot drehen | Kanal 1–16, Velocity (0 folgt der Taste), Transposition in Halbtönen, Tempo 30–300 |
| Sprechblase | Hilfe öffnen und schließen. Loslassen klingender Töne bleibt aktiv. |
| Stop | Wiedergabe und Aufnahme beenden, Noten freigeben |
| Shift + Stop | Panic für die von Studio benutzten Kanäle |

**USB** kennzeichnet eine konfigurierte USB-Geräteverbindung. **H1** und **H2** zeigen die beiden möglichen MIDI-Ausgänge im Host-Modus des Field. **OFF** kennzeichnet einen nicht bereiten Ausgang.

Während der Sitzung erreichen ungenutzte Bedienelemente die verdeckte Seite nicht. Gerätelautstärke, Netzschalter und vorrangige Systemdialoge verbleiben beim Betriebssystem. Panic kann auch andere Stimmen desselben externen MIDI-Kanals beenden.

Im Live-Setup drehen für Kanal, Velocity, Transposition und Tempo. Klicken für Port, Modus, lokale Tastatur und Zurück.

## Wiedergabequellen

Neue Projekte beginnen mit SEQ OFF und TAKES OFF. SEQ schaltet alle Patterns, Tape alle Takes. Die Spurwahl OFF, SEQ, REC oder BOTH filtert diese Freigaben zusätzlich. Die Aufnahme schaltet nach einem aufgenommenen Ereignis die Take-Wiedergabe für Play frei, sofern Tape während REC nicht von Hand umgeschaltet wurde. Die Klaviatur bleibt unabhängig spielbar.

**Löschen** · Sequencer öffnen, 2 gedrückt halten und zweimal Schere drücken, um nur das aktuelle Pattern zu leeren. Im Recorder zweimal Schere leert nur den Take der ausgewählten Spur. Bestätigungszeit 2,5 Sekunden. Während der Aufnahme ist beides gesperrt.

## Sequencer und Transport

**1** öffnet Live Play, **2** den Sequencer und das **Metronom** die Clock-Einstellungen. Play startet ab Anfang, Shift + Play setzt fort. Ohne gespeicherte Position beginnt CONTINUE am Anfang und berücksichtigt den Versatz des ersten Steps. Stop beendet die Wiedergabe und gibt die Noten frei. Für Panic Shift + Stop drücken.

| Sequencer | Funktion |
| --- | --- |
| Klaviatur | Note im gewählten Step ein- oder ausschalten. Mehrere Tasten ergeben einen Akkord. |
| 2 halten + 1–8 | Step innerhalb der aktuellen Achtergruppe direkt wählen und halten |
| Drehen | Step, Velocity, Länge in Ticks (0 verwendet Gate), Gate in Prozent |
| Shift + Drehen | Länge 1–64, Auflösung, Swing, Pattern 1–8 |
| Jeweils drücken und drehen | Microtiming in Prozent, Wahrscheinlichkeit, Wiederholungen, Transposition |
| Klicken | Eingabe oder Live, vorherige Note, nächste Note, nächstes Pattern. Shift + Rot klickt zurück. |
| Synth | Lift / Drop wechseln Pattern, Timing und CC. Auf Timing Blau für Tie klicken. Auf CC Ocker für Nummer, Grau für Wert, Rot klicken für an/aus. |
| Schere | Step leeren. Shift + Schere dupliziert ins folgende Pattern. Bei belegtem Ziel innerhalb von 2,5 Sekunden wiederholen oder mit Drum abbrechen. |
| Lift / Drop | Step kopieren / einsetzen. Mit gehaltener 2 das ganze Pattern. |
| Shift + Lift / Drop | Rückgängig / Wiederholen |

**Metronom** · Die vier Encoder schalten Clock-Eingang, Clock-Ausgang, Transport-Eingang und Transport-Ausgang. Shift + Drehen setzt BPM. Eingang und Ausgang desselben Typs sind gegenseitig gesperrt. Transport Out folgt zunächst Clock Out (AUTO). Rot schaltet explizit ON/OFF. Shift + Rot klicken setzt AUTO. TX START, TX CONT und TX STOP zeigen das letzte an den USB-Treiber übergebene Transportpaket.

## Recorder · Taste 3

Im neuen Projekt folgt REC der Auswahl T1–T4. Grau halten und T1–T4 drücken wechselt zur manuellen Auswahl. REC beginnt die Aufnahme und startet bei Bedarf den Transport. Ein zweites REC schließt den Take bei laufender Wiedergabe. Stop schließt ihn und hält an. Shift + REC wählt Overdub.

Blau wählt die Spur, Ocker den Ausgangskanal, Grau die Aufnahmebereitschaft und Rot die lokale Take-Freigabe. Ocker klicken stellt die automatische Spurwahl wieder her. Synth öffnet Modus, Loop-Länge, Quantisierung und Eingangsfilter. Rot klicken wechselt die Eingangsquelle. REPLACE bei belegten Takes innerhalb von 3,5 Sekunden mit REC bestätigen oder mit Drum abbrechen. Overdub ergänzt, Loop schichtet, Step öffnet die Step-Eingabe. Pro Spur bis 4096 Events.

## MIDI Routing · Taste 7

Lift und Drop wechseln die vier Ansichten. T1–T4 wählen die Spur. Die vier Werte folgen den Encoderfarben.

| Ansicht | Blau | Ocker | Grau | Rot |
| --- | --- | --- | --- | --- |
| CHANNEL | Eingang 1–16, OMNI, OFF. Klick lernt den nächsten Kanal. | Ausgang 1–16. Klick wählt ALL, USB oder OS als Eingangsquelle. | Thru an/aus | Port A/B drehen, Spurausgabe per Klick schalten |
| CC MAP | Regler wählen | Eingangs-CC oder OFF | Ziel-CC | Wert senden |
| KEYS | Lokale Klaviatur | Layer auch bei anderer gewählter Spur | Erste Taste | Letzte Taste |
| PORTS | USB oder OS NOTES | Spur auf A oder B | Clock und Transport nach A, B oder A+B | Klick löscht Zähler |

**MIDI-Learn** · Auf CC MAP den gewünschten Encoder klicken und extern einen CC von 0 bis 119 senden. Dieser CC steuert jetzt die Zielnummer des Reglers. Erneut klicken bricht ab. Für einen Split T1 auf Tasten 1–12, T2 auf 13–24 setzen und beide Layer aktivieren. Thru ist zunächst aus. Rückwege am Instrument ausschalten. Der Echofilter kann identische Nachrichten innerhalb von 48 ms verwerfen.

**USB** · A nutzt je nach Rolle den USB-Geräteanschluss oder den ersten aktiven Host-Ausgang (H1). B ist ausschließlich der zweite Host-Ausgang (H2). Das Field muss den entsprechenden Anschluss bereitstellen. Gleiche Kanäle auf A und B bleiben getrennt. Clock und Transport zunächst auf A. Portwahl, Sync-Ziel und Spurzuweisung werden gespeichert. **OS NOTES** ist ein experimenteller Notenausgang über die im OP-1 eingestellte MIDI-Route. Nur im Stop wechseln. Keine CC-, Bend- oder Clock-Ausgabe über OS NOTES. Die Anzeige OS bestätigt die Verfügbarkeit des Routers, keine physische Verbindung. Der USB-Eingang verarbeitet Kabel 0 unabhängig von der Quellkennung. OS IN ergänzt vom Gerät bereits gefilterte Kanalmeldungen. Die Ansicht PORTS zeigt den letzten Eingang und die verfügbaren Filter. Clock und Transport kommen über den direkten USB-Eingang. Vor der Nutzung am Originalgerät Tape anhalten und Aufnahmebereitschaft ausschalten.

## Piano Roll · Taste 4

Nach dem Schließen der Aufnahme die Spur wählen. Synth öffnet EDIT TOOLS. Blau wählt eines von zehn Werkzeugen. Rot klicken führt es aus. Ocker transponiert, Grau ändert das Raster und Rot den Zoom. Blau klicken wechselt zwischen Noten und CC. Ocker und Grau klicken für Undo und Redo. Drum führt zurück. Gold zeigt den Cursor, Grün den laufenden Transport. Weiß kennzeichnet den aktuellen Eintrag, markierte Noten tragen einen roten Rand. Ohne Markierung wirkt die Bearbeitung auf den aktuellen Eintrag.

| Geste | Blau | Ocker | Grau | Rot |
| --- | --- | --- | --- | --- |
| Drehen | Ereignis | Beginn | Länge bzw. CC-Nummer | Velocity bzw. Wert |
| Shift + Drehen | Zeitcursor | Tonhöhe des Cursors | Auswahl transponieren | Zoom |
| Drücken + Drehen | Raster | Beginn in Ticks | Länge in Ticks | Bend fein |
| Klick | Markierung wechseln | CC-Ansicht wechseln | Quantisieren | Note bzw. CC einfügen |
| Shift + Klick | Alle markieren / lösen | CC-Ansicht | Quantisieren | Akkord markieren |

Pfeile scrollen eine halbe Ansicht. Klaviertasten setzen einzelne Töne am Cursor. Mit Shift + Blau den Cursor verschieben, mit Rot einfügen. Lift kopiert, Schere löscht, Shift + Schere schneidet aus, Drop fügt ab Cursor ein. Shift + Lift / Drop steuern acht Rückgängig- und Wiederholen-Schritte für Takes, auch auf der Recorder-Seite. Die Pattern-Historie bleibt separat. Bei laufender Wiedergabe endet der gerade klingende Take der bearbeiteten Spur. Die nächsten Ereignisse folgen dem Transport.

## Projects · Taste 8

Transport stoppen. Blau wählt einen der 16 Speicherplätze, Ocker die Aktion, Grau eine Zeichenposition im Namen, Rot das Zeichen. Blau klicken übernimmt den Namen auf dem Speicherplatz, Ocker den Namen im Arbeitsspeicher. Rot führt aus. Bei einer Warnung innerhalb von 2,5 Sekunden mit Rot bestätigen oder mit Drum abbrechen.

| Aktion | Ergebnis |
| --- | --- |
| SAVE | Alle Spuren aus RAM unter dem angezeigten Namen im Slot speichern |
| LOAD | Neueste gültige Kopie in den Arbeitsspeicher laden |
| PREVIOUS | Vorherige Generation laden, sofern beide gültig sind |
| NEW | Unbenanntes Projekt im RAM beginnen |
| RENAME | Gespeichertes Projekt umbenennen. Ungespeicherte Noten bleiben im RAM. |
| COPY | Aktuelles RAM-Projekt in einen freien Slot kopieren |
| DELETE | Beide zugehörigen Dateien entfernen. Der RAM-Inhalt bleibt bestehen. |

RECOVER lädt die intakte Kopie eines beschädigten Slots und wählt COPY. Ein freies Ziel wählen. Vor LOAD, NEW und PREVIOUS ungespeicherte Änderungen sichern. Keine automatische Speicherung. SAVE VERIFIED erscheint nach erfolgreichem Rücklesen. RECOVERED bedeutet, dass eine der beiden Kopien defekt ist. Bei SLOT CHANGED / RETRY zuerst den Slot erneut prüfen und die Aktion neu bestätigen. Den Ordner `midistudio` komplett sichern. Beim Rückspielen beide Dateien unter ihren ursprünglichen Namen beibehalten.

## Arpeggiator · Taste 5

Blau klicken schaltet den Arpeggiator pro Spur, Rot klicken hält die Eingabe (Hold). Ocker klicken startet die Folge neu, Grau klicken wechselt die Reihenfolge. Drehen stellt Reihenfolge, Auflösung, 1–4 Oktaven und Gate ein. Synth öffnet das Setup. Dort drehen oder im Hauptbereich Shift + Drehen ändert Swing, BPM, Transposition und Velocity. UP/DOWN lässt die beiden Randnoten einmal erklingen. PLAYED folgt der Eingabereihenfolge. Mit Hold ersetzt die erste neue Taste nach dem Loslassen die gehaltene Gruppe. Stop beendet auch gehaltene Folgen. Im internen Takt läuft der Arpeggiator ohne Play.

## Chord Mode · Taste 6

Blau klicken schaltet Akkorde ein oder aus. Rot klicken, Grundton und weitere Tasten spielen, erneut Rot zum Speichern oder Drum zum Abbrechen. Die Form bleibt relativ zum Grundton. MSFP v6 merkt sich die angezeigten Notennamen. Ältere Dateien zeigen die Intervalle ab C4. An den Encodern Form 1–8, Stimme, Intervall und Transposition einstellen. Ocker klicken entfernt die gewählte Zusatzstimme, Grau fügt eine hinzu. Der Grundton bleibt bei 0. Lift und Drop kopieren die Form, Schere setzt auf den Grundton zurück.

Rot klicken, zuerst den Grundton, dann bis zu 15 weitere Töne spielen und mit Rot speichern. Schere bricht das Lernen ab. Die Klaviatur löst die Form transponiert aus. Der Step-Editor schreibt die Einzeltöne. Wenn beide Modi aktiv sind, zerlegt der Arpeggiator den Akkord. Der Recorder erhält die erzeugten Noten, einschließlich Eingaben mit aktivem Thru. Zur polyphonen Wiedergabe POLY wählen.

## MIDI Files · Taste 8, Lift oder Drop

Bei gestopptem Transport mit Lift oder Drop zwischen Projekten und MIDI-Dateien wechseln. Blau wählt eine .mid- oder .midi-Datei aus dem Ordner `midistudio`. Blau klicken liest das Verzeichnis neu. Ocker wählt die Aktion. Rot klicken führt aus. Bei Datenverlust erscheint eine Warnung. Rot bestätigt innerhalb von 2,5 Sekunden, Drum bricht ab.

| Aktion | Inhalt |
| --- | --- |
| IMPORT | Grau auf ALL ersetzt das Projekt im RAM. CH 1–16 lädt den gewählten Quellkanal als REC-Take in T1–T4 auf der aktiven Spur. Projekttempo, Pattern, Transposition und Routing bleiben bei CH erhalten. |
| TAKES | Alle Takes je einmal, unabhängig von Quelle und Mute |
| PATTERN | Die gewählten Pattern-Bänke aller Spuren |
| MIX | Loop-Wiedergabe mit den gewählten Quellen, Enable, Solo und Mute |

Vor ALL speichern. Nach Import das Ergebnis mit SAVE sichern. Für den Export wählt Grau SMF 0 (gemeinsame Spur) oder 1 (Tempo und vier Einzelspuren). Rot wählt bei PATTERN und MIX 1–128 Takte. Export berücksichtigt die Transposition, schreibt eine neue Datei ab `studio001.mid` und liest sie zur Kontrolle zurück. Bei ENDS REPAIRED wurden offene Noten oder Pedale geschlossen.

### Clock und USB bei laufendem Spiel

Ein Wechsel der Clock-Quelle behält die Transportposition. Vor CLOCK IN eine externe Clock bereitstellen. Bei ausbleibenden Impulsen stoppt die Wiedergabe nach rund 750 ms. STOP verwirft auch noch nicht übertragene Anschläge. Shift + STOP setzt zusätzlich die benutzten Kanäle zurück.
