# JK AXIS | Code-Kompass – verständlich erklären

V9.1-Entwicklungskandidat. Kein neuer Spielmodus, keine Freigabe und kein bestätigter Lernabschluss.

## 1. Pflichtkonsole zuerst

| Datei | In einem Satz |
|---|---|
| [main.cpp](../../src/main.cpp) | Erstellt ein Game-Objekt und startet run(). |
| [Player.h](../../include/Player.h) | Speichert Name und Symbol eines Spielers. |
| [Board.h](../../include/Board.h), [Board.cpp](../../src/Board.cpp) | Enthält Raster, Schwerkraft, Undo und Gewinnprüfung. |
| [Game.h](../../include/Game.h), [Game.cpp](../../src/Game.cpp) | Verwaltet Eingaben, Menü und Rundenablauf. |
| [GameState.h](../../include/GameState.h) | Verbindet Zugverwaltung, Siegprüfung und GYM1-Validierung. |
| [ConsoleUI.cpp](../../src/ConsoleUI.cpp), [GameViews.cpp](../../src/GameViews.cpp) | Zeigen den Zustand an, ohne einen Zug auszuführen. |
| [GameStorage.cpp](../../src/GameStorage.cpp), [ScoreFile.h](../../include/ScoreFile.h), [AtomicFile.h](../../include/AtomicFile.h) | Speichern und prüfen Spielstände sowie Highscores. |

## 2. Einen Zug erklären

main → Game::run → Game::play → gym::playMove → Board::drop → Board::hasWon → Board::isFull → Spielerwechsel (nur wenn die Runde weiterläuft).

Beispiel: Spieler 1 wählt Spalte 4. Die Oberfläche rechnet auf Index 3 um. Das Board sucht die freie Zeile und setzt den Stein. Der Zug wird protokolliert. Erst nach Gewinn- und Remisprüfung wechselt der Spieler. Eine volle Spalte verändert den Zustand nicht.

## 3. Optionale Erweiterungen

| Programm | Einstieg | Steuerung | Darstellung |
|---|---|---|---|
| 2D | [Main.cpp](../../src/gui/Main.cpp) | [App2D.cpp](../../src/gui/App2D.cpp) | [App2DWidgets.cpp](../../src/gui/App2DWidgets.cpp), [App2DRender.cpp](../../src/gui/App2DRender.cpp) |
| 3D | [Main3D.cpp](../../src/gui/Main3D.cpp) | [Arena3D.cpp](../../src/gui/Arena3D.cpp) | [Arena3DWorld.cpp](../../src/gui/Arena3DWorld.cpp), [Arena3DHud.cpp](../../src/gui/Arena3DHud.cpp) |
| KI-Arena | [ArenaMain.cpp](../../src/gui/ArenaMain.cpp) | [ArenaApp.cpp](../../src/gui/ArenaApp.cpp) | [ArenaRender.cpp](../../src/gui/ArenaRender.cpp) |

2D und 3D verwenden MatchSession; die KI-Arena verwendet ArenaSession. Alle greifen auf Board zurück. Die KI simuliert Züge, bewertet mögliche Ergebnisse und nimmt Suchzüge wieder zurück. Das echte Board bleibt bei der KI-Suche unverändert.

## 4. Fachgespräch: selbst beantworten

- Was ist der Unterschied zwischen Klasse und Objekt? Zeige Board und ein konkretes Board-Objekt.
- Warum sind die Attribute private? Was macht const bei einer Methode?
- Warum beginnt der Spaltenindex bei null? Was passiert bei einer vollen Spalte?
- Warum prüft hasWon vier Achsen in jeweils zwei Richtungen?
- Warum wird beim Laden zuerst ein Kandidat geprüft?
- Was ist der Unterschied zwischen Header, CPP-Datei und Linker?
- Warum ändert die KI nicht das Original-Board? Was unterscheidet Minimax und Alpha-Beta-Pruning?

## 5. Nachweis statt Auswendiglernen

Setze einen Breakpoint in Board::drop, verfolge rowPlaced, nextRow_ und tokens_. Ändere einen eigenen Test für eine volle Spalte. Erkläre danach ohne Vorlage die Aufrufkette. Für die Schulkonsole zuerst das vorhandene console-Preset und CTest verwenden. Für die optionalen Programme die bestehenden Presets und Tests nutzen. Manuelle Windows-Abnahme bleibt erforderlich.
