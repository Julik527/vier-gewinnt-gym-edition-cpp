/**
 * @file src/gui/ArenaApp.cpp
 * @brief Fenster, KI-Worker und Benutzeraktionen.
 * @details Implementiert die Methoden der Oberflächenklasse.
 * @par Abhängigkeiten
 * C++17, ArenaApp.h.
 * @par Wichtige Randbedingungen
 * Spielregeln und Speicherformate bleiben in den bestehenden Kernklassen.
 */
#include "ArenaApp.h"

namespace gymarena_ui {

void ArenaApp::run(bool smoke) {
    sf::Clock clock;
    int frames = 0, smokePhase = 0;
    if (smoke) {
        if (!game_.start(AiLevel::Normal) || !game_.humanMove(3))
            throw std::runtime_error("Arena smoke setup");
        launchAi();
    }
    while (window_.isOpen()) {
        const float dt = clock.restart().asSeconds();
        while (const auto event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>()) requestClose();
            if (const auto* e = event->getIf<sf::Event::Resized>())
                if (e->size.x && e->size.y) resize();
            if (const auto* e = event->getIf<sf::Event::MouseButtonPressed>())
                if (e->button == sf::Mouse::Button::Left && window_.isOpen())
                    click(window_.mapPixelToCoords(e->position));
            if (const auto* e = event->getIf<sf::Event::KeyPressed>())
                key(e->code);
        }
        if (!window_.isOpen()) break;
        pollAi();
        if (autoplay_ && replay_) {
            replayTime_ += dt;
            if (replayTime_ >= .55f) {
                replayTime_ = 0;
                if (!replay_->next()) autoplay_ = false;
            }
        }
        draw();
        if (smoke && ++frames >= 12 && !worker_.valid()) {
            if (smokePhase == 0) {
                if (game_.board().tokenCount() != 2 || game_.turn() != 'R' || aiError_)
                    throw std::runtime_error("Arena smoke AI move not applied");
                if (!game_.undoPair() || game_.board().tokenCount() != 0 ||
                    !game_.start(AiLevel::Easy))
                    throw std::runtime_error("Arena smoke undo failed");
                // Script a legal result, using only the isolated smoke-test file.
                for (int col = 0; col < 3; ++col)
                    if (!game_.humanMove(col) || !game_.aiMove(6))
                        throw std::runtime_error("Arena smoke fixture failed");
                if (!game_.humanMove(3) || game_.outcome() != ArenaOutcome::HumanWin ||
                    game_.pendingStats() || game_.totalStatistics().wins != 1)
                    throw std::runtime_error("Arena smoke result failed");
                smokePhase = 1; frames = 0;
            } else if (smokePhase == 1) {
                act(Action::Replay);
                if (!replay_ || replay_->position() != 0)
                    throw std::runtime_error("Arena smoke replay opening failed");
                act(Action::Next);
                if (replay_->position() != 1 || game_.board().tokenCount() != 7)
                    throw std::runtime_error("Arena smoke replay isolation failed");
                smokePhase = 2; frames = 0;
            } else if (smokePhase == 2) {
                act(Action::Last);
                if (!replay_ || replay_->position() != 7 ||
                    replay_->board().cells() != game_.board().cells())
                    throw std::runtime_error("Arena smoke final replay failed");
                smokePhase = 3; frames = 0;
            } else if (smokePhase == 3) {
                act(Action::Back);
                if (replay_ || !game_.refreshStats() || game_.totalStatistics().wins != 1)
                    throw std::runtime_error("Arena smoke statistics failed");
                smokePhase = 4; frames = 0;
            } else window_.close();
        }
        if (smoke && frames >= 600) throw std::runtime_error("Arena smoke timeout");
    }
}

void ArenaApp::resize() {
    sf::View view(sf::FloatRect({0.f, 0.f}, {W, H}));
    view.setViewport(gymui::fitViewport(window_.getSize(), W, H));
    window_.setView(view);
}

void ArenaApp::launchAi() {
    if (busy() || !playing() || game_.turn() != 'B') return;
    try {
        const Board snapshot = game_.board();
        const auto level = game_.level();
        worker_ = std::async(std::launch::async, [snapshot, level] {
            const auto start = std::chrono::steady_clock::now();
            const auto choice = gym::chooseAiMove(snapshot, 'B', level);
            return AiResult{choice, std::chrono::duration<double, std::milli>(
                std::chrono::steady_clock::now() - start).count()};
        });
        aiError_ = false;
        notice_.clear();
    } catch (const std::exception&) {
        aiError_ = true;
        notice_ = "KI konnte nicht gestartet werden. Erneut versuchen.";
    }
}

void ArenaApp::pollAi() {
    if (!busy() || worker_.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return;
    try {
        last_ = worker_.get();
        if (!game_.aiMove(last_.choice.column)) throw std::runtime_error("invalid AI move");
        aiError_ = false;
    } catch (const std::exception&) {
        aiError_ = true;
        notice_ = "KI-Suche fehlgeschlagen. Wiederholen oder neues Duell.";
    }
}

void ArenaApp::move(int col) {
    if (confirmNew_ || confirmExit_ || !humanTurn()) return;
    if (game_.humanMove(col)) {
        notice_.clear();
        if (playing()) launchAi();
    }
}

void ArenaApp::start(AiLevel level) {
    if (busy() || !game_.start(level)) return;
    replay_.reset(); autoplay_ = false; aiError_ = false;
    last_ = {}; notice_.clear();
}

void ArenaApp::requestClose() {
    if (game_.pendingStats() || (playing() && !game_.history().empty())) {
        confirmExit_ = true; confirmNew_ = false;
    } else window_.close();
}

void ArenaApp::act(Action action) {
    if (confirmNew_ || confirmExit_) {
        if (action == Action::Cancel) { confirmNew_ = confirmExit_ = false; return; }
        if (action != Action::Confirm) return;
        if (confirmExit_) { window_.close(); return; }
        confirmNew_ = false; start(game_.level()); return;
    }
    switch (action) {
        case Action::Easy: case Action::Normal: case Action::Hard:
            if (!busy() && !replay_ && game_.history().empty())
                start(action == Action::Easy ? AiLevel::Easy :
                      action == Action::Hard ? AiLevel::Hard : AiLevel::Normal);
            break;
        case Action::New:
            if (!busy() && !game_.pendingStats()) {
                if (playing() && !game_.history().empty()) confirmNew_ = true;
                else start(game_.level());
            }
            break;
        case Action::Undo:
            if (humanTurn() && game_.undoPair()) { last_ = {}; notice_.clear(); }
            break;
        case Action::Replay:
            if (!playing() && !busy()) { replay_ = game_.replay(); autoplay_ = false; }
            break;
        case Action::First:
            if (replay_) { autoplay_ = false; while (replay_->previous()) {} }
            break;
        case Action::Previous:
            if (replay_) { autoplay_ = false; replay_->previous(); }
            break;
        case Action::Next:
            if (replay_) { autoplay_ = false; replay_->next(); }
            break;
        case Action::Last:
            if (replay_) { autoplay_ = false; while (replay_->next()) {} }
            break;
        case Action::Play:
            if (replay_) {
                if (replay_->position() == replay_->totalMoves())
                    while (replay_->previous()) {}
                autoplay_ = !autoplay_; replayTime_ = 0;
            }
            break;
        case Action::Back: replay_.reset(); autoplay_ = false; break;
        case Action::Retry:
            if (game_.pendingStats()) {
                notice_ = game_.retryStats() ? "Statistik gespeichert." : "Speicherung blockiert.";
            } else if (aiError_) launchAi();
            break;
        case Action::Refresh:
            if (!game_.pendingStats()) notice_ = game_.refreshStats() ?
                "Statistik aktualisiert." : "Statistikdatei nicht lesbar.";
            break;
        case Action::Confirm: case Action::Cancel: break;
    }
}

void ArenaApp::key(sf::Keyboard::Key k) {
    using K = sf::Keyboard::Key;
    if (k == K::Escape) {
        if (confirmNew_ || confirmExit_) act(Action::Cancel);
        else if (replay_) act(Action::Back);
        else requestClose();
        return;
    }
    if (confirmNew_ || confirmExit_) return;
    if (replay_) {
        if (k == K::Left) act(Action::Previous);
        if (k == K::Right) act(Action::Next);
        if (k == K::Space) act(Action::Play);
        return;
    }
    const K keys[] = {K::Num1,K::Num2,K::Num3,K::Num4,K::Num5,K::Num6,K::Num7};
    for (int c = 0; c < 7; ++c) if (k == keys[c]) move(c);
    if (k == K::U) act(Action::Undo);
    if (k == K::R) act(Action::Retry);
}

void ArenaApp::click(sf::Vector2f point) {
    for (const auto& b : buttons_) {
        if (b.enabled && b.area.contains(point)) { act(b.action); return; }
    }
    if (point.x >= BX && point.x < BX + 7 * Cell &&
        point.y >= BY - 38 && point.y < BY + 6 * Cell)
        move(static_cast<int>((point.x - BX) / Cell));
}

} // namespace gymarena_ui
