# JK AXIS | Projekt-Lernpfad

**Ziel:** Die vorhandene Software eigenständig erklären, gezielt ändern und testen können. 28 Einheiten, als Vorschlag 25–40 Minuten pro Tag. Schulische Pflicht-Konsole vor optionaler Grafik. Kein bestätigter Lernabschluss.

Als Einstieg: [Code-Kompass](CODE_KOMPASS.md) mit Aufrufketten und kurzen Selbsttests.

## Lernmethode

1. 5–8 Minuten: einen kleinen Codeabschnitt lesen und Begriffe klären.
2. 5 Minuten: ohne Vorlage Zweck, Parameter, Rückgabewert und Zustandsänderung erklären.
3. 10–20 Minuten: Ausgabe vorhersagen, kleine Änderung selbst schreiben, Test ausführen.
4. 5 Minuten: Fehler analysieren; Ergebnis, Commit und KI-Hilfe notieren.

Wiederholung nach einem, drei, sieben und vierzehn Tagen. Rot = Erklärung nötig; Gelb = mit Hilfe; Grün = neue Variante selbst gelöst und getestet. Bei Zeitmangel eine kurze Wiederholung statt einer weiteren großen Einheit. Für Experimente einen eigenen lokalen Branch verwenden; main und Abgabe nicht ungeprüft verändern.

## Woche 1 – C++ und Spielregeln

| Tag | Quellcode | Eigene Aufgabe / messbarer Nachweis |
|---|---|---|
| 1 | [main.cpp](../../src/main.cpp) | Game-Objekt, run und try/catch erklären; Exitcode vorhersagen |
| 2 | [Player.h](../../include/Player.h) | Attribute und Objekt erklären; zwei Spieler selbst anlegen |
| 3 | [Board.h](../../include/Board.h) | private/public, Konstruktor, Getter, const und Referenz erklären |
| 4 | [Board.cpp](../../src/Board.cpp) | Spielfeldgrößen 2/3/4 Spieler aus Code herleiten |
| 5 | [Board.cpp](../../src/Board.cpp) | nextFreeRow/drop: gültigen und ungültigen Zug von Hand verfolgen |
| 6 | [Board.cpp](../../src/Board.cpp) | Vier Gewinnachsen zeichnen; hasWon und countDirection erläutern |
| 7 | [board_tests.cpp](../../tests/board_tests.cpp) | Eigenen Test für volle Spalte oder Diagonale schreiben; Wochenabruf |

## Woche 2 – Programmablauf und Dateien

| Tag | Quellcode | Eigene Aufgabe / messbarer Nachweis |
|---|---|---|
| 8 | [Game.h](../../include/Game.h), [Game.cpp](../../src/Game.cpp) | Zustandsvariablen und Hauptmenü als PAP darstellen |
| 9 | [Game.cpp](../../src/Game.cpp) | Spieleranlage und Namensprüfung mit Randfällen erklären |
| 10 | [Game.cpp](../../src/Game.cpp) | Spielerwechsel und Undo anhand einer Zugfolge vorhersagen |
| 11 | [ConsoleUI.cpp](../../src/ConsoleUI.cpp) | Ausgabe von Spielregeln trennen; eine harmlose Textänderung testen |
| 12 | [GameState.h](../../include/GameState.h) | GYM1-Felder und Validierung anhand einer Testdatei nachvollziehen |
| 13 | [ScoreFile.h](../../include/ScoreFile.h), [AtomicFile.h](../../include/AtomicFile.h) | Highscore lesen/schreiben und Fehlerfälle begründen |
| 14 | [integration_smoke.py](../../tests/integration_smoke.py) | Eine vollständige Konsolenrunde testen und erklären |

## Woche 3 – Build, Python, Git und Tests

| Tag | Quellcode | Eigene Aufgabe / messbarer Nachweis |
|---|---|---|
| 15 | [CMakeLists.txt](../../CMakeLists.txt) | target, include-Pfad, Bibliothek, Linker und C++17 erläutern |
| 16 | [CMakePresets.json](../../CMakePresets.json) | console-Preset bauen; Debug und Release unterscheiden |
| 17 | [VS-Code-Konfiguration](../VS_CODE_DEBUG.md) | Breakpoint in Board::drop; Werte im Debugger verfolgen |
| 18 | [board_property_tests.cpp](../../tests/board_property_tests.cpp) | Unit-Test und Property-Test unterscheiden; eigenen Randfall ergänzen |
| 19 | [package-school-console.py](../../scripts/package-school-console.py) | Python-Funktionen, dict, Path und Schleife erklären; kleine Kopie üben |
| 20 | [school_package_test.py](../../tests/school_package_test.py) | ZIP, SHA-256, Manifest, Negativtest erklären und ausführen |
| 21 | [cpp-quality.yml](../../.github/workflows/cpp-quality.yml) | Git-Commit, CI-Job, Build/Test und Logs erklären; Wochenabruf |

## Woche 4 – Grafik und KI

| Tag | Quellcode | Eigene Aufgabe / messbarer Nachweis |
|---|---|---|
| 22 | [MatchSession.cpp](../../src/MatchSession.cpp) | Gemeinsamen Regelkern und GUI-Sitzung unterscheiden |
| 23 | [App2D.cpp](../../src/gui/App2D.cpp), [App2DRender.cpp](../../src/gui/App2DRender.cpp), [GymHud.h](../../src/gui/GymHud.h) | Ereignisschleife, Koordinaten und Rendering erklären |
| 24 | [Gym3DMath.h](../../src/gui/Gym3DMath.h) | Vektor, Kamera und Projektion skizzieren |
| 25 | [Gym3DPicking.h](../../src/gui/Gym3DPicking.h), [Gym3DRender.h](../../src/gui/Gym3DRender.h) | Mausposition zur Spielfeldspalte nachvollziehen; [3D-Vertiefung](3D_LERNPFAD.md) |
| 26 | [GymAi.cpp](../../src/GymAi.cpp), [GymAiSearch.h](../../src/GymAiSearch.h) | Suchbaum, Bewertung und Suchgrenze mit kleinem Beispiel erklären |
| 27 | [ArenaSession.cpp](../../src/ArenaSession.cpp), [GymReplay.cpp](../../src/GymReplay.cpp) | KI-Zug, Undo und Replay-Abgrenzung erklären |
| 28 | [ArenaMain.cpp](../../src/gui/ArenaMain.cpp) | UI-Thread und Hintergrundsuche erklären; Abschlussdemonstration und neue Transferaufgabe |

## Nachweis pro Einheit (lokal führen)

Datum / Tag / Datei:Methode / Erklärung ohne Vorlage / eigene Änderung / Testbefehl und beobachtetes Ergebnis / KI-Hilfe / Rot-Gelb-Grün / nächste Wiederholung. Keine persönlichen Notizen oder privaten Spielstände ungefragt veröffentlichen.

**Abschlusskriterium:** Eine zufällig ausgewählte Funktion erklären, einen neuen Randfall vorhersagen, eine kleine Änderung ohne vorgegebene Lösung umsetzen und den zugehörigen Test erfolgreich ausführen. Grüne CI allein genügt nicht.
