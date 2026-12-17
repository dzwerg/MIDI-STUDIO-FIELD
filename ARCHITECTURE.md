# Architektur und technische Befunde

## Festgelegte Quellen

| Projekt | Ausgangsstand | Verwendung |
| --- | --- | --- |
| [Open Field](https://github.com/LaP0573/open-field/tree/0b68742684577bb3079f52a936a1e540cb945b2f) | `0b68742684577bb3079f52a936a1e540cb945b2f` | MIT. OS 1.7.3, freigegebene Base 79 / 0.52, Loader N2. API aus module/build_r6e_card.h. Der Quellstand enthält bereits unveröffentlichte Änderungen für Base 80. Keine Abhängigkeit davon. |
| [Open XY](https://github.com/etcetc000/open-xy/tree/f10f6bdc397b2766bb02ee68041687fcc478bdd1) | `f10f6bdc397b2766bb02ee68041687fcc478bdd1` | SDK-Werkzeuge unter MIT, geprüfte Blackfin-Toolchain. Nur beim Bauen. |
| [RUN4 FIELD](https://github.com/ha1dcre/run4-ctl/tree/07a2b72c1f53148ff76395505f83646afcf2b0fa/controllers/op1-field) | `07a2b72c1f53148ff76395505f83646afcf2b0fa` | Primäre Architekturvorlage. Adapter v4 unter MIT, inklusive Eingabe- und USB-Schnittstelle. [Anleitung](https://github.com/ha1dcre/run4-ctl/blob/07a2b72c1f53148ff76395505f83646afcf2b0fa/docs/op1-field/README.md). |
| [MIDItracks](https://github.com/hasis/field-packs-releases/tree/f8bddf3cd6d9dac6e5c931e2a05f1b1160c3e132/packs/miditracks) | `f8bddf3cd6d9dac6e5c931e2a05f1b1160c3e132` | MIT. Bedienkonzept, Kanalwahl, Notenaufnahme, Ausgabe und Pack-Metadaten von Version 58. Der Hersteller des Packs veröffentlicht in diesem Repository keine Quellen. |

Die Lizenztexte stehen in [licenses](licenses/). Keine RUN4-SDK-Dateien, App-Oberflächen, Fremdpacks, TE-Assets oder Firmware im Produkt. Änderungen erfolgen ausschließlich in dzwerg/MIDI-STUDIO-FIELD.

## Die primäre Vorlage

Der [Eingabehandler](https://github.com/ha1dcre/run4-ctl/blob/07a2b72c1f53148ff76395505f83646afcf2b0fa/controllers/op1-field/src/controller.cpp#L351-L445) von RUN4 liest bei Tastendruck Shift aus dem Ereignis und einem eigenen Haltezustand. Drop hat ID 11. Die Kombination öffnet eine leere eigene Seite mit `op1f_page_show(card, nullptr, 0)` oder schließt sie mit `op1f_page_close`. Das ist eine normale Open-Field-Karte. Es gibt keine Auswahl eines eingebauten Sequencers.

Die Base bedient die oberste Karte zuerst. Bei `e->mine` gehören die Eingaben deren Seite. Rückgabe 1 übernimmt einen Druck und sichert das zugehörige Loslassen auch nach dem Schließen. `OP1F_SEEN` beobachtet beides und lässt die Taste durch. Die 24 Klaviertasten sind nicht fortlaufend nummeriert. RUN4 übersetzt die Scan-Codes in Indizes 0–23 ab MIDI 53. Die Anschlagstärke kommt aus `record[1]`. Drehwerte liefern 1024 Einheiten pro Rastung, 61–64 sind die vier gedrückten Knöpfe, 54–57 die synthetischen Klicks. Transport liegt auf 33–35. RUN4 übergibt Ereignisse per begrenztem Ringpuffer an den Display-Thread.

Im [Frame-Handler](https://github.com/ha1dcre/run4-ctl/blob/07a2b72c1f53148ff76395505f83646afcf2b0fa/controllers/op1-field/src/controller.cpp#L446) entscheidet `now->page == &card && !now->disk` über die Sitzung. Eine angenommene Öffnungsanfrage allein genügt nicht. Bei Sichtverlust verwirft RUN4 veraltete Eingaben, beendet gehaltene Noten und Knöpfe und schaltet die App zurück. [display.cpp](https://github.com/ha1dcre/run4-ctl/blob/07a2b72c1f53148ff76395505f83646afcf2b0fa/controllers/op1-field/src/display.cpp) zeichnet mit den Base-Funktionen auf die 480 × 224 Pixel große RGB565-Fläche. RUN4 bekommt wesentliche Inhalte vom iOS-Host. Dessen Verbindungs-, Seiten- und SysEx-Protokoll entfällt hier vollständig.

## Eigenständiger Betrieb

Die Workstation führt alle Seiten, Noten, Speicher- und Zeitdaten selbst. Eigener Einstieg über Shift, gehaltenes Blau und einen roten Klick. Der normale Betrieb lässt Shift + Drop unverändert an RUN4. In der eigenen Seite werden auch sonst unbelegte Eingaben konsumiert. Erst die aktive Seite schließen, dann die andere öffnen. Keine Schreibzugriffe auf Tape, Mixer, Synth-Parameter oder fremde Pack-Ordner.

Der [RUN4-Plattformcode](https://github.com/ha1dcre/run4-ctl/blob/07a2b72c1f53148ff76395505f83646afcf2b0fa/controllers/op1-field/src/platform.cpp) prüft den USB-Gerätemodus, die Konfiguration und den Platz im Ausgangsring mit 512 Wörtern Reserve. Er übergibt USB-MIDI-1.0-Pakete an den OS-Ausgang. Dieselbe Sendefunktion nutzt Open Field in `module/build_r4c_door.cpp`. Diese Route erfordert einen USB-Host am anderen Ende. Für direkte Verbindungen mit USB-Peripherie ist ein eigener Host-Sendeweg nachzuweisen. Die BLE-SysEx-Antwort der Base ist an den Thread der anfragenden Verbindung gebunden.

Der [RUN4-Eingangsfilter](https://github.com/ha1dcre/run4-ctl/blob/07a2b72c1f53148ff76395505f83646afcf2b0fa/controllers/op1-field/src/usb_input.cpp) übernimmt ausschließlich seine SysEx-Nachrichten. Das [Profil](https://github.com/ha1dcre/run4-ctl/blob/07a2b72c1f53148ff76395505f83646afcf2b0fa/controllers/op1-field/profile.json) belegt den Parser-Einstieg 0x8fc8e0a8 per Loader-Trampolin. Ein zweiter unbedingter Hook würde kollidieren. Der vorhandene Konfliktschutz bleibt erhalten. Der Betrieb mit RUN4 ist kein Abnahmekriterium. Keine direkten Laufzeit-Patches.

## MIDItracks als Vergleich

Das [Katalogobjekt](https://github.com/LaP0573/open-field/blob/0b68742684577bb3079f52a936a1e540cb945b2f/catalog/packs/miditracks.json) führt zum Release-Repository von hasis. Die geprüfte Datei hat SHA-256 `e2bb285f363875d97de17f8cbe274ff17aee0e2b1513084aec8fd0032e3e53ff`. Der Strukturprüfer zeigt Format 3, Level 7, acht Patch-Einträge, einen Notenbeobachter, eine Tape-Einstellung und 196608 Byte Arbeitsspeicher. Dokumentiert sind Kanal 1–16, Aufnahme eigener und externer Noten sowie die Ausgabewahl. MIDItracks koppelt seine Daten an das Band. Unser Laufwerk, die vier Spuren und die Projektdateien bleiben unabhängig. Kein Import von MIDItracks-Symbolen.

## Prüfbarkeit

Die C++-Musiklogik wird ohne Standardbibliothek gebaut. Ein Host-Test liefert Ereignisse und nimmt die MIDI-Ausgabe entgegen. Erst ein echter OP-1 Field kann den Ablauf vom physischen Taster bis zum MIDI-Empfänger belegen. Ein erfolgreiches Linken genügt dafür nicht.

## Implementierungsstand 0.1

`src/adapter.cpp` organisiert die eigenen Karten-Callbacks. Die Base beobachtet den blauen Druck mit OP1F_SEEN. Ein roter Klick bei Shift und gehaltenem Blau beantragt die leere Seite. Nach vier vergeblichen Frames verfällt der Antrag. Geräterolle, Sichtbarkeit, gültiger Canvas, Disk-Modus und Verfügbarkeit der Master-Stufe werden getrennt geprüft. Das Studio verlässt die Seite bei Ausfall der Stufe oder Übernahme der Anzeige. Die Master-Stufe gibt außerhalb der Sitzung jedes Sample unverändert weiter. Sie zählt die 64er-Blöcke bei 44,1 kHz und nullt während der Sitzung den Stereo-Ausgang. Es werden keine internen Notenfunktionen aufgerufen. Bereits laufendes Tape oder externe Steuersignale können unabhängig weiterlaufen. Vor dem Einstieg den normalen Transport stoppen.

Die Eingabe kopiert Zeit, Wert, Taste und Modifikatoren in einen Ring mit 256 Einträgen. Der kurze kritische Abschnitt nutzt die Base-Maskierung. Die Verarbeitung erfolgt im Frame. Jede Stimme behält Ausgangskanal und Tonhöhe. Der letzte Eigentümer einer Tonhöhe sendet das Ende. Bei Überlauf werden alte Eingaben verworfen und die belegten Kanäle bereinigt. Der Sendeweg puffert 4096 USB-Pakete und hat nach dem Schließen bis zu 1600 ms zum Nachsenden. Eine getrennte Leitung kann keine Freigabe garantieren.

## Laufwerke und USB ab 0.2

Je Spur acht Patterns mit eigenen Längen, Auflösungen und Swing. 960 Ticks je Viertel, 40 je F8, Restakkumulator gegen Rundungsdrift. Der nächste Einsatz berücksichtigt Swing und Microtiming. Jede App-Stimme besitzt ihr Note-Off. Die Base liefert für das Master-Gate 64 Samples je Block. Ereignisse erhalten beim Eingang einen Blockzeitstempel, die Ausgabe erfolgt im Frame.

Die einzige Patchstelle ist der von RUN4 v4 dokumentierte USB-Geräteparser. `marks` lässt sie bei Anwesenheit von RUN4 FIELD frei. Unbelegter Rücksprungbereich bedeutet OUTPUT ONLY. Bei eigenem Filter bleiben SysEx und fremde Kabel beim OS, außerhalb der Sitzung alle Pakete. Keine Verbindung zum RUN4-Protokoll.

## Recorder ab 0.3

Pro Spur 4096 sortierte Ereignisse mit Zeit, Typ und zwei Datenbytes. Pro Millisekunde kommen 2 × BPM Zeiteinheiten hinzu. Ein MIDI-Clock-Puls entspricht 5000 Einheiten. FREE bleibt unabhängig vom Pattern-Raster. Neue Overdub-Events werden im laufenden Durchlauf übersprungen. Loops schließen gehaltene Noten am Ende und öffnen sie am Anfang wieder.

## MIDI-Routing ab 0.3.1

Der USB-Geräteausgang überträgt alle sieben Channel-Voice-Typen und Echtzeitnachrichten. Optionaler OS-Notenweg nach der Schnittstelle des MIT-Packs MIDItracks v58. Getrennte Note-On/Off-Aufrufe mit Kanal 0–15, Tonhöhe und nativem Routingziel. Keine Synth-Aufrufe. Die OS-Einstellung bestimmt die erreichbaren Empfänger. Der Eingang bleibt am USB-Geräteparser. Thru verwaltet Quellkanäle, Originalziel und Pedale pro Spur. Identische zurückgesendete Nachrichten werden mit einem 48-ms-Fenster begrenzt.

## Projekte ab 0.5

`midistudio/msf01a.msf` bis `msf16b.msf`. MSFP v1, Little Endian. Header mit 24 Byte, Kennung, Version und Headergröße (je 16 Bit), Gesamtlänge, Generation, Slot ab 0 und CRC-32 über die Datei mit genulltem CRC-Feld. Nutzdaten in src/files.hpp. Keine Speicherabbilder. Nur belegte Steps erhalten Nutzdaten. Im 2-MiB-Arbeitsbereich der Base liegen Dateipuffer und Staging-Projekt.

Vor dem Speichern beide Namen erneut prüfen. In die inaktive Generation schreiben, zurücklesen, Generation, Prüfsumme, Struktur und Werte prüfen. Die gültige Vorgängerversion bleibt erhalten. Bei DELETE zuerst die ältere Datei entfernen. Über das ABI sind pro Datei bis zu 1 MiB möglich.

## USB-Host ab 0.6

Die [dokumentierte USB-Schnittstelle für OS 1.7.3+0](https://github.com/atticusmas/op1emu/blob/e6994c87f0b3585e68badab5ea9ba60f545893b9/research/knowledge/os/midi-usb.md#L246-L277) liefert die Modus- und Ringzuordnung. Nur Schnittstellenfakten, kein Emulatorcode. Die OS-Funktion midi_out wählt bei Modus 1 den Geräte-Ring und bei Modus 2 den zum Index passenden Host-Ring. Aktiv-Flag, Sender, verfügbarer Platz und Fortschritt des Schreibzählers werden geprüft. Die Firmware verwaltet die Ringe. A ist Gerät oder Hostindex 0, B ausschließlich Hostindex 1. MSFP v2 ergänzt Sync-Maske und vier Busnummern.

## Zweiter Empfangsweg ab 0.6.1

Die [OS-Dispatcher-Schnittstelle](https://github.com/atticusmas/op1emu/blob/e6994c87f0b3585e68badab5ea9ba60f545893b9/research/knowledge/os/midi-usb.md#L69-L70) nach dem OS-Filter erhält Status und Daten über einen Nachrichtenzeiger. Prüfsumme und Sprungstelle stimmen mit den Metadaten von [markers v114](https://github.com/hasis/field-packs-releases/blob/f8bddf3cd6d9dac6e5c931e2a05f1b1160c3e132/packs/markers.pack) überein. Bedingter Loader-Eintrag, bleibt bei markers frei. Getrennte Quellkennung für Thru. Keine Systemmeldungen oder Firmwareaufrufe bei Übernahme. MSFP v3 fügt pro Spur einen Eingangsfilter hinzu.

## 0.10 · Globale Wiedergabe

MSFP v5 hängt zwei Bytes an den v4-Inhalt an. engines enthält Bit 0 für Patterns und Bit 1 für Takes. manualArm aktiviert die gespeicherten Arm-Bits. Andernfalls folgt die Aufnahme der ausgewählten Spur. Bei v1–4 gelten 3 und 1. Keine Änderung der Profile oder der USB-Wörter. In der lokalen Queue liegen separate Herkunftsbytes für ausstehende Sequencer- und Take-Pakete. Beim Abschalten werden nur zurückgehaltene Daten vor der Übergabe an den Treiber entfernt. Eine Note bleibt bestehen, solange eine weitere Stimme sie beansprucht. Bereits dem OS übergebene Pakete kann das Pack nicht zurückziehen.

## 0.10 · Akkordanzeige

MSFP v6 ergänzt nach dem v5-Inhalt 32 Referenztöne als einzelne Bytes, nach Spur und Form sortiert. Erlaubt sind 0 bis 127. Für v1 bis v5 gilt C4 als Referenz. Die hörbare Form bleibt relativ zur gespielten Taste.

## 0.10 · Eingabe, Zustände und Freigabe

Die Tasten 1–8 setzen die Ansicht. SEQ und Tape schalten getrennt die globalen Freigaben. Der Schnitt aus globaler Freigabe und Quellenmaske der Spur steuert Lane und TakePlayer. Mute, Solo und der Ausgangsschalter bestimmen zusätzlich die hörbaren Spuren. Der Transport führt beide Positionen weiter. Beim Abschalten eines Bereichs enden nur dessen Stimmen und ausstehende Wiederholungen. Die Clock kann währenddessen weiterlaufen.

Die Queue jeder USB-Route enthält pro Wort ein Herkunftsbyte mit zwei möglichen Bits je Spur. Bei Rückstau scannt Port::cancelQueued höchstens 4096 Einträge zweimal. Der erste Durchgang markiert verfallene Note-Ons. Der zweite entfernt deren noch nicht nötige Enden und die verworfenen Automationswerte. Bereits an den Treiber übertragene Pedal- und Bend-Zustände bleiben für fällige Rückstellungen berücksichtigt. Bei gleicher Tonhöhe auf demselben Ziel teilen sich mehrere Stimmen einen Anschlag. Jede Stimme gibt ihre ursprüngliche Adresse frei.

STOP schließt die Aufnahme, entfernt wartende Anschläge und beendet die Stimmen. Shift + STOP veranlasst zusätzlich die Kanalrückstellung. Sichtverlust, Verbindungsfehler und Überlauf haben weiterhin einen eigenen Sicherheitsweg. Ausgabepakete entstehen im Frame, der Audiopfad bleibt beim Stummschalten und der Zeitbasis.

SavedState merkt sich Optionen und Bankwahl. Änderungen der Musikdaten setzen ein eigenes Flag. Die Anzeige benötigt weder Serialisierung noch einen Vergleich ganzer Takes. Ein Undo kann das Sternchen deshalb bis zum nächsten SAVE sichtbar lassen. COPY lässt den aktiven Speicherplatz und seinen Änderungszustand bestehen.

Die Hosttests rufen die Kartenfunktionen mit nachgebildeten Geräte-Callbacks auf. Der Layouttest nutzt die 6 × 7-Zeichenzellen der Testumgebung. Nur das echte Gerät kann Lesbarkeit, Bediengefühl, Timing und interne Stille bestätigen.

## UI-Rework 1.0 · Zuordnung und Prüfung vor dem Umbau

| Bereich | Bestand in cf244e9 | Ziel |
|---|---|---|
| Sitzung, Tasten, Clock | adapter.cpp, types.hpp, studio.hpp, transport.inc | Kartenlebenszyklus erhalten, Modus von Ansicht trennen, Quellen pro Spur ableiten |
| Aufnahme, MIDI, Generatoren | record.inc, take.hpp, midi.hpp, routing.inc, harmony.inc | Eigene Spur, explizite Kombination, autonomer ARP, Freigaben bei Wechsel |
| Oberfläche | navigation.inc, display.hpp und View-Dateien | Kontext mit Rückkehr, grafischer Einzelinhalt, Mixer als Übersicht |
| Editor | pattern.hpp, roll.hpp, roll_controls.inc | Gleiche Werkzeuge auf Step- und Take-Daten, Loop je Quelle, Undo |
| Dateien | storage.hpp, files.hpp, projects.inc, midi_files.hpp, smf_read.hpp, smf_write.hpp | Benannte Objekte, Typfilter, verifiziertes Schreiben, alte Projekte lesen |
| DJ | Lane und TakePlayer | Gemeinsame Zeitachse und zuständige Tasten je ausgelöster Gruppe |

**Abgleich der Tasten am 17.12.2026** · [TE, OP-1 field guide Rev. 10, S. 40](https://assets.teenage.engineering/_img/69f248938d433104c4dd1846_original.pdf#page=40), [Open Field Base 79, Eingabe](https://github.com/LaP0573/open-field/blob/0b68742684577bb3079f52a936a1e540cb945b2f/docs/base.md#L743-L779) und [MIDI Buttons, Zuordnung der Soundtasten](https://github.com/hooligan333/open-field-midi-buttons/blob/913e8ad/source/midi_buttons.cpp#L233-L241) stimmen mit der Matrix in types.hpp überein. Quellenprüfung, kein Versuch am Gerät.

| Beschriftung | Key-ID |
|---|---|
| Metronom, Synth, Drum, Tape, Mixer | 1–5 |
| T1–T4 | 6–9 |
| LIFT, DROP, Schere | 10, 11, 12 |
| 1 IN, 2 OUT, 3 LOOP | 45, 46, 47 |
| 4–8 | 16–20 |
| SEQ, REC, PLAY, STOP | 21, 33, 34, 35 |
| Links, rechts, Shift | 36–38 |
| Klick, mechanischer Druck | 54–57, 61–64 |

Es gibt keine drei weiteren Loop-Tasten. Innerhalb von SEQ EDIT und REC EDIT gelten die aufgedruckten Funktionen IN, OUT und LOOP. Mit 4 zurück zur Hauptansicht, dort wählen dieselben drei Tasten LIVE, SEQ und REC. Das vermeidet einen Moduswechsel beim Setzen der Grenzen. Die bisherigen Freigaben im Datenformat begründen keine globale Bedienfunktion mehr.

## UI-Rework · Gemeinsame Piano Roll

Die Ansicht und die Bedienung arbeiten auf einer gemeinsamen Zeitachse. Der Recorder nutzt die sortierten Ereignisse und eine FIFO-Paarung. Der Sequencer adressiert Step und Stimme direkt im aktiven Pattern. Vor der Änderung einer Gruppe prüft pattern_roll.inc die Zielpositionen im vorhandenen Undo-Arbeitsbereich. Eine Kollision, ein voller Step oder eine unzulässige Tonhöhe verwirft den gesamten Entwurf. Die musikalische Quelle bleibt stets die Bank. Die acht Aufnahme- und zwölf Pattern-Zustände verteilen sich auf spur- und bankgebundene Undo-Verläufe. Das Umschalten einer Ansicht verändert keine Zuweisung.

## Benannte Dateien ab UI 1.0

Die Dateischicht in src/named.hpp arbeitet bei geöffnetem Pack in einem einzigen Ordner. Der [Vertrag von Open Field Base 79](https://github.com/LaP0573/open-field/blob/0b68742684577bb3079f52a936a1e540cb945b2f/docs/base.md#files) erlaubt 39 ASCII-Zeichen je Name und 1 MiB je Schreibvorgang. Die USB-Ansicht im Disk-Modus zeigt maximal 64 Dateien je Ordner. Für die eigene Liste erhält op1f_list den 1-MiB-Puffer. Nur die drei sichtbaren Namen verbleiben außerhalb dieses Puffers. Die Liste darf verworfen werden, bevor der Decoder dieselben Bytes verwendet.

Vor Änderungen erneut auflisten und Namen ohne Beachtung der Großschreibung auflösen. Bei Mehrdeutigkeit oder Lesefehlern abbrechen. Die Bestätigung bindet Länge und CRC-32 über alle Bytes einschließlich einer Prüfsumme im Dateikopf. Die Base schreibt atomar. Beim Ersetzen zuerst eine freie Sicherung mit gleichem Dateityp und ~NNN im Namen anlegen und zurücklesen. Das Original beim Umbenennen erst nach überprüfter Kopie und erneuter Prüfung löschen. Projektvorgänger bleiben als eigenständig ladbare Datei erhalten.

## Manueller Transport

src/dj.inc benutzt den nächsten noch offenen Index von Lane oder TakePlayer. Die musikalische Clock friert ein. Beim manuellen Anschlag rückt der vorhandene Cursor um genau einen belegten Step oder eine Zeitgruppe vor. Der Abstand zur nächsten automatischen Position bleibt erhalten. Bei einem Take werden zusätzlich die angebrochenen 125stel eines Ticks übernommen. Der nächste Puls liegt immer in der Zukunft. Die Liste der übersprungenen Note-Offs verhindert, dass ein noch ausstehendes Ende aus dem manuellen Teil eine jüngere Note abschneidet.

ManualKeys verwaltet die Ausgabestimmen jeder physischen Taste. MIDI 1.0 fasst gleiche Tonhöhen auf einem Kanal zusammen. Für einen erneuten Anschlag beendet das Studio die vorherige klingende Stimme und startet sie mit der neuen Velocity, falls ausschließlich DJ-Tasten diese Tonhöhe halten. Die letzte Taste gibt sie endgültig frei. Ein externer Thru-Eigentümer verhindert den Zwischenanschlag.
