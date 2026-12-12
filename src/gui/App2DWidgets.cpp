/**
 * @file src/gui/App2DWidgets.cpp
 * @brief 2D-Zeichenelemente und Menütasten.
 * @details Implementiert die Methoden der Oberflächenklasse.
 * @par Abhängigkeiten
 * C++17, App2D.h.
 * @par Wichtige Randbedingungen
 * Spielregeln und Speicherformate bleiben in den bestehenden Kernklassen.
 */
#include "App2D.h"

namespace gym2d_ui {

void App::box(float x, float y, float w, float h, sf::Color fill,
         sf::Color border) {
    gymui::rectangle(window_, x, y, w, h, fill, border);
}

void App::roundedBox(float x, float y, float w, float h, float radius,
                sf::Color fill, sf::Color outline) {
    sf::ConvexShape shape;
    shape.setPointCount(24);
    radius = std::min(radius, std::min(w, h) * .5f);
    constexpr float pi = 3.14159265358979323846f;
    const array<sf::Vector2f, 4> centres = {{
        {w - radius, radius}, {w - radius, h - radius},
        {radius, h - radius}, {radius, radius}
    }};
    for (int corner = 0; corner < 4; ++corner) {
        for (int point = 0; point < 6; ++point) {
            const float angle = (-.5f + corner * .5f + point / 10.f) * pi;
            shape.setPoint(static_cast<size_t>(corner * 6 + point),
                {centres[corner].x + std::cos(angle) * radius,
                 centres[corner].y + std::sin(angle) * radius});
        }
    }
    shape.setPosition({x, y});
    shape.setFillColor(fill);
    if (outline != sf::Color::Transparent) {
        shape.setOutlineColor(outline);
        shape.setOutlineThickness(1.f);
    }
    window_.draw(shape);
}

void App::backdrop() {
    sf::VertexArray gradient(sf::PrimitiveType::TriangleStrip, 4);
    gradient[0].position = {0.f, 0.f};
    gradient[1].position = {W, 0.f};
    gradient[2].position = {0.f, H};
    gradient[3].position = {W, H};
    gradient[0].color = sf::Color(9, 22, 41);
    gradient[1].color = sf::Color(14, 32, 56);
    gradient[2].color = sf::Color(6, 13, 27);
    gradient[3].color = sf::Color(9, 22, 39);
    window_.draw(gradient);
    for (int x = 24; x < static_cast<int>(W); x += 64)
        box(static_cast<float>(x), 112, 1, H - 112, sf::Color(83, 139, 189, 12));
    for (int y = 112; y < static_cast<int>(H); y += 64)
        box(0, static_cast<float>(y), W, 1, sf::Color(83, 139, 189, 12));
    sf::CircleShape glow(260.f, 64);
    glow.setPosition({-190.f, 430.f});
    glow.setFillColor(sf::Color(33, 104, 197, 13));
    window_.draw(glow);
    glow.setRadius(200.f);
    glow.setPosition({1030.f, 115.f});
    glow.setFillColor(sf::Color(62, 164, 228, 10));
    window_.draw(glow);
}

void App::menuHero() {
    roundedBox(712, 171, 462, 552, 24, sf::Color(15, 35, 60, 235), border);
    box(742, 209, 46, 3, green);
    label("GYM EDITION  /  2D", 798, 196, 18, sky, true);
    label("DEINE ARENA.", 742, 244, 28, white, true);
    label("DEIN NAECHSTER ZUG ZAEHLT.", 742, 283, 17, muted);

    const float tile = 49.f, ox = 760.f, oy = 347.f;
    roundedBox(745, 332, 396, 279, 16, sf::Color(7, 20, 39), border);
    const array<array<int, 7>, 4> demo = {{
        {{-1, -1, -1, -1, -1, -1, -1}},
        {{-1, -1, -1, -1, -1, -1, -1}},
        {{-1, -1,  0,  1, -1, -1, -1}},
        {{-1,  1,  0,  0,  1, -1, -1}}
    }};
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 7; ++col) {
            const float x = ox + col * tile, y = oy + row * tile;
            roundedBox(x + 2, y + 2, tile - 5, tile - 5, 8,
                       sf::Color(20, 43, 72));
            const int player = demo[static_cast<size_t>(row)][static_cast<size_t>(col)];
            if (player >= 0)
                dumbbell(x + tile / 2.f, y + tile / 2.f, tile * .61f,
                         tokenColor(player));
        }
    }
    // An animated, decorative preview uses no MatchSession state.
    const int previewCol = static_cast<int>(uiTime_ * .85f) % 7;
    const float floatY = std::sin(uiTime_ * 3.4f) * 5.f;
    roundedBox(757 + previewCol * tile, 332, 41.f, 4.f, 2.f,
               sf::Color(64, 225, 177, 125));
    dumbbell(ox + (previewCol + .5f) * tile, oy + 18.f + floatY,
             tile * .44f, green, .75f);
    label("LOKAL  /  2-4 SPIELER", 757, 630, 16, green, true);
    label("TAKTIK   •   PRAEZISION   •   SPASS", 757, 665, 15, muted);
    if (match_.active()) {
        label("LAUFENDES MATCH  /  RUNDE " + to_string(match_.round()),
              743, 695, 14, green, true);
    } else {
        label("SPIELBEREIT  /  DRUECKE 1 FUER DEN START",
              743, 695, 14, sky, true);
    }
    label("WILLKOMMEN ZURUECK", 132, 157, 17, sky, true);
    label("HEBEN. SETZEN.", 132, 185, 33, white, true);
    label("SIEGEN.", 132, 223, 33, green, true);
}

void App::label(const string& value, float x, float y, unsigned size,
           sf::Color color, bool bold) {
    gymui::text(window_, font_, value, x, y, size, color, bold);
}

void App::dumbbell(float cx, float cy, float size, sf::Color color, float opacity) {
    color.a = static_cast<std::uint8_t>(255 * opacity);
    const float barW = size * .73f, barH = size * .12f;
    box(cx - barW / 2, cy - barH / 2, barW, barH, color);
    const float plateW = size * .17f, plateH = size * .60f;
    box(cx - size * .42f, cy - plateH / 2, plateW, plateH, color);
    box(cx + size * .25f, cy - plateH / 2, plateW, plateH, color);
    box(cx - size * .48f, cy - plateH * .34f, size * .055f, plateH * .68f, color);
    box(cx + size * .425f, cy - plateH * .34f, size * .055f, plateH * .68f, color);
}

void App::brandSymbol(float x, float y, float scale) {
    gymui::brandSymbol(window_, x, y, scale, white, sf::Color(121, 165, 255));
}

void App::title(const string& subtitle) {
    box(0, 0, W, 112, sf::Color(9, 24, 45, 245));
    box(0, 110, W, 2, blue);
    box(20, 110, 125, 2, green);
    brandSymbol(20, 5, .75f);
    label("JK AXIS  |  VIER GEWINNT", 132, 20, 28, white, true);
    label("GYM EDITION  /  VIER GEWINNT", 133, 63, 16, muted);
    label(subtitle, 803, 29, 18, sky, true);
    if (schoolLogoReady_) {
        sf::Sprite school(schoolLogo_);
        const auto size = schoolLogo_.getSize();
        if (size.x != 0 && size.y != 0) {
            const float scale = std::min(221.f / size.x, 86.f / size.y);
            box(998, 8, 252, 96, white);
            school.setPosition({1010.f, 13.f});
            school.setScale({scale, scale});
            window_.draw(school);
        }
    } else {
        // Der Schulname wird nicht als gefaelschtes Logo ausgegeben.
        label("BERND BLINDOW SCHULEN | RAVENSBURG", 797, 72, 15, muted);
    }
}

vector<Button> App::buttons() const {
    auto add = [](vector<Button>& b, const char* name, float x, float y,
                  float w, int action, bool enabled = true) {
        b.push_back({name, sf::FloatRect({x, y}, {w, 53.f}), action, enabled});
    };
    const auto compact = [](vector<Button>& b, const char* name, float y,
                            int action) {
        b.push_back({name, sf::FloatRect({965.f, y}, {269.f, 42.f}), action, true});
    };
    vector<Button> b;
    switch (screen_) {
        case Screen::Menu:
            add(b, "NEUES SPIEL", 132, 289, 452, 1);
            if (!match_.scoreSaved()) add(b, "HIGHSCORE ERNEUT SICHERN", 132, 357, 452, 6);
            else add(b, "SPIEL FORTSETZEN", 132, 357, 452, 2, match_.active());
            add(b, "SPIELSTAND LADEN", 132, 425, 452, 3);
            add(b, "BESTENLISTE", 132, 493, 452, 4);
            add(b, "ANLEITUNG", 132, 561, 452, 5);
            add(b, "BEENDEN", 132, 629, 452, 0);
            break;
        case Screen::Count:
            add(b, "2 SPIELER", 390, 275, 500, 2);
            add(b, "3 SPIELER", 390, 344, 500, 3);
            add(b, "4 SPIELER", 390, 413, 500, 4);
            add(b, "ZURÜCK", 390, 530, 500, 0);
            break;
        case Screen::Names:
            add(b, "NAME ÜBERNEHMEN (ENTER)", 390, 420, 500, 1, !input_.empty());
            add(b, "ABBRECHEN", 390, 510, 500, 0);
            break;
        case Screen::Confirm:
            add(b, "TRAINING STARTEN", 390, 480, 500, 1);
            add(b, "NAMEN KORRIGIEREN", 390, 555, 500, 2);
            add(b, "ABBRECHEN", 390, 630, 500, 0);
            break;
        case Screen::Arena:
            // Erst unterhalb aller vier Spielernamen beginnen.
            compact(b, "LETZTEN ZUG ZURÜCK", 506, 1);
            compact(b, "SPIEL SPEICHERN", 554, 2);
            compact(b, animation_ ? "ANIMATION: AN" : "ANIMATION: AUS", 602, 3);
            compact(b, "ANLEITUNG", 650, 4);
            compact(b, "HAUPTMENUE", 698, 0);
            break;
        case Screen::Result:
            compact(b, "REVANCHE", 516, 1);
            compact(b, "NEUE SPIELER", 568, 2);
            compact(b, "HAUPTMENUE", 620, 0);
            if (!match_.scoreSaved()) compact(b, "HIGHSCORE ERNEUT SICHERN", 672, 6);
            break;
        case Screen::Scores: case Screen::Help:
            add(b, "ZURÜCK", 420, 673, 440, 0);
            break;
        case Screen::ConfirmNew: case Screen::ConfirmLoad: case Screen::ConfirmExit:
            add(b, "JA, WEITER", 385, 436, 242, 1);
            add(b, "NEIN, ZURÜCK", 654, 436, 242, 0);
            break;
    }
    // Audiobedienung bleibt auf allen Bildschirmen erreichbar.
    b.push_back({"-", sf::FloatRect({audioMinusX, audioButtonY},
                {audioSideWidth, audioButtonHeight}), 97, musicVolume_ > 0});
    b.push_back({musicOn_ ? "MUSIK PAUSE" : "MUSIK START",
                sf::FloatRect({audioPlayX, audioButtonY},
                {audioPlayWidth, audioButtonHeight}), 99, true});
    b.push_back({"+", sf::FloatRect({audioPlusX, audioButtonY},
                {audioSideWidth, audioButtonHeight}), 98, musicVolume_ < 100});
    return b;
}

void App::drawButtons() {
    const auto pixel = sf::Mouse::getPosition(window_);
    const sf::Vector2f mouse = window_.mapPixelToCoords(pixel);
    for (const auto& b : buttons()) {
        const bool hover = b.enabled && b.box.contains(mouse);
        const bool audio = b.action >= 97 && b.action <= 99;
        const bool primary = (screen_ == Screen::Menu && b.action == 1)
            || (screen_ == Screen::Confirm && b.action == 1)
            || (screen_ == Screen::Result && b.action == 1);
        roundedBox(b.box.position.x, b.box.position.y + 3.f,
                   b.box.size.x, b.box.size.y, audio ? 10.f : 13.f,
                   sf::Color(0, 0, 0, audio ? 28 : 45));
        const sf::Color fill = !b.enabled ? sf::Color(29, 43, 62)
            : hover ? sf::Color(42, 105, 176)
            : primary ? sf::Color(34, 96, 170)
            : sf::Color(22, 48, 77);
        roundedBox(b.box.position.x, b.box.position.y,
                   b.box.size.x, b.box.size.y, audio ? 10.f : 13.f,
                   fill, b.enabled ? (hover || primary ? blue : border)
                                   : sf::Color(44, 61, 79));
        if (primary && b.enabled)
            roundedBox(b.box.position.x + 4.f, b.box.position.y + 8.f,
                       4.f, b.box.size.y - 16.f, 2.f, green);
        const float textX = b.box.position.x + (audio ? 12.f : 22.f)
            + (hover && !audio ? 4.f : 0.f);
        const float textY = b.box.position.y + (audio ? 8.f : 13.f);
        label(b.text, textX, textY, audio ? 15u : 17u,
              b.enabled ? white : muted, true);
        if (hover && !audio) {
            // A restrained light strip follows the highlighted action.
            roundedBox(b.box.position.x + 5.f, b.box.position.y + 7.f,
                       4.f, b.box.size.y - 14.f, 2.f, green);
        }
        if (screen_ == Screen::Menu && !audio) {
            const string shortcut = "[" + to_string(b.action) + "]";
            label(shortcut, b.box.position.x + b.box.size.x - 54.f,
                  b.box.position.y + 13.f, 16,
                  !b.enabled ? muted : hover ? green : sky, true);
        }
    }
}

} // namespace gym2d_ui
