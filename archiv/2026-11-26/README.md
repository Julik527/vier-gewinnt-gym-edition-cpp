# Meilenstein 2 – 26.11.2026 | Zwei-Spieler-Konsole

[Alle Meilensteine](../../milestones/README.md) · [V6-Dateiindex](../meilenstein-1-und-2/v6/README.md) · [V6-Leitfragen](../meilenstein-1-und-2/v6/vorfuehrung/15_Leitfragen_und_Antworten_JK_AXIS_V6.txt) · [Schulabgabe](../../school/README.md)

**Ziel gemäß V6-Unterlagen:** Eine spielbare Zwei-Spieler-Version mit einem Raster von sieben Spalten und sechs Reihen. Spielerwechsel nur nach gültigem Zug; fehlerhafte Eingaben sollen den Spielzustand nicht verändern.

## Ergebnis- und Abnahmestand

| Kriterium | Einordnung |
|:--|:--|
| Ziel | 7 × 6 Konsolenspiel für zwei Personen mit Eingabevalidierung und Spielerwechsel demonstrieren |
| Dokumente | [M2-Ausarbeitung](../meilenstein-1-und-2/v6/schulunterlagen/02_Meilenstein_2_Grundversion_und_Tests_JK_AXIS_Abgabefassung_V5.pdf), [Live-Demo-Plan](../meilenstein-1-und-2/v6/vorfuehrung/08_Live_Demo_26_11_2026.md) und [Testprotokoll](../meilenstein-1-und-2/v6/schulunterlagen/04_Test_und_Abnahmeprotokoll_M1_M2_JK_AXIS_Abgabefassung_V5.docx) vorhanden |
| Historische Tests | Linux-CTest-Nachweis aus einem älteren Referenzstand, kein aktueller Windows-Beleg |
| Offen | Konsolen-Start auf Schul-PC, dokumentierte Demo, Lehrkraftabnahme |
| Nach der Vorführung | Commit, Zeitpunkt, Testfälle, Ergebnis und offene Fehler festhalten |

## Vorführung vorbereiten

- [ ] Aktuellen Git-Commit notieren und den Konsolen-Build auf dem vorgesehenen Rechner testen
- [ ] Neues Spiel mit zwei Personen und unterschiedlichen Namen starten
- [ ] Spielzug in Spalte 4 setzen, falsche Eingabe prüfen und Undo demonstrieren
- [ ] Den Ablauf in `main.cpp`, `Game.cpp` und `Board.cpp` erklären
- [ ] Echte Ergebnisse mit Datum und Schulrechner ins Testprotokoll schreiben

**Wichtig:** Das V6-Archiv berichtet über sechs erfolgreiche CTest-Tests auf Linux für einen älteren Referenzcommit vom 12.11.2026. Das ist kein aktueller Windows-/Schul-PC-Abnahmenachweis.

Die V6-PDFs, DOCX und Präsentationen sind im [V6-Dateiindex](../meilenstein-1-und-2/v6/README.md) auf diesem Branch vorhanden. Die praktische Vorführung und die schulische Freigabe bleiben offen.
