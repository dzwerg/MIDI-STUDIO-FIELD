# Übergabe · 0.10.0

Vor jedem Arbeitsabschnitt main prüfen. AGENTS.md und den UI-Auftrag am Ende von LASTENHEFT.md beachten.

## F · Softwareprüfung und Testpaket · 0.10.0

feat: finish 0.10.0 controller workflow and verify a four-track panel session (auf 91f1a86). Pack 13 startet nach NEW unmittelbar in LIVE. Der Eingangskanal bleibt bei fehlendem MIDI-Eingang sichtbar. In der CC-Ansicht kann die Akkordauswahl keine ausgeblendeten Noten mehr markieren. Der neue Vier-Spur-Test bedient Tasten und Encoder über die Karten-Callbacks.

Alle 15 Softwarefälle aus §21, die Host-Suite einschließlich panelSession, die Layoutprüfungen und der unabhängige Mido-Rundlauf bestanden. BF707-Doppelbuild identisch, CRC und Produktprüfung bestanden. [Actions für 91f1a86](https://github.com/dzwerg/MIDI-STUDIO-FIELD/actions/runs/49850608420) erfolgreich. Doppelbuild und Prüfsumme siehe STATUS.md. Die Jobs native und blackfin zum Commit prüfen. Bei grünem Lauf keine Wiederholung ohne Änderungen.

**Als Nächstes** · Actions für Pack 13 verfolgen, Prüfsummen vergleichen, das experimentelle Artefakt und den Versions-Tag prüfen. Hardwarefälle separat offen lassen.

Direkter Git-Netzzugriff scheiterte in der Sandbox. GitHub-Connector mit Fast-Forward verwenden. WSL nicht verfügbar. Lokales Zig C++ benötigte -UNDEBUG für aktive Assertions. Der erste Compile-Versuch mit abgeschalteten Assertions scheiterte an Warnungen. Sanitizer über Actions.

Als Nächstes Rückmeldungen zu #2–4 und die Matrix in TESTPLAN.md abgleichen. Zuerst Start, Stille und Rückkehr absichern. Für #4 TX-Anzeige und Messung am Empfänger getrennt festhalten. Keine Geräteinstallation durch Agenten.

Nur 0.3.0-a1 wurde teilweise am OP-1 Field getestet. Gerätefälle #2–4 gemäß TESTPLAN.md offen halten, insbesondere getrennte Recorder-Wiedergabe, vier Spuren, START/STOP/CONTINUE, USB-Trennung und Stille. Kein stabiler Release vor Abnahme.
Beim ersten lokalen Audit fiel gemischte Textkodierung auf. Dokumentation auf UTF-8 korrigiert. Für Python unter Windows explizit UTF-8 verwenden.

Nachtrag E. GitHub-CLI kann mit erlaubtem Netzwerk die Versions-Tags auflisten. Vor dem Anlegen eines experimentellen Tags den SHA von main und beide Actions-Jobs prüfen. Ein direkter Zugriff aus der Netzwerk-Sandbox auf den Tags-Endpunkt scheiterte. Bis 78eb708 bestehen die Tags v0.1.0-alpha.1 und v0.5.0-alpha.1.

Auftraggeber-Nachtrag. Keine Bestandsprojekte vorhanden. Zusätzliche Altprojektversuche überspringen, den vorhandenen Leser und die bisherigen Regressionen beibehalten. Neue Projekte und Bedienung priorisieren. Die Versionsdatei ist src/types.hpp, die numerische Pack-Version steht in recipe.json. Die externen Abhängigkeiten und das Kartenprofil bleiben unverändert.
