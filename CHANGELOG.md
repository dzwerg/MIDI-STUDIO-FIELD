# Änderungen

## 2026-12-16 · Phase 0

**docs: anchor the autonomous controller in RUN4 FIELD and pin upstream revisions**

- Vollständigen Auftrag mit korrigierter Primärreferenz übernommen. Aktivierung, Display, Eingabepfad, Sitzungsende und USB-Konflikt aus RUN4 FIELD v4 dokumentiert.
- Open Field und Open XY festgelegt, den Referenzbuild geprüft und die Aussagekraft des MIDItracks-Releases abgegrenzt.
- Prüfplan, Entwicklungsregeln und Lizenzen angelegt. Kein eigener Gerätebuild in diesem Schritt.

## 2026-12-16 · 0.1.0-a1

**feat: own the Field page, play four MIDI channels and verify native packs on every push**

- Native Open-Field-Karte mit exklusiver Eingabe, eigenem Display und reversibler Stummschaltung. Vier Kanäle, Keyboard, CC, Sustain, Bend und Notenverwaltung.
- Reproduzierbaren BF707-Doppelbuild, dokumentierte Bedienung, Host-Grenztests und automatische Prüfungen im öffentlichen Repository eingerichtet. Keine Geräteabnahme.

## 2026-12-16 · 0.2.0-a1

**feat: sequence four polyphonic tracks and route USB clock alongside RUN4 FIELD**

- Vier Pattern-Laufwerke, polyphone Eingabe, individuelle Längen, Gate, Tie, Swing, Microtiming, Zufall, Wiederholungen und CC. Undo/Redo und Zwischenablage.
- Master/Slave und getrennte Transport-Schalter, bedingter USB-Parser, Koexistenzregel und Tests. Die reale Abnahme bleibt offen.

## 2026-12-16 · 0.3.0-a1

**feat: record timestamped MIDI takes with overdub, loop and reserved note releases**

- Eigene Takes mit 4096 Events je Spur, lokal und USB. Reserve für Freigaben, Loop-Grenzen, Quantisierung und Overdub. Tests für Originalabstände und Transposition.

## 2026-12-16 · 0.3.1-a1

**feat: add per-track MIDI routing, learn, splits and optional OS note output**

- Routing-Ansicht und MIDI-Monitor, Ein- und Ausgangswahl, Thru mit Echofilter, Learn, Split und Layer. Experimenteller OS-Notenausgang.
- Hardwarebericht 0.3.0-a1, geänderte Priorität, neue Wiedergabequellen im Auftrag und separate Machbarkeitsstudien in FUTURE.md.

## 2026-12-16 · 0.3.2-a1

**feat: switch pattern and take playback independently and follow clock for transport by default**

- Ocker + T schaltet SEQ, Rot + T REC. Status je Spur, unabhängiges Löschen von Pattern und Take. Wechsel unter laufendem Transport.
- AUTO für Transport Out, weiterhin manuelles ON/OFF. Settings zeigt das letzte gesendete Transportkommando. Hardware-Beobachtung in #4.

## 2026-12-16 · 0.4.0-a1

**feat: edit recorded notes and automation with a native piano roll and take history**

- Piano Roll mit CC-Ansicht, Zoom, Gruppenauswahl, Akkordbearbeitung, Quantisierung und spurübergreifender Zwischenablage.
- Acht Rückgängig-Schritte für Takes einschließlich Aufnahme und Löschen. Pedal und Bend am Take-Ende freigeben.

## 2026-12-16 · 0.5.0-a1

**feat: persist complete four-track projects with versioned A/B recovery and verified saves**

- Projects auf Taste 8. 16 Slots, zwölfstellige Namen, zwei Generationen mit CRC-32, Rücklesen und Schutz gegen unbekannte Formate.
- Alle vier Quellen, Tracks, Patterns, Takes und Einstellungen gespeichert. 2 MiB Arbeitsspeicher über die Base, weder Tape- noch Mixerzugriffe.

## 2026-12-16 · 0.6.0-a1

**feat: route USB MIDI across device and two host endpoints with independent queues**

- USB-Geräterolle und Host-Rolle mit H1/H2. Auswahl je Spur, getrennte Puffer und gemeinsames Sync-Ziel A, B oder A+B. Quellkennung des USB-Empfangs bleibt beim Durchreichen erhalten.
- MSFP v2 speichert Spur-Busse und Sync-Ziel. Projekte aus v1 bleiben lesbar.

## 2026-12-16 · 0.6.1-a1

**feat: capture OS-dispatched channel messages alongside direct USB input**

- Zusätzlicher bedingter OS-Eingang. Filter ALL/USB/OS pro Spur, Status im MIDI-Monitor und separate Freigaben gleicher Töne. Quellwahl in MSFP v3.

## 2026-12-16 · 0.7.0-a1

**feat: add four arpeggiators and recordable chord shapes to live and step entry**

- Eigene Seiten 5 und 6 mit vier Arpeggiatoren, Akkordlernen, frei editierbaren Formen und Hold. Akkordübernahme in Steps und Aufnahme der erzeugten MIDI-Noten.
- MSFP v4 hält Arpeggiator-Optionen und acht Akkordformen je Spur.

## 2026-12-16 · 0.8.0-a1

**feat: import and render standard MIDI files with independent interoperability tests**

- MIDI Files in Projects mit vollständigem SMF-Import oder gezieltem Kanalimport als Take. SMF 0/1 für Takes, Pattern oder Mix.
- Unabhängige Interoperabilitätstests mit Mido im Ubuntu-Job. YAML-Block für die pip-Option `--only-binary` korrigiert.

## 2026-12-16 · 0.9.0-a1

**fix: isolate track releases and sustain across simultaneous playback and recording**

- Mute, Solo und Enable lassen weiter hörbare Spuren samt Live-Tasten, Sequencer, Recorder, Thru und Arpeggiator laufen. Stop bleibt global.
- Getrennte Haltepedale für gemeinsam benutzte Ziele, Freigabe für CC64-Automation und Vier-Spur-Lasttest.

## 2026-12-16 · 0.9.1-a1

**fix: preserve clock phase and recover transport stop after queue saturation**

- CONTINUE nach externer Clock holt keine alten Pulse nach. Bei Clock-Ausfall endet ein lokal gestarteter Transport mit STOP.
- Bei Überlauf während Panic wird ein verworfenes STOP vor den Kanal-Resets nachgereicht. Regressionstests in tests/playback.inc.

## 2026-12-16 · 0.9.2-a1

**fix: recheck damaged project copies and reserve hidden MIDI filenames**

- SAVE und DELETE vergleichen beschädigte Generationen einschließlich CRC-Feld vor dem Schreiben erneut. Fehlender Dateispeicher hebt die Bestätigung auf.
- Die Exportnamensuche berücksichtigt die gesamte gelieferte Dateiliste. Der Browser zeigt weiterhin bis zu 128 Namen. Bestehende Dateien bleiben durch die letzte Leseprüfung geschützt.

## 2026-12-16 · 0.9.3-a1

**fix: initialize first continue after boot and project changes**

- Erstes CONTINUE nach Start oder Projektwechsel sendet FB und initialisiert den ersten Step samt Microtiming. Bei unveränderter Clock-Quelle läuft die Wiedergabe weiter.
- Regressionstest für beide Startzustände und Abnahmematrix für Abschnitt 23 ergänzt.

### Prüfnachweis 0.9.3-a1 · 16.12.2026

**docs: record verified 0.9.3 build and pending OP-1 Field acceptance**

- [2bb4165](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49802639879) bestand beide Actions-Jobs. Die lokale und die in CI erzeugte Pack-Datei haben dieselbe SHA-256. Geräteabnahme offen.

## 0.10.0 · Phase A

**docs: map Field controls and plan the 0.10.0 usability work**

- Pflichtenheft übernommen. Globales Schalten, Projektstart, Aufnahme, Hilfe und Panic als Bedienkonflikte erfasst. Matrix für die belegten OP-1-Tasten entworfen. Laufzeit unverändert.

## 0.10.0-a1 · B · Engine-Isolation

**feat: isolate global sequencer and take playback with controller defaults**

Neue Projekte öffnen als Controller. SEQ und Tape schalten Wiedergabe unabhängig von der Seite. Das Ausschalten verwirft ausstehende Anschläge und erhält gemeinsam gehaltene Noten. STOP beendet den Transport, Shift + STOP löst Panic aus. MSFP v5 speichert beide Schalter und die automatische oder manuelle Spurwahl. v1–4 behalten beide globalen Quellen und ihre manuellen Aufnahmespuren.

## 0.10.0-a2 · C · Status und Navigation

**feat: show global status, track matrix, contextual controls and unsaved edits**

Gemeinsame Kopfzeile mit Port, Clock, Transport, Quellen, Arm und Änderungsstern. Mixer öffnet vier Spurzeilen, Drum kehrt zurück. Die Sprechblase erklärt die aktuelle Ansicht einschließlich der MIDI-Unterseiten.

**fix: preserve Ink type in track overview under GCC**

Ubuntu-GCC beanstandete eine Typmischung im Farbwert für den Mixer. Korrektur ohne Änderungen der Pack-Bytes oder der Warnstufen.

## 0.10.0-a3 · D1 · Live, Step, Recorder und Arp

**feat: separate play controls from setup and guard replace recording**

Synth öffnet Setup, Drum führt zurück. Der Step-Editor zeigt bis zu 16 Tonhöhen. Pattern, Timing und CC haben eigene Seiten. Der Recorder unterscheidet automatische und manuelle Spurwahl. REPLACE fragt vor dem Ersetzen belegter Takes nach.

## 0.10.0-a4 · D2 · Editor, Akkorde und Routing

**feat: expose edit tools, chord learning and channel routing directly**

EDIT TOOLS bündelt Auswahl, CC, Raster, Zoom, Zwischenablage und Verlauf. LEARN zeigt Grundton und gespeicherte Noten. MSFP v6 sichert je Form den Referenzton. MIDI öffnet immer mit Eingangs- und Ausgangskanal, Thru und Port.

## 0.10.0-a5 · D3 · Projekte und Bestätigungen

**feat: warn before losing edits and streamline safe saves and recovery**

Freie Ziele und neue Exporte benötigen nur einen Klick. Vor Überschreiben, Löschen oder dem Verlust ungesicherter Änderungen nennt das Display die Aktion und das Ziel. RECOVER lädt die intakte Generation abseits des beschädigten Slots. Pattern und Akkordformen erhalten einen Ersetzungsschutz.

## 0.10.0-a6 · D4 · USB-Stau und Clock-Wechsel

**fix: retire queued playback by track and preserve independent clock and releases**

Bei einer blockierten Verbindung verwirft das Abschalten jetzt auch pro Spur vorgemerkte Pattern- und Take-Ereignisse. Maßgeblich für die Freigabe von Sustain und Pitch Bend sind bereits übermittelte Werte. STOP entfernt ungesendete Anschläge. Der Wechsel zwischen interner und externer Clock erhält Transportposition und aktive Stimmen.

## 0.10.0-a7 · D5 · Anzeige und Bedienkontext

**fix: clarify controller state and isolate edit commands with display regression tests**

LIVE zeigt CONTROLLER im passiven Grundzustand. Die Spurfelder berücksichtigen die globalen Schalter. Der Mixer zeigt die gespeicherte Freigabe. PLAY und REC funktionieren auch aus der Hilfe. Shift + Lift und Shift + Drop ändern nur im passenden Editor den Verlauf. Dialoge verdecken den Hintergrund vollständig.

## 0.10.0-a7 · E · Anleitung und Schnellstart

**docs: publish 0.10 quick start and complete German operating guide**

README enthält den Schnellstart. CONTROLS beschreibt alle acht Bereiche, globale Schalter, Mixer, Clock, Hilfe, Sicherung und Wiederherstellung. Das Actions-Artefakt soll alle Markdown-Verweise auch offline enthalten.

## 0.10.0 · F · Softwareprüfung und Testpaket

**feat: finish 0.10.0 controller workflow and verify a four-track panel session**

Pack 13 startet nach NEW unmittelbar in LIVE. Der Eingangskanal bleibt bei fehlendem MIDI-Eingang sichtbar. In der CC-Ansicht kann die Akkordauswahl keine ausgeblendeten Noten mehr markieren. Der neue Vier-Spur-Test bedient Tasten und Encoder über die Karten-Callbacks.

## 0.10.0 · Prüfergebnisse und Wechseltest

**test: stress STOP and project saves across 96000 panel actions**

[0957b29](https://github.com/dzwerg/MIDI-STUDIO-FIELD/commit/0957b2912a5f66355c0638e4336c283e26dd31c7) bestand beide Actions-Jobs. Die Pack-Prüfsummen aus lokalem Doppelbuild und CI stimmen überein. Das heruntergeladene Archiv enthält alle 20 erwarteten Dateien. Der zusätzliche Wechseltest mit neuen Projekten prüft STOP, USB-Stau und Speicherkonsistenz. Keine Änderungen am Produktcode. Die Geräteabnahme bleibt offen.

## 2026-12-17 · Rework 1.0 · Auftrag

**docs: adopt the binding UI rework and verify the shared loop keys**

Auftrag einschließlich §26 übernommen, widersprüchliche Vorgaben für die weitere Arbeit aufgehoben und Zuständigkeiten im Bestand geprüft. Das Handbuch und die Key-Matrix belegen die Doppelbelegung von 1–3. cf244e9 bestand CI nach einem HTTP-504-Fehler im ersten Download. Produktcode unverändert.

## 1.0.0-a1 · Modus und Spur

**feat: isolate playback and generators by mode and track**

1, 2, 3, 5 und 6 spielen unmittelbar LIVE, SEQ, REC, ARP und CHORD. 7 kombiniert explizite Spureinstellungen. Moduswechsel geben Noten und HOLD frei. T1–T4 wählen die Spur. Die früheren globalen Schalter haben keine Wirkung.

tests/engines.inc prüft alte Schalterwerte, Moduswechsel, PLAY, HOLD, Quellenbesitz und T1–T4. 96.000 Bedienaktionen mit 1.558 Anschlägen und 320 geprüften STOP- und Speicherpunkten bestanden.

## 1.0.0-a2 · Projekt und Bereichsgrenzen

**feat: persist per-track recording, chord voicings and loop ranges in MSFP 7**

MSFP 7 sichert Aufnahmeart, Taktzahl und Quantisierung je Spur, Umkehrung, Oktave, Transposition und Velocity je Akkord sowie Loop-Positionen je Pattern und Aufnahme. Abspiel- und Aufnahme-Engines verwenden halboffene Bereiche. Der Anschluss an die neuen Ansichten folgt.

tests/ranges.inc prüft Bereichswiedergabe, einmaligen Durchlauf, Aufnahme über die Grenze, Umkehrung, Rücklesen und Ablehnung ungültiger Grenzen. Ältere MSFP-Leser übernehmen die Aufnahmewerte für alle vier Spuren. Der v6-Test prüft die frühere Dateilänge separat.

## 1.0.0-a3 · Hauptansichten und Navigation

**feat: focus the display on one track and replace modifier gestures with contextual controls**

LIVE, SEQ, REC, ARP, CHORD und PERFORMANCE haben Einzelansichten. REC zeigt offene und abgeschlossene Noten in der Piano Roll. 4, Shift + 4 und Shift + 8 steuern den Kontext. Nur der Mixer zeigt vier Spuren. Gedrücktes Drehen, Synth und Drum als Menütasten sowie Zeitlimits für Bestätigungen entfallen.

Hostprüfung mit 3.003 Anschlägen in 96.000 Bedienaktionen. tests/interface.inc prüft Grenzen, Kollisionen und sichtbare Regler, tests/navigation.inc Rückkehr, T1–T4 und Akkordumkehrungen. Zwei lokale Übersichtsbilder aus den Zeichenaufrufen mit Ersatzschrift gesichtet. Kein Gerätebild.

## 1.0.0-a4 · Piano Roll für Aufnahmen

**feat: edit recorder notes with marked groups, split and original loop keys**

REC EDIT verwendet die Belegung aus §26.4 einschließlich Vorhören, Markierungen, Bereichen, Schere, LIFT, DROP, IN, OUT und LOOP. Die begrenzten Undo-Speicher trennen Spur und Pattern. Die SHIFT-Werkzeuge ändern Raster, Zoom, Transposition und CC.

tests/roll.inc und tests/ranges.inc prüfen unter anderem Split in Note-Off und neuen Anschlag am selben Zeitpunkt, Gruppentransposition, 4.096 Events, Stimmenende nach 180 ms, Spurwechsel, Loop und unveränderte Daten bei unmarkierter Cursorfahrt. 3.016 Anschläge und 320 STOP-Kontrollen im gemischten Bedienversuch.

## 1.0.0-a5 · Piano Roll für Sequencer-Patterns

**feat: edit sequencer voices directly in the shared piano roll**

SEQ EDIT und REC EDIT nutzen dieselbe Ansicht, Tasten und Werkzeuge. Die Pattern-Bearbeitung in src/pattern_roll.inc schreibt direkt in den aktiven Speicher. Stimmenreihenfolge und Step-Einstellungen bleiben bei Tonhöhen-, Längen- und Velocity-Änderungen erhalten.

tests/roll.inc prüft direkte Wiedergabe, atomare Zurückweisung einer Kollision, Akkord und Bereich, Teilen, CC, Loop, Undo je Bank und unveränderte Aufnahme. 3.033 Anschläge im gemischten Bedienversuch. Die Abnahme am Gerät bleibt offen.

## 1.0.0-a6 · Einzeldateien und MIDI-Konvertierung

**feat: serialize native presets and banks and convert individual MIDI patterns**

Die neue Dateischicht für .seq, .sqb, .chd, .chb, .arp und .ctl verwendet die bestehenden Projektfelder, Typprüfung und CRC. Sie lädt zunächst in den Arbeitsspeicher für Dateien und übernimmt nur die angeforderten Daten. Der MIDI-Renderer kann ein vollständiges Pattern exportieren. Der Import erfasst Einschränkungen bei Zeit, Länge, Stimmen, CC und anderen Daten. Der Anschluss an die Bedienoberfläche ist noch offen.

tests/objects.inc prüft sechs Dateitypen, falsche Typen, Prüfsummen, Wertebereiche, Spur- und Bankgrenzen sowie SMF mit Akkord und CC in beiden Richtungen. Der Fehlertest deckt auch zu lange und ungenau darstellbare Inhalte ab.

## 1.0.0-a7 · Sichere Dateioperationen

**feat: verify named file transactions and preserve recovery copies**

Die Dateischicht liest den gemeinsamen Ordner nach Endungen, prüft Namenskonflikte und bindet Änderungen an den geprüften Dateiinhalt. Vor Ersetzen erzeugt sie eine geprüfte Sicherung. Umbenennen kopiert zuerst und entfernt das unveränderte Original nach dem Rücklesen. Die Anbindung an die Bedienoberfläche ist der nächste Schritt.

tests/named.inc prüft 163 passende MIDI-Dateien, Pfadgrenzen, Doppelnamen, Fehler beim Lesen, Schreiben, Rücklesen und Löschen sowie Zugriff auf eine intakte Sicherung. Geprüft wurde die simulierte Schnittstelle. Das Dateisystem am Gerät ist offen.

## 1.0.0-a8 · Gemeinsamer Dateibrowser

**feat: connect context browsers and named projects to all eight file types**

8 und Shift + 8 öffnen denselben Browser mit passenden Dateien. Namen, Einzelobjekte und Bänke, bestätigte Aktionen, Projektsicherungen, alte A/B-Lesedaten und MIDI-Import mit Verlustanzeige sind angeschlossen. REC speichert eine Aufnahme und exportiert wahlweise alle vier Spuren. Setup trennt MIDI-Dateioptionen von der musikalischen Bedienung.

tests/browser.inc prüft die acht Endungen über simulierte Tasten und Encoder. Hinzu kommen A/B-Rettung, Format 0 und 1, Spurisolation, direkte Wiedergabe und Bearbeitung, Projektvorgänger, Fehlerschutz und Layout. Der Blackfin-Build enthält jetzt den Browser. Kein Gerätetest.

## 1.0.0-a9 · DJ und Casio-Modus

**feat: pause transport for polyphonic manual triggering and resume in time**

In SEQ und REC einschließlich EDIT schaltet ein zweites PLAY in DJ. Jede Taste erhält einen eigenen Akkord mit gespeicherter Velocity. Der Cursor folgt den Anschlägen und überspringt reine Pausen. PLAY setzt phasenrichtig fort. STOP gibt die Stimmen frei und verlässt DJ. Automatik und DJ teilen sich den Positionszeiger.

tests/dj.inc prüft Pausen, Ratchets, Notenüberlappungen, Velocity, 24 Tasten mit je 128 Tonhöhen, kurze Tastenfolgen, Bereichsgrenzen, Enden, USB-Stau, FC, FB, F8 und Rückkehr zu normaler Eingabe. Gemessen wurde ausschließlich im Hostmodell.

## 1.0.0-a10 · Anzeigen und Bedienkontext

**fix: follow the visible take and show pattern activity in the mixer**

Das kleine Raster im Mixer zeigt das aktive Pattern und die Wiedergabeposition. Kanal und Port bleiben in SETUP. Im Recorder folgt die Tonlage dem sichtbaren Zeitbereich. Ein Wechsel aus SEQ EDIT stellt das richtige Zeitraster der Aufnahmespur wieder her.

tests/session.inc prüft bei 96.000 Bedienaktionen auch 48.000 Layouts auf Textüberlappung. 2.996 Anschläge und 320 STOP- und Speicherkontrollen bestanden im Hostmodell. tests/interface.inc und tests/navigation.inc prüfen C2 bis C8, die Mixerbeschriftungen und den Rasterwechsel. Der DJ-Build des Vorgängers bestand beide Actions-Jobs.

## 1.0.0-a10 · MIDI-Austausch über den Browser

**test: cross-read the exported browser files with Mido**

Mido liest die über SAVE, EXPORT MID und ALL TAKES ausgegebenen Bytes unabhängig vom Studio. Die neue Prüfung ergänzt den direkten Dateiformattest. Das Pack bleibt unverändert bei Version 23.

tests/browser.inc und tools/interop.py prüfen den untransponierten Take, den Einzel-Export mit Transposition, vier Spuren mit Tempotrack und einen vollständigen Pattern-Durchlauf trotz engerer Loop-Grenzen. Noten, Note-Off-Velocity, CC, Kanäle, Zeitpunkte und Dateilänge stimmen überein. Nach Neustart liest das Studio den eigenen Mehrspurexport. Host und Mido sind lokal bestanden. Den erfolgreichen Doppelbuild von 63177af ohne Quelländerung weiterverwenden.

## 1.0.0-a11 · Aufnahmeschutz

**fix: protect armed takes and keep recorder playback on its original track**

PERFORMANCE prüft Aufnahmeart, Loop-Länge und Ersetzungsbestätigung für jede scharfe Spur vor der ersten Änderung. Beim Spurwechsel in REC bleiben Aufnahme und Wiedergabe an die ursprüngliche Spur gebunden. Die Step-Eingabe folgt der aktiven Spur. Behebt #5.

## 1.0.0-a12 · Transport und Navigation

**fix: preserve note ownership on transport changes and external record start**

Alte Note-Offs verkürzen wiederholte Töne nach einem Wiedereinstieg nicht mehr. Ein empfangenes START unmittelbar nach REC vor dem ersten externen Puls erhält die Aufnahme. T1–T4 beenden bei laufender Step-Eingabe die bisherige automatische Wiedergabe. Behebt #6.

## 1.0.0-a13 · REC EDIT und Mehrfachauswahl

**fix: preserve note selection and MIDI data in recorder edits**

Bei gleichem Zeitpunkt erhält die passende Note Vorrang vor anderen Ereignissen. Die Änderung von Notenlänge oder Velocity lässt Controller und Program Change in gemischten Auswahlen unverändert. Nach einer Aufnahme hinter Mixer, Clock oder Dateibrowser wird die Auswahl verworfen und die Zuordnung von Anschlag und Ende erneuert. Korrektur zu #7.
