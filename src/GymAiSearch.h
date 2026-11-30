/**
 * @file src/GymAiSearch.h
 * @brief Interne Geometrie und begrenzte Transpositionstabelle fuer die 7x6-KI.
 * @details Exakte Positionsschluessel und konservative Alpha-Beta-Schranken.
 * @par Abhängigkeiten
 * C++17, keine GUI und keine Dateizugriffe.
 * @par Wichtige Randbedingungen
 * Cache gilt nur fuer eine Suche; Kollisionen werden anhand des vollen Schluessels erkannt.
 */
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace gym_ai_detail {
struct Cell { int row; int col; };
using Window = std::array<Cell, 4>;
constexpr auto makeWindows() {
    std::array<Window, 69> windows{};
    constexpr int dr[] = {0, 1, 1, 1};
    constexpr int dc[] = {1, 0, 1, -1};
    std::size_t n = 0;
    for (int row = 0; row < 6; ++row)
        for (int col = 0; col < 7; ++col)
            for (int axis = 0; axis < 4; ++axis) {
                const int r = row + 3 * dr[axis], c = col + 3 * dc[axis];
                if (r < 0 || r >= 6 || c < 0 || c >= 7) continue;
                for (int i = 0; i < 4; ++i)
                    windows[n][i] = {row + i * dr[axis], col + i * dc[axis]};
                ++n;
            }
    return windows;
}
inline constexpr auto windows = makeWindows();
static_assert(windows.size() == 69, "7x6 has 69 four-cell windows");

struct PositionKey {
    std::uint64_t red = 0;
    std::uint64_t blue = 0;
    void toggle(int row, int col, char symbol) {
        const auto mask = std::uint64_t{1} << (row * 7 + col);
        (symbol == 'R' ? red : blue) ^= mask;
    }
};
enum class Bound { Exact, Lower, Upper };
struct Entry {
    PositionKey key{};
    int depth = -1;
    int score = 0;
    char next = '.';
    Bound bound = Bound::Exact;
};

class SearchCache {
public:
    SearchCache() : entries_(capacity) {}
    bool probe(const PositionKey& key, int depth, char next, int alpha, int beta, int& score) const {
        const auto& entry = entries_[index(key)];
        if (entry.depth != depth || entry.next != next ||
            entry.key.red != key.red || entry.key.blue != key.blue) return false;
        // Never narrow the window: only use exact values or safe cutoffs.
        if (entry.bound == Bound::Exact ||
            (entry.bound == Bound::Lower && entry.score >= beta) ||
            (entry.bound == Bound::Upper && entry.score <= alpha)) {
            score = entry.score;
            return true;
        }
        return false;
    }
    void store(const PositionKey& key, int depth, char next, int score, int alpha, int beta) {
        const Bound bound = score <= alpha ? Bound::Upper
            : score >= beta ? Bound::Lower : Bound::Exact;
        entries_[index(key)] = {key, depth, score, next, bound};
    }
private:
    static constexpr std::size_t capacity = 1u << 15;
    static std::size_t index(const PositionKey& key) {
        // Unsigned arithmetic is defined modulo 2^64. Hash only chooses a slot.
        auto hash = key.red ^ (key.blue * UINT64_C(0x9E3779B97F4A7C15));
        hash ^= hash >> 30;
        hash *= UINT64_C(0xBF58476D1CE4E5B9);
        hash ^= hash >> 27;
        hash *= UINT64_C(0x94D049BB133111EB);
        hash ^= hash >> 31;
        return static_cast<std::size_t>(hash) & (capacity - 1);
    }
    std::vector<Entry> entries_;
};
} // namespace gym_ai_detail
