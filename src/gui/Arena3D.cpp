/**
 * @file src/gui/Arena3D.cpp
 * @brief Fenster, Kameraeingaben und Spielsteuerung.
 * @details Implementiert die Methoden der Oberflächenklasse.
 * @par Abhängigkeiten
 * C++17, Arena3D.h.
 * @par Wichtige Randbedingungen
 * Spielregeln und Speicherformate bleiben in den bestehenden Kernklassen.
 */
#include "Arena3D.h"

namespace gym3d_ui {

void Arena3D::run(int maxFrames) {
    // Musik nur außerhalb des Fenster-Smoke-Tests starten.
    if (maxFrames < 0 && audio_.assets().complete()) {
        audio_.setScene(gymaudio::Scene::Intro);
        audio_.setVolume(static_cast<float>(volume_));
        music_ = audio_.play();
        if (!music_) notice(audio_.lastError());
    }
    // Der Fenster-Smoke-Test beginnt im Menü.
    if(maxFrames>0)page_=Page::Menu;
    sf::Clock clock;int frames=0;
    while(window_.isOpen()) {
        const float dt=min(clock.restart().asSeconds(),.06f);
        elapsed_+=dt;
        introTime_+=(page_==Page::Intro?dt:0.f);
        if(page_==Page::Intro && introTime_>4.f) page_=Page::Menu;
        if(messageTime_>0.f)messageTime_=max(0.f,messageTime_-dt);
        // Erst nach 440 ms wird der animierte Stein wirklich gesetzt.
        // So kann während des Fallens kein zweiter Zug starten.
        if(dropActive_) {
            dropTime_+=dt;
            if(dropTime_>=.44f) {
                dropActive_=false;
                if(match_.drop(dropCol_)) {
                    if(match_.finished()) {
                        audio_.win();
                        page_=Page::Result;victoryTime_=0.f;
                    }
                }
            }
        }
        if(page_==Page::Result) victoryTime_+=dt;
        while(const auto event=window_.pollEvent()) {
            if(const auto* resized=event->getIf<sf::Event::Resized>()) {
                if(resized->size.x&&resized->size.y)resizeView();
            }
            if(event->is<sf::Event::Closed>()) {
                if(match_.active() && dropActive_) {
                    notice("WARTEN BIS DER SPIELSTEIN LIEGT");
                } else if(match_.active() || !match_.scoreSaved()) page_=Page::ConfirmExit;
                else window_.close();
            }
            if(const auto* key=event->getIf<sf::Event::KeyPressed>()) keyPressed(key->code);
            if(const auto* typed=event->getIf<sf::Event::TextEntered>()) typedText(typed->unicode);
            if(const auto* wheel=event->getIf<sf::Event::MouseWheelScrolled>())
                camera_.distance=gym3d::clamp(camera_.distance-wheel->delta*1.1f,12.f,30.f);
            if(const auto* mouse=event->getIf<sf::Event::MouseButtonPressed>()) {
                if(mouse->button==sf::Mouse::Button::Right) {drag_=true;lastMouse_=mouse->position;}
                if(mouse->button==sf::Mouse::Button::Left) click(window_.mapPixelToCoords(mouse->position));
            }
            if(const auto* mouse=event->getIf<sf::Event::MouseButtonReleased>())
                if(mouse->button==sf::Mouse::Button::Right) drag_=false;
            if(event->is<sf::Event::FocusLost>()) drag_=false;
            if(const auto* moved=event->getIf<sf::Event::MouseMoved>()) {
                if(drag_) {
                    const auto dx=moved->position.x-lastMouse_.x;
                    const auto dy=moved->position.y-lastMouse_.y;
                    camera_.yaw=gym3d::clamp(camera_.yaw+dx*.007f,-.82f,.82f);
                    camera_.pitch=gym3d::clamp(camera_.pitch-dy*.006f,-.35f,.55f);
                    lastMouse_=moved->position;
                } else if(page_==Page::Playing && !dropActive_) {
                    const int hover=boardColumnAt(window_.mapPixelToCoords(moved->position));
                    if(hover>=0) selected_=hover;
                }
            }
        }
        if(!window_.isOpen())break;
        // Der Audiozustand folgt dem Bildschirm und dem Füllstand des Boards.
        const auto scene = page_ == Page::Intro ? gymaudio::Scene::Intro
            : page_ == Page::Playing
                ? gymaudio::gameplayScene(match_.board().tokenCount(),
                     match_.board().rows()*match_.board().columns())
            : page_ == Page::Result ? gymaudio::Scene::Results
            : page_ == Page::Menu ? gymaudio::Scene::Menu
            : gymaudio::Scene::Setup;
        audio_.setScene(scene);
        audio_.update(dt);
        draw();
        if(maxFrames>0 && ++frames>=maxFrames)window_.close();
    }
}

void Arena3D::resizeView() {
    const auto size = window_.getSize();
    if (!size.x || !size.y) return;
    viewport_ = gymui::fitViewport(size, W, H);
    sf::View view(sf::FloatRect({0.f, 0.f}, {W, H}));
    view.setViewport(viewport_);
    window_.setView(view);
}

void Arena3D::musicToggle() {
    if(music_) {
        audio_.stop(); music_=false; notice("SOUNDTRACK PAUSIERT");return;
    }
    audio_.setVolume(static_cast<float>(volume_));
    music_=audio_.play();
    notice(music_?string("AUDIO: ")+audio_.sourceLabel()
                 :audio_.lastError()+" - AUDIO_PRUEFEN.CMD");
}

void Arena3D::volumeBy(int step) {
    volume_=std::clamp(volume_+step,0,100);
    audio_.setVolume(static_cast<float>(volume_));
    notice("MUSIKLAUTSTAERKE: "+to_string(volume_)+" %");
}

void Arena3D::startNames() {
    if(!match_.scoreSaved()){page_=Page::Result;notice("HIGHSCORE ZUERST SICHERN");return;}
    names_.clear();nameInput_.clear();page_=Page::Names;
    notice("NAMEN EINGEBEN, ENTER BESTAETIGT");
}

void Arena3D::commitName() {
    if(!MatchSession::validName(nameInput_)) {notice("NAME: 1-24 ZEICHEN, NICHT LEER");return;}
    if(find(names_.begin(),names_.end(),nameInput_)!=names_.end()) {
        notice("BITTE EINEN EINDEUTIGEN NAMEN EINGEBEN");return;
    }
    names_.push_back(nameInput_);
    nameInput_.clear();
    if(static_cast<int>(names_.size())==playerCount_) {
        if(match_.begin(names_)) {
            selected_=match_.board().columns()/2;
            page_=Page::Playing;notice("SPIEL GESTARTET - VIEL ERFOLG!");
        } else notice("SPIELSTART FEHLGESCHLAGEN");
    }
}

string Arena3D::encodeUtf8(unsigned int code) {
    string out;
    if(code<0x80)out.push_back(static_cast<char>(code));
    else if(code<0x800) {
        out.push_back(static_cast<char>(0xc0|(code>>6)));
        out.push_back(static_cast<char>(0x80|(code&0x3f)));
    } else if(code<0x10000) {
        out.push_back(static_cast<char>(0xe0|(code>>12)));
        out.push_back(static_cast<char>(0x80|((code>>6)&0x3f)));
        out.push_back(static_cast<char>(0x80|(code&0x3f)));
    } else {
        out.push_back(static_cast<char>(0xf0|(code>>18)));
        out.push_back(static_cast<char>(0x80|((code>>12)&0x3f)));
        out.push_back(static_cast<char>(0x80|((code>>6)&0x3f)));
        out.push_back(static_cast<char>(0x80|(code&0x3f)));
    }
    return out;
}

void Arena3D::eraseUtf8(string& value) {
    if(value.empty())return;
    unsigned char byte=0;
    do {
        byte=static_cast<unsigned char>(value.back());
        value.pop_back();
    } while(!value.empty() && (byte&0xc0)==0x80);
}

void Arena3D::typedText(unsigned int code) {
    if(page_!=Page::Names)return;
    if(code==8){eraseUtf8(nameInput_);return;}
    if(code<32||code==127||code>0x10ffff||(code>=0xd800&&code<=0xdfff))return;
    const string next=encodeUtf8(code);
    if(nameInput_.size()+next.size()<=24)nameInput_+=next;
}

void Arena3D::startDrop() {
    if(page_!=Page::Playing||!match_.active()||dropActive_)return;
    const int row=match_.board().nextFreeRow(selected_);
    if(row<0){notice("DIESE SPALTE IST VOLL");return;}
    dropCol_=selected_;dropRow_=row;dropPlayer_=match_.current();
    dropTime_=0.f;dropActive_=true;
}

void Arena3D::act(int action) {
    if(action!=10 && action!=11 && action!=12)audio_.button();
    switch(action) {
        case 1:
            if(dropActive_) {notice("WARTEN BIS DER SPIELSTEIN LIEGT");break;}
            if(match_.active())page_=Page::ConfirmNew;
            else startNames();
            break;
        case 2: if(match_.active())page_=Page::Playing;break;
        case 3:
            if(dropActive_) {notice("WARTEN BIS DER SPIELSTEIN LIEGT");break;}
            if(match_.active())page_=Page::ConfirmLoad;
            else act(17);
            break;
        case 4: page_=Page::Help;break;
        case 5:
            if(dropActive_) {notice("WARTEN BIS DER SPIELSTEIN LIEGT");break;}
            page_=Page::Menu;break;
        case 6: if(match_.active()&&!dropActive_&&match_.save())notice("SPIELSTAND GESPEICHERT");else notice("SPEICHERN NICHT MOEGLICH");break;
        case 7: if(match_.active()&&!dropActive_&&match_.undo())notice("LETZTER ZUG RUECKGAENGIG");else notice("RUECKGAENGIG NICHT MOEGLICH");break;
        case 8: startDrop();break;
        case 9:
            if(match_.rematch()){page_=Page::Playing;selected_=match_.board().columns()/2;notice("REVANCHE GESTARTET");}
            else if(!match_.scoreSaved())notice("HIGHSCORE ZUERST SICHERN");
            break;
        case 10: musicToggle();break;
        case 11: volumeBy(-10);break;
        case 12: volumeBy(10);break;
        case 13: window_.close();break;
        case 14:
            if(!match_.scoreSaved() && !match_.retryPendingScoreSave()) {
                page_=Page::Result;notice("HIGHSCORE NICHT GESPEICHERT");break;
            }
            if(!match_.active()) { window_.close(); break; }
            if(dropActive_) { notice("STEIN WIRD NOCH GESETZT"); break; }
            if(match_.save()) {
                window_.close();
            } else {
                page_=Page::Playing;
                notice("SPEICHERN FEHLGESCHLAGEN - PARTIE BLEIBT OFFEN");
            }
            break;
        case 15: page_=!match_.scoreSaved()?Page::Result:match_.active()?Page::Playing:Page::Menu;break;
        case 20: playerCount_=2;break;
        case 21: playerCount_=3;break;
        case 22: playerCount_=4;break;
        case 16: startNames();break;
        case 18:
            if(match_.retryPendingScoreSave())
                notice("HIGHSCORE ERFOLGREICH GESPEICHERT");
            else
                notice("HIGHSCORE NOCH NICHT GESPEICHERT - DATEIZUGRIFF PRUEFEN");
            break;
        case 17:
            if(!match_.scoreSaved()){page_=Page::Result;notice("HIGHSCORE ZUERST SICHERN");break;}
            if(match_.load()) {
                selected_=match_.board().columns()/2;
                page_=Page::Playing;
                notice("SPIELSTAND GELADEN");
            } else {
                page_=match_.active()?Page::Playing:Page::Menu;
                notice("KEIN GUELTIGER SPIELSTAND GEFUNDEN");
            }
            break;
    }
}

void Arena3D::keyPressed(sf::Keyboard::Key key) {
    using K=sf::Keyboard::Key;
    if(key==K::F9) {musicToggle();return;}
    if(key==K::F10) {volumeBy(-10);return;}
    if(key==K::F11) {volumeBy(10);return;}
    if(key==K::R && !match_.scoreSaved() && (page_==Page::Result||page_==Page::Menu)){act(18);return;}
    if(key==K::Escape) {
        if(dropActive_) {notice("WARTEN BIS DER SPIELSTEIN LIEGT");return;}
        if(page_==Page::Intro)page_=Page::Menu;
        else if(page_==Page::Playing||page_==Page::Result)page_=Page::Menu;
        else if(page_==Page::ConfirmExit||page_==Page::ConfirmNew||page_==Page::ConfirmLoad)
            page_=match_.active()?Page::Playing:Page::Menu;
        else page_=Page::Menu;
        return;
    }
    if(page_==Page::Intro){page_=Page::Menu;return;}
    if(page_==Page::Menu) {
        if(key==K::Num2||key==K::Numpad2)playerCount_=2;
        if(key==K::Num3||key==K::Numpad3)playerCount_=3;
        if(key==K::Num4||key==K::Numpad4)playerCount_=4;
        if(key==K::Enter)startNames();
        if(key==K::L)act(3);
    } else if(page_==Page::Names) {
        if(key==K::Enter)commitName();
    } else if(page_==Page::Playing) {
        const int columns=match_.board().columns();
        if(key==K::Left)selected_=(selected_+columns-1)%columns;
        if(key==K::Right)selected_=(selected_+1)%columns;
        if(key==K::Space||key==K::Enter)startDrop();
        if(key==K::U)act(7);
        if(key==K::S)act(6);
        if(key==K::A)camera_.yaw=gym3d::clamp(camera_.yaw-.13f,-.82f,.82f);
        if(key==K::D)camera_.yaw=gym3d::clamp(camera_.yaw+.13f,-.82f,.82f);
        if(key==K::Q)camera_.pitch=gym3d::clamp(camera_.pitch-.10f,-.35f,.55f);
        if(key==K::E)camera_.pitch=gym3d::clamp(camera_.pitch+.10f,-.35f,.55f);
        if(key==K::C){camera_.yaw=.21f;camera_.pitch=.14f;notice("KAMERA ZENTRIERT");}
    } else if(page_==Page::Result&&key==K::Enter)act(9);
    else if(page_==Page::Help&&key==K::Enter)act(5);
}

int Arena3D::boardColumnAt(sf::Vector2f pixel) const {
    if(!match_.active() || pixel.x<0.f || pixel.x>=viewportWidth ||
       pixel.y<viewportTop || pixel.y>=H) return -1;
    return gym3d::pickColumn({pixel.x,pixel.y},camera_,
         {viewportWidth*.5f,viewportTop+viewportHeight*.5f},
         viewportHeight,match_.board().rows(),match_.board().columns());
}

void Arena3D::click(sf::Vector2f p) {
    for(auto it=hits_.rbegin();it!=hits_.rend();++it) {
        if(it->area.contains(p)) {act(it->action);return;}
    }
    if(page_==Page::Intro){page_=Page::Menu;return;}
    if(page_!=Page::Playing || dropActive_)return;
    const int col=boardColumnAt(p);
    if(col>=0) {selected_=col;startDrop();}
}

} // namespace gym3d_ui
