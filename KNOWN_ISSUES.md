# Bekannte Einschränkungen

**Das Rework ist experimentell.** Für die neue Bedienung und MIDI-Ausgabe am OP-1 Field fehlt die Abnahme.

- [#1](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/1) Die primäre Referenz wurde als RUN4 FIELD identifiziert. Der Quelltext von MIDItracks v58 ist im verlinkten Release-Repository nicht enthalten. Die Analyse nutzt die veröffentlichte Bedienung und die prüfbaren Schnittstellen des MIT-Packs.
- [#2](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/2) Teilerfolg am OP-1 Field mit 0.3.0-a1, siehe [TESTPLAN.md](TESTPLAN.md). Vier Spuren, isolierte Take-Wiedergabe, Transportausgabe, Stille und Rückkehr bleiben offen.
- [#3](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/3) Der USB-Geräteausgang wurde mit 0.3.0-a1 teilweise getestet. Im Host-Modus sind H1/H2, beide Richtungen und die Zuordnung zu Geräten am Field zu prüfen. OS NOTES nutzt den nativen Notenausgang, die erreichbaren BLE-Ziele sind offen. Bei bereits belegten Eingängen bleibt der vorhandene Konfliktschutz aktiv. Der OS-Dispatcher liegt hinter der Kanalfilterung und möglichen Tape-Startauswertung. Vor der Sitzung Tape stoppen und Aufnahmebereitschaft am Originalgerät lösen. Die OS-Route kann keine vollständige BLE-Clock oder Rückwirkungsfreiheit bei externem Sync garantieren. Ausgehende Daten werden im Display-Frame übertragen. Der USB-Jitter ist ungemessen.
- [#4](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/4) Clock sichtbar, START/STOP auf 0.3.0-a1 nicht beobachtet. Transport ab 0.3.2 voreingestellt auf AUTO. Gerätemessung ausstehend.
- Die Unterstützung von OS-Versionen außerhalb des festgelegten Profils ist ungeprüft. Keine anderen Betriebssystemstände voraussetzen.
- MIDI-Dateien bis 1 MiB, SMF 0/1 mit PPQN oder SMPTE, höchstens 256 Dateispuren und 256 Tempowechsel. PROJECT importiert bis zu vier Kombinationen aus Dateispur und Kanal mit je 4096 Events. Für größere Arrangements einzelne Kanäle übernehmen. Dateinamen haben bis zu 39 ASCII-Zeichen. Für die Liste gemeinsam stehen 1 MiB bereit. Im USB-Disk-Modus zeigt Base 79 nur die ersten 64 Dateien je Ordner. Sicherungen mit ~ und Nummer zählen mit. Tempoänderungen gehen in die Ereigniszeiten ein. Export mit konstantem Tempo, 4/4 und 960 PPQN. Metadaten und SysEx werden nicht originalgetreu übertragen. Projekte als MSFP sichern.

## Hinweise zur Bedienung

- Der Änderungsstern ist bei Musikdaten vorsichtig. Nach Rückgängig oder einer Bearbeitung am Werteanschlag kann er bis zum nächsten Speichern des gesamten Projekts bestehen bleiben. COPY ändert die aktive Datei nicht.
- Historische MSFP-Wiedergabeschalter sind in den Einzelmodi wirkungslos. PERFORMANCE nutzt die Quellenkonfiguration der Spuren. Vor einem Formatwechsel Sicherung anlegen.
- Das Abschalten verwirft wartende Ereignisse im Pack. Bereits vom USB-Treiber übernommene Daten lassen sich nicht zurückziehen. Bei Kabelverlust muss der Empfänger offene Noten selbst beenden. Panic kann fremde Stimmen auf dem gleichen MIDI-Kanal treffen.
