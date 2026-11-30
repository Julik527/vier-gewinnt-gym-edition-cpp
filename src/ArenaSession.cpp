/**
 * @file src/ArenaSession.cpp
 * @brief Implementiert die grafikunabhaengige Arena-Logik.
 * @details Legale Zuege, Ergebnis-Delta unter Dateisperre und isolierte Replay-Snapshots.
 * @par Abhängigkeiten
 * ArenaSession, ScoreFile und C++17.
 * @par Wichtige Randbedingungen
 * Abbruch zaehlt nicht als Duell; Statistikdatei bleibt von Multiplayer-Highscores getrennt.
 */
#include "ArenaSession.h"
#include "ScoreFile.h"
#include <stdexcept>
#include <utility>

namespace {
const char* levelKey(gym::AiLevel level) {
    switch (level) {
        case gym::AiLevel::Easy: return "easy";
        case gym::AiLevel::Normal: return "normal";
        case gym::AiLevel::Hard: return "hard";
    }
    throw std::invalid_argument("Arena: ungueltige Schwierigkeit");
}
bool validKey(const std::string& key) {
    for (const char* level : {"easy", "normal", "hard"})
        for (const char* result : {"win", "loss", "draw"})
            if (key == std::string(level) + "." + result) return true;
    return false;
}
std::string outcomeKey(gym::AiLevel level, gym::ArenaOutcome outcome) {
    const char* result = outcome == gym::ArenaOutcome::HumanWin ? "win"
        : outcome == gym::ArenaOutcome::AiWin ? "loss" : "draw";
    return std::string(levelKey(level)) + "." + result;
}
}

namespace gym {
ArenaSession::ArenaSession(std::string statsPath) : path_(std::move(statsPath)) {
    history_.reserve(42);
}
bool ArenaSession::start(AiLevel level) {
    if (pending_) return false;
    if (level != AiLevel::Easy && level != AiLevel::Normal && level != AiLevel::Hard)
        return false;
    board_ = Board(2);
    history_.clear();
    turn_ = 'R';
    level_ = level;
    outcome_ = ArenaOutcome::Playing;
    return true;
}
bool ArenaSession::humanMove(int column) { return move(column, 'R'); }
bool ArenaSession::aiMove(int column) { return move(column, 'B'); }
bool ArenaSession::move(int column, char symbol) {
    if (outcome_ != ArenaOutcome::Playing || turn_ != symbol) return false;
    int row = -1;
    if (!board_.drop(column, symbol, row)) return false;
    history_.push_back(column);
    if (board_.hasWon(row, column, symbol))
        outcome_ = symbol == 'R' ? ArenaOutcome::HumanWin : ArenaOutcome::AiWin;
    else if (board_.isFull()) outcome_ = ArenaOutcome::Draw;
    if (outcome_ == ArenaOutcome::Playing) turn_ = symbol == 'R' ? 'B' : 'R';
    else {
        pending_ = true;
        retryStats();
    }
    return true;
}
bool ArenaSession::undoPair() {
    if (outcome_ != ArenaOutcome::Playing || turn_ != 'R' || history_.size() < 2)
        return false;
    // Rebuild a candidate first; no partial undo if an invariant is violated.
    Board next(2);
    for (std::size_t i = 0; i + 2 < history_.size(); ++i) {
        int row = -1;
        if (!next.drop(history_[i], i % 2 == 0 ? 'R' : 'B', row)) return false;
    }
    board_ = std::move(next);
    history_.resize(history_.size() - 2);
    return true;
}
bool ArenaSession::retryStats() {
    if (!pending_) return true;
    try {
        if (!recordScoreWins(path_, {{outcomeKey(level_, outcome_), 1}}, stats_, validKey)) {
            readable_ = false;
            return false;
        }
        pending_ = false;
        readable_ = true;
        return true;
    } catch (...) { readable_ = false; return false; }
}
bool ArenaSession::refreshStats() {
    if (pending_) return false;
    try {
        ScoreLock lock(path_);
        if (!lock) { readable_ = false; return false; }
        ScoreMap next;
        bool exists = false;
        if (!score_detail::read(path_, next, exists, validKey)) {
            readable_ = false;
            return false;
        }
        stats_.swap(next);
        readable_ = true;
        return true;
    } catch (...) { readable_ = false; return false; }
}
ArenaStats ArenaSession::statistics(AiLevel level) const {
    const std::string prefix = std::string(levelKey(level)) + ".";
    const auto count = [&](const char* key) -> std::uint64_t {
        const auto it = stats_.find(prefix + key);
        return it == stats_.end() ? 0u : static_cast<std::uint64_t>(it->second);
    };
    return {count("win"), count("loss"), count("draw")};
}
ArenaStats ArenaSession::totalStatistics() const {
    ArenaStats total;
    for (auto level : {AiLevel::Easy, AiLevel::Normal, AiLevel::Hard}) {
        const auto row = statistics(level);
        total.wins += row.wins; total.losses += row.losses; total.draws += row.draws;
    }
    return total;
}
MatchReplay ArenaSession::replay() const {
    if (outcome_ == ArenaOutcome::Playing) throw std::logic_error("Arena: Duell noch aktiv");
    return MatchReplay(history_);
}
} // namespace gym
