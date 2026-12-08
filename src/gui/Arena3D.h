/**
 * @file src/gui/Arena3D.h
 * @brief Schnittstelle der Arena3D-Oberfläche.
 * @details Zustand und Methodendeklarationen; Implementierung nach Aufgaben getrennt.
 * @par Abhängigkeiten
 * C++17, SFML und bestehender Spielkern.
 * @par Wichtige Randbedingungen
 * Die Klasse bleibt Eigentümerin ihres Fensters und Spielzustands.
 */
#pragma once
#include "MatchSession.h"
#include "Gym3DMath.h"
#include "Gym3DPicking.h"
#include "GymAudio.h"
#include "GymPlatform.h"
#include "GymHud.h"
#include "Gym3DRender.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace gym3d_ui {
using namespace std;
inline constexpr float W=1440.f,H=900.f;
inline constexpr float viewportWidth=1072.f,viewportTop=120.f,viewportHeight=780.f;
inline constexpr float backButtonY = 720.f;
inline constexpr float audioDividerY = 780.f;
inline constexpr float audioVolumeY = 786.f;
inline constexpr float audioStatusY = 809.f;
inline constexpr float audioButtonY = 835.f;
inline constexpr float buttonHeight = 52.f;
static_assert(backButtonY + buttonHeight < audioDividerY);
static_assert(audioVolumeY + 20.f < audioStatusY);
static_assert(audioStatusY + 18.f < audioButtonY);
static_assert(audioButtonY + buttonHeight < H);
inline const sf::Color white(244,248,255),muted(153,176,206),blue(63,131,242),green(69,224,180);
inline const array<sf::Color,4> colors={sf::Color(61,149,252),sf::Color(247,190,85),
                                 sf::Color(76,217,163),sf::Color(196,145,252)};
enum class Page { Intro,Menu,Names,Playing,Result,Help,ConfirmExit,ConfirmNew,ConfirmLoad };
inline sf::Color forSymbol(char symbol) {
    switch(symbol) {case 'R':return colors[0];case 'B':return colors[1];
        case 'G':return colors[2];case 'Y':return colors[3];default:return muted;}
}
using gym3d_render::color;
using gym3d_render::cube;
using gym3d_render::disc;
using gym3d_render::dumbbellRelief;
using gym3d_render::ring;
using gym3d_render::cameraGL;
struct Hit {sf::FloatRect area;int action;};

class Arena3D {
public:
    explicit Arena3D(const std::filesystem::path& executable)
        : window_(sf::VideoMode({1440u,900u}),"JK AXIS | Gym Edition 3D"),
          font_(gymui::systemFont()), audio_(executable) {
        window_.setFramerateLimit(60);
        resizeView();
        camera_.distance=16.f;
        window_.setKeyRepeatEnabled(false);
    }
    // Spielfenster-Schleife: Events, Kamera, Fallanimation, Musik und Bild.
    // --window-smoke begrenzt Frames und benötigt kein echtes Audiogerät.
    void run(int maxFrames=-1);
private:
    sf::RenderWindow window_;
    sf::Font font_;
    MatchSession match_;
    gymaudio::Director audio_;
    bool music_=false;
    int volume_=35;
    Page page_=Page::Intro;
    gym3d::Camera camera_{};
    float elapsed_=0.f,introTime_=0.f,victoryTime_=0.f;
    int playerCount_=2;
    vector<string> names_;
    string nameInput_;
    string info_;
    float messageTime_=0.f;
    int selected_=3;
    bool dropActive_=false;
    float dropTime_=0.f;
    int dropCol_=0,dropRow_=0,dropPlayer_=0;
    bool drag_=false;
    sf::Vector2i lastMouse_{};
    vector<Hit> hits_;
    sf::FloatRect viewport_{{0.f,0.f},{1.f,1.f}};

    void resizeView();
    void notice(string message) {info_=std::move(message);messageTime_=4.f;}
    void musicToggle();
    void volumeBy(int step);
    void startNames();
    void commitName();
    // Unicode-Codepunkt in ein bis vier UTF-8-Bytes umwandeln.
    // Die Gültigkeit von Steuerzeichen/Surrogaten wird vor dem Aufruf geprüft.
    static string encodeUtf8(unsigned int code);
    // Backspace entfernt alle Bytes des letzten UTF-8-Zeichens statt nur
    // ein einzelnes Byte. So bleiben Umlaute bei der Namenseingabe intakt.
    static void eraseUtf8(string& value);
    void typedText(unsigned int code);
    // Die Zielzeile kommt aus Board::nextFreeRow; hier startet nur die
    // visuelle Fallbewegung. MatchSession::drop() erfolgt später.
    void startDrop();
    // Button-Aktionen verändern die Ansicht oder rufen MatchSession auf;
    // die Audioeffekte sind von den Spielentscheidungen getrennt.
    void act(int action);
    // Bedienung per Tastatur: globale Audiotasten zuerst, dann
    // bildschirmabhängige Navigation/Kamera-/Spielzugtasten.
    void keyPressed(sf::Keyboard::Key key);
    // Leitet einen Bildschirmklick durch den zentralen Raycast auf eine
    // nullbasierte Spalte ab; -1 bedeutet außerhalb des Boards.
    int boardColumnAt(sf::Vector2f pixel) const;
    void click(sf::Vector2f p);
    void text(const string& s, float x, float y, unsigned size = 20,
              sf::Color tint = white, bool bold = false, float maxWidth = 0.f);
    void rect(float x, float y, float w, float h, sf::Color fill,
              sf::Color outline = sf::Color::Transparent);
    void button(string title,float x,float y,float width,int action,bool active=true);
    void logo(float x, float y, float scale);
    // 3D-Pass: Tiefentest, Lichtquellen und Kamera für die räumliche Arena.
    // Anschließend wird der OpenGL-Zustand für das SFML-HUD zurückgesetzt.
    void renderWorld();
    // Zeichnungsreihenfolge: 3D-Welt zuerst, 2D-Bedienelemente darüber.
    // SFML muss seine OpenGL-Zustände zwischen beiden Pässen sichern.
    void draw();
};

} // namespace gym3d_ui
