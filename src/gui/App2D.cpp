/**
 * @file src/gui/App2D.cpp
 * @brief Fenster, Eingaben und Spielsteuerung.
 * @details Implementiert die Methoden der Oberflächenklasse.
 * @par Abhängigkeiten
 * C++17, App2D.h.
 * @par Wichtige Randbedingungen
 * Spielregeln und Speicherformate bleiben in den bestehenden Kernklassen.
 */
#include "App2D.h"

namespace gym2d_ui {

void App::run(int maxFrames) {
    // Musik nur im normalen Spielstart aktivieren.
    if (maxFrames < 0 && audio_.assets().complete()) {
        audio_.setVolume(static_cast<float>(musicVolume_));
        musicOn_ = audio_.play();
        if (!musicOn_) notice_ = audio_.lastError();
    }
    int rendered = 0;
    sf::Clock frame;
    while (window_.isOpen()) {
        const float dt = std::min(frame.restart().asSeconds(), 0.08f);
        uiTime_ += dt;
        while (const auto event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                if (match_.active() || !match_.scoreSaved()) screen_ = Screen::ConfirmExit;
                else window_.close();
                continue;
            }
            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                if (resized->size.x && resized->size.y) resizeView();
            }
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left)
                    click(window_.mapPixelToCoords(mouse->position));
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
                keyDown(key->code);
            if (const auto* typed = event->getIf<sf::Event::TextEntered>())
                textInput(typed->unicode);
        }
        // Nach Fenster-X kein Rendern auf ein bereits geschlossenes Fenster.
        if (!window_.isOpen()) break;
        // Der Stein wird erst bei Erreichen der Zielzeile in MatchSession
        // gesetzt. Vorher ist seine Position ausschließlich eine Animation.
        if (falling_ && screen_ == Screen::Arena) {
            fallRow_ += dt * (fallRow_ < targetRow_ - 1.f ? 13.f : 7.f);
            if (fallRow_ >= static_cast<float>(targetRow_)) {
                falling_ = false;
                if (match_.drop(fallColumn_) && match_.finished()) {
                    audio_.win();
                    screen_ = Screen::Result;
                }
            }
        }
        // AudioScene gehört zum angezeigten Zustand; die Musik ändert
        // weder Spielerfolge noch Spielregeln oder gespeicherte Daten.
        const auto scene = screen_ == Screen::Arena
            ? gymaudio::gameplayScene(match_.board().tokenCount(),
                match_.board().rows() * match_.board().columns())
            : screen_ == Screen::Result ? gymaudio::Scene::Results
            : screen_ == Screen::Menu ? gymaudio::Scene::Menu
            : gymaudio::Scene::Setup;
        audio_.setScene(scene);
        audio_.update(dt);
        render();
        if (maxFrames > 0 && ++rendered >= maxFrames) window_.close();
    }
}

void App::resizeView() {
    const auto size = window_.getSize();
    if (!size.x || !size.y) return;
    sf::View view(sf::FloatRect({0.f, 0.f}, {W, H}));
    view.setViewport(gymui::fitViewport(size, W, H));
    window_.setView(view);
}

void App::newSetup() {
    if (!match_.scoreSaved()) { screen_ = Screen::Result; notice_ = "Highscore zuerst sichern."; return; }
    names_.clear(); input_.clear(); number_ = 2;
    notice_.clear();
    screen_ = Screen::Count;
}

void App::toggleMusic() {
    if (musicOn_) {
        audio_.stop();
        musicOn_ = false;
        notice_ = "Musik pausiert. F9 = Fortsetzen.";
        return;
    }
    audio_.setVolume(static_cast<float>(musicVolume_));
    musicOn_ = audio_.play();
    notice_ = musicOn_
        ? string("Soundtrack: ") + audio_.sourceLabel() + "  |  F9 ein/aus."
        : audio_.lastError() + "  |  AUDIO_PRUEFEN.cmd";
}

void App::act(int choice) {
    if (choice == 97 || choice == 98) {
        musicVolume_ = std::clamp(musicVolume_ + (choice == 98 ? 10 : -10), 0, 100);
        audio_.setVolume(static_cast<float>(musicVolume_));
        notice_ = "Musiklautstaerke: " + to_string(musicVolume_) + "%";
        return;
    }
    if (choice == 99) {
        toggleMusic();
        return;
    }
    if (choice == 6 && (screen_ == Screen::Result || screen_ == Screen::Menu)) {
        notice_ = match_.retryPendingScoreSave() ? "Highscore gespeichert." : "Highscore nicht gespeichert - Datei pruefen.";
        return;
    }
    audio_.button();
    switch (screen_) {
        case Screen::Menu:
            if (choice == 1) {
                if (match_.active()) screen_ = Screen::ConfirmNew;
                else newSetup();
            } else if (choice == 2 && match_.active()) {
                screen_ = Screen::Arena;
            } else if (choice == 3) {
                if (match_.active()) screen_ = Screen::ConfirmLoad;
                else load();
            } else if (choice == 4) {
                scoreRows_ = match_.topScores(11);
                screen_ = Screen::Scores;
            } else if (choice == 5) { helpReturn_ = Screen::Menu; screen_ = Screen::Help; }
            else if (choice == 0) {
                if (match_.active() || !match_.scoreSaved()) screen_ = Screen::ConfirmExit;
                else window_.close();
            }
            break;
        case Screen::Count:
            if (choice == 0) screen_ = Screen::Menu;
            else {number_ = choice; names_.clear(); input_.clear(); screen_ = Screen::Names;}
            break;
        case Screen::Names:
            if (choice == 0) screen_ = Screen::Menu;
            else acceptName();
            break;
        case Screen::Confirm:
            if (choice == 0) screen_ = Screen::Menu;
            else if (choice == 2) {
                names_.clear(); input_.clear(); screen_ = Screen::Names;
            } else if (match_.begin(names_)) {
                notice_.clear(); selectedColumn_ = 0; screen_ = Screen::Arena;
            } else notice_ = "Namen bitte pruefen (1-24 Bytes, eindeutig).";
            break;
        case Screen::Arena:
            if (falling_) return;
            if (choice == 1) {
                notice_ = match_.undo() ? "Letzter Zug entfernt." : "Kein Zug zum Zuruecknehmen.";
            } else if (choice == 2) {
                notice_ = match_.save() ? "Spielstand sicher gespeichert." : "Speichern nicht moeglich.";
            } else if (choice == 3) animation_ = !animation_;
            else if (choice == 4) { helpReturn_ = Screen::Arena; screen_ = Screen::Help; }
            else if (choice == 0) screen_ = Screen::Menu;
            break;
        case Screen::Result:
            if (choice == 1) {
                if (match_.rematch()) { selectedColumn_ = 0; screen_ = Screen::Arena; notice_.clear(); }
                else if (!match_.scoreSaved()) notice_ = "Highscore zuerst sichern.";
            } else if (choice == 2) newSetup();
            else if (choice == 0) screen_ = Screen::Menu;
            break;
        case Screen::Help:
            screen_ = helpReturn_;
            break;
        case Screen::Scores:
            screen_ = Screen::Menu;
            break;
        case Screen::ConfirmNew:
            if (choice == 1) newSetup(); else screen_ = Screen::Menu;
            break;
        case Screen::ConfirmLoad:
            if (choice == 1) load(); else screen_ = Screen::Menu;
            break;
        case Screen::ConfirmExit:
            if (choice == 1) window_.close();
            else screen_ = !match_.scoreSaved() ? Screen::Result : Screen::Menu;
            break;
    }
}

void App::load() {
    if (!match_.scoreSaved()) { screen_ = Screen::Result; notice_ = "Highscore zuerst sichern."; return; }
    if (match_.load()) {
        falling_ = false; notice_ = "Spielstand geladen."; selectedColumn_ = 0;
        screen_ = Screen::Arena;
    } else {
        notice_ = "Kein gueltiger GYM1-Spielstand gefunden.";
        screen_ = Screen::Menu;
    }
}

void App::acceptName() {
    if (!MatchSession::validName(input_)) {
        notice_ = "Bitte 1 bis 24 Bytes ohne Steuerzeichen.";
        return;
    }
    if (std::find(names_.begin(), names_.end(), input_) != names_.end()) {
        notice_ = "Jeder Spieler braucht einen eigenen Namen.";
        return;
    }
    names_.push_back(input_); input_.clear(); notice_.clear();
    if (static_cast<int>(names_.size()) == number_) screen_ = Screen::Confirm;
}

App::Grid App::grid() const {
    const float cell = std::min(72.f,
         std::min(520.f / match_.board().rows(), 835.f / match_.board().columns()));
    return {100.f + (815.f - cell * match_.board().columns()) / 2.f,
            185.f, cell};
}

void App::move(int column) {
    if (falling_ || !match_.active()) return;
    const int goal = match_.board().nextFreeRow(column);
    if (goal < 0) {notice_ = "Diese Spalte ist bereits voll."; return;}
    selectedColumn_ = column;
    notice_.clear();
    if (!animation_) {
        if (match_.drop(column) && match_.finished()) {
            audio_.win();
            screen_ = Screen::Result;
        }
        return;
    }
    falling_ = true;
    fallColumn_ = column;
    targetRow_ = goal;
    fallRow_ = -1.2f;
}

void App::click(sf::Vector2f point) {
    for (const auto& b : buttons()) {
        if (b.enabled && b.box.contains(point)) { act(b.action); return; }
    }
    if (screen_ == Screen::Arena && !falling_) {
        const auto g = grid();
        const int col = static_cast<int>(std::floor((point.x - g.x) / g.cell));
        if (point.x >= g.x && col >= 0 && col < match_.board().columns()
            && point.y >= g.y - 48.f
            && point.y <= g.y + g.cell * match_.board().rows())
            move(col);
    }
}

void App::textInput(char32_t unicode) {
    if (screen_ != Screen::Names) return;
    if (unicode < 32 || unicode == 127) return;
    const auto utf8 = sf::String(unicode).toUtf8();
    if (input_.size() + utf8.size() <= 24)
        for (const auto byte : utf8) input_.push_back(static_cast<char>(byte));
}

void App::keyDown(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Key::F10) { act(97); return; }
    if (key == sf::Keyboard::Key::F11) { act(98); return; }
    if (key == sf::Keyboard::Key::F9) {
        toggleMusic();
        return;
    }
    if (key == sf::Keyboard::Key::R && !match_.scoreSaved() &&
        (screen_ == Screen::Result || screen_ == Screen::Menu)) { act(6); return; }
    if (key == sf::Keyboard::Key::Escape) {
        if (screen_ == Screen::Arena && falling_) return;
        if (screen_ == Screen::Arena || screen_ == Screen::Result) screen_ = Screen::Menu;
        else if (screen_ == Screen::Names || screen_ == Screen::Confirm ||
                 screen_ == Screen::Count) screen_ = Screen::Menu;
        else if (screen_ == Screen::Help || screen_ == Screen::Scores) act(0);
        else if (screen_ == Screen::Menu) act(0);
        else screen_ = Screen::Menu;
        return;
    }
    if (screen_ == Screen::Names) {
        if (key == sf::Keyboard::Key::Backspace && !input_.empty()) {
            // UTF-8-Zeichen komplett entfernen, nicht nur ein Byte.
            do {
                input_.pop_back();
            } while (!input_.empty()
                && (static_cast<unsigned char>(input_.back()) & 0xC0) == 0x80);
        }
        if (key == sf::Keyboard::Key::Enter) acceptName();
        return;
    }
    if (screen_ == Screen::Arena && !falling_) {
        if (key == sf::Keyboard::Key::Left)
            selectedColumn_ = (selectedColumn_ + match_.board().columns() - 1)
                            % match_.board().columns();
        else if (key == sf::Keyboard::Key::Right)
            selectedColumn_ = (selectedColumn_ + 1) % match_.board().columns();
        else if (key == sf::Keyboard::Key::Space || key == sf::Keyboard::Key::Enter)
            move(selectedColumn_);
        else if (key == sf::Keyboard::Key::U) act(1);
        else if (key == sf::Keyboard::Key::S) act(2);
        else if (key == sf::Keyboard::Key::A) act(3);
        else if (key == sf::Keyboard::Key::H) act(4);
    } else if (screen_ == Screen::Menu) {
        if (key == sf::Keyboard::Key::Num1) act(1);
        else if (key == sf::Keyboard::Key::Num2) act(2);
        else if (key == sf::Keyboard::Key::Num3) act(3);
        else if (key == sf::Keyboard::Key::Num4) act(4);
        else if (key == sf::Keyboard::Key::Num5) act(5);
        else if (key == sf::Keyboard::Key::Num0) act(0);
    } else if (screen_ == Screen::Count) {
        if (key == sf::Keyboard::Key::Num2) act(2);
        else if (key == sf::Keyboard::Key::Num3) act(3);
        else if (key == sf::Keyboard::Key::Num4) act(4);
    }
}

} // namespace gym2d_ui
