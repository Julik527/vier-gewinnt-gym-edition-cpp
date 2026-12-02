# Vortragstext | V7.2 – M2 + M3

Zielzeit 08:50; Reserve 01:10. Sprechtext mit KI-Unterstützung; persönliche Probe erforderlich. Code-Snapshot: b6005b3536486cbc14397b24a5279e3f60b12f0c.

## Folie 01 | 00:00–00:30 | Projekt und Leitfrage

Guten Tag zusammen. Mein Projekt heißt Vier Gewinnt – Gym Edition. Heute zeige ich die Zwei-Spieler-Grundversion und den technischen Fortschritt beim dritten Meilenstein. Meine Leitfrage ist: Wie sorgen klare C++-Klassen für gültige Züge und ein korrektes Spielergebnis?

**Regie:** Ruhig beginnen. M2 und M3 benennen.

## Folie 02 | 00:30–00:50 | Agenda

Zuerst ordne ich die Meilensteine ein. Dann erkläre ich die Klassen, den Einwurf und die Gewinnprüfung. Anschließend zeige ich Remis, Fehlerbehandlung und die beiden kurzen Funktionsdemos.

**Regie:** Agenda anklickbar; im Vortrag normal weiter.

## Folie 03 | 00:50–01:35 | M2 und M3

Meilenstein zwei umfasst das spielbare Feld mit zwei Personen, gültige Eingaben und den Zugwechsel. Meilenstein drei erweitert das Regelwerk um Gewinn, Remis und Fehlerfälle. Diese Regeln sind bereits implementiert und automatisch getestet. Der reguläre M3-Termin ist der 17. Dezember. Die persönliche Abnahme steht noch aus.

**Regie:** M2 links, M3 rechts. M4 nur als Ausblick.

## Folie 04 | 01:35–02:30 | Objektorientierte Architektur

In main entsteht ein Game-Objekt. Game steuert das Menü und den Ablauf. Board speichert das Spielfeld und die Regeln. Player enthält Name und Symbol. ConsoleUI übernimmt die Ausgabe. So kann ich die Spielfeldlogik unabhängig von der Oberfläche testen.

**Regie:** main.cpp zeigen: Game game; game.run();

## Folie 05 | 02:30–03:40 | Schwerkraft und Einwurf

Spalte vier entspricht intern Index drei. nextFreeRow prüft die Spaltengrenzen und liest nextRow_. Beim leeren Spielfeld ist die freie Zeile fünf. Minus eins bedeutet ungültig oder voll. drop setzt den Stein und verringert nextRow_. Über den Referenzparameter rowPlaced erhält der Aufrufer die erreichte Zeile.

**Regie:** Board.cpp: nextFreeRow, drop. Index 5 wird 4.

## Folie 06 | 03:40–04:50 | Gewinnerkennung

Nach jedem gültigen Zug prüft Board vier Achsen: horizontal, vertikal und beide Diagonalen. countDirection zählt gleiche Nachbarsteine in beiden Richtungen. Der letzte Stein zählt einmal dazu. Ab vier zusammenhängenden Steinen gibt hasWon true zurück. Was passiert aber, wenn das Spielfeld vollständig belegt ist und niemand gewonnen hat?

**Regie:** Kurz auf Antwort warten; dann Folie 7.

## Folie 07 | 04:50–05:55 | Remis und Fehlerbehandlung

Bei einem ungültigen Zug endet playMove sofort. Nach einem gültigen Zug prüft das Programm zuerst den Sieg. Ist kein Sieg vorhanden und sind alle 42 Felder belegt, entsteht ein Remis. Nur wenn die Partie weiterläuft, wird zum nächsten Spieler gewechselt. Diese Reihenfolge verhindert falsche Ergebnisse.

**Regie:** GameState.h: drop, hasWon, isFull, Modulo.

## Folie 08 | 05:55–07:50 | Live-Demo M2 und M3

Im ersten Profil zeige ich die Vorschau, eine ungültige Spalte, einen gültigen Zug und Undo. Danach starte ich den vorbereiteten M3-Test. Er prüft einen horizontalen Sieg, ein Remis nach 42 gültigen Zügen und die Fehlerbehandlung. Die anderen Gewinnrichtungen werden durch die regulären Board-Tests abgedeckt.

**Regie:** M2 bereits offen: V 4 > 0 > 4 > U. Dann vorbereiteten M3-Test starten; kein Build live.

## Folie 09 | 07:50–08:50 | Fazit und Ausblick

M2 ist technisch umgesetzt. Auch das M3-Regelwerk ist vorhanden und die automatisierten Funktionsprüfungen sind erfolgreich. Die getrennten Klassen machen den Code nachvollziehbar und testbar. Mein nächster Schritt ist der persönliche Funktionsnachweis und die sichere Erklärung des Codes. Vielen Dank für eure Aufmerksamkeit.

**Regie:** Spätestens 08:50 Schluss. Folie 10 nur Feedback.

## Quellen am geprüften Commit

- [src/main.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/b6005b3536486cbc14397b24a5279e3f60b12f0c/src/main.cpp)
- [include/Board.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/b6005b3536486cbc14397b24a5279e3f60b12f0c/include/Board.h)
- [src/Board.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/b6005b3536486cbc14397b24a5279e3f60b12f0c/src/Board.cpp)
- [include/Player.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/b6005b3536486cbc14397b24a5279e3f60b12f0c/include/Player.h)
- [src/Game.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/b6005b3536486cbc14397b24a5279e3f60b12f0c/src/Game.cpp)
- [include/GameState.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/b6005b3536486cbc14397b24a5279e3f60b12f0c/include/GameState.h)
- [milestones/2026-12-02/code/demo_m3.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/b6005b3536486cbc14397b24a5279e3f60b12f0c/milestones/2026-12-02/code/demo_m3.cpp)

## Fachgespräch

**Warum class statt struct?** class ist standardmäßig private, struct public. Beide können Methoden haben. Board kapselt seinen Zustand.

**Was bedeutet int& rowPlaced?** Referenz: Die Methode schreibt die Zeile in die Variable des Aufrufers.

**Warum const bei nextFreeRow?** Die Methode liest den Zustand und verändert normale Member nicht.

**Was macht --nextRow_[column]?** Nach dem Einwurf liegt das nächste freie Feld eine Zeile höher.

**Warum beide Richtungen zählen?** Der letzte Stein kann in der Mitte der Gewinnlinie liegen.

**Was ist Remis?** Vollständiges Feld ohne Gewinner; bei zwei Spielern sind es 42 Steine.

**Warum zuerst Sieg, dann Remis?** Auch der letzte freie Platz kann einen Sieg erzeugen.

**Wann wechselt der Spieler?** Erst nach gültigem Zug ohne Sieg oder Remis. Modulo sorgt für Rotation.

**Warum kein delete im Board?** std::vector und std::array verwalten ihre Ressourcen automatisch.

**Was ist GYM1 (M4)?** Textformat für Spielstände; Laden prüft den Kandidaten vor der Übernahme.

**Was beweist CI?** Automatisierte Builds und Tests, keine persönliche Abnahme.

**Wie wurde KI eingesetzt?** Unterstützung bei Entwurf, Code, Prüfung und Dokumentation; Eigenbeiträge belegen.
