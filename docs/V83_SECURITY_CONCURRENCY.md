# JK AXIS | V8.3 – Security & Concurrency

Entwicklungskandidat vom 30.11.2026, Basis `bd48113ba1b352e675f548711ebf2fef8c9974fa`. Keine Release-Freigabe.

## Transaktionsmodell

Konsole, 2D und 3D verwenden `ScoreFile.h`. Eine persistente Sidecar-Datei `highscore.txt.lock` wird exklusiv über Windows-Handles bzw. POSIX flock gesperrt. Die Sperre gilt vom Lesen bis zum atomaren Ersetzen der Highscore-Datei. Betriebssysteme geben Handles bei Prozessende frei. Keine Löschung der Sperrdatei während laufender Programme. Blockierte Writer brechen nach etwa zwei Sekunden ab und behalten ungesicherte Siege im RAM; die Konsole wiederholt beim nächsten Sieg, Aufruf der Bestenliste oder Beenden. Expliziter Snapshot-Export darf keine anderslautende vorhandene Liste überschreiben. Fehlende Score-Dateien beginnen leer; absichtlich gelöschte Dateien werden nicht durch veraltete Snapshots wiederbelebt.

Maximal 512 Bytes je Zeile, 1 MiB pro Highscore-Datei. Lesen und Schreiben verwenden dieselben Größenlimits; ungültige Daten werden nicht teilweise übernommen. Symlinks zur Highscore-Datei und zur Sperrdatei werden abgelehnt (keine Garantie gegen hostile Verzeichnis-Manipulationen). GYM1 bleibt unverändert. Kein Stromausfall-/Crash-Journal; ein vor dem Commit im RAM befindlicher Sieg kann bei erzwungenem Prozessende verloren gehen. Keine Unterstützung für konkurrierende ältere Writer, Netzwerkdateisysteme oder gleichzeitige GYM1-Speicherung.

## CI/CD

Alle acht Workflow-Dateien: externe Actions auf die am 30.11.2026 per GitHub Commit-API aufgelösten SHAs fixiert; Checkout speichert keine Credentials. Wöchentliche Dependabot-Prüfung der GitHub Actions konfiguriert. Keine Secret-Werte abgefragt, keine Branch-Regeln geändert. Branch-Schutz war im V8.2-Audit nicht lesbar (403); weiterhin separat prüfen. Transitive Action-Abhängigkeiten, Compiler-/Paketquellen, SFML und Logo-Download nicht vollständig gehärtet.

## Prüfplan

- C++-Unit-Tests: Parsergrenzen, ungültiger Stream, Sättigung, Retry und Schutz veralteter Snapshot-Exporte.
- Mehrprozess-Test: vier unabhängige Score-Worker und zwei echte Konsolenprozesse, insgesamt 82 neue Siege; Lock-Timeout, erzwungenes Prozessende, erneute Sperre und unveränderte korrupte Datei.
- Separate Schulabgabe: gleiche Menüs, Spielregeln, Dateiformate und Allowlist; nur Persistenzimplementierung und notwendiger Thread-Link geändert. Historische Schulunterlagen und alte ZIPs unverändert.
- CI-Nachweis auf exaktem Kandidaten-Commit; lokale Git-Kopie wegen DNS nicht verfügbar. Manuelle Windows-GUI-Abnahme, vollständiges Quellcode-Audit, crash-durable Journal und Release bleiben offen.
