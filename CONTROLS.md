# Bedienung

**Shift halten, den blauen Encoder drücken und halten, dann den roten Encoder klicken.** Blau und Shift loslassen. Dieselbe Geste schließt die Seite. Beim Öffnen darf keine andere Pack-Seite oben liegen. Für RUN4 FIELD erst zur normalen Oberfläche zurückkehren und dort Shift + Drop verwenden.

## Live Play

| Bedienung | Wirkung |
| --- | --- |
| T1 bis T4 | Spur wählen. Bereits gehaltene Töne behalten ihren Kanal und ihre Tonhöhe. |
| Shift + T | Mute umschalten |
| Blau halten + T | Solo umschalten |
| Grau halten + T | Aufnahmebereitschaft umschalten |
| Klaviatur | F3 bis E5 ab MIDI 53. Drum-Belegung ab MIDI 36. |
| Pfeil links / rechts | Oktave um eine Stufe bis ±4 ändern |
| Mikrofontaste halten | Sustain, CC 64 |
| Ocker klicken | Poly, Mono oder Drum |
| Blau halten und Rot drehen | Pitch Bend. Blau loslassen zentriert die Tonhöhe. |
| Vier Encoder | Je einen CC-Wert senden. Werkseinstellung 74, 71, 1 für Modulation und 7. |
| Encoder drücken und drehen | CC-Nummer 0–119 zuweisen |
| Shift + Blau / Ocker / Grau / Rot drehen | Kanal 1–16, Velocity (0 folgt der Taste), Transposition in Halbtönen, Tempo 30–300 |
| Sprechblase | Hilfe öffnen und schließen. Loslassen klingender Töne bleibt aktiv. |
| Stop | Panic für die von Studio benutzten Kanäle |

**USB** kennzeichnet eine konfigurierte USB-Geräteverbindung. **OFF** bedeutet, dass kein unterstützter Empfänger verbunden ist. Ein Instrument mit USB-Host-Anschluss kann diese Rolle übernehmen. Eine reine USB-Gerätebuchse am Empfänger reicht dafür nicht.

Während der Sitzung erreichen ungenutzte Bedienelemente die verdeckte Seite nicht. Gerätelautstärke, Netzschalter und vorrangige Systemdialoge verbleiben beim Betriebssystem. Stop kann auch andere Stimmen desselben externen MIDI-Kanals beenden.

## Sequencer und Transport

**1** öffnet Live Play, **2** oder **Seq** den Sequencer und das **Metronom** die Clock-Einstellungen. Play startet ab Anfang, Shift + Play setzt fort, Stop beendet die Wiedergabe und sendet Panic.

| Sequencer | Funktion |
| --- | --- |
| Klaviatur | Note im gewählten Step ein- oder ausschalten. Mehrere Tasten ergeben einen Akkord. |
| Seq halten + 1–8 | Step innerhalb der aktuellen Achtergruppe direkt wählen und halten |
| Drehen | Step, Velocity, Länge in Ticks (0 verwendet Gate), Gate in Prozent |
| Shift + Drehen | Länge 1–64, Auflösung, Swing, Pattern 1–8 |
| Jeweils drücken und drehen | Microtiming in Prozent, Wahrscheinlichkeit, Wiederholungen, Transposition |
| Klicken | Eingabe oder Live, Tie, nächste Akkordnote, CC-Bearbeitung |
| CC-Bearbeitung | Ocker wählt CC, Grau den Wert. Shift + Rot klicken entfernt den CC. |
| Schere | Step leeren. Shift + Schere dupliziert ins folgende Pattern und ersetzt dessen Inhalt. |
| Lift / Drop | Step kopieren / einsetzen. Mit gehaltenem Seq das ganze Pattern. |
| Shift + Lift / Drop | Rückgängig / Wiederholen |

**Metronom** · Die vier Encoder schalten Clock-Eingang, Clock-Ausgang, Transport-Eingang und Transport-Ausgang. Shift + Drehen setzt BPM. Eingang und Ausgang desselben Typs sind gegenseitig gesperrt. Mit installiertem RUN4 FIELD bleibt dessen Eingangsfilter zuständig.

## Recorder · Taste 3

Grau halten und T1–T4 drücken, um die Aufnahmespuren vorzuwählen. REC beginnt die Aufnahme und startet bei Bedarf den Transport. Ein zweites REC schließt den Take bei laufender Wiedergabe. Stop schließt ihn und hält an. Shift + REC wählt Overdub.

Blau wählt den Modus, Ocker die Loop-Länge von 1–128 Takten, Grau die Quantisierung (FREE für Originalabstände) und Rot den Eingangskanal. Rot klicken schaltet die aktuelle Spur aufnahmebereit. **Replace ersetzt die Takes der scharfen Spuren**, Overdub ergänzt, Loop schichtet pro Durchlauf, Step öffnet den Sequencer und rückt nach dem Loslassen des Akkords weiter. Pro Spur stehen 4096 Ereignisse zur Verfügung. Events, die eine Freigabe erfordern, reservieren dafür einen zweiten Platz.
