# Bekannte Einschränkungen

- [#1](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/1) Die primäre Referenz wurde als RUN4 FIELD identifiziert. Der Quelltext von MIDItracks v58 ist im verlinkten Release-Repository nicht enthalten. Die Analyse nutzt die veröffentlichte Bedienung und die prüfbaren Schnittstellen des MIT-Packs.
- [#2](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/2) Kein realer OP-1-Field-Test. Insbesondere Stille, Rückkehr, Echtzeitverhalten und Koexistenz müssen am Gerät bestätigt werden.
- [#3](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/3) Der USB-Geräteausgang braucht einen Host. USB-Host-Rolle und BLE sind gesondert nachzuweisen. Bei installiertem RUN4 FIELD lässt die bedingte Patch-Tabelle den Eingang bei RUN4. In diesem Fall ist Studio auf Ausgabe beschränkt. Ausgehende Daten werden im Display-Frame übertragen. Der USB-Jitter ist ungemessen.
- Die Unterstützung von OS-Versionen außerhalb des festgelegten Profils ist ungeprüft. Keine anderen Betriebssystemstände voraussetzen.
