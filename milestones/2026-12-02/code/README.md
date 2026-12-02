# Code-Demo | Vier Gewinnt – Gym Edition

**Einziger Vorführordner für die Einzelpräsentation V7.2 (M1 + M2 + M3).** Vollständige eigenständig baubare Pflichtkonsole, keine SFML-/OpenGL-Abhängigkeiten. Die 21 übernommenen Quell-, Test- und Beispieldateien sind unveränderte Git-Blobs vom Commit `b5baad8aeb639a66f1b424440f5176999f643c28`. Dies ist ein eingefrorener Vortragsstand, keine zweite Entwicklungsfassung. Änderungen am Hauptprojekt erfolgen weiterhin außerhalb dieses Ordners.

## 1. Start auf dem eigenen Laptop (Windows / VS Code)

1. Repository aktualisieren: `git pull --ff-only` (bei lokalen Änderungen zunächst Status prüfen).
2. In VS Code über Datei > Ordner öffnen **diesen Ordner code** öffnen, nicht das Repository-Hauptverzeichnis. Alternativ aus dem Repository: `code milestones/2026-12-02/code`.
3. C/C++-Erweiterung installieren, falls noch nicht vorhanden. MSYS2 UCRT64 mit g++, gdb, CMake und Ninja unter `D:/ucrt64/bin` wird vorausgesetzt. CMake ab 3.21 für Presets; Python 3 für Integrationstests.
4. F5 und Profil **01 | Pflichtkonsole (M2)** wählen. Für die kurze Testdemo Profil **02 | Sieg, Remis und Fehler (M3)** wählen.
5. Über Terminal > Task ausführen stehen dieselben beiden Starts ohne Debugger sowie **Demo: Alle Tests** bereit.

Die JSON-Dateien enthalten die aus deiner bisherigen VS-Code-Konfiguration bekannte Toolchain. Wenn der Compiler auf dem Schul-PC anders liegt, die Pfade in launch.json, tasks.json und settings.json anpassen oder den folgenden Terminalstart nutzen. Vor dem Vortrag einmal bauen; dann bereits laufende Konsole verwenden. Keine Abhängigkeit vom Internet nach Installation der Werkzeuge.

## 2. Terminalstart (anderer Rechner)

Aus diesem Ordner mit einem C++17-Compiler im PATH, CMake ab 3.16:

~~~sh
cmake -S . -B build-local
cmake --build build-local --config Debug
ctest --test-dir build-local -C Debug --output-on-failure
~~~

Linux/Ninja: Programmdateien unter build-local/vier-gewinnt und build-local/demo-m3 (unter Windows/Ninja jeweils .exe). Visual Studio: meist build-local/Debug/vier-gewinnt.exe und build-local/Debug/demo-m3.exe. Für die Konsole das Arbeitsverzeichnis run verwenden; Beispiel mit PowerShell bei Visual Studio:

~~~powershell
Set-Location run
..\build-local\Debug\vier-gewinnt.exe
~~~

Die Demo startet in run; Spielstände und Highscores werden nur dort gespeichert und ignoriert. M3-Testprogramm schreibt keine Spielstände. Die Hauptkonsole und ihre Daten bleiben unangetastet.

## 3. Vortrag (maximal zehn Minuten)

- Folie 3: [Projektauftrag](../../../docs/planung/PROJECT_CHARTER.md), [Product Backlog](../../../docs/planung/PRODUCT_BACKLOG.md), [M1-Bericht](../../../docs/planung/MILESTONE_2026-10-29.md) – Planung und Nachweise. Das Hauptmenü ist der vorführbare M1-Baustein.

- Folie 4: [src/main.cpp](src/main.cpp), anschließend [include/Board.h](include/Board.h) – Game-Objekt, run, Kapselung.
- Folie 5: [src/Board.cpp](src/Board.cpp) – nextFreeRow, drop, Referenzparameter rowPlaced.
- Folie 6: dieselbe Datei – hasWon und countDirection; vier Achsen, zwei Richtungen.
- Folie 7: [include/GameState.h](include/GameState.h) und bei Bedarf [src/Game.cpp](src/Game.cpp) – playMove: ungültig, Sieg, Remis, Spielerwechsel; Kandidatenvalidierung nur auf Nachfrage (M4).
- Folie 8 (05:40–07:50): Profil 01 vorab im Hauptmenü starten. M1-Menü zeigen, dann 1, 2, Ada, Ben, 0, 4, U für M2 eingeben. Danach bereits gebaute M3-EXE im zweiten Terminal ausführen (aus code: `./build-demo/demo-m3.exe`) oder Task M3 ohne Debugger. Profil 02 zeigt horizontalen Sieg, 42-Zug-Remis und Fehlerbehandlung. Vier Gewinnachsen sind separat im Originaltest abgedeckt. Spätestens 07:50 zur KI-Folie; bei Störung nach 20 Sekunden Plan B.
- Folie 9: KI-Promptregister (FR-16), P-06 zur Erklärung von main.cpp und P-04 als rekonstruierter UML-Auftrag. Folie 10: Fazit ab 08:25.
- Plan B: Codefenster offen lassen, Sollverhalten erklären und auf getestete Codeabschnitte zeigen. Keine vorgetäuschte Live-Vorführung.

## 4. Testnachweise und Quelle

~~~sh
python verify_snapshot.py
~~~

Die Originaltests sind über CTest verfügbar. demo_m3.cpp ist ein zusätzlicher, klar abgegrenzter Testtreiber; keine Neuimplementierung der Regeln. Der Quellstand wird in QUELLSTAND.json dokumentiert. Persönlicher Start, tatsächliche Sprechzeit und die schulische Abnahme müssen am Zielgerät geprüft werden.

Beispieldaten in tests/fixtures sind Originaldaten, keine privaten Spielstände. Für eine optionale vorbereitete Sieg-Demo zuerst run/data/savegame.txt sichern, falls vorhanden, dann school-near-win-2p.txt nur bei leerem Demo-Ziel als savegame.txt kopieren, Menüpunkt 3 laden und Spalte 4 wählen. Alternativ Profil 02 nutzen, das keinen Dateikopiervorgang benötigt.

[Vortragsunterlagen](../README.md) · [Codeerklärung (PDF)](../unterlagen/03_Codeerklaerung_Fachgespraech.pdf) · [Meilensteinübersicht](../MEILENSTEIN_STATUS.md)
