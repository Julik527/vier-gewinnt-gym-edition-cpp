# JK AXIS | V8.2 – Maximum Stability & Data Integrity

Stand: 30.11.2026. Kandidat, keine Freigabe. Basis: `b89a4ade65f254469e5e692cd89dbd4e3de25958` (main, 26.11.2026).

## Befund und Umfang

Gezielte statische Prüfung der Persistenz, GUI-Aktionspfade, CMake, vorhandener Tests, Workflow-Metadaten, Release-Dokumentation und offenen Issues. Kein lückenloses Review jeder Quellcodezeile. Pflichtkonsole, Schulmaterial, GYM1, CMake und Packaging bleiben unverändert.

| Befund | Status |
|---|---|
| Pending-Flag bei begin/rematch/load verworfen | Schutz in MatchSession; Regression ergänzt |
| 2D ohne Retry-Schaltfläche, 3D Retry nur Ergebnis | Retry auf Ergebnis und Menü; R als Shortcut |
| Verlassen bei ungesichertem Sieg ohne Warnung | Bestätigung in beiden GUIs |
| GUI überschreibt beschädigte vorhandene Bestenliste | Validierung vor Ersatz; Byte-Erhalt getestet durch neue Regression |
| Veraltete Highscore-Snapshots | GUI-Gewinnspeicherung liest die aktuelle Liste und ergänzt genau einen Sieg; sequenzielle Zugriffe geprüft durch neue Regression. Echte parallele Zugriffe bleiben offen. |
| Pflichtkonsole behandelt fehlerhafte Score-Datei anders | Bewusst unverändert |
| GUI-Monolithen / gemeinsame Session-Logik | Offen, Issue #3 |
| Keine Releases, reale Geräteabnahme offen | Issues #2, #4 |
| Historische Issue-/Backlog-Verweise | #2–5 offen, keine offenen PRs vor Kandidat; Historie nicht umschreiben |

## CI/CD-Sicherheitsprüfung

Alle acht Workflows besitzen `contents: read`. Trigger: push, pull_request, workflow_dispatch; kein pull_request_target. Action-Referenzen nutzen Major-Tags (checkout@v4, setup-python@v5, upload-artifact@v4, setup-msys2@v2). Weiterer Hardening-Bedarf: unveränderliche Commit-SHAs nach Herkunftsprüfung, Dependabot für Actions, nicht benötigte Checkout-Credentials deaktivieren, Branch-Regeln separat prüfen. Keine Secret-Werte angefordert. Keine vollständige Supply-Chain-Freigabe. SFML nutzt einen Versions-Tag; Schullogo-Download und Rechte separat prüfen.

## Test- und Freigabestatus

Vorheriger grüner Build: [11 Jobs am 26.11.](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/actions/runs/45839901262), nicht der neue Commit. Neue Regressionen: blockierte Datei, Revanche/Neustart/Load-Sperre, Score-Reload-Sperre, Wiederholung ohne Doppelzählung, beschädigte Datei bytegenau erhalten, reparierte Rangliste plus einen Sieg übernehmen, sequenzielle veraltete Sitzungen ohne Datenverlust. Lokaler Clone scheiterte an DNS; Kandidat benötigt neue CI-Läufe. Keine Aussage über reale Windows-Bedienbarkeit oder Audio.

Vor Merge: C++-, Dokumentations- und Schulchecks prüfen; 2D/3D auf Windows mit blockiertem Ziel, Wiederholung, Abbruch und bewusster Beendigung testen. Korrupte Highscore-Datei zuerst separat sichern und prüfen; kein automatisches Löschen. Gleichzeitige Spielinstanzen bis zu einer gemeinsamen Sperr-/Delta-Lösung vermeiden. Keine automatische Zusammenführung.

Offene Issues [#2](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/issues/2), [#3](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/issues/3), [#4](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/issues/4), [#5](https://github.com/Julik527/vier-gewinnt-gym-edition-cpp/issues/5).
