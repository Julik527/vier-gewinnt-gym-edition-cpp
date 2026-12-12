/**
 * @file src/gui/Arena3DHud.cpp
 * @brief SFML-Bedienelemente und Bildschirmdarstellung.
 * @details Implementiert die Methoden der Oberflächenklasse.
 * @par Abhängigkeiten
 * C++17, Arena3D.h.
 * @par Wichtige Randbedingungen
 * Spielregeln und Speicherformate bleiben in den bestehenden Kernklassen.
 */
#include "Arena3D.h"

namespace gym3d_ui {

void Arena3D::text(const string& s, float x, float y, unsigned size,
          sf::Color tint, bool bold, float maxWidth) {
    gymui::text(window_, font_, s, x, y, size, tint, bold, maxWidth);
}

void Arena3D::rect(float x, float y, float w, float h, sf::Color fill,
          sf::Color outline) {
    gymui::rectangle(window_, x, y, w, h, fill, outline);
}

void Arena3D::button(string title,float x,float y,float width,int action,bool active) {
    const sf::FloatRect bounds({x,y},{width,buttonHeight});
    const auto cursor=window_.mapPixelToCoords(sf::Mouse::getPosition(window_));
    const bool hover=active && bounds.contains(cursor);
    const bool selected=(action==20&&playerCount_==2)
                     ||(action==21&&playerCount_==3)
                     ||(action==22&&playerCount_==4);
    const bool primary=action==1||action==8||action==9;
    const sf::Color fill=!active?sf::Color(25,39,54)
           :hover?sf::Color(42,103,158)
           :selected?sf::Color(26,91,98)
           :primary?sf::Color(34,82,140):sf::Color(25,58,96);
    rect(x,y+3,width,buttonHeight,sf::Color(0,5,13,105));
    rect(x,y,width,buttonHeight,fill,
         !active?sf::Color(32,51,75)
                :(hover||selected?green:sf::Color(51,100,158)));
    if((hover||selected||primary)&&active)
        rect(x+3,y+8,4,36,hover||selected?green:blue);
    text(std::move(title),x+(hover?21.f:16.f),y+12,18,
         active?white:muted,true);
    if(selected)
        rect(x+width-20.f,y+18,8,17,green);
    if(active)hits_.push_back({bounds,action});
}

void Arena3D::logo(float x, float y, float scale) {
    gymui::brandSymbol(window_, x, y, scale, sf::Color(225, 238, 255), blue);
}

void Arena3D::draw() {
    window_.clear(sf::Color(6,14,28));
    window_.pushGLStates();
    renderWorld();
    window_.popGLStates();
    window_.resetGLStates();
    hits_.clear();
    rect(0,0,W,117,sf::Color(9,24,44));
    rect(0,113,W,4,blue);
    rect(0,113,180,4,green);
    logo(22,11,.67f);
    text("JK AXIS  /  VIER GEWINNT",124,22,27,white,true);
    text("GYM EDITION   3D SIGNATURE ARENA",126,65,17,muted);
    rect(1073,117,367,H-117,sf::Color(10,26,47));
    rect(1071,117,2,H-117,sf::Color(45,91,153));
    if(page_==Page::Intro) {
        const float t=gym3d::easeOut(introTime_/2.4f);
        text("DIE ARENA",116,210,55,white,true);
        text("WIRD LEBENDIG.",116,275,55,green,true);
        text("3D  /  PRECISION  /  POWER",118,351,22,muted);
        text(introTime_>1.2f?"HEBEN. SETZEN. SIEGEN.":"",118,399,23,white,true);
        rect(119,454,380*t,4,green);
        text("ENTER ODER KLICK = INTRO UEBERSPRINGEN",118,823,18,muted);
    } else if(page_==Page::Menu) {
        text("DEINE ARENA.",94,192,47,white,true);
        text("DREHEN. PLANEN. GEWINNEN.",94,250,23,green,true);
        text("3D-BRETT  /  FREIE KAMERA  /  LOKALER MULTIPLAYER",95,297,17,muted);
        rect(95,344,385,3,sf::Color(38,78,118));
        rect(95,344,95.f+25.f*sin(elapsed_*1.7f),3,green);
        text("01  SPIELER WAEHLEN",95,382,20,white,true);
        text("02  MATCH STARTEN",95,423,20,white,true);
        text("03  VIER IN EINER REIHE SETZEN",95,464,20,white,true);
        if(match_.active())
            text("AKTIVE RUNDE "+to_string(match_.round())+
                 "  /  DU KANNST FORTSETZEN",95,535,19,green,true);
    } else if(page_==Page::Names) {
        text("DEIN TEAM",94,184,44,white,true);
        text("SPIELER "+to_string(names_.size()+1)+" VON "+to_string(playerCount_),95,249,23,green,true);
        rect(90,312,720,68,sf::Color(19,46,77),blue);
        text(nameInput_+"_",110,326,27,white,true);
        text("NAME EINGEBEN UND ENTER DRUECKEN",94,419,20,muted);
        for(size_t i=0;i<names_.size();++i)
            text(to_string(i+1)+".  "+names_[i],96,486+40.f*i,22,white);
    } else if(page_==Page::Playing||page_==Page::Result) {
        text("DIE 3D-ARENA",88,135,21,white,true);
        if(page_==Page::Result) {
            text(match_.winner().empty()?"UNENTSCHIEDEN!":"SIEG: "+match_.winner(),
                 80,806,31,green,true);
            if(!match_.scoreSaved())
                text("HIGHSCORE NICHT GESPEICHERT - RECHTS ERNEUT VERSUCHEN",
                     82,759,16,sf::Color(255,194,116),true);
        }
        else text(dropActive_?"DEIN STEIN FAELLT ...":"SPALTE "+to_string(selected_+1)+
             " / "+to_string(match_.board().columns())+"  -  ZUG "+to_string(match_.board().tokenCount()+1),
             82,821,21,muted);
        if(page_==Page::Playing)
            text("PFEILE: SPALTE  |  SPACE: EINWERFEN  |  RECHTSKLICK: KAMERA",
                 82,851,14,muted);
    } else if(page_==Page::Help) {
        text("3D STEUERUNG",96,196,44,white,true);
        const array<string,8> help={{
            "MAUS LINKS      /  SPALTE SETZEN",
            "MAUS RECHTS    /  KAMERA DREHEN",
            "MAUSRAD            /  ZOOM",
            "PFEILE LINKS/RECHTS / SPALTE",
            "LEERTASTE         /  STEIN EINWERFEN",
            "A / D, Q / E     /  KAMERA",
            "U = UNDO   S = SPEICHERN   C = RESET",
            "F9 = MUSIK   F10/F11 = LAUTSTAERKE"
        }};
        for(size_t i=0;i<help.size();++i)text(help[i],100,275+61.f*i,20,muted);
    } else if(page_==Page::ConfirmExit) {
        text("SPIEL VERLASSEN?",95,222,39,white,true);
        text(!match_.scoreSaved()?"Der Highscore ist noch nicht gesichert.":"Deine laufende Runde ist noch nicht beendet.",96,288,21,muted);
    } else if(page_==Page::ConfirmNew||page_==Page::ConfirmLoad) {
        text(page_==Page::ConfirmNew?"NEUES MATCH?":"SPIELSTAND LADEN?",
             95,222,37,white,true);
        text("Die laufende Runde koennte verloren gehen.",96,288,21,muted);
        text("Du kannst vorher im Match-Menue speichern.",96,324,19,green);
    }
    text("MATCH CONTROL",1100,156,23,white,true);
    rect(1100,196,305,2,blue);
    if(page_==Page::Menu) {
        text("SPIELERANZAHL",1100,221,17,muted,true);
        text(to_string(playerCount_)+" SPIELER  /  "+to_string(7+(playerCount_-2)*2)+"x"+
             to_string(6+(playerCount_-2)*2),1100,256,23,green,true);
        rect(1100,290,300,2,sf::Color(38,77,116));
        rect(1100,290,100.f*static_cast<float>(playerCount_-1),2,green);
        button("2 SPIELER",1100,302,146,20);
        button("3 SPIELER",1255,302,146,21);
        button("4 SPIELER",1100,362,300,22);
        button("NEUES MATCH",1100,455,300,1);
        button("SPIELSTAND LADEN",1100,515,300,3);
        if(!match_.scoreSaved())button("HIGHSCORE ERNEUT SICHERN",1100,575,300,18);
        else if(match_.active())button("RUNDE FORTSETZEN",1100,575,300,2);
        button("STEUERUNG",1100,675,300,4);
    } else if(page_==Page::Names) {
        text("GIB DEINEN NAMEN EIN",1100,247,18,muted);
        button("ZURUECK",1100,695,300,5);
    } else if(page_==Page::Playing||page_==Page::Result) {
        text("RUNDE  "+to_string(match_.round()),1100,217,21,muted,true);
        for(size_t i=0;i<match_.players().size();++i) {
            const auto& player=match_.players()[i];
            const float y=265+static_cast<float>(i)*55.f;
            const bool current=page_==Page::Playing&&static_cast<int>(i)==match_.current();
            rect(1099,y,305,48,current?sf::Color(31,75,115):sf::Color(17,38,61));
            rect(1101,y+7,7,33,colors[i]);
            text(player.getName().substr(0,17),1116,y+5,17,current?white:muted,true);
            text(to_string(match_.wins(player.getName()))+" W",1328,y+7,17,colors[i],true);
        }
        const float played=static_cast<float>(match_.board().tokenCount());
        const float capacity=static_cast<float>(
            match_.board().rows()*match_.board().columns());
        rect(1100,486,300,5,sf::Color(37,65,91));
        if(played>0.f)rect(1100,486,300.f*played/capacity,5,
                          page_==Page::Result?green:blue);
        const float buttonY=510;
        if(page_==Page::Playing) {
            button("STEIN SETZEN",1100,buttonY,300,8,!dropActive_);
            button("RUECKGAENGIG",1100,buttonY+60,300,7,!dropActive_);
            button("SPEICHERN",1100,buttonY+120,300,6,!dropActive_);
        } else {
            button("REVANCHE",1100,buttonY+40,300,9);
            if(!match_.scoreSaved())
                button("HIGHSCORE ERNEUT SICHERN",1100,buttonY+105,300,18);
        }
        button("HAUPTMENUE",1100,backButtonY,300,5);
    } else if(page_==Page::Help) {
        button("ZURUECK",1100,backButtonY,300,5);
    } else if(page_==Page::ConfirmExit) {
        button("SICHERN UND BEENDEN",1100,422,300,14);
        button("OHNE SICHERN BEENDEN",1100,484,300,13);
        button("ABBRECHEN",1100,546,300,15);
    } else if(page_==Page::ConfirmNew||page_==Page::ConfirmLoad) {
        button(page_==Page::ConfirmNew?"NEUES SPIEL STARTEN":"DATEI JETZT LADEN",
               1100,430,300,page_==Page::ConfirmNew?16:17);
        button("ABBRECHEN",1100,494,300,15);
    }
    // Eigene Zeilen für Lautstärke und Audiostatus, getrennt vom Spielmenü.
    rect(1099,audioDividerY,300,1,sf::Color(47,94,143));
    text("LAUTSTAERKE",1100,audioVolumeY,15,muted,true);
    text(to_string(volume_)+" %",1343,audioVolumeY,16,music_?green:white,true,56.f);
    text(audio_.statusLabel(),1100,audioStatusY,13,
         music_&&audio_.usingSciFiPack()?green:muted,false,300.f);
    button(music_?"MUSIK PAUSE":"MUSIK START",1099,audioButtonY,177,10);
    button("-",1282,audioButtonY,55,11);
    button("+",1343,audioButtonY,55,12);
    if(messageTime_>0.f)text(info_.substr(0,87),68,875,15,green);
    window_.display();
}

} // namespace gym3d_ui
