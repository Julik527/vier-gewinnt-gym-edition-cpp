# Architektur der Gym Edition

C++17 mit optionalen SFML-, OpenGL- und KI-Erweiterungen. Die praktische Abnahme dieses Entwicklungsstands steht aus.

## Vier ausführbare Programme

| Programm | Einstieg | Steuerung | Darstellung |
|:--|:--|:--|:--|
| `vier-gewinnt` | `src/main.cpp` | `Game` | Konsole, SFML-frei |
| `vier-gewinnt-gui` | `src/gui/Main.cpp` | `App` + `MatchSession` | SFML Graphics/Audio 3.1.0 |
| `vier-gewinnt-3d` | `src/gui/Main3D.cpp` | `Arena3D` + `MatchSession` | SFML und OpenGL-Kompatibilitätsprofil |

| `vier-gewinnt-ki` | `src/ai_main.cpp` | `AiConsoleGame` | Separater Konsolenmodus ohne dauerhafte Highscores |

`Board` implementiert die Spielfeldregeln. `Game` steuert die Konsole; `MatchSession` verwaltet den Zustand für 2D und 3D. Beide verwenden `GameState.h` für Zugfolge, Undo, Namensprüfung und GYM1-Spielstände. Der KI-Modus verwendet `Board` mit eigener Sitzungsbilanz. `AtomicFile.h` und `ScoreFile.h` sichern die Dateiablage.

`GymPlatform.h` enthält die gemeinsame SFML-Systemschrift und den Unicode-sicheren Windows-Executable-Pfad für die 2D-Variante. `GymHud.h` enthält die gemeinsamen Text-, Rechteck-, Logo- und Viewportfunktionen. `Gym3DRender.h` kapselt klassische OpenGL-Primitiven ohne Spiellogik. Die 3D-Version nutzt absichtlich noch ein Kompatibilitätsprofil, keine moderne Shader-/PBR-Pipeline.

```mermaid
flowchart TD
    C["Konsole: main.cpp"] --> G["Game"]
    G --> U["console_ui"]
    G --> S["GameState"]
    S --> B["Board"]
    A["SFML 2D: Main.cpp"] --> M["MatchSession"]
    D["OpenGL 3D: Main3D.cpp"] --> M
    M --> S
    K["KI: ai_main.cpp"] --> B
    A --> H["GymHud"]
    D --> H
    A --> P["GymPlatform"]
    D --> P
    D --> R["Gym3DRender"]
    S --> F["AtomicFile + ScoreFile"]
    G --> F
    M --> F
```

## Verantwortlichkeiten und Beziehungen

| Baustein | Wichtige Daten | Wesentliche Methoden und Funktionen |
|:--|:--|:--|
| `Board` | `rows_`, `columns_`, `grid_`, `nextRow_`, `tokens_` | `nextFreeRow`, `drop`, `undo`, `hasWon`, `winningCells`, `isFull` |
| `Player` | Name, Symbol | `getName`, `getSymbol` |
| `Game` | Ein Board, 2–4 Player, `vector<Move>`, Highscore-Map, Rundenzustand | `run`, `newGame`, `play`, `rematch`, `saveGame`, `loadGame` |
| `MatchSession` | Ein Board, 2–4 Player, `vector<GymMove>`, Score-Map, Gewinnlinie | `begin`, `drop`, `undo`, `rematch`, `save`, `load`, `saveScores` |
| `GameState.h` | `gym::Move`, `SavedGame` | `playMove`, `undoMove`, `readGame`, `writeGame`, `validPlayerName` |
| `console_ui` | Darstellungsfunktionen und Ansichtsdaten | `arena`, `present`, `result`, `animateDrop` |
| `App` | 2D-Fenster, Schullogo, `MatchSession`, optionaler `GymBeat` | Ereignisschleife, `act`, `move`, `render`, `toggleMusic` |
| `Arena3D` | 3D-Kamera, Fenster, `MatchSession`, optionaler `GymBeat` | Kamera, Benutzeraktionen und Szenenaufbau |
| `GymPlatform` | Schrift- und Unicode-Pfadintegration | `systemFont`, `executablePath` |
| `Gym3DRender` | OpenGL-Grundformen | `cube`, `disc`, `ring`, `cameraGL` |
| `GymBeat` | SoundBuffer, danach erzeugter Sound | Töne erzeugen, `play`, `stop`, `playing` |
| `gym::writeSafely` | Individueller temporärer Dateipfad | Vollständig schreiben, prüfen und vorhandene Datei ersetzen |
| `gym::parseScores` | Highscore-Datei | Vollständig validieren, ohne halbe Ergebnisse zu übernehmen |

`Game` und `MatchSession` besitzen jeweils ihr Board und ihre Spieler. Es gibt kein gemeinsames, gleichzeitig benutztes Board-Objekt zwischen zwei gestarteten Programmen. `Player` enthält keinen Siegstand. Siege stehen in `Game::highscores_` beziehungsweise `MatchSession::scores_`.

## Ein gültiger Spielzug

Die Oberfläche wandelt eine Spaltenauswahl in einen nullbasierten Index um. `Board::nextFreeRow` liest die zwischengespeicherte nächste freie Zeile in konstanter Zeit; Drop und Undo halten Spaltencache und Steinzahl synchron. `Board::drop` setzt ein Symbol. `gym::playMove` merkt sich den Zug, prüft `hasWon`, danach `isFull` und wechselt bei weiterlaufender Partie den Spieler. Ungültige Züge ändern weder Raster noch Zugfolge.

In der GUI berechnet `App` zunächst die Zielzeile und zeigt bei aktiver Animation eine fallende Hantel. Erst nach dem Fall übernimmt `MatchSession::drop` den Zug in den Spielzustand. Währenddessen blockiert die GUI weitere Spielaktionen. Die Konsole erzeugt ihre Animationsbilder in `console_ui`, ohne eine Grafikbibliothek zu benötigen.

## Gewinnerkennung

`Board::hasWon` zählt vom letzten Stein aus waagerecht, senkrecht sowie entlang beider Diagonalen. Jede Achse wird in beide Richtungen untersucht. Die Länge enthält den neuen Stein nur einmal. Ab vier zusammenhängenden Symbolen liegt ein Sieg vor. `winningCells` liefert die zu markierenden Koordinaten. Bei einer längeren zusammenhängenden Gewinnlinie können mehr als vier Felder markiert werden.

## Speichern und Laden

Konsole, 2D und 3D verwenden `data/savegame.txt` im Format `GYM1` und `data/highscore.txt`. Ein Spielstand enthält Spielerzahl, aktuellen Spieler, Abmessungen, Namen, Symbole, Zugfolge und Raster. `gym::readGame` baut zuerst einen geprüften Kandidaten auf. Erst nach erfolgreichen Prüfungen ersetzt er den laufenden Zustand.

`gym::writeSafely` schreibt zuerst eine temporäre Datei im Zielordner. Unter Windows ersetzt `MoveFileExW` das Ziel, unter anderen unterstützten Systemen `std::filesystem::rename`. Tests prüfen auch blockierte Temp-Dateien. Temporäre Dateien verwenden nun einen eindeutigen Suffix; die zuvor geteilte `.tmp`-Datei blockiert andere Aufrufe nicht mehr. `gym::parseScores` in `include/ScoreFile.h` prüft Highscore-Datensätze streng und verwirft die komplette Liste bei kaputten, doppelten oder abgeschnittenen Einträgen. Ein Datei-Ersatz ist **keine** Transaktion zwischen gleichzeitig gestarteten Spielinstanzen und garantiert nicht in allen Situationen vollständige Stromausfallsicherheit. Seit V8.3 koordiniert ScoreLock die Highscore-Transaktionen aktueller Konsole, 2D und 3D. GYM1-Spielstände sind weiterhin nicht prozessübergreifend koordiniert; der Demonstrationsstarter führt GUI und Konsole nacheinander aus.

### Ausstehende Highscores (V8.2/V8.3)

Ein fehlgeschlagener Schreibvorgang bleibt sichtbar. Neue Runde, Revanche sowie Laden von Partie oder Bestenliste bleiben bis zur erfolgreichen Wiederholung gesperrt. Beide GUIs bieten Wiederholung per Schaltfläche bzw. R auf Ergebnis- und Menüseite. Beenden ohne Speicherung erfordert bei ausstehendem Highscore eine bewusste Bestätigung. Beschädigte Highscore-Dateien werden durch die GUI nicht still überschrieben. Die automatische Gewinnspeicherung liest die gültige aktuelle Bestenliste und ergänzt genau einen ausstehenden Sieg. Dadurch bleiben zwischenzeitlich sequenziell gespeicherte Punkte erhalten; V8.3 ergänzt die prozessübergreifende Sperre auch für die Konsole. GYM1 und die Schul-Menüstruktur bleiben unverändert.

Die Sperrdatei `data/highscore.txt.lock` bleibt absichtlich bestehen. Windows verwendet einen exklusiven Handle, POSIX flock. Nach etwa zwei Sekunden Wartezeit meldet ein blockierter Writer einen Fehler; der Sieg bleibt im RAM vorgemerkt. Alle aktuellen Writer lesen unter derselben Sperre, validieren und ersetzen die Bestenliste. Alte Programmversionen, externe Editoren, Netzwerkdateisysteme und Stromausfall sind nicht durch diese Garantie abgedeckt. Details: [V8.3](V83_SECURITY_CONCURRENCY.md).

## V8.4: Architektur und Performance

Der Board-Kern hält Raster, freie Spaltenzeilen und Steinzahl als Invariante. Die Schnittstelle sowie Siegprüfung und GYM1 bleiben unverändert. Die KI nutzt `GymAiSearch.h` als internes Modul für 69 vorberechnete Bewertungsfenster und eine pro Suche begrenzte Transpositionstabelle. Volle Rot-/Blau-Bitmasken, Tiefe und Seite am Zug werden geprüft; Hashkollisionen dürfen keine falschen Treffer liefern. Die 2D-Bestenliste rendert einen begrenzten, beim Öffnen erstellten Snapshot aus `MatchSession::topScores`. Kein Sortieren der gesamten Liste pro Frame. Details und Messmethodik: [V8.4](V84_ARCHITECTURE_PERFORMANCE.md).

## V9.0: Intelligent Arena

`vier-gewinnt-arena` ist ein zusätzlicher SFML-2D-Prozess. `ArenaSession` kapselt Board, Zugfolge, Ergebnis und Ergebnisstatistik ohne Grafikabhängigkeit. `GymAi` läuft auf einer Kopie asynchron; der UI-Thread übernimmt ausschließlich legale Ergebnisse. `MatchReplay` zeigt isolierte Snapshots abgeschlossener Duelle. Die Statistik nutzt die vorhandene transaktionale ScoreFile-Infrastruktur mit getrenntem Dateinamen und neun zulässigen Schlüsseln. [Details](V90_INTELLIGENT_ARENA.md).

## Grenzen und offene Arbeiten

- Das `GYM1`-Format speichert keine laufende Revanche-Rundennummer. Nach dem Laden beginnt die Anzeige bei Runde 1.
- Das 24-Byte-Limit für Namen ist bei UTF-8 nicht gleichbedeutend mit 24 sichtbaren Buchstaben.
- Zugverwaltung und GYM1-Validierung sind gemeinsam. Menüs, Rundensteuerung und Highscore-Fehlerbehandlung bleiben getrennt.
- Es gibt keine eigenständige 3D-Engine und keinen Netzwerkmodus. Der KI-Gegner ist als optionaler Konsolenmodus und eigenständige grafische Arena verfügbar.
- Interaktive Zielgeräteprüfung und Unterrichtserklärung stehen noch aus.

Weitere Belege: [Entwicklungsprotokoll](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/6680d98ff3cf0371d8b013800a234e9fdb5e579b/docs/DEVELOPMENT_LOG_2026-10-28.md), [Qualität](QUALITY_AND_TESTS.md), [GUI-Testplan](pruefung/GUI_TESTPLAN.md).

## Verständlichkeits-Refactoring (V9.1-Kandidat)

Die drei grafischen Einstiegspunkte enthalten nur noch Startparameter und Fehlerbehandlung. Die jeweiligen Klassen deklarieren ihren Zustand in `App2D.h`, `Arena3D.h` und `ArenaApp.h`; Steuerung und Darstellung liegen in benannten C++-Modulen. Die Konsole trennt lesende Ansichten (`GameViews.cpp`) und Dateioperationen (`GameStorage.cpp`) von `Game.cpp`. Der Regelkern, die Schul-Menüstruktur und die Dateiformate sollen unverändert bleiben. [Code-Kompass](entwicklung/CODE_KOMPASS.md).
