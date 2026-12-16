# Bekannte Einschränkungen

- [#1](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/1) Die primäre Referenz wurde als RUN4 FIELD identifiziert. Der Quelltext von MIDItracks v58 ist im verlinkten Release-Repository nicht enthalten. Die Analyse nutzt die veröffentlichte Bedienung und die prüfbaren Schnittstellen des MIT-Packs.
- [#2](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/2) Teilerfolg am OP-1 Field mit 0.3.0-a1, siehe [TESTPLAN.md](TESTPLAN.md). Vier Spuren, isolierte Take-Wiedergabe, Transportausgabe, Stille und Rückkehr bleiben offen.
- [#3](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/3) Der USB-Geräteausgang wurde mit 0.3.0-a1 teilweise getestet. Im Host-Modus sind H1/H2, beide Richtungen und die Zuordnung zu Geräten am Field zu prüfen. OS NOTES nutzt den nativen Notenausgang, die erreichbaren BLE-Ziele sind offen. Bei installiertem RUN4 FIELD lässt die bedingte Patch-Tabelle den Eingang bei RUN4. In diesem Fall ist Studio auf Ausgabe beschränkt. Ausgehende Daten werden im Display-Frame übertragen. Der USB-Jitter ist ungemessen.
- [#4](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/4) Clock sichtbar, START/STOP auf 0.3.0-a1 nicht beobachtet. Transport ab 0.3.2 voreingestellt auf AUTO. Gerätemessung ausstehend.
- Die Unterstützung von OS-Versionen außerhalb des festgelegten Profils ist ungeprüft. Keine anderen Betriebssystemstände voraussetzen.
