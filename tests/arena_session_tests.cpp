/**
 * @file tests/arena_session_tests.cpp
 * @brief Testet Arena-Zustaende, Replay und persistente Statistik.
 * @details Isolierte Temp-Dateien, Gewinn/Niederlage/Remis und fehlerhafte Speicherung.
 * @par Abhängigkeiten
 * ArenaSession, Board, GymReplay und Standardbibliothek.
 * @par Wichtige Randbedingungen
 * Kein Display und keine echten Benutzerdaten.
 */
#include "ArenaSession.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;
using namespace gym;
void check(bool ok, const char* why) { if (!ok) throw std::runtime_error(why); }
void humanWin(ArenaSession& game) {
    for (int c = 0; c < 3; ++c) {
        check(game.humanMove(c), "human move");
        check(game.aiMove(6), "AI move");
    }
    check(game.humanMove(3), "human terminal move");
}
void aiWin(ArenaSession& game) {
    for (int c = 0; c < 4; ++c) {
        check(game.humanMove(c % 2), "human move");
        check(game.aiMove(6), "AI terminal move");
    }
}
int main() {
    const auto temp = fs::temp_directory_path() /
        ("gym-arena-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    bool created = false;
    try {
        created = fs::create_directory(temp);
        check(created, "isolated temp directory");
        const auto path = (temp / "stats.txt").u8string();
        ArenaSession game(path);
        check(game.refreshStats() && game.totalStatistics().played() == 0, "empty stats");
        check(!game.aiMove(1) && !game.humanMove(-1), "invalid turn/column");
        check(game.humanMove(3) && !game.humanMove(4), "human once");
        const auto choice = chooseAiMove(game.board(), 'B', AiLevel::Normal);
        check(game.aiMove(choice.column), "real AI move");
        check(game.undoPair() && game.board().tokenCount() == 0, "undo pair");
        check(game.totalStatistics().played() == 0, "undo does not count");
        check(game.start(AiLevel::Easy), "easy");
        humanWin(game);
        check(game.outcome() == ArenaOutcome::HumanWin && !game.pendingStats(), "win saved");
        check(!game.humanMove(4) && !game.aiMove(4) && !game.undoPair(), "terminal immutable");
        auto replay = game.replay();
        check(replay.position() == 0 && replay.totalMoves() == 7, "replay initial");
        while (replay.next()) {}
        check(replay.board().cells() == game.board().cells(), "replay final board");
        check(replay.previous() && game.board().tokenCount() == 7, "replay isolation");
        check(game.retryStats() && game.statistics(AiLevel::Easy).wins == 1, "idempotent");
        ArenaSession other(path);
        check(other.refreshStats() && other.statistics(AiLevel::Easy).wins == 1, "restart");
        check(game.start(AiLevel::Hard), "hard");
        aiWin(game);
        check(game.outcome() == ArenaOutcome::AiWin && game.statistics(AiLevel::Hard).losses == 1, "loss saved");
        // Another instance started with a stale snapshot; delta must retain both results.
        check(other.start(AiLevel::Normal), "normal");
        humanWin(other);
        check(other.totalStatistics().played() == 3, "stale snapshot merged");
        check(game.refreshStats() && game.totalStatistics().played() == 3, "refresh");
        check(game.start(AiLevel::Normal), "draw fixture start");
        const int drawMoves[] = {1,0,0,6,4,0,3,2,1,1,0,5,0,4,1,4,5,5,5,4,4,5,0,3,5,2,6,6,3,1,6,1,4,6,6,3,3,3,2,2,2,2};
        for (std::size_t i = 0; i < 42; ++i)
            check(i % 2 == 0 ? game.humanMove(drawMoves[i]) : game.aiMove(drawMoves[i]), "draw move");
        check(game.outcome() == ArenaOutcome::Draw && game.statistics(AiLevel::Normal).draws == 1, "draw saved");
        check(game.replay().totalMoves() == 42 && game.totalStatistics().played() == 4, "draw replay");
        const std::string corrupt = "\"unknown\" 4\n";
        { std::ofstream out(fs::u8path(path)); out << corrupt; }
        check(!game.refreshStats() && !game.statsReadable(), "invalid stats rejected");
        check(game.start(AiLevel::Easy), "new round despite read error");
        humanWin(game);
        check(game.pendingStats() && !game.start(AiLevel::Hard), "pending protects result");
        check(!game.retryStats(), "invalid data blocks retry");
        { std::ifstream in(fs::u8path(path)); std::string actual((std::istreambuf_iterator<char>(in)), {});
          check(actual == corrupt, "corrupt original preserved"); }
        { std::ofstream out(fs::u8path(path)); out << "\"easy.win\" 1\n\"hard.loss\" 1\n\"normal.win\" 1\n\"normal.draw\" 1\n"; }
        check(game.retryStats() && game.retryStats(), "repair and idempotent retry");
        check(game.totalStatistics().played() == 5 && game.statistics(AiLevel::Easy).wins == 2, "one delta");
        check(game.start(AiLevel::Normal) && game.totalStatistics().played() == 5, "new round no count");
        fs::remove_all(temp);
        std::cout << "Arena: turns, actual AI, undo, win/loss/draw, replay, restart, delta and repair OK.\n";
        return 0;
    } catch (const std::exception& e) {
        std::error_code ignored;
        if (created) fs::remove_all(temp, ignored);
        std::cerr << e.what() << '\n';
        return 1;
    }
}
