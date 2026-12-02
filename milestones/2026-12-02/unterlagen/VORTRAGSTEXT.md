# Vortragstext | V7.2 – M1 + M2 + M3 + KI-Prompts

Zielzeit 08:50; Reserve 01:10. Sprechtext mit KI-Unterstützung; persönliche Probe erforderlich. Code-Snapshot unverändert.

## Folie 01 | 00:00–00:30 | Projekt und Leitfrage

Guten Tag zusammen. Mein Projekt heißt Vier Gewinnt – Gym Edition. Ich zeige heute die ersten drei Meilensteine: von der Projektplanung über die spielbare Grundversion bis zum vollständigen Regelwerk. Meine Leitfrage ist: Wie wird aus einer Idee ein getestetes C++-Programm?

**Regie:** M1 als Grundlage betonen.

## Folie 02 | 00:30–00:50 | Agenda

Zuerst erkläre ich Planung und Klassenentwurf. Dann zeige ich Einwurf, Gewinnprüfung und die Live-Demo. Zum Schluss erkläre ich meine KI-Nutzung und ziehe ein Fazit.

**Regie:** Agenda anklickbar; normal weiter.

## Folie 03 | 00:50–02:10 | M1 | Planung und Projektstart

Im ersten Meilenstein habe ich das Projektziel und die Anforderungen festgelegt. Die Pflicht ist eine C++-Konsole. Im Product Backlog werden Aufgaben priorisiert, zum Beispiel Menü, Spielfeld und Siegprüfung. Der Klassenentwurf legt Verantwortlichkeiten fest. GitHub dokumentiert Code und Änderungen. Der Menü-Prototyp macht den ersten Stand vorführbar. M2 und M3 bauen auf dieser Grundlage auf.

**Regie:** Projektauftrag, Backlog, UML und GitHub als vorhandene Nachweise nennen. M1-Termin: 29.10.

## Folie 04 | 02:10–03:05 | M1 → M2 | Klassenentwurf

In main entsteht ein Game-Objekt. Game steuert Menü und Ablauf. Board speichert Spielfeld und Regeln. Player enthält Name und Symbol. ConsoleUI übernimmt die Ausgabe. So wird der Klassenentwurf aus M1 in M2 zu einer spielbaren Grundversion. Die Regeln lassen sich unabhängig von der Oberfläche testen.

**Regie:** main.cpp und Klassendiagramm zeigen.

## Folie 05 | 03:05–04:00 | M2 | Schwerkraft

Spalte vier entspricht intern Index drei. nextFreeRow prüft die Grenzen und liest die nächste freie Zeile. Minus eins bedeutet ungültig oder voll. drop setzt den Stein und verringert nextRow_. Die Referenz rowPlaced liefert die erreichte Zeile zurück.

**Regie:** Board.cpp: Index 5 wird 4.

## Folie 06 | 04:00–04:55 | M3 | Gewinnerkennung

Board prüft vier Achsen: horizontal, vertikal und beide Diagonalen. Der letzte Stein zählt einmal, dazu kommen gleiche Nachbarsteine in beiden Richtungen. Ab vier gewinnt der Spieler. Was passiert, wenn alle Felder belegt sind und niemand gewonnen hat?

**Regie:** Kurze Publikumsfrage, dann weiter.

## Folie 07 | 04:55–05:40 | M3 | Remis und Fehler

Ein ungültiger Zug wird abgelehnt. Nach einem gültigen Zug prüft das Programm zuerst den Sieg, dann ein volles Feld. Sind alle 42 Felder belegt und hat niemand gewonnen, entsteht Remis. Nur bei laufender Partie wechselt der Spieler.

**Regie:** GameState.h: drop, hasWon, isFull.

## Folie 08 | 05:40–07:50 | Live-Demo M1–M3

Das Hauptmenü zeigt den Ursprung aus M1. Ich starte zwei Spieler, zeige eine ungültige Spalte und setze einen Stein. Damit demonstriere ich M2. Danach prüft der vorbereitete M3-Test einen Sieg, ein Remis nach 42 gültigen Zügen und Fehlerfälle. Die übrigen Gewinnrichtungen decken die Board-Tests ab.

**Regie:** Profil 01 am Menü: 1, 2, Ada, Ben, 0, 4, U; dann bereits gebaute M3-EXE.

## Folie 09 | 07:50–08:25 | KI-Nutzung und Prompt-Dokumentation

ChatGPT unterstützte Planung, Code und Tests. Ein Beispiel ist mein Prompt zur Erklärung von main.cpp. Die Prompts, Ergebnisse und Kontrollen sind dokumentiert. Automatische Tests ersetzen nicht mein eigenes Verständnis.

**Regie:** P-06 als Originalauszug zeigen; P-04 ist eine Rekonstruktion. FR-16 und Promptregister nennen.

## Folie 10 | 08:25–08:50 | Fazit und Ausblick

M1 liefert die Planung, M2 die Grundversion und M3 das Regelwerk. Die Tests sind erfolgreich. Die persönliche Abnahme steht noch aus. Vielen Dank.

**Regie:** Schluss bei 08:50; Folie 11 nur bei Feedback.

## KI-Prompt-Beleg (FR-16)

P-06, 23.10.2026, Originalauszug aus dokumentierter Verlaufsnotiz: „… erkläre mir anschließend den nächsten Abschnitt von main.cpp auf Schülerniveau.“ Ergebnis: Erklärung des Programmstarts und der Game-Instanz. P-04: rekonstruierter Auftrag zum UML-Entwurf und Header-Abgleich. Belegquelle: [Promptregister](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/main/docs/schule/KI_PROMPT_DOKUMENTATION.md). Eigene Prüfung und Kenntnisnachweis offen.

## Quellen am geprüften Commit

- [docs/planung/PROJECT_CHARTER.md](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/docs/planung/PROJECT_CHARTER.md)
- [docs/planung/PRODUCT_BACKLOG.md](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/docs/planung/PRODUCT_BACKLOG.md)
- [docs/planung/MILESTONE_2026-10-29.md](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/docs/planung/MILESTONE_2026-10-29.md)
- [reference/UML_Klassendiagramm_JK-CD-DE-2026-003.pdf](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/reference/UML_Klassendiagramm_JK-CD-DE-2026-003.pdf)
- [reference/Anforderungsanalyse_JK-CD-DE-2026-003.pdf](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/reference/Anforderungsanalyse_JK-CD-DE-2026-003.pdf)
- [src/main.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/src/main.cpp)
- [include/Board.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/include/Board.h)
- [src/Board.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/src/Board.cpp)
- [include/Player.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/include/Player.h)
- [src/Game.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/src/Game.cpp)
- [include/GameState.h](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/include/GameState.h)
- [milestones/2026-12-02/code/demo_m3.cpp](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/blob/2834d465d37f23b997f1553c6ba5f388b91b1255/milestones/2026-12-02/code/demo_m3.cpp)

## Fachgespräch

**Was ist das Product Backlog?** Priorisierte Liste der noch zu bearbeitenden Anforderungen und Aufgaben.

**Was gehört zu M1?** Projektziel, Anforderungen, Backlog, GitHub, Klassenentwurf und Menü-Prototyp.

**Wozu GitHub und UML?** GitHub dokumentiert Änderungen; UML visualisiert Klassen und ihre Beziehungen.

**Warum class statt struct?** class ist standardmäßig private, struct public. Board kapselt seinen Zustand.

**Was bedeutet int& rowPlaced?** Referenz: Die Methode schreibt die Zeile in die Variable des Aufrufers.

**Warum const bei nextFreeRow?** Die Methode liest den Zustand und verändert normale Member nicht.

**Warum beide Richtungen zählen?** Der letzte Stein kann in der Mitte der Gewinnlinie liegen.

**Was ist Remis?** Vollständiges Feld ohne Gewinner; bei zwei Spielern sind es 42 Steine.

**Warum zuerst Sieg, dann Remis?** Auch der letzte freie Platz kann einen Sieg erzeugen.

**Wann wechselt der Spieler?** Erst nach gültigem Zug ohne Sieg oder Remis. Modulo sorgt für Rotation.

**Was beweist CI?** Automatisierte Builds und Tests, keine persönliche Abnahme.

**Was zeigt das KI-Promptregister?** P-06 als Originalauszug und P-04 als Rekonstruktion. Anfrage, Ergebnis, Kontrolle und Eigenbeitrag werden getrennt dokumentiert.
