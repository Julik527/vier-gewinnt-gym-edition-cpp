/**
 * @file tests/ai_performance_tests.cpp
 * @brief Vergleicht V8.4-KI mit eingefrorener V8.3-Suche.
 * @details Feste Stellungen, beide Symbole, identische Wahl und Bewertung, messbare Suchknoten.
 * @par Abhängigkeiten
 * GymAi, Board und testinterne Referenz.
 * @par Wichtige Randbedingungen
 * Knotenanzahl ist die CI-Schranke; Laufzeit dient nur zur Beobachtung.
 */
#include "GymAi.h"
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace gym { AiChoice chooseAiMoveReferenceV83(const Board&, char, AiLevel); }

int main() {
    try {
        using Clock = std::chrono::steady_clock;
        const std::vector<std::vector<int>> positions{
            {}, {3}, {3,2}, {3,2,4,3}, {3,3,2,4,2,4}, {0,6,1,5,3,2},
            {3,2,3,2,4,5,0,6}, {2,3,1,2,4,3,5,4},
            {6,0,5,1,4,2}, {3,3,3,3,3,3}, {0,1,0,1,0,2},
            {0,6,0,6,1,5,1,5,2,4}
        };
        std::size_t oldNodes = 0, newNodes = 0, hits = 0, comparisons = 0;
        double oldMs = 0, newMs = 0;
        for (const auto& sequence : positions) {
            Board board(2);
            char turn = 'R';
            for (int col : sequence) {
                int row = -1;
                if (!board.drop(col, turn, row)) throw std::runtime_error("invalid fixture");
                if (board.hasWon(row, col, turn)) throw std::runtime_error("terminal fixture");
                turn = turn == 'R' ? 'B' : 'R';
            }
            const auto before = board.cells();
            for (char symbol : {'R', 'B'})
                for (auto level : {gym::AiLevel::Normal, gym::AiLevel::Hard}) {
                    auto start = Clock::now();
                    const auto old = gym::chooseAiMoveReferenceV83(board, symbol, level);
                    oldMs += std::chrono::duration<double, std::milli>(Clock::now()-start).count();
                    start = Clock::now();
                    const auto now = gym::chooseAiMove(board, symbol, level);
                    newMs += std::chrono::duration<double, std::milli>(Clock::now()-start).count();
                    if (old.column != now.column || old.score != now.score || board.cells() != before)
                        throw std::runtime_error("AI regression at fixture " + std::to_string(comparisons));
                    oldNodes += old.nodes;
                    newNodes += now.nodes;
                    hits += now.cacheHits;
                    ++comparisons;
                }
        }
        std::cout << "V8.4 comparisons=" << comparisons << " reference_nodes=" << oldNodes
                  << " optimized_nodes=" << newNodes << " cache_hits=" << hits
                  << " reference_ms=" << oldMs << " optimized_ms=" << newMs << '\n';
        if (hits == 0 || newNodes >= oldNodes)
            throw std::runtime_error("expected deterministic reduction in visited nodes");
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
