# Bauen und Wiederherstellen

## Abhängigkeiten

Für den Blackfin-Build Windows x86-64, Python 3, Git und die in [ARCHITECTURE.md](ARCHITECTURE.md) benannten Stände verwenden. Das Open-Field-Werkzeug baut das Pack ohne Firmware des Geräts. Unter Linux kann der hardwareunabhängige Kern mit g++ getestet werden.

```sh
git clone https://github.com/dzwerg/MIDI-STUDIO-FIELD.git
git clone https://github.com/LaP0573/open-field.git
git -C open-field checkout --detach 0b68742684577bb3079f52a936a1e540cb945b2f
git clone https://github.com/etcetc000/open-xy.git open-field/open-xy
git -C open-field/open-xy checkout --detach f10f6bdc397b2766bb02ee68041687fcc478bdd1
python open-field/open-xy/sdk.py toolchain fetch
cd open-field
python -I tools/build_all.py --out ../upstream-validation
python -I -m unittest discover -s tools/tests
node builder/validate-devmode.mjs
python -I tools/publish_check.py --forms-only docs examples module packs profiles tools
```

Der Compiler-Download wird durch die SDK-Hashes geprüft. Für jeden Lauf von build_all ein neues, leeres Ausgabeverzeichnis angeben. Der Quellstand der Base ist dem veröffentlichten base.pack voraus. Für das Gerät nur den freigegebenen Stand verwenden.

## Gerät

Aktuell keine Freigabe. Gerätedaten vor Tests getrennt sichern. Diese Software setzt ein bereits eingerichtetes und kompatibles Open Field auf OS 1.7.3 voraus. Maßgeblich sind [Anleitung und Risiken](https://github.com/LaP0573/open-field/blob/0b68742684577bb3079f52a936a1e540cb945b2f/docs/guide.md) sowie die [Pack-Anleitung](https://github.com/LaP0573/open-field/blob/0b68742684577bb3079f52a936a1e540cb945b2f/docs/first-pack.md). Keine Firmware im Repository, kein Eingriff in den Bootloader.

Für einen freigegebenen Test nur die einzelne geprüfte Pack-Datei über die Plus-Schaltfläche der Open-Field-Pack-Verwaltung hinzufügen, Änderung am Gerät prüfen, mit T1 bestätigen und den Neustart abwarten. Zum Entfernen ausschließlich dieses Pack abwählen und neu starten. Bei Startproblemen die Hilfetaste mit der Sprechblase beim Einschalten bis zum Startbild halten. Der einmalige Start ohne Packs erlaubt das Entfernen der betroffenen Datei. Projektdateien separat sichern und erhalten.
