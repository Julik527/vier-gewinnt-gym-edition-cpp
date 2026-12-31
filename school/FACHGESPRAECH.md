# Fachgespräch | C++17-Konsolenprogramm

**Ziel:** Den Code verstehen und am Bildschirm erklären. Die Musterantworten sind Lernhilfen, keine auswendig vorzutragenden Antworten.

## 1. Einstieg in 60 Sekunden

„Ich habe Vier Gewinnt als objektorientiertes C++17-Konsolenspiel umgesetzt. `Board` verwaltet ausschließlich das Raster und die Spielregeln. `Game` übernimmt Menü, Eingaben, Spielzüge und gespeicherte Daten. `Player` hält den Namen und das Spielsymbol, `console_ui` erzeugt die Textdarstellung. Zwei bis vier Personen können spielen. Nach jedem gültigen Einwurf wird auf vier zusammenhängende Spielsteine oder ein Remis geprüft.“

## 2. Codefragen, die ich selbst beantworten können muss

**Wo beginnt das Programm?** In `src/main.cpp`, Funktion `main()`. Es wird ein Objekt vom Typ `Game` erstellt und dessen `run()` aufgerufen. Unerwartete Ausnahmen werden abgefangen.

**Was ist ein Konstruktor?** Eine spezielle Klassenfunktion zur Initialisierung eines Objekts. `Board(int playerCount)` setzt in der Initialisierungsliste die Rastergröße und füllt das Feld mit Punkten `'.'` als Leerfeldsymbol. Über `nextRow_.fill(rows_ - 1)` beginnt jede Spalte unten.

**Was bedeutet Kapselung?** Interne Daten wie `rows_`, `columns_` und `grid_` sind `private` und werden kontrolliert über Methoden verändert oder gelesen.

**Warum ein `std::vector<std::vector<char>>`?** Der äußere Vector enthält die Zeilen, jeder innere Vector eine Zeile aus Feldsymbolen. Die Größen werden zur Laufzeit festgelegt. Die Vectors verwalten ihren Speicher selbst (RAII); für dieses Raster sind keine eigenen `new`-/`delete`-Aufrufe nötig. Zeilen und Spalten beginnen im Code bei Index 0; die angezeigte Spaltennummer beginnt bei 1.

**Was macht `Board::nextFreeRow`?** Sie prüft, ob die Spalte existiert, und liest `nextRow_[column]`. Dieser Index speichert die nächste freie Position; `-1` bedeutet volle oder ungültige Spalte. Die Abfrage dauert unabhängig von der Füllhöhe konstant lange (O(1)). Bei einem Einwurf wird der Index um eins verringert, bei Undo wieder erhöht. Auf einem leeren 6×7-Feld lautet er zunächst 5.

**Was passiert beim Einwurf?** `Board::drop(int column, char symbol, int& rowPlaced)` lässt nur R, B, G und Y zu und lehnt ungültige/volle Spalten ab. Bei einem gültigen Zug setzt es ein Symbol, verringert `nextRow_[column]`, erhöht `tokens_` und gibt `true` zurück. Die Zeile wird über die Referenz `rowPlaced` an den Aufrufer übergeben. Bei einem ungültigen Zug kommt `false` zurück, `rowPlaced` wird −1 und das Spielfeld bleibt unverändert.

**Warum werden die Spieler nicht doppelt gespeichert?** Die Klasse `Game` verwendet `players_` als einzige Quelle für Namen, Symbole und Spielerzahl (`players_.size()`). Beim Start einer Runde werden die neue Spielerliste und das neue Board zunächst lokal vorbereitet. Erst anschließend werden sie in die Game-Objekte übernommen. `std::move` ermöglicht die Übernahme der verwalteten Ressourcen, statt eine weitere Kopie anzulegen.

**Wie prüfst du einen Gewinn?** Vom letzten Stein aus in vier Achsen. Für jede Achse werden beide Richtungen gezählt; der Startstein wird einmal addiert. `>= 4` bedeutet Sieg.

**Wie funktioniert der Spielerwechsel?** `gym::playMove` prüft den Einwurf, protokolliert den Zug, prüft zuerst den Sieg, dann Remis und wechselt erst danach mit `(current + 1) % static_cast<int>(players.size())` zum nächsten Spieler. Beispiel bei drei Spielern: 0 → 1 → 2 → 0. `TurnResult` ist ein typisierter `enum class`, der `Invalid`, `Continue`, `Win` und `Draw` unterscheidet. Bei einem Sieg mit dem letzten freien Feld bleibt es ein Sieg, kein Remis.

**Wie verhinderst du einen ungültigen Undo?** `Board::undo` entfernt nur den obersten vorhandenen Stein einer Spalte. `gym::undoMove` liest den letzten Eintrag aus `history` mit `back()`, entfernt den Stein und erst nach Erfolg den Eintrag mit `pop_back()`. Der Spieler, der den Zug ausgeführt hat, ist wieder am Zug; eine leere Historie bleibt unverändert.

**Wann ist das Spiel unentschieden?** Wenn nach einem Zug kein Sieg vorliegt und das ganze Feld belegt ist (`Board::isFull`).

**Warum `std::map<std::string, int>`?** Der Spielername dient als Schlüssel, die Zahl der Siege als Wert. Die Bestenliste wird bei der Ausgabe nach Siegen sortiert.

**Wie funktioniert Speichern?** `Game::saveGame` in `GameStorage.cpp` ruft für eine aktive Partie `gym::writeGame` in `GameState.h` auf. Dieses schreibt die Formatkennung `GYM1`, Metadaten, Spieler, Zugliste und Zellen. `gym::writeSafely` schreibt zunächst in eine temporäre Datei und ersetzt bei Erfolg die Zieldatei.

**Was verhindert das Laden fehlerhafter Dateien?** `gym::readGame` prüft Dateigröße, Format, Spieler, Maße und Zugfolge. Es spielt alle Züge in einer Kandidatenpartie nach und vergleicht das rekonstruierte Raster mit der Datei. Erst nach vollständigem Erfolg übernimmt `Game::loadGame` die geprüften Daten. Ein beschädigter Speicherstand zerstört die laufende Partie nicht.

**Warum ist das Speichern nicht vollkommen absturzsicher?** Ein Austausch per `rename` oder Windows-Dateioperation ist keine Garantie gegen Stromausfall. Spielstände haben keine Mehrprozess-Koordination. Highscores dagegen nutzen `ScoreLock` und Delta-Updates für kooperierende Prozesse im selben lokalen Datenordner. Die Sperre verhindert dort gleichzeitig ausgeführte Lese-Änderungs-Schreib-Zyklen; sie schützt nicht vor externen Änderungen.

**Wie bleibt die Vorschau rein visuell?** `ConsoleUI::arena` zeigt bei `V 4` einen zusätzlichen Vorschauhinweis, ohne Board oder Historie zu ändern. Nach der nächsten Eingabe wird bei aktiver Vorschau das echte Feld wieder angezeigt, auch wenn der Befehl ungültig ist oder nichts am Zustand ändert.

**Wozu Unit- und Integrationstests?** Unit-Tests prüfen einzelne Teile wie `Board`. Integrationstests starten das echte Konsolenprogramm mit simulierten Eingaben. Property-Tests vergleichen viele deterministische Zustände mit einem Referenzmodell.

**Was bedeutet `const`?** Eine als `const` markierte Methode darf den beobachtbaren Objektzustand nicht verändern. `const T&` vermeidet eine Kopie und erlaubt nur lesenden Zugriff auf den übergebenen Wert.

**Warum CMake?** Es beschreibt plattformübergreifend, welche Quelldateien zusammengehören, wie das Programm kompiliert wird und wie CTest die Prüfungen ausführt.

## 3. Praktische Demonstration am Quellcode

1. `Board.h` öffnen und `private` sowie `public` erläutern.
2. `Board.cpp`: Größe für 2/3/4 Spieler, `nextFreeRow`, `drop` und vier Gewinnachsen zeigen.
3. `Game.cpp`: Hauptmenü, `play()` und die Umrechnung von Spaltennummer zu Index zeigen; `GameState.h`: `playMove`, `undoMove`, Gewinn vor Remis und Spielerwechsel erläutern. `GameStorage.cpp`: Aufrufe für Speichern/Laden und Highscore zeigen.
4. `ConsoleUI.cpp`: Trennung von Darstellung und Spielzustand erläutern.
5. `tests/board_tests.cpp`: einen gezielten Grenzfall prüfen; `tests/integration_smoke.py`: Vorschau-Rücksetzung, Remis und Sieg auf dem letzten freien Feld zeigen.
6. Konsolenprogramm starten, eine kurze Partie und Spielstand demonstrieren.

## 4. Kritische Fragen

**„Warum keine GUI?“** „Die Schulaufgabe fordert ein C++-Konsolenprogramm. Ich gebe nur die vollständig dokumentierte und prüfbare Konsolenfassung ab.“

**„Hast du den Code eigenständig verstanden?“** An einer unbekannten Eingabe oder einem konkreten Grenzfall die Wirkung der Funktionen **live** erläutern und notfalls eine kleine Änderung mit anschließendem Test vornehmen. KI-Unterstützung offen angeben.

**„Was würdest du verbessern?“** Weitere Vereinfachung der Benutzereingaben, robustere Dateiverarbeitung, klarere Trennung von Menü und Regeln und zusätzliche manuelle Endtests. Nicht behaupten, dass bereits alles perfekt ist.
