# Änderungsprotokoll

## V9.1 – Readable Code (Entwicklungskandidat, 08.12.2026)

- Große GUI-Dateien nach Einstieg, Steuerung und Rendering aufgeteilt; keine neue Spielvariante.
- Konsolenansichten und Dateioperationen von der Rundensteuerung getrennt.
- Gemeinsamer Audiocheck für 2D und 3D.
- CMake, Schul-ZIP-Allowlist, Konsistenztests und Code-Kompass angepasst.
- Keine Release-Freigabe; CI und reale Windows-Abnahme erforderlich.

## In Entwicklung

- V9.0-Kandidat: eigenständige SFML-Intelligent-Arena mit drei KI-Stufen, asynchroner Suche, Paar-Undo, Ergebnisanzeige und interaktivem Replay mit Autoplay.
- Persistente, pro Stufe getrennte Sieg-/Niederlagen-/Remis-Statistik mit V8.3-Dateisperre, Wiederholung fehlgeschlagener Schreibvorgänge und separater Datei. Keine Vermischung mit Multiplayer-Highscores.
- Grafikfreie Arena-Session-Tests, Headless- und mehrstufiger Fenster-Smoke-Test, Windows-Kandidaten-ZIP mit SHA-256-Prüfung.

- V8.4-Kandidat: Board verwaltet Spaltenhöhe und Steinzahl inkrementell; O(1) für nächste freie Zeile, Steinzahl, Vollprüfung und Undo bei unveränderter API.
- KI: vorkompilierte 69 Viererfenster, begrenzte Transpositionstabelle mit vollständigem Positionsschlüssel und Alpha-Beta-Schranken; Normal/Schwer behalten Tiefe, Bewertungsfunktion und Mitte-zuerst-Reihenfolge.
- 2D-Bestenliste: begrenzte Rangliste beim Öffnen statt vollständiger Kopie und Sortierung pro Frame. Referenzvergleich mit V8.3, erweiterte Board- und Ranking-Regressionen.

- V8.3-Kandidat: Gemeinsame Betriebssystem-Sperre für Highscore-Transaktionen in Konsole, 2D und 3D; Delta-Updates, begrenzte Parser-Eingabe, sichere Snapshot-Exporte und Mehrprozess-Regression. C++17, GYM1 und Highscore-Textformat bleiben kompatibel.
- CI: alle externen Action-Referenzen auf überprüfte Commit-SHAs fixiert, Checkout-Credentials deaktiviert, Dependabot für Actions konfiguriert. Keine automatische Zusammenführung.

- V8.2-Kandidat: Ausstehende GUI-Highscores bleiben bis zur erfolgreichen Sicherung sichtbar; Revanche, Neustart und Laden sind bis dahin gesperrt. Beide GUIs ermöglichen Wiederholung; beschädigte Highscore-Dateien werden nicht still ersetzt. GUI-Siege werden auf die aktuell gültige Bestenliste angewendet statt veraltete Snapshots zu überschreiben. Regressionstests und Auditstatus ergänzt. Keine Freigabe vor CI und praktischer Abnahme.

- KI: direkt spielbare Bedrohungen bewerten, Normal/Schwer bis Tiefe 4/7, Suchzüge per Undo, Zugtipps und Rücknahme eines Zugpaars; Replay markiert finale Gewinnzellen.

- Gemeinsame Zugverwaltung und GYM1-Validierung für Konsole und Grafikversionen.
- CMake-Presets für Konsole, 2D, 3D und KI; F5 und Demo verwenden dieselben Build-Pfade.
- Gemeinsame HUD-Zeichenfunktionen für beide Grafikversionen; Logos und Farbwerte bleiben erhalten.
- Kürzere Startseite mit direktem Zugang zur Schulabgabe und zum Versionsregister.
- Windows-Kompatibilität: Makrokollision im Viewport-Selbsttest behoben.
- 3D-Audiobedienung: getrennte Zeilen für Lautstärke und Status; lange Audiomeldungen in 2D und 3D auf verfügbare Breite begrenzt.
- 2D-Audiobedienung: eigener kompakter Bereich unter der Kopfzeile mit getrennten Status- und Lautstärkezeilen; Meldungen im Fußbereich begrenzt.
- Abnahme der Änderungen steht noch aus.

## 17.11.2026: Meilenstein- und Dateinavigation

- Verweisordner `milestones/`, `deliverables/` und `quality/` für Meilensteine, wichtige Unterlagen und Prüfnachweise angelegt.
- Bestehende PDFs, PowerPoints und Quellcodedateien bewusst nur verlinkt, nicht dupliziert oder verschoben.
- Haupt-README und Dokumentationsindex um direkte Navigation erweitert; historische Nachweise bleiben unverändert.
- Kein Eingriff in Spiellogik, Build-Konfiguration, Workflows oder bisherige Git-Historie.

## 11.11.2026: GUI-Wartbarkeit und aktuelle Installationshinweise

- Systemschrift und Unicode-Pfadprüfung für 2D und 3D gemeinsam in `src/gui/GymPlatform.h`.
- Klassische OpenGL-Zeichenfunktionen nach `src/gui/Gym3DRender.h` ausgelagert.
- Veraltete Entwicklungsbranch-Anweisungen im Windows-Quickstart berichtigt.
- Technische Release- und Abnahmekriterien unter `docs/RELEASE_ABNAHME.md` dokumentiert.


## 11.11.2026: Abgabeweg ausschließlich Konsole (PR-Vorschlag)

- Eigenständiges, quelloffenes C++17-Konsolen-Schulabgabe-ZIP per Datei-Allowlist und SHA-256-Manifest.
- Nur die Konsolenquellen, passende Unit-/Property-/Integrationstests und schulbezogene Dokumente gelangen ins ZIP.
- Isoliertes CMake für das Abgabepaket ohne SFML/OpenGL, Windows-/Linux-Prüfung in Debug und Release.
- Handout, Fachgesprächsleitfaden, Abgabecheckliste, KI-Nutzungs- und echtes manuelles Testprotokoll ergänzt.
- Grafische 2D- und 3D-Entwicklungen im Repository bleiben unverändert, sind aber keine Schulabgabe.


## 31.10.2026: Eigenständige OpenGL-3D-Arena

- Freiwilliges `vier-gewinnt-3d`-Programm mit räumlichen Materialien, beleuchteten 3D-Steinen, Metallrahmen, Perspektive, Tiefentest und Orbit-Kamera.
- Cinematisches, sofort überspringbares Intro, Fallanimationen, pulsierender Auswahlring und Gewinn-Partikel.
- Kompatible `MatchSession` mit zwei bis vier Spielern, Namenseingabe, Undo, Revanche, GYM1-Speicherung und Highscores.
- Vorhandener eigener Original-Soundtrack; keine externen Musik-/3D-Assets.
- SFML-freie 3D-Mathematiktests, OpenGL-CMake-Ziel, VS-Code-F5-Profil, Windows-Preflight und plattformübergreifende CI-Prüfung ergänzt.
- Sicht- und Hörtests auf der echten Hardware bleiben offen.


## 31.10.2026: Neue 2D-Oberfläche und originaler Soundtrack

- Eigenständige, prozedural generierte elektronische Komposition mit 116 BPM, Stereo, vier Harmonien, Bass, Synth-Pad, Arpeggio, ergänzender Melodie und Drum-Layer.
- Klangerzeugung in reinem C++17 (`GymSoundtrack.h`) von SFML-Audiowiedergabe getrennt; automatischer Offline-Test prüft Peak-Pegel, Datenlänge, Stereo, Wiederholbarkeit und leisen Loop-Übergang.
- Neues JK-AXIS-Interface mit kontrastreichen Karten, abgerundeten Buttons, Menü-Arenavorschau und besser hervorgehobenem aktiven Spieler sowie Gewinnfeldern.
- Musik bleibt standardmäßig ausgeschaltet. F9 schaltet ein/aus, F10/F11 beziehungsweise die Minus-/Plus-Schalter regeln 0 bis 100 %.
- Keine externen Musiktitel oder urheberrechtlich fremden Samples.
- Echte Sicht- und Hörtests auf einem Windows-Rechner bleiben für die endgültige Abnahme erforderlich.


## 31.10.2026: Unicode-Pfadkorrektur der Windows-2D-Anwendung

- GUI-Code verwendet für den tatsächlichen Windows-Programmpfad die UTF-16-API `GetModuleFileNameW` statt eines aus `argv[0]` konvertierten ANSI-Pfads.
- `--path-self-test` prüft die Dateipfadermittlung ohne Fenster; der MSYS2-UCRT64-CI-Job startet die EXE zusätzlich aus einem Pfad mit `ß` und `Ü`.
- Unterschied zwischen veralteter lokaler EXE und aktualisiertem Quellcode dokumentiert.

## 31.10.2026: Lokaler 2D-Start und UCRT64-GUI-Nachweis

- Windows-2D-Schnellstart für den tatsächlichen lokalen Fehlerfall: `main` statt GUI-Branch, fehlende Quellcode-Datei, CMake/Ninja und GDB-Sonderzeichenpfad.
- Read-only Diagnoseskript `scripts/check-2d.ps1` mit Abhängigkeits-, Branch- und Build-Pfadkontrolle.
- `scripts/demo.ps1` gibt bei fehlendem 2D-Quellcode und fehlenden MSYS2-Werkzeugen aussagekräftige Hinweise.
- GitHub Actions erhält einen eigenständigen SFML-3.1-GUI-Build mit MSYS2 UCRT64 / GCC. Dieser Job ist von einem erfolgreichen Windows-MSVC-GUI-Build zu unterscheiden.

## 31.10.2026: Datensicherheit und verifizierbare Windows-Auslieferung

- Gemeinsamer strikter `ScoreFile.h`-Parser für Highscores in Konsole und GUI. Beschädigte, doppelte oder abgeschnittene Records werden vor Zustandsänderung abgewiesen.
- `AtomicFile.h`: eindeutige temporäre Dateinamen statt eines festen `.tmp`-Namens. Keine Freigabe für konkurrierende, unkoordinierte Prozesse.
- Zusätzliche Unit- und Integrationstests für Datenintegrität und Temp-Kollisionen; überholte Fehlererwartungen an die neue Semantik angepasst.
- GitHub Actions ergänzt um MSYS2 UCRT64 Debug und Release sowie eine Windows-ZIP-Paketierung mit Self-Test und SHA-256.
- README verschlankt, reale Projektgrenzen hervorgehoben; [Abnahmecheckliste](docs/pruefung/RELEASE_CHECKLIST.md) und [Lizenzhinweise](docs/LICENSING.md) ergänzt.
- Manuelle GUI-, Audio-, Zweitgerät- und Präsentationsabnahme weiterhin offen. Nur tatsächlich grüne CI-Jobs zählen als nachgewiesen.


## 28.10.2026: Entwicklungsstand Gym Edition 2.0

### Gestaltung und Projektdokumentation

- JK-AXIS-Präzisionssymbol in README und Projektunterlagen integriert. Historische Logo-Migration: `ea8bbef8`.
- Kommentarrichtlinien mit Dateiköpfen und verständlicher Schülersprache ergänzt.
- Heutigen Entwicklungsverlauf, Fehlerberichte, KI-Prompts, tatsächliche CI-Ergebnisse und offene Zielgeräteprüfung dokumentiert.
- Präsentation auf Konsole plus echte 2D-GUI aktualisiert. Alte Planungsunterlagen in den PDF-Nachträgen eindeutig als historisch eingeordnet.

### Bedienung und Stabilität

- Geführter Start, Fortsetzen, Ergebnisbildschirm und Revanche.
- Trainings-Arena, dauerhafte Vorschau, lesbare lange Namen und sichtbare Gewinnlinie.
- Sicherer Dateiersatz über `.tmp`; vorhandene Dateien bleiben bei den geprüften Fehlerfällen erhalten (`30ea62f`, danach gemeinsamer Helfer `34765ca`).
- Echte Fallbilder statt Punkt-Fortschritt (`4558ba3`, `3a13d28`).
- Beschädigten Markdown-Testplan repariert und Strukturprüfung ergänzt (`681b663`, `bb96456`).

### Zusätzliche 2D-Version

- Optionales SFML-3.1.0-Ziel mit Maus/Tastatur und testbarer MatchSession (`17d5aee`, `fa594f3`).
- Synthetischer 120-BPM-Beat, F9-Schalter, gut hörbarer Melodiebereich und Audio-Gerätediagnose (`939e5f2`, `ff83551`, `274d98a`). Hörtest bleibt offen.
- Schullogo mit Quellenhinweis, alternativer Bezugsquelle bei HTTP 429 und lokaler Installation. Skalierte JPEG-Kopie eingecheckt (`b7c9f44`, `7c50fef`, `702bdf7`).
- Beide Vorführwege nacheinander über `scripts/demo.ps1` (`6e42b08`).
- UCRT64-Suchpfad in beide GUI-Build-Aufgaben aufgenommen (`ab83df11`). Lokaler Wiederholungsversuch noch offen.

### Verifikation und Übergabe

Sechs C++-/GUI-Jobs und Dokumentenjob am Ausgangscommit `02eb79f8` erfolgreich. Beleg: [CI-Snapshot](docs/evidence/CI_SNAPSHOT_2026-10-28.json). Keine automatische Übernahme des [Draft-PR #1](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/pull/1) nach `main`. Windows-F5, Hörtest, vollständige manuelle Spielrunde und PowerPoint-/Beamerprobe sind weiterhin offen.

## 25.10.2026: Abgabegrundlage

Anforderungsanalyse, ursprüngliches Klassenmodell, Backlog, KI-Protokoll, Präsentation und historische Linux-Tests. Die acht PDF-/PPTX-Dateien wurden im Upload-Commit `53612455` veröffentlicht. Die ursprünglichen Nachweise bleiben als Historie erhalten.
