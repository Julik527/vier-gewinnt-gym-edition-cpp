/**
 * @file include/ArenaSession.h
 * @brief Grafikfreie Zustandsmaschine fuer die Intelligent Arena.
 * @details Mensch gegen KI, isoliertes Replay und persistente Ergebnisstatistik.
 * @par Abhängigkeiten
 * Board, GymAi, GymReplay und C++17.
 * @par Wichtige Randbedingungen
 * Nur der UI-Thread aendert den Zustand. Ein beendetes Duell wird genau einmal verbucht.
 */
#pragma once
#include "GymAi.h"
#include "GymReplay.h"
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace gym {
enum class ArenaOutcome { Playing, HumanWin, AiWin, Draw };
struct ArenaStats {
    std::uint64_t wins = 0, losses = 0, draws = 0;
    std::uint64_t played() const { return wins + losses + draws; }
};
class ArenaSession {
public:
    explicit ArenaSession(std::string statsPath = "data/arena_stats.txt");
    bool start(AiLevel level);
    bool humanMove(int column);
    bool aiMove(int column);
    bool undoPair();
    bool retryStats();
    bool refreshStats();
    ArenaStats statistics(AiLevel level) const;
    ArenaStats totalStatistics() const;
    MatchReplay replay() const;
    const Board& board() const { return board_; }
    const std::vector<int>& history() const { return history_; }
    char turn() const { return turn_; }
    AiLevel level() const { return level_; }
    ArenaOutcome outcome() const { return outcome_; }
    bool pendingStats() const { return pending_; }
    bool statsReadable() const { return readable_; }
private:
    bool move(int column, char symbol);
    Board board_{2};
    std::vector<int> history_;
    char turn_ = 'R';
    AiLevel level_ = AiLevel::Normal;
    ArenaOutcome outcome_ = ArenaOutcome::Playing;
    std::string path_;
    std::map<std::string, int> stats_;
    bool pending_ = false, readable_ = true;
};
} // namespace gym
