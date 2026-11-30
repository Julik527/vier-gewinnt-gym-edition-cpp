/**
 * @file include/MatchSession.h
 * @author Julian Krauß
 * @date 2026-11-12 (Dokumentationsstand)
 * @par Projekt
 * Vier Gewinnt | Gym Edition (C++17)
 * @par Schule
 * Bernd-Blindow-Schule Ravensburg
 * @par Klasse
 * ITA25/9
 * @par Unterricht
 * Programmiertechnik (C++)
 * @par Fachlehrer
 * Dr. Litera
 * @brief Deklariert den gemeinsamen Spielzustand der 2D- und 3D-Version.
 * @details MatchSession verwaltet Spieler, Zughistorie, Runden, Sieger, Gewinnzellen, GYM1 und die Bestenliste.
 * @par Abhängigkeiten
 * Board, Player und C++17; GUIs benötigen keine eigene Gewinnlogik.
 * @par Wichtige Randbedingungen
 * Fehlerhafte Dateien dürfen laufende Partien nicht verändern; scoreSaved_ meldet ausstehende Highscore-Speicherung.
 */

#pragma once
#include "Board.h"
#include "Player.h"
#include "GameState.h"
#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

using GymMove = gym::Move;

class MatchSession {
public:
    MatchSession();
    // Startet nur mit 2 bis 4 gültigen, unterschiedlichen Namen.
    // Bei ungültiger Eingabe oder ausstehender Highscore-Sicherung bleibt die Session unverändert.
    bool begin(const std::vector<std::string>& names);
    // Ein Zug ist nur während eines aktiven Spiels erlaubt.
    // Sieg/Remis beenden die Runde, sonst wechselt der aktuelle Spieler.
    bool drop(int zeroBasedColumn);
    // Setzt nur den letzten Zug einer noch laufenden Runde zurück.
    bool undo();
    // Neue Runde erst nach erfolgreicher Highscore-Sicherung.
    bool rematch();
    // Schreibvorgänge verwenden eine temporäre Datei; GYM1 bleibt kompatibel.
    bool save(const std::string& path = "data/savegame.txt") const;
    // Prüft die komplette Zugfolge durch Nachspielen; keine Teilübernahme bei Fehlern.
    bool load(const std::string& path = "data/savegame.txt");
    // Keine Überschreibung ausstehender Siege durch erneutes Laden.
    bool loadScores(const std::string& path = "data/highscore.txt");
    // Expliziter Snapshot-Export; bei ausstehendem Sieg nicht erlaubt.
    bool saveScores(const std::string& path = "data/highscore.txt") const;
    // Speichert genau den ausstehenden Sieg auf Basis der aktuell gültigen Datei.
    // Wiederholungen nach Erfolg sind ohne erneute Gutschrift; gemeinsame Prozesssperre.
    bool retryPendingScoreSave();

    const Board& board() const { return board_; }
    const std::vector<Player>& players() const { return players_; }
    const std::vector<std::pair<int, int>>& winLine() const { return winLine_; }
    const std::string& winner() const { return winner_; }
    const std::map<std::string, int>& scores() const { return scores_; }
    int current() const { return current_; }
    int round() const { return round_; }
    bool active() const { return active_; }
    bool finished() const { return finished_; }
    bool scoreSaved() const { return scoreSaved_; }
    int wins(const std::string& name) const;
    // Begrenzte Rangliste; Siege absteigend, bei Gleichstand Name aufsteigend.
    std::vector<std::pair<std::string, int>> topScores(std::size_t limit) const;
    static bool validName(const std::string& name);

private:
    Board board_{2};
    std::vector<Player> players_;
    std::vector<GymMove> moves_;
    std::map<std::string, int> scores_;
    std::vector<std::pair<int, int>> winLine_;
    std::string winner_;
    int current_ = 0;
    int round_ = 1;
    bool active_ = false;
    bool finished_ = false;
    // false: Gewinn im Speicher gezählt, aber noch nicht auf Platte gesichert.
    bool scoreSaved_ = true;
};
