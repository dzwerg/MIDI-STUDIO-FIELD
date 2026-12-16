# MIDI STUDIO FIELD

> Der unten beschriebene Stand 0.10.0 ist die Ausgangsversion. Die verbindliche neue Belegung steht im [UI-Auftrag einschließlich §26](LASTENHEFT.md). Sie ist in diesem Dokumentationsschritt noch nicht implementiert.

**DATENZWERG · 0.10.0 · Experimentelles Open-Field-Pack für den OP-1 Field**

Mit MIDI STUDIO FIELD spielst du externe MIDI-Instrumente auf vier Spuren. Klaviatur, Regler, Aufnahme, Sequencer, Piano Roll und Projekte laufen auf dem Field. Das Studio hat keine eigene Klangerzeugung. Die Bedienung erfordert keine Begleit-App.

[Experimentelle Builds](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/workflows/build.yml) enthalten das Pack und die SHA-256-Prüfsumme. Die Geräteabnahme steht aus. Lies vor einem Test [Build und Rückkehr](BUILD.md) sowie die [bekannten Einschränkungen](KNOWN_ISSUES.md).

## Schnellstart

1. **Öffnen.** Auf dem normalen OP-1 die Tape-Wiedergabe und Aufnahmebereitschaft beenden. Shift halten, den blauen Encoder gedrückt halten, den roten Encoder klicken. Beide loslassen. Die gleiche Geste schließt das Studio.
2. **Spielen.** Ein neues Projekt öffnet den Controller mit **SEQ OFF** und **TAKES OFF**. Ein externes Instrument mit passendem MIDI-Kanal verbinden. T1 bis T4 wählen anfangs Kanal 1 bis 4. Auf Seite **1** spielen, mit den Pfeilen die Oktave ändern. Für einen anderen Kanal Shift halten und Blau drehen.
3. **Aufnehmen.** Spur wählen, **REC** drücken, spielen, **STOP** drücken, **PLAY** drücken. Nach der Aufnahme ist der Take freigegeben. Der Sequencer bleibt aus.
4. **Steps setzen.** **2** öffnen, mit Blau einen Step wählen und eine oder mehrere Tasten spielen. Die eigene Taste **SEQ** schaltet die Patterns aller Spuren frei. **Tape** schaltet die Takes. Mit **PLAY** vom Anfang hören.
5. **Speichern.** **STOP**, dann **8**. Mit Blau einen freien Slot wählen, **SAVE** stehen lassen und Rot klicken. **SAVE VERIFIED** bestätigt das Rücklesen. Es gibt keine automatische Speicherung.
6. **Anhalten.** **STOP** beendet Aufnahme und Wiedergabe. **Shift + STOP** löst zusätzlich Panic auf den benutzten Kanälen aus.

**1–8** öffnen Ansichten. **Synth** führt zu den Einstellungen, **Mixer** zur Spurübersicht, die **Sprechblase** zur passenden Hilfe. **Drum** geht zurück oder bricht ab.

## Anleitungen und Entwicklung

- [Vollständige Bedienungsanleitung](CONTROLS.md) mit allen Tasten, Encodern und Aufnahmearten
- [Bauen und Wiederherstellen](BUILD.md) und [Prüfplan](TESTPLAN.md)
- [Aktueller Stand](STATUS.md), [Einschränkungen](KNOWN_ISSUES.md) und [Architektur](ARCHITECTURE.md)
- [Auftrag](LASTENHEFT.md), [Entwicklungsregeln](AGENTS.md), [Übergabe](HANDOVER.md), [Aufgaben](TODO.md) und [Änderungen](CHANGELOG.md)

Inoffizielles Projekt ohne Verbindung zu Teenage Engineering. Open Field verändert die Firmware. Eine fehlgeschlagene Installation kann das Gerät unbrauchbar machen. Vor jedem Test Daten sichern und den [Hinweis von Open Field](https://github.com/LaP0573/open-field/blob/0b68742684577bb3079f52a936a1e540cb945b2f/NOTICE.md) lesen. Das Repository enthält keine Herstellerfirmware.

[MIT](LICENSE) · [Lizenzhinweise](licenses/)
