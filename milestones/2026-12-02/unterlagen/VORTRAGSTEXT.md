# Vortragstext | V7.2

Zielzeit 08:50; Reserve 01:10. Sprechtext mit KI-Unterstützung erstellt; persönliche Probe erforderlich. Quellcodebasis: 521e7dba0516128fd7ed61f106ece92c33fc45f9.

## Folie 01 | 00:00–00:35 | Einstieg und Leitfrage

Guten Tag zusammen. Mein Projekt heißt Vier Gewinnt – Gym Edition. Es ist ein objektorientiertes Konsolenspiel in C++17. Heute zeige ich den zweiten Meilenstein und erkläre, wie die Klassen gültige Spielzüge und eine zuverlässige Gewinnerkennung ermöglichen.

**Regie:** Titelfolie: Leitfrage zeigen. Ruhig beginnen.

## Folie 02 | 00:35–00:55 | Agenda

Zuerst stelle ich die Anforderungen vor. Danach erkläre ich die Klassenstruktur, den Einwurf und die Gewinnerkennung. Anschließend zeige ich die Speicherung, eine kurze Live-Demo und mein Fazit.

**Regie:** Nicht jeden Agendapunkt einzeln wiederholen.

## Folie 03 | 00:55–01:45 | Meilenstein 2

Das Vorführziel ist die Grundversion für zwei Spieler auf sieben Spalten und sechs Reihen. Sie müssen abwechselnd gültige Züge machen können. Das Spiel prüft, ob jemand gewonnen hat. Das Gesamtprojekt unterstützt zusätzlich drei und vier Spieler, Undo, Spielstände und Highscores. Die Grafikvarianten sind freiwillige Erweiterungen, nicht Teil der Pflichtkonsole.

**Regie:** Unterschied Vorführziel / Gesamtprojekt zeigen.

## Folie 04 | 01:45–02:45 | Objektorientierte Architektur

In main wird ein Game-Objekt erzeugt. Game steuert das Menü und den Spielablauf. Board speichert das Spielfeld und enthält die Regeln. Player enthält Name und Symbol. ConsoleUI übernimmt die Textausgabe. Auf die privaten Attribute greift man über öffentliche Methoden zu. Dadurch kann ich die Spielfeldregeln unabhängig von der Oberfläche testen.

**Regie:** Code: main.cpp, Game game; game.run();

## Folie 05 | 02:45–04:00 | Schwerkraft und Einwurf

Wenn der Spieler Spalte vier eingibt, wird daraus intern Index drei. nextFreeRow prüft die Grenzen und liest die nächste freie Zeile aus nextRow_. Beim leeren Spielfeld ist das Zeile fünf. Minus eins bedeutet ungültig oder voll. drop setzt den Stein in das freie Feld, verringert nextRow_ und erhöht die Steinanzahl. rowPlaced ist eine Referenz; damit erhält der Aufrufer die erreichte Zeile.

**Regie:** Zeige return nextRow_[column]; dann drop. Keine Suchschleife behaupten.

## Folie 06 | 04:00–05:10 | Gewinnerkennung

Nach einem gültigen Zug prüft Board vier Achsen: horizontal, vertikal und beide Diagonalen. Die Methode countDirection zählt gleiche, zusammenhängende Nachbarsteine. Sie wird für jede Achse in beide Richtungen aufgerufen. Der zuletzt gesetzte Stein zählt einmal dazu. Ist die Summe mindestens vier, gibt hasWon true zurück. Damit wird auch ein Gewinn erkannt, wenn der neue Stein mitten in der Reihe liegt.

**Regie:** Beispiel: links zwei + neuer Stein + rechts einer = vier.

## Folie 07 | 05:10–06:05 | GYM1: Speichern und Laden

Eine Partie wird im Textformat GYM1 gespeichert. Beim Laden wird der Inhalt zunächst geprüft und auf einem separaten Kandidaten-Spielfeld nachgespielt. Erst wenn die Daten und das Raster zusammenpassen, wird der Spielzustand übernommen. Eine ungültige Datei soll die laufende Partie nicht verändern. Beim Speichern reduziert eine temporäre Datei das Risiko beschädigter Spielstände.

**Regie:** Code: Game::loadGame; Rückgabe false vor Übernahme.

## Folie 08 | 06:05–07:45 | Live-Demo

Ich starte ein neues Spiel mit zwei Personen. Mit V 4 zeige ich nur eine Vorschau. Die Eingabe null ist ungültig; der Spieler bleibt am Zug. Jetzt setze ich mit vier einen Stein. Mit U nehme ich den Zug zurück und mit M gehe ich ins Hauptmenü. So sieht man den Unterschied zwischen Vorschau, gültigem Zug und Rücknahme.

**Regie:** Eingaben: 1 > 2 > Ada > Ben > V 4 > 0 > 4 > U > M. Bei Problem zur Folie zurück.

## Folie 09 | 07:45–08:50 | Fazit und Ausblick

Zusammengefasst: Board kapselt die Regeln und Game steuert die Bedienung. Die klare Trennung erleichtert Tests. Die automatische Qualitätssicherung prüft unter anderem Züge, Gewinnrichtungen und Dateifehler. Sie ersetzt nicht die persönliche Vorführung. Mein nächster Lernschritt ist, den Code selbstständig noch sicherer zu erklären und gezielt zu verändern. Vielen Dank für eure Aufmerksamkeit.

**Regie:** Bei 08:50 Schluss. Folie 10 nur für Feedback, wenn Zeit.

## Quellen am geprüften Commit

- [src/main.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/521e7dba0516128fd7ed61f106ece92c33fc45f9/src/main.cpp)
- [include/Board.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/521e7dba0516128fd7ed61f106ece92c33fc45f9/include/Board.h)
- [src/Board.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/521e7dba0516128fd7ed61f106ece92c33fc45f9/src/Board.cpp)
- [include/Player.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/521e7dba0516128fd7ed61f106ece92c33fc45f9/include/Player.h)
- [src/Game.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/521e7dba0516128fd7ed61f106ece92c33fc45f9/src/Game.cpp)
- [include/GameState.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/521e7dba0516128fd7ed61f106ece92c33fc45f9/include/GameState.h)

## Fachgespräch

**Warum class statt struct?** Beide können Methoden enthalten. class ist standardmäßig private, struct public. Board kapselt seinen Zustand.

**Was bedeutet int& rowPlaced?** Eine Referenz auf eine Variable des Aufrufers; die Methode schreibt die erreichte Zeile hinein.

**Warum const bei nextFreeRow?** Die Methode liest den Zustand, verändert normale Member nicht.

**Warum beginnt der Index bei null?** C++-Container sind nullbasiert. Die sichtbare Spalte 4 wird zu Index 3.

**Was macht --nextRow_[column]?** Nach einem Einwurf liegt das nächste freie Feld eine Zeile höher. Bei voller Spalte steht dort -1.

**Warum nicht nur nach rechts zählen?** Der letzte Stein kann in der Mitte der Gewinnlinie liegen; deshalb beide Richtungen.

**Wann wechselt der Spieler?** In playMove erst nach einem gültigen Zug, der weder Sieg noch Remis ist; Modulo stellt die Rotation her.

**Warum kein delete im Board?** std::vector und std::array verwalten ihre Ressourcen automatisch; kein eigenes new erforderlich.

**Was ist GYM1?** Kennung eines textbasierten Spielstandformats; beim Laden wird der Inhalt vor der Übernahme validiert.

**Sind GUI und KI Pflicht?** Nein. Die Pflichtabgabe ist die C++17-Konsole.

**Was beweist CI?** Automatisierte Builds und Tests für einen bestimmten Commit, keine persönliche Abnahme.

**Wie wurde KI eingesetzt?** Unterstützung bei Entwurf, Implementierung, Review, Tests und Dokumentation; eigene Beiträge und Verständnis getrennt belegen.
