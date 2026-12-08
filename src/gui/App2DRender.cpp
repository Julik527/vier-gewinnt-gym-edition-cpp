/**
 * @file src/gui/App2DRender.cpp
 * @brief Spielfeld und Bildschirmdarstellung.
 * @details Implementiert die Methoden der Oberflächenklasse.
 * @par Abhängigkeiten
 * C++17, App2D.h.
 * @par Wichtige Randbedingungen
 * Spielregeln und Speicherformate bleiben in den bestehenden Kernklassen.
 */
#include "App2D.h"

namespace gym2d_ui {

void App::renderBoard(bool finished) {
    const auto g = grid();
    const Board& board = match_.board();
    roundedBox(g.x - 24, g.y - 26, g.cell * board.columns() + 48,
        g.cell * board.rows() + 55, 20, sf::Color(15, 34, 61), border);
    roundedBox(g.x - 15, g.y - 15, g.cell * board.columns() + 30,
        g.cell * board.rows() + 30, 14, sf::Color(31, 68, 112), blue);
    const auto pixel = sf::Mouse::getPosition(window_);
    const auto mouse = window_.mapPixelToCoords(pixel);
    int hover = static_cast<int>(std::floor((mouse.x - g.x) / g.cell));
    if (mouse.x < g.x || hover < 0 || hover >= board.columns()) hover = selectedColumn_;
    if (!finished && !falling_ && board.nextFreeRow(hover) >= 0) {
        // Selected-column guide and pulsing preview always follow mouse/keyboard.
        roundedBox(g.x + hover * g.cell + 4.f, g.y - 15.f,
                   g.cell - 8.f, 3.f, 1.5f,
                   tokenColor(match_.current()));
        dumbbell(g.x + (hover + .5f) * g.cell, g.y - 29.f,
                 g.cell * .62f, tokenColor(match_.current()),
                 .62f + .24f * (.5f + .5f * std::sin(uiTime_ * 3.4f)));
    }
    for (int r = 0; r < board.rows(); ++r) {
        for (int c = 0; c < board.columns(); ++c) {
            const float x = g.x + c * g.cell, y = g.y + r * g.cell;
            const bool focused = !finished && c == hover;
            roundedBox(x + 2, y + 2, g.cell - 4, g.cell - 4, 8,
                       focused ? sf::Color(27, 56, 89) : navy2);
            const char symbol = board.cells()[r][c];
            if (symbol != '.') {
                int player = 0;
                for (size_t i = 0; i < match_.players().size(); ++i)
                    if (match_.players()[i].getSymbol() == symbol) player = static_cast<int>(i);
                const bool winner = std::find(match_.winLine().begin(), match_.winLine().end(),
                                              make_pair(r, c)) != match_.winLine().end();
                if (winner) {
                    const float wave = .5f + .5f * std::sin(uiTime_ * 4.6f);
                    roundedBox(x + 3, y + 3, g.cell - 6, g.cell - 6, 9,
                        sf::Color(29, static_cast<std::uint8_t>(82 + 23 * wave),
                                  81), green);
                }
                dumbbell(x + g.cell / 2, y + g.cell / 2, g.cell * .78f,
                         winner ? green : tokenColor(player));
            }
        }
    }
    if (falling_)
        dumbbell(g.x + (fallColumn_ + .5f) * g.cell,
                 g.y + (fallRow_ + .5f) * g.cell, g.cell * .78f,
                 tokenColor(match_.current()));
    for (int col = 0; col < board.columns(); ++col)
        label(to_string(col + 1), g.x + (col + .5f) * g.cell - 6, g.y - 58, 19, muted);
}

void App::arena(bool end) {
    renderBoard(end);
    roundedBox(947, arenaPanelY, 300, 594, 18, sf::Color(16, 35, 60), border);
    box(967, 206, 64, 3, end ? green : blue);
    label(end ? "MATCH BEENDET" : "LIVE-MATCH", 967, 180, 20, white, true);
    label("RUNDE " + to_string(match_.round()) +
          "    /    " + to_string(match_.board().tokenCount()) + " ZUEGE",
          967, 224, 16, muted);
    const float played = static_cast<float>(match_.board().tokenCount());
    const float capacity = static_cast<float>(
        match_.board().rows() * match_.board().columns());
    roundedBox(967, 251, 262, 5, 2, sf::Color(36, 66, 96));
    if (played > 0.f) roundedBox(967, 251, 262.f * played / capacity, 5.f, 2.f,
                                end ? green : blue);
    label(end ? "ERGEBNIS" : "AKTIVER SPIELER", 967, 266, 14, sky, true);
    for (size_t i = 0; i < match_.players().size(); ++i) {
        const auto& player = match_.players()[i];
        const float y = 296 + static_cast<float>(i) * 48.f;
        if (static_cast<int>(i) == match_.current() && !end)
            roundedBox(960, y - 3, 276, 45, 10, sf::Color(31, 78, 122), blue);
        dumbbell(983, y + 17, 25, tokenColor(static_cast<int>(i)));
        label(player.getName(), 1007, y, 16);
        const int count = match_.wins(player.getName());
        label(to_string(count) + (count == 1 ? " SIEG" : " SIEGE"),
              1007, y + 23, 13, muted);
    }
    if (end) {
        roundedBox(75, 708, 834, 59, 12, sf::Color(25, 74, 84), green);
        label(match_.winner().empty() ? "REMIS - GUTES TRAINING!"
                 : "GEWONNEN: " + match_.winner(), 95, 718, 23, green, true);
        if (!match_.scoreSaved()) label("Warnung: Highscore konnte nicht gespeichert werden.", 96, 751, 12);
    } else {
        label(falling_ ? "HANTEL FÄLLT ..." : "MAUS: SPALTE WAEHLEN  /  LEERTASTE: SETZEN",
              89, 710, 17, muted);
        const int next = selectedColumn_ + 1;
        label("AKTIVE SPALTE  " + to_string(next) + " / " +
              to_string(match_.board().columns()), 89, 742, 15, sky, true);
    }
}

void App::render() {
    window_.clear(navy);
    backdrop();
    if (screen_ != Screen::Menu && screen_ != Screen::Arena &&
        screen_ != Screen::Result)
        roundedBox(260, 171, 760, 568, 22, sf::Color(12, 30, 52, 232), border);
    title(screen_ == Screen::Arena ? "TRAININGS-ARENA"
          : screen_ == Screen::Result ? "ERGEBNIS"
          : screen_ == Screen::Menu ? "HAUPTMENUE" : "GYM EDITION");
    switch (screen_) {
        case Screen::Menu:
            menuHero();
            if (match_.active()) label("Du kannst deine laufende Runde fortsetzen.", 132, 259, 15, muted);
            break;
        case Screen::Count:
            label("WIE VIELE ATHLETEN SPIELEN?", 390, 190, 26, white, true);
            label("Je nach Spielerzahl wächst das Feld auf 7x6, 9x8 oder 11x10.", 390, 230, 17, muted);
            break;
        case Screen::Names:
            label("SPIELER " + to_string(names_.size() + 1) + " VON " +
                  to_string(number_), 390, 237, 28, white, true);
            label("Name eingeben, dann Enter druecken.", 390, 295, 18, muted);
            box(390, 343, 500, 59, panel, blue);
            label(input_ + "_", 409, 358, 25, white, true);
            break;
        case Screen::Confirm:
            label("DEIN TEAM IST BEREIT", 390, 194, 28, white, true);
            for (size_t i = 0; i < names_.size(); ++i) {
                dumbbell(408, 267 + 52 * i, 26, tokenColor(static_cast<int>(i)));
                label(names_[i], 443, 252 + 52 * i, 23);
            }
            break;
        case Screen::Arena: arena(false); break;
        case Screen::Result: arena(true); break;
        case Screen::Scores: {
            label("BESTENLISTE - HARTES TRAINING ZÄHLT", 335, 178, 25, white, true);
            const auto& sorted = scoreRows_;
            if (sorted.empty()) label("Noch keine Siege eingetragen.", 410, 283, 22, muted);
            for (size_t i = 0; i < sorted.size(); ++i) {
                label(to_string(i + 1) + ".  " + sorted[i].first, 365,
                      227 + 36 * i, 20, i == 0 ? green : white);
                label(to_string(sorted[i].second) + (sorted[i].second == 1 ? " Sieg" : " Siege"), 760,
                      227 + 36 * i, 20, muted);
            }
            break;
        }
        case Screen::Help:
            label("SO FUNKTIONIERT DIE GYM EDITION", 365, 176, 26, white, true);
            label("Vier Hanteln waagerecht, senkrecht oder diagonal gewinnen.", 304, 248, 20);
            label("Maus: Spalte anklicken oder Hantel ueber dem Feld waehlen.", 304, 297, 19, muted);
            label("Tastatur: Pfeile links/rechts, Leertaste oder Enter zum Setzen.", 304, 339, 19, muted);
            label("U = Rueckgaengig   S = Speichern   A = Animation an/aus.", 304, 381, 19, muted);
            label("Original-Musik: F9 an/aus, F10 leiser, F11 lauter.",
                  304, 509, 18, muted);
            label("Escape = Hauptmenue   H = Anleitung.", 304, 423, 19, muted);
            label("Nach einem Sieg: Revanche mit denselben Spielern moeglich.", 304, 465, 19, muted);
            break;
        case Screen::ConfirmNew: case Screen::ConfirmLoad: case Screen::ConfirmExit:
            if (screen_ == Screen::ConfirmExit && !match_.scoreSaved()) {
                label("HIGHSCORE NICHT GESPEICHERT.", 360, 249, 25, white, true);
                label("Ohne Sicherung beenden? Der Sieg geht verloren.", 330, 317, 20, muted);
                break;
            }
            label("DU HAST NOCH EINE LAUFENDE RUNDE.", 360, 249, 25, white, true);
            label(screen_ == Screen::ConfirmNew ? "Neue Runde starten und bisherige Runde verlassen?"
                  : screen_ == Screen::ConfirmLoad ? "Den laufenden Spielstand durch die Datei ersetzen?"
                  : "Spiel beenden und laufende Runde verlassen?", 330, 317, 20, muted);
            break;
    }
    // Lautstärke, Status und Schaltflächen bilden einen gemeinsamen Bereich.
    roundedBox(audioPanelX, audioPanelY, audioPanelWidth, audioPanelHeight,
               9.f, sf::Color(12, 27, 48), border);
    gymui::text(window_, font_, "LAUTSTÄRKE", audioTextX, audioVolumeY,
                14, muted, true, 148.f);
    gymui::text(window_, font_, to_string(musicVolume_) + " %",
                audioPercentX, audioVolumeY, 14,
                musicOn_ ? green : white, true, 46.f);
    gymui::text(window_, font_, audio_.statusLabel(), audioTextX, audioStatusY,
                12, musicOn_ && audio_.usingSciFiPack() ? green : muted,
                false, 201.f);
    if (!notice_.empty())
        gymui::text(window_, font_, notice_, 78, 775, 14,
                    sf::Color(254, 213, 132), false, 1124.f);
    drawButtons();
    window_.display();
}

} // namespace gym2d_ui
