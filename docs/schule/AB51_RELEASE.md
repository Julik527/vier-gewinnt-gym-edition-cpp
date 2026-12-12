# AB51 – versionierter Schul-Release

Die Pflichtkonsole bleibt getrennt von V9.0. Es wird keine Endfreigabe vorgetäuscht. GitHub Releases waren beim Ausgangsaudit leer; vorhandene Tags konnten nicht zuverlässig aufgelistet werden.

## Kandidat und Freigabe

1. PR prüfen und erst nach erfolgreicher CI in main übernehmen. Änderungen der Pflichtfunktionen bis zum Feature Freeze am 28.01.2027 abschließen.
2. Saubere Arbeitskopie auf main: `git status --short`, `git rev-parse HEAD`, `git tag --list`. Den exakt vorgeführten Commit notieren.
3. `python scripts/package-school-console.py` und `python scripts/package-school-console.py --verify` ausführen. ZIP entpacken und unabhängig bauen/testen. Keine persönlichen Spielstände veröffentlichen.
4. Manuelle K01–K18, Handout-Druck, Folienlesbarkeit und Generalprobe dokumentieren. CI-Links desselben Commit zuordnen.
5. Über GitHub Releases einen Entwurf erstellen. Für einen vorläufigen Stand ggf. einen klar gekennzeichneten Tag (z. B. `v0.9-school-rc1`) anlegen. Den endgültigen Tag `v1.0-school` erst nach erfüllten Kriterien verwenden. Vorhandene Tags niemals verschieben.
6. Geprüftes Quellcode-ZIP und die zugehörige .sha256-Datei anhängen, Commit, Testumfang und offene Grenzen in den Release Notes nennen. Abschlussunterlagen getrennt bereitstellen; optionale GUI nicht als Pflichtkonsole kennzeichnen.

## Release-Notes-Vorlage

Version / Commit / Datum / CI-Links / ZIP-SHA256 / persönlich getestete Umgebung / durchgeführte Prüffälle / bekannte Einschränkungen / Handout- und Präsentationsversion / Freigabestatus.

Der Release-Entwurf wird erst nach realer Kontrolle veröffentlicht. Diese Anleitung ist kein veröffentlichter GitHub Release.

Die Abschlussunterlagen werden mit `python scripts/export-ab51.py` aus den aktuellen Quellen als PPTX/PDF erzeugt und im Dokumentenworkflow als Prüffassung hochgeladen. Die strukturelle Kontrolle ersetzt nicht die Prüfung am Beamer und im Ausdruck.
