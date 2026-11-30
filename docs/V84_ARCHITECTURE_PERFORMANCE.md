# JK AXIS | V8.4 – Architecture & Performance

Entwicklungskandidat vom 30.11.2026. Basis: `ccc8b725a788a7cae7b16ebdfebaaae928acbe02` (V8.3-Merge). Keine Release-Freigabe.

## Gezielte Architektur

- Board: Raster bleibt die öffentliche Ansicht; Spaltencache und Steinzahl werden bei jedem erfolgreichen Drop/Undo gemeinsam aktualisiert. Der private Cache umfasst 11 Zeilenindizes und einen Zähler; Kopien enthalten ihren eigenen Zustand. Ungültige Operationen verändern ihn nicht.
- KI: `GymAiSearch.h` kapselt statische Geometrie, Positionsschlüssel und Cache. 69 Fenster werden zur Compile-Zeit erzeugt. Normal und Schwer behalten die bisherigen Tiefen und Heuristik. Cache mit 2048 bzw. 32768 Einträgen, pro Wahl neu erstellt; volle Schlüsselprüfung, nur exakte Werte oder sichere Alpha-Beta-Cutoffs. Keine persistente KI-Datei.
- 2D: `MatchSession::topScores` erstellt eine begrenzte deterministisch sortierte Rangliste. Die GUI hält maximal 11 Zeilen beim Öffnen der Bestenliste; keine Kopie/Sortierung der kompletten Score-Map pro Frame. Keine Live-Aktualisierung von externen Dateischreibern.

## Algorithmische Kosten

| Operation | V8.3 | V8.4 |
|---|---|---|
| Nächste freie Zeile | O(R) | O(1) |
| Steinzahl / Vollprüfung | O(R×C) | O(1) |
| Drop / Undo | O(R) | O(1) |
| KI-Heuristik | Kandidatenfenster prüfen | 69 gültige Fenster direkt besuchen |
| KI-Suche | Wiederholte Positionen erneut untersuchen | Begrenzter Cache, Wiederverwendung zulässiger Werte |
| 2D-Rangliste (N Einträge, K=11) | O(N log N) je Frame | O(N log K) beim Öffnen, O(K) Darstellung je Frame |

Komplexität beschreibt Algorithmen, keine gemessenen FPS. Siegprüfung bleibt unverändert. Cache benötigt zusätzlichen RAM; Worst-Case-Suchkomplexität bleibt exponentiell.

## Prüfplan und Messmethodik

- Bestehende 360 Board-Referenzspiele: Spalten- und Steinzähler nach jedem Schritt, Kopieren/Verschieben und vollständiges Leeren in zufälliger Reihenfolge zusätzlich prüfen.
- KI-Referenz `tests/ai_reference_v83.cpp` enthält die eingefrorene V8.3-Suche ausschließlich für Tests. Vergleich auf 12 festen Positionen, beide Symbole, Normal/Schwer (48 Fälle): Zug, Bewertung, unverändertes Board; aggregierte Suchknoten müssen sinken, Cache-Treffer vorhanden.
- Beide KI-Implementierungen werden mit demselben aktuellen Board kompiliert. Damit isoliert der Vergleich die KI-Änderung; er ist kein vollständiger V8.3/V8.4-Laufzeitvergleich. Laufzeit wird beobachtet, nicht als instabile CI-Schwelle verwendet. Windows-Kandidatenworkflow gibt Messdaten explizit aus.
- Ranking-Regression prüft Begrenzung, Gleichstand, unveränderte Scores. Separate Schulabgabe und V8.3-Mehrprozess-Tests erneut prüfen.

## Kompatibilität und offene Grenzen

C++17, alle Spielvarianten, GYM1, Highscore-Format, Dateisperre und Schulmenüs unverändert. Board-Implementierung und Board-Tests werden in zukünftige Schul-ZIPs übernommen; historische Unterlagen und bestehende Archive werden nicht bearbeitet. Kein neues Gameplay, keine Abhängigkeiten, kein automatischer Merge. GUI-FPS/GPU-Profiling und manuelle Windows-Abnahme stehen aus. Vollständige Aufteilung der GUI-Monolithen sowie Konsolen-/GUI-Sitzungsvereinheitlichung werden bewusst separat geplant. V8.3-Grenzen (RAM-Pending, alte Writer, GYM1-Parallelität) bleiben bestehen.
