# MIDI STUDIO FIELD

**DATENZWERG · UI-Rework 1.0 · Experimentelles Open-Field-Pack für den OP-1 Field**

MIDI STUDIO FIELD steuert externe Instrumente auf vier Spuren. Du kannst direkt spielen, Patterns bauen, polyphon aufnehmen und die Quellen in PERFORMANCE kombinieren. Das Studio hat keine eigene Klangerzeugung und braucht keine Begleit-App.

[Experimentelle Builds](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml) enthalten das Pack und die SHA-256-Prüfsumme. Die Geräteabnahme steht aus. Lies vor einem Test [Build und Rückkehr](BUILD.md) sowie die [bekannten Einschränkungen](KNOWN_ISSUES.md).

## Schnellstart

1. **Öffnen** · Tape-Wiedergabe und Aufnahmebereitschaft am OP-1 beenden. Shift und den blauen Encoder halten, den roten Encoder klicken und loslassen. Die gleiche Geste schließt das Studio.
2. **Spielen** · Am externen Empfänger Kanal 1 wählen. Auf **1 LIVE** spielen. T1 bis T4 wählen die Spur mit den voreingestellten Kanälen 1 bis 4. In **Shift + 4** findest du die MIDI-Einstellungen.
3. **Aufnehmen** · **3 REC** und die gewünschte Spur wählen. REC drücken, spielen, STOP und anschließend PLAY drücken. Die Aufnahme erscheint direkt in der Piano Roll.
4. **Steps setzen** · **2 SEQ** drücken. Blau bewegt den Cursor. Eine oder mehrere Klaviertasten setzen Noten. Rot wählt das Pattern. PLAY spielt es direkt.
5. **Rhythmus selbst spielen** · Drücke während PLAY in SEQ oder REC erneut PLAY. Bei **DJ** löst jede Klaviertaste den nächsten Akkord aus. Loslassen gibt den Akkord frei. PLAY setzt die Automatik fort.
6. **Kombinieren** · **7 PERFORMANCE** öffnen. Je Spur mit Grau SEQ, TAKE oder BOTH wählen. Mit Rot ARP oder CHORD zuschalten. Der Mixer zeigt die vier Spuren gemeinsam.
7. **Anhalten** · STOP beendet Aufnahme, Wiedergabe und gehaltene Noten. Shift + STOP löst zusätzlich MIDI-Panic aus. Mit **Shift + 8** speicherst du den aktuellen Inhalt einzeln. Mit **8** sicherst du vor dem Ausschalten das vollständige Projekt.

## Anleitungen und Entwicklung

- [Vollständige Bedienungsanleitung](CONTROLS.md) mit allen Tasten, Encodern und Aufnahmearten
- [Bauen und Wiederherstellen](BUILD.md) und [Prüfplan](TESTPLAN.md)
- [Aktueller Stand](STATUS.md), [Einschränkungen](KNOWN_ISSUES.md) und [Architektur](ARCHITECTURE.md)
- [Auftrag](LASTENHEFT.md), [Entwicklungsregeln](AGENTS.md), [Übergabe](HANDOVER.md), [Aufgaben](TODO.md) und [Änderungen](CHANGELOG.md)

Inoffizielles Projekt ohne Verbindung zu Teenage Engineering. Open Field verändert die Firmware. Eine fehlgeschlagene Installation kann das Gerät unbrauchbar machen. Vor jedem Test Daten sichern und den [Hinweis von Open Field](https://github.com/LaP0573/open-field/blob/0b68742684577bb3079f52a936a1e540cb945b2f/NOTICE.md) lesen. Das Repository enthält keine Herstellerfirmware.

[MIT](LICENSE) · [Lizenzhinweise](licenses/)
