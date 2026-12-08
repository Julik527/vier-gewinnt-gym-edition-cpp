/**
 * @file src/GameStorage.cpp
 * @brief Speichert und lädt Konsolenspielstände und Highscores.
 * @details GYM1, validierte Snapshots und ausstehende Siege.
 * @par Abhängigkeiten
 * Game.h, ScoreFile.h, C++17.
 * @par Wichtige Randbedingungen
 * Dateiformate und vorhandene Fehlerbehandlung bleiben unverändert.
 */
#include "Game.h"
#include "ScoreFile.h"
#include <filesystem>
#include <iostream>
#include <limits>
#include <utility>

using namespace std;

// Speichert den Spielstand als Textdatei, damit man später weiterspielen kann.
bool Game::saveGame(const string& path) const {
    return active_ && gym::writeGame(path, board_, players_, history_, current_);
}

bool Game::loadGame(const string& path) {
    gym::SavedGame saved;
    if (!gym::readGame(path, saved)) return false;

    board_ = std::move(saved.board);
    players_ = std::move(saved.players);
    history_ = std::move(saved.history);
    current_ = saved.current;
    chosenPlayers_ = static_cast<int>(players_.size());
    chosenNames_.clear();
    for (const auto& player : players_) chosenNames_.push_back(player.getName());
    active_ = true;
    resultPending_ = false;
    lastWinner_.clear();
    lastWinningCells_.clear();
    round_ = 1; // GYM1 speichert keine Rundennummer.
    return true;
}

// Liest nur einen vollständig geprüften Snapshot.
void Game::loadHighscores() {
    if (gym::readScoreSnapshot("data/highscore.txt", highscores_, gym::validPlayerName)) return;
    error_code error;
    if (std::filesystem::exists("data/highscore.txt", error) || error)
        cerr << "Warnung: Beschaedigte oder nicht lesbare Bestenliste wird ignoriert.\n";
}

// Nur noch nicht gesicherte Siege hinzufügen; kein veralteter Gesamtstand.
bool Game::saveHighscores() {
    if (pendingWins_.empty()) return true;
    if (!gym::recordScoreWins("data/highscore.txt", pendingWins_, highscores_, gym::validPlayerName))
        return false;
    pendingWins_.clear();
    return true;
}

void Game::addWin(const string& name) {
    auto& victories = highscores_[name];
    if (victories < numeric_limits<int>::max()) ++victories;
    auto& pending = pendingWins_[name];
    if (pending < numeric_limits<int>::max()) ++pending;
    if (!saveHighscores())
        cerr << "Warnung: Highscore konnte nicht gespeichert werden. Erneuter Versuch beim naechsten Sieg, Bestenliste oder Beenden.\n";
}
