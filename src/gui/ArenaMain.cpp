/**
 * @file src/gui/ArenaMain.cpp
 * @brief Eigenstaendige grafische JK AXIS Intelligent Arena.
 * @details SFML-Oberflaeche, asynchrone KI, Replay und Ergebnis-Dashboard.
 * @par Abhängigkeiten
 * ArenaSession, GymHud, GymPlatform, SFML 3.1 und C++17.
 * @par Wichtige Randbedingungen
 * Worker liest eine Board-Kopie; nur der UI-Thread aendert Spielzustand und Dateien.
 */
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

namespace {
using gym::AiLevel;
using gym::ArenaOutcome;
constexpr float W = 1280.f, H = 800.f;
constexpr float BX = 68.f, BY = 218.f, Cell = 80.f;
const sf::Color navy(10, 19, 34), panel(16, 30, 50), border(43, 66, 94);
const sf::Color blue(49, 104, 237), gold(244, 194, 92), white(239, 246, 255);
const sf::Color muted(154, 174, 202), green(76, 222, 169);
const sf::Color dark(7, 15, 29);

const char* levelName(AiLevel level) {
    return level == AiLevel::Easy ? "Einfach" : level == AiLevel::Normal ? "Normal" : "Schwer";
}
const char* resultName(ArenaOutcome result) {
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
    void run(bool smoke) {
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

    void resize() {
        sf::View view(sf::FloatRect({0.f, 0.f}, {W, H}));
        view.setViewport(gymui::fitViewport(window_.getSize(), W, H));
        window_.setView(view);
    }
    bool busy() const { return worker_.valid(); }
    bool playing() const { return game_.outcome() == ArenaOutcome::Playing; }
    bool humanTurn() const { return playing() && game_.turn() == 'R' && !busy() && !replay_; }
    void launchAi() {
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
    void pollAi() {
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
    void move(int col) {
        if (confirmNew_ || confirmExit_ || !humanTurn()) return;
        if (game_.humanMove(col)) {
            notice_.clear();
            if (playing()) launchAi();
        }
    }
    void start(AiLevel level) {
        if (busy() || !game_.start(level)) return;
        replay_.reset(); autoplay_ = false; aiError_ = false;
        last_ = {}; notice_.clear();
    }
    void requestClose() {
        if (game_.pendingStats() || (playing() && !game_.history().empty())) {
            confirmExit_ = true; confirmNew_ = false;
        } else window_.close();
    }
    void act(Action action) {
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
    void key(sf::Keyboard::Key k) {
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
    void click(sf::Vector2f point) {
        for (const auto& b : buttons_) {
            if (b.enabled && b.area.contains(point)) { act(b.action); return; }
        }
        if (point.x >= BX && point.x < BX + 7 * Cell &&
            point.y >= BY - 38 && point.y < BY + 6 * Cell)
            move(static_cast<int>((point.x - BX) / Cell));
    }
    void rect(float x,float y,float w,float h,sf::Color fill,sf::Color edge = sf::Color::Transparent) {
        gymui::rectangle(window_,x,y,w,h,fill,edge);
    }
    void label(const std::string& value,float x,float y,unsigned size,sf::Color color=white,
               bool bold=false,float width=0) {
        gymui::text(window_,font_,value,x,y,size,color,bold,width);
    }
    void button(const std::string& text,float x,float y,float w,Action action,
                bool enabled=true,bool selected=false) {
        const sf::FloatRect area({x,y},{w,42.f});
        buttons_.push_back({area,action,enabled});
        rect(x,y,w,42,selected ? blue : panel,enabled ? blue : border);
        label(text,x+10,y+9,16,enabled ? white : muted,true,w-20);
    }
    void drawBoard(const Board& board) {
        rect(BX-14,BY-10,7*Cell+28,6*Cell+20,panel,border);
        for (int col=0;col<7;++col) label(std::to_string(col+1),BX+col*Cell+31,BY-39,19,muted,true);
        std::vector<std::pair<int,int>> winLine;
        if (!playing() && (!replay_ || replay_->position() == replay_->totalMoves())) {
            for (int row=0;row<6 && winLine.empty();++row)
                for (int col=0;col<7 && winLine.empty();++col) {
                    const char token=board.cells()[row][col];
                    if (token!='.' && board.hasWon(row,col,token))
                        winLine=board.winningCells(row,col,token);
                }
        }
        for (int row=0;row<6;++row) for (int col=0;col<7;++col) {
            const char token=board.cells()[row][col];
            sf::CircleShape shape(31.f);
            shape.setPosition({BX+col*Cell+9,BY+row*Cell+9});
            shape.setFillColor(token=='R'?blue:token=='B'?gold:dark);
            const bool winning=std::find(winLine.begin(),winLine.end(),std::make_pair(row,col))!=winLine.end();
            shape.setOutlineThickness(winning?5.f:2.f);
            shape.setOutlineColor(winning?green:token=='.'?border:white);
            window_.draw(shape);
            if (token!='.') label(token=='R'?"DU":"KI",BX+col*Cell+23,BY+row*Cell+27,15,
                                  token=='R'?white:dark,true,40);
        }
    }
    void statsRow(const std::string& name,const gym::ArenaStats& stats,float y) {
        const auto played=stats.played();
        label(name,700,y,16,white,true,135);
        label(std::to_string(stats.wins),852,y,16,green,false,65);
        label(std::to_string(stats.losses),940,y,16,gold,false,65);
        label(std::to_string(stats.draws),1028,y,16,muted,false,65);
        label(played?std::to_string(100*stats.wins/played)+" %":"--",1116,y,16,white,false,85);
    }
    void draw() {
        buttons_.clear();
        window_.clear(navy);
        gymui::brandSymbol(window_,29,11,.48f,blue,white);
        label("JK AXIS  /  INTELLIGENT ARENA",106,20,29,white,true);
        label("V9.0   |   MENSCH GEGEN KI   |   REPLAY   |   STATISTIK",108,62,15,muted);
        rect(40,108,1200,1,border);
        label(replay_?"REPLAY":resultName(game_.outcome()),68,124,27,green,true);
        label(replay_?"Zug "+std::to_string(replay_->position())+" / "+std::to_string(replay_->totalMoves()):
              busy()?"KI berechnet einen Zug ...":aiError_?"KI-Suche fehlgeschlagen":
              playing()?"Du bist am Zug":"Duell beendet",68,161,19,white,false,550);
        drawBoard(replay_?replay_->board():game_.board());
        rect(676,124,564,576,panel,border);
        label("SCHWIERIGKEIT",700,143,17,muted,true);
        const bool change=!busy()&&!replay_&&game_.history().empty();
        button("Einfach",700,177,160,Action::Easy,change,game_.level()==AiLevel::Easy);
        button("Normal",876,177,160,Action::Normal,change,game_.level()==AiLevel::Normal);
        button("Schwer",1052,177,164,Action::Hard,change,game_.level()==AiLevel::Hard);
        label("STATISTIK  /  GESPEICHERT",700,244,20,white,true);
        label("STUFE",700,281,13,muted,true);
        label("SIEGE",852,281,13,muted,true);
        label("NIEDERL.",940,281,13,muted,true);
        label("REMIS",1028,281,13,muted,true);
        label("QUOTE",1116,281,13,muted,true);
        statsRow("Einfach",game_.statistics(AiLevel::Easy),311);
        statsRow("Normal",game_.statistics(AiLevel::Normal),348);
        statsRow("Schwer",game_.statistics(AiLevel::Hard),385);
        rect(700,421,516,1,border);
        statsRow("Gesamt",game_.totalStatistics(),436);
        label("Duellsumme: "+std::to_string(game_.totalStatistics().played()),700,471,17,muted);
        label("LETZTE KI-SUCHE",700,513,16,muted,true);
        label("Knoten: "+std::to_string(last_.choice.nodes)+"   Cache: "+std::to_string(last_.choice.cacheHits),
              700,544,19,white,false,510);
        label("Dauer: "+std::to_string(last_.ms).substr(0,8)+" ms   |   "+levelName(game_.level()),
              700,579,18,muted,false,510);
        if (game_.pendingStats()) label("ERGEBNIS NOCH NICHT GESICHERT",700,612,17,gold,true,510);
        else if (!game_.statsReadable()) label("Statistik nicht lesbar; letzter gueltiger Stand",700,612,16,gold,false,510);
        button("Aktualisieren",700,646,220,Action::Refresh,!game_.pendingStats());
        button("Erneut versuchen",936,646,280,Action::Retry,game_.pendingStats()||aiError_);
        if (replay_) {
            button("|<",68,724,66,Action::First);
            button("<",144,724,66,Action::Previous);
            button(autoplay_?"Pause":"Play",220,724,108,Action::Play);
            button(">",338,724,66,Action::Next);
            button(">|",414,724,66,Action::Last);
            button("Zurueck",490,724,138,Action::Back);
        } else {
            button("Neues Duell",68,724,174,Action::New,!busy()&&!game_.pendingStats());
            button("Undo (2)",254,724,156,Action::Undo,humanTurn()&&game_.history().size()>=2);
            button("Replay",422,724,206,Action::Replay,!playing()&&!busy());
        }
        label(notice_.empty()?"1-7: Spalte  |  U: Undo  |  R: Retry  |  ESC: Zurueck / Ende":notice_,
              676,730,16,notice_.empty()?muted:gold,false,564);
        if (confirmNew_ || confirmExit_) {
            buttons_.clear();
            rect(0,0,W,H,sf::Color(0,0,0,185));
            rect(330,275,620,230,panel,blue);
            label(confirmExit_?"ARENA BEENDEN?":"NEUES DUELL?",365,302,26,white,true);
            label(game_.pendingStats()?"Ungesichertes Ergebnis geht verloren.":
                  "Das laufende Duell wird nicht gewertet.",365,351,18,gold,false,550);
            button("Bestaetigen",365,421,260,Action::Confirm);
            button("Abbrechen",650,421,265,Action::Cancel);
        }
        window_.display();
    }
};
}
int main(int argc,char** argv) {
    try {
        const bool smoke=argc>1&&std::string(argv[1])=="--window-smoke";
        if (argc>1&&std::string(argv[1])=="--self-test") {
            if (!gymui::viewportSelfTest()) return 1;
            gym::ArenaSession game;
            if (!game.humanMove(3)) return 1;
            const auto choice=gym::chooseAiMove(game.board(),'B',AiLevel::Easy);
            if (!game.aiMove(choice.column)||game.board().tokenCount()!=2) return 1;
            std::cout<<"Arena headless: OK\n"; return 0;
        }
        if (smoke) {
            // A unique directory prevents the window test from modifying user data.
            const auto temp = std::filesystem::temp_directory_path() /
                ("gym-arena-window-" + std::to_string(
                    std::chrono::steady_clock::now().time_since_epoch().count()));
            if (!std::filesystem::create_directory(temp))
                throw std::runtime_error("Arena smoke temp directory collision");
            try {
                ArenaApp app((temp / "stats.txt").u8string(),true);
                app.run(true);
            } catch (...) {
                std::error_code ignored;
                std::filesystem::remove_all(temp,ignored);
                throw;
            }
            std::filesystem::remove_all(temp);
            std::cout<<"Arena window: async AI, undo, result, replay and statistics OK\n";
            return 0;
        }
        std::error_code error;
        std::filesystem::create_directories("data",error);
        ArenaApp app("data/arena_stats.txt");
        app.run(false);
        return 0;
    } catch (const std::exception& e) {
        std::cerr<<"Intelligent Arena: "<<e.what()<<'\n';
        return 1;
    }
}
