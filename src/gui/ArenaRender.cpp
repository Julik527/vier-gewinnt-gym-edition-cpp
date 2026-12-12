/**
 * @file src/gui/ArenaRender.cpp
 * @brief Spielfeld, Replay und Statistikdarstellung.
 * @details Implementiert die Methoden der Oberflächenklasse.
 * @par Abhängigkeiten
 * C++17, ArenaApp.h.
 * @par Wichtige Randbedingungen
 * Spielregeln und Speicherformate bleiben in den bestehenden Kernklassen.
 */
#include "ArenaApp.h"

namespace gymarena_ui {

void ArenaApp::rect(float x,float y,float w,float h,sf::Color fill,sf::Color edge) {
    gymui::rectangle(window_,x,y,w,h,fill,edge);
}

void ArenaApp::label(const std::string& value,float x,float y,unsigned size,sf::Color color,
           bool bold,float width) {
    gymui::text(window_,font_,value,x,y,size,color,bold,width);
}

void ArenaApp::button(const std::string& text,float x,float y,float w,Action action,
            bool enabled,bool selected) {
    const sf::FloatRect area({x,y},{w,42.f});
    buttons_.push_back({area,action,enabled});
    rect(x,y,w,42,selected ? blue : panel,enabled ? blue : border);
    label(text,x+10,y+9,16,enabled ? white : muted,true,w-20);
}

void ArenaApp::drawBoard(const Board& board) {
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

void ArenaApp::statsRow(const std::string& name,const gym::ArenaStats& stats,float y) {
    const auto played=stats.played();
    label(name,700,y,16,white,true,135);
    label(std::to_string(stats.wins),852,y,16,green,false,65);
    label(std::to_string(stats.losses),940,y,16,gold,false,65);
    label(std::to_string(stats.draws),1028,y,16,muted,false,65);
    label(played?std::to_string(100*stats.wins/played)+" %":"--",1116,y,16,white,false,85);
}

void ArenaApp::draw() {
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

} // namespace gymarena_ui
