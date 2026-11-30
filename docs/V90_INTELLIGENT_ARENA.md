# JK AXIS | V9.0 – Intelligent Arena

Entwicklungskandidat vom 30.11.2026 auf V8.4 (`8947d3e81f676dc320d0d34b6af8ded1665c2668`). Zusätzliches SFML-2D-Programm; keine Release-Freigabe.

## Start

CMake ab 3.28, bestehende SFML-3.1-Voraussetzungen. Aus dem Repository-Stammordner:

```powershell
cmake --preset gui2d
cmake --build --preset gui2d --target vier-gewinnt-arena --parallel 2
.\build-preset-gui2d\vier-gewinnt-arena.exe
```

Linux: `./build-preset-gui2d/vier-gewinnt-arena`. Alternativ das CI-Artefakt `intelligent-arena-windows-msvc` nach erfolgreichem Windows-Job entpacken und die EXE aus einem beschreibbaren Ordner starten. Gegebenenfalls MSVC-Laufzeit installieren.

## Bedienung

Mensch (blau, DU, intern R) beginnt gegen KI (gold, intern B). Einfach, Normal, Schwer vor dem ersten Zug auswählen. Maus oder Ziffern 1–7 setzen einen Stein. KI-Suche läuft auf einer Kopie im Hintergrund; währenddessen sind Spielzüge und Neustart gesperrt. U nimmt ein vollständiges Mensch/KI-Zugpaar einer laufenden Partie zurück. Neues Duell verlangt bei laufender Partie eine Bestätigung; abgebrochene Partien zählen nicht. Nach Spielende Replay öffnen, erster/letzter Zug, vor/zurück und Play/Pause (Pfeile, Leertaste). Die Originalpartie bleibt unverändert. Replay bleibt bis zum nächsten Duell im RAM und wird nicht auf Platte archiviert.

## Statistik

Pro Stufe und gesamt: Siege, Niederlagen, Remis, Anzahl abgeschlossener Duelle, Siegquote (ganzzahlige Prozentanzeige; Siege / alle abgeschlossenen Duelle). Letzte KI-Suche: besuchte Knoten, Cache-Treffer und gemessene Dauer (ms, keine garantierte Latenz). Die Statistikdatei `data/arena_stats.txt` befindet sich relativ zum Startordner und verwendet neun erlaubte Schlüssel (`easy.win`, `normal.loss`, `hard.draw` usw.). ScoreFile-Sperre und atomare Delta-Updates verhindern verlorene Updates kooperierender aktueller Prozesse. Beim Fehler bleibt das Ergebnis vorgemerkt; R bzw. Retry wiederholt, neue Duelle sind gesperrt. Statistikanzeige zeigt gespeicherte Ergebnisse; Aktualisieren lädt den aktuellen Stand. Beschädigte Dateien werden nicht überschrieben. Lock-Datei nicht löschen. Keine Verbindung zu `highscore.txt` oder GYM1; keine Cloud. Ein erzwungenes Prozessende kann ungesicherte RAM-Daten verlieren. Kein Schutz gegen absichtliche Bearbeitung durch externe Prozesse.

## Architektur und Prüfung

`ArenaSession` (grafikfrei) → Board, GymAi, GymReplay, ScoreFile. `ArenaMain.cpp` → SFML, GymHud, GymPlatform. Worker liefert nur KI-Entscheidung und Zeitmessung, UI-Thread verarbeitet sie. Keine neuen Drittanbieterabhängigkeiten. Die beendete KI-Suche kann beim Schließen kurz abgewartet werden; kein Abbruchsignal. Dateisperren können bei Konflikt bis etwa zwei Sekunden blockieren.

- Unit-Tests: Reihenfolge, ungültige Züge, echte KI, Paar-Undo, Gewinn/Niederlage/Remis, Replay-Isolation, Neustart, veraltete Statistik-Snapshots, beschädigte Datei, Retry und Deltaintegrität.
- Headless GUI-Self-Test und Linux/Xvfb-Fenstertest mit asynchronem KI-Zug, Undo, Ergebnisanzeige, Replay-Ansichten und erneuter Statistiklesung in isoliertem Temp-Ordner; Windows-Kandidaten-ZIP aus geprüfter EXE, DLLs, Anleitung, Commit-ID und SHA-256.
- Bestehende C++-, GUI-, Schul-ZIP- und Dokumentenprüfungen müssen grün sein. Manuelle Bedienung, visuelle Abnahme, reale Windows-Installation und Profiling bleiben gesonderte Abnahmepunkte.
- Keine neue 3D-KI, keine persistente Replay-Bibliothek, kein Arena-Audio, kein Netzwerkmodus. Die bestehenden vier Programme, Schulunterlagen, Speicherformate und F5-Profile bleiben erhalten.
