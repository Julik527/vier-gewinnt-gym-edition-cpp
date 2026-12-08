/**
 * @file src/gui/ArenaApp.h
 * @brief Schnittstelle der ArenaApp-Oberfläche.
 * @details Zustand und Methodendeklarationen; Implementierung nach Aufgaben getrennt.
 * @par Abhängigkeiten
 * C++17, SFML und bestehender Spielkern.
 * @par Wichtige Randbedingungen
 * Die Klasse bleibt Eigentümerin ihres Fensters und Spielzustands.
 */
#pragma once
#include "ArenaSession.h"
#include "GymHud.h"
#include "GymPlatform.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <future>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace gymarena_ui {
using gym::AiLevel;
using gym::ArenaOutcome;
inline constexpr float W = 1280.f, H = 800.f;
inline constexpr float BX = 68.f, BY = 218.f, Cell = 80.f;
inline const sf::Color navy(10, 19, 34), panel(16, 30, 50), border(43, 66, 94);
inline const sf::Color blue(49, 104, 237), gold(244, 194, 92), white(239, 246, 255);
inline const sf::Color muted(154, 174, 202), green(76, 222, 169);
inline const sf::Color dark(7, 15, 29);

inline const char* levelName(AiLevel level) {
    return level == AiLevel::Easy ? "Einfach" : level == AiLevel::Normal ? "Normal" : "Schwer";
}
inline const char* resultName(ArenaOutcome result) {
    switch (result) {
        case ArenaOutcome::HumanWin: return "DU GEWINNST";
        case ArenaOutcome::AiWin: return "KI GEWINNT";
        case ArenaOutcome::Draw: return "REMIS";
        default: return "DUELL AKTIV";
    }
}
enum class Action { Easy, Normal, Hard, New, Undo, Replay, First, Previous, Next, Last,
                    Play, Back, Retry, Refresh, Confirm, Cancel };
struct Button { sf::FloatRect area; Action action; bool enabled; };
struct AiResult { gym::AiChoice choice; double ms; };

class ArenaApp {
public:
    explicit ArenaApp(std::string path, bool smoke = false)
        : window_(sf::VideoMode({1280u, 800u}), "JK AXIS | Intelligent Arena V9.0"),
          font_(gymui::systemFont()), game_(std::move(path)) {
        window_.setFramerateLimit(60);
        window_.setKeyRepeatEnabled(false);
        resize();
        if (!smoke) game_.refreshStats();
    }
    void run(bool smoke);
private:
    sf::RenderWindow window_;
    sf::Font font_;
    gym::ArenaSession game_;
    std::future<AiResult> worker_;
    std::optional<gym::MatchReplay> replay_;
    std::vector<Button> buttons_;
    AiResult last_{};
    bool autoplay_ = false, aiError_ = false, confirmNew_ = false, confirmExit_ = false;
    float replayTime_ = 0;
    std::string notice_;

    void resize();
    bool busy() const { return worker_.valid(); }
    bool playing() const { return game_.outcome() == ArenaOutcome::Playing; }
    bool humanTurn() const { return playing() && game_.turn() == 'R' && !busy() && !replay_; }
    void launchAi();
    void pollAi();
    void move(int col);
    void start(AiLevel level);
    void requestClose();
    void act(Action action);
    void key(sf::Keyboard::Key k);
    void click(sf::Vector2f point);
    void rect(float x,float y,float w,float h,sf::Color fill,sf::Color edge = sf::Color::Transparent);
    void label(const std::string& value,float x,float y,unsigned size,sf::Color color=white,
               bool bold=false,float width=0);
    void button(const std::string& text,float x,float y,float w,Action action,
                bool enabled=true,bool selected=false);
    void drawBoard(const Board& board);
    void statsRow(const std::string& name,const gym::ArenaStats& stats,float y);
    void draw();
};

} // namespace gymarena_ui
