# Nächste Aufgaben

0.10.0 ist als experimenteller Stand softwareseitig geprüft. Der [Prüfplan](TESTPLAN.md) trennt Softwareergebnisse, Geräteversuch und Freigabe. Die folgenden Aufgaben benötigen einen OP-1 Field oder einen Bericht vom Gerät.

1. **P0 · Stille und Rückkehr** – [#2](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/2). Sicherung und Testaufbau dokumentieren. Vom normalen OP-1 aus öffnen, bei gehaltenen Tönen, Pedal und Bend verlassen. Interne Stille, Rückkehr zum vorherigen Zustand und Freigaben messen.
2. **P0 · Transport und Isolation** – [#4](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/4). Mit neuem Projekt auf T3 ohne SEQ aufnehmen und abspielen. Vier Kanäle parallel, SEQ und Tape einzeln schalten. Am Empfänger FA, FB, FC und 24 F8 je Viertel nachweisen. STOP und Shift + STOP getrennt protokollieren.
3. **P1 · Bedienversuch** – Die zwölf Aufgaben in TESTPLAN.md ohne vorbereitende Tastenerklärung durchführen. Lesbarkeit, Bedienfehler, Bestätigungen, Abbruch, Speicherstand nach Neustart und MIDI-Dateien prüfen.
4. **P1 · MIDI-Verbindungen** – [#3](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/3). USB-Gerät, H1/H2, Eingänge, OS NOTES, tatsächlich erreichbare BLE-Wege, Trennung, Wiederkehr, Latenz und Jitter untersuchen.
5. **P2 · Freigabe** – Alle 19 ursprünglichen Kriterien einzeln abnehmen. Nur nach Freigabe ein stabiles Release aus dem geprüften Commit mit SHA-256 veröffentlichen.

Bestehenden Konfliktschutz erhalten. Keine weiteren RUN4- oder zusätzlichen Altprojektversuche. Die Quellenfrage [#1](https://github.com/dzwerg/MIDI-STUDIO-FIELD/issues/1) bleibt separat. Neue musikalische Funktionen liegen außerhalb des UI-Auftrags. Ideen stehen in [FUTURE.md](FUTURE.md).
