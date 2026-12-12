<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/brand/jk-axis-precision-symbol-inverse.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/brand/jk-axis-precision-symbol.svg">
    <img src="assets/brand/jk-axis-precision-symbol.svg" alt="JK AXIS" width="88" height="92">
  </picture>
</p>

# Vier Gewinnt | Gym Edition

C++17-Schulprojekt für die Ausbildung zum Informationstechnischen Assistenten. Zwei bis vier Personen spielen am selben Rechner. Vier gleiche Spielsteine in einer waagerechten, senkrechten oder diagonalen Reihe gewinnen.

[![C++-Tests](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/actions/workflows/cpp-quality.yml/badge.svg)](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/actions/workflows/cpp-quality.yml)
[![Dokumente](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/actions/workflows/docs-quality.yml/badge.svg)](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/actions/workflows/docs-quality.yml)

Die Konsole ist die Schulabgabe. SFML-2D, OpenGL-3D und ein optionaler KI-Gegner sind Erweiterungen; sie werden getrennt gebaut.

| Spieler | Spielfeld |
|---|---|
| 2 | 7 × 6 |
| 3 | 9 × 8 |
| 4 | 11 × 10 |

## Orientierung

| Ziel | Einstieg |
|---|---|
| Lehrkraft / Pflichtabgabe | [Projektinfo](PROJEKTINFO.txt), [Schulkonsole](school/README.md) |
| Aktueller Vortrag | [V7.2 – M1 bis M3 und KI-Prompts](milestones/2026-12-02/README.md) |
| Entwicklung und Lernen | [Code-Lernpfad](docs/entwicklung/PROJEKT_LERNPFAD.md), [Architektur](docs/ARCHITECTURE.md) |
| Technische Prüfung | [GitHub Actions](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/actions), [Abnahmekriterien](docs/RELEASE_ABNAHME.md) |

## Schnellstart

Voraussetzung: C++17-Compiler und CMake ab 3.16. Für die Schulversion ist keine Grafikbibliothek nötig.

~~~sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
~~~

Das Programm liegt je nach Generator unter `build/vier-gewinnt` (Linux), `build/vier-gewinnt.exe` (Windows/Ninja) oder `build/Debug/` (Visual Studio).

Mit CMake ab 3.21 und Ninja sind auch diese Befehle möglich:

~~~sh
cmake --preset console
cmake --build --preset console
ctest --preset console
~~~

Weitere Presets: `gui2d`, `gui3d` und `ai`. Für die Grafikversionen werden CMake ab 3.28 und zusätzlich die [SFML-/OpenGL-Voraussetzungen](docs/WINDOWS_QUICKSTART.md) benötigt. Unter Windows empfiehlt sich ein UCRT64-Terminal oder die [VS-Code-Konfiguration mit vier F5-Profilen](docs/VS_CODE_DEBUG.md).

F5 und der Terminal-Build verwenden dieselben Presets und getrennte Build-Ordner.

## V9.0: Intelligent Arena (Entwicklungskandidat)

Die zusätzliche 2D-KI-Arena bietet Mensch gegen KI, drei Stufen, Replay und lokal gespeicherte Statistiken. Mit dem vorhandenen Grafik-Preset:

```powershell
cmake --preset gui2d
cmake --build --preset gui2d --target vier-gewinnt-arena --parallel 2
.\build-preset-gui2d\vier-gewinnt-arena.exe
```

[Anleitung, Datenformat und Abnahmekriterien](docs/V90_INTELLIGENT_ARENA.md). Keine veröffentlichte Endabnahme; reale Windows- und Grafiktests bleiben offen. Die vier bisherigen F5-Profile und die Pflichtkonsole bleiben unverändert.

## Schulabgabe und Präsentation

**[AB51 – zentrale Anforderungs- und Nachweismatrix](docs/schule/SCHULANFORDERUNGEN_51_STATUS.md)** · [Abschlusspräsentation (HTML, offline)](praesentation/ABSCHLUSS_AB51.html) · [Generalprobe](docs/schule/GENERALPROBE_2027.md) · [Release-Plan](docs/schule/AB51_RELEASE.md). Die V7.2 bleibt der Kurzvortrag; der Abschlussvortrag ist separat.

~~~sh
python scripts/package-school-console.py
python scripts/package-school-console.py --verify
~~~

- [PROJEKTINFO.txt – Pflichtangaben für die Lehrkraft](PROJEKTINFO.txt)
- [Schulabgabe: Anleitung und Checkliste](school/README.md)
- **[Einzelpräsentation V7.2 – M1 bis M3, Herr Funke](milestones/2026-12-02/README.md)**
- [Archiv der früheren Meilensteine](archiv/README.md)

Die aktive V7.2 umfasst zehn Folien; persönliche Vorführung und Lehrkraftabnahme bleiben offen.

## Quellcode

[Kurzer Code-Kompass für das Fachgespräch](docs/entwicklung/CODE_KOMPASS.md).

| Datei | Aufgabe |
|---|---|
| [Board.cpp](src/Board.cpp) | Spielfeld, Schwerkraft und Gewinnprüfung |
| [Game.cpp](src/Game.cpp) | Eingaben, Menüs und Konsolenspiel |
| [GameViews.cpp](src/GameViews.cpp) | Lesende Konsolenansichten |
| [GameStorage.cpp](src/GameStorage.cpp) | Spielstände und Highscores |
| [GameState.h](include/GameState.h) | Gemeinsame Zugverwaltung und GYM1-Spielstände |
| [MatchSession.cpp](src/MatchSession.cpp) | Match-Zustand für die Grafikversionen |
| [Player.h](include/Player.h) | Spielername und Symbol |
| [ConsoleUI.cpp](src/ConsoleUI.cpp) | Konsolendarstellung |

[Architektur](docs/ARCHITECTURE.md) · [Dokumentation](docs/README.md) · [Projektverlauf](milestones/README.md) · [Abgabedateien](docs/schule/ABGABEDATEIEN.md)

## Tests und Nachweise

[V9.0 Intelligent Arena](docs/V90_INTELLIGENT_ARENA.md) · [V8.4 Architecture & Performance](docs/V84_ARCHITECTURE_PERFORMANCE.md) · [V8.3 Security & Concurrency](docs/V83_SECURITY_CONCURRENCY.md) · [V8.2-Audit](docs/V82_INTEGRITY_AUDIT.md) · [Tests und Qualität](docs/QUALITY_AND_TESTS.md) · [Abnahmekriterien](docs/RELEASE_ABNAHME.md) · [Änderungen](CHANGELOG.md) · [KI-Nutzung](school/KI_NUTZUNG.md) · [Lizenzen](docs/LICENSING.md)

Automatisierte Tests ersetzen keine praktische Vorführung auf dem Schul-PC. Die Originalunterlagen und früheren Prüfnachweise bleiben erhalten.
