/**
 * @file demo_m3.cpp
 * @brief Vorbereitete Funktionsdemo fuer Meilenstein 3.
 * @details Nutzt unveraenderten Regelkern und echte alternierende Spielzuege.
 * @par Abhängigkeiten
 * Board.h, GameState.h und C++17.
 * @par Wichtige Randbedingungen
 * Keine GUI, keine Schreibzugriffe auf Spielstaende; jeder Fehler liefert Exitcode 1.
 */
#include "GameState.h"
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

void require(bool condition, const char* message) {
    if (!condition) throw runtime_error(message);
}

// Die Eingaben sind fuer den Vortrag 1-basiert, Board arbeitet 0-basiert.
gym::TurnResult playSequence(Board& board, const vector<int>& columns) {
    vector<Player> players{{"Ada", 'R'}, {"Ben", 'B'}};
    vector<gym::Move> history;
    int current = 0;
    gym::TurnResult result = gym::TurnResult::Continue;
    for (size_t i = 0; i < columns.size(); ++i) {
        result = gym::playMove(board, players, history, current, columns[i] - 1);
        require(result != gym::TurnResult::Invalid, "Ungueltiger vorbereiteter Zug");
        if (i + 1 < columns.size())
            require(result == gym::TurnResult::Continue, "Partie endet zu frueh");
    }
    require(history.size() == columns.size(), "Zughistorie stimmt nicht");
    return result;
}

int main() {
    try {
        Board win(2);
        // Ada: Spalten 1, 2, 3, 4. Ben: Spalte 7.
        require(playSequence(win, {1,7,2,7,3,7,4}) == gym::TurnResult::Win,
                "Horizontaler Sieg fehlt");
        cout << "M3 | 1. Horizontaler Sieg: OK\n";
        win.print();

        Board draw(2);
        // 42 legale abwechselnde Zuege; kein frueher Sieg.
        const vector<int> drawMoves{
            2,6,4,2,6,7,5,3,1,3,7,5,3,6,4,4,5,6,1,4,2,
            1,7,6,5,7,7,7,5,4,3,1,6,3,3,1,4,2,2,2,1,5
        };
        require(playSequence(draw, drawMoves) == gym::TurnResult::Draw,
                "Remis fehlt");
        require(draw.tokenCount() == 42 && draw.isFull(), "Feld nicht voll");
        cout << "M3 | 2. Remis nach 42 gueltigen Zuegen: OK\n";
        draw.print();

        Board full(2);
        vector<Player> players{{"Ada", 'R'}, {"Ben", 'B'}};
        vector<gym::Move> history;
        int current = 0;
        for (int i = 0; i < 6; ++i)
            require(gym::playMove(full, players, history, current, 0)
                    == gym::TurnResult::Continue, "Vorbereitete Spalte fehlerhaft");
        const int before = current;
        require(gym::playMove(full, players, history, current, 0)
                == gym::TurnResult::Invalid, "Volle Spalte nicht abgelehnt");
        require(gym::playMove(full, players, history, current, -1)
                == gym::TurnResult::Invalid, "Ungueltige Spalte nicht abgelehnt");
        require(current == before && history.size() == 6 && full.tokenCount() == 6,
                "Fehlerhafter Zug hat Zustand veraendert");
        cout << "M3 | 3. Fehlerbehandlung und Zugwechsel: OK\n";
        cout << "M3 | Alle drei vorbereiteten Funktionsnachweise bestanden.\n";
        return 0;
    } catch (const exception& error) {
        cerr << "DEMO FEHLER: " << error.what() << '\n';
        return 1;
    }
}
