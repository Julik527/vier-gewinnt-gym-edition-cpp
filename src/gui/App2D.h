/**
 * @file src/gui/App2D.h
 * @brief Schnittstelle der App-Oberfläche.
 * @details Zustand und Methodendeklarationen; Implementierung nach Aufgaben getrennt.
 * @par Abhängigkeiten
 * C++17, SFML und bestehender Spielkern.
 * @par Wichtige Randbedingungen
 * Die Klasse bleibt Eigentümerin ihres Fensters und Spielzustands.
 */
#pragma once
#include "MatchSession.h"
#include "GymAudio.h"
#include "GymPlatform.h"
#include "GymHud.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace gym2d_ui {
using namespace std;
inline constexpr float W = 1280.f;
inline constexpr float H = 800.f;
inline constexpr float audioPanelX = 788.f;
inline constexpr float audioPanelY = 114.f;
inline constexpr float audioPanelWidth = 459.f;
inline constexpr float audioPanelHeight = 50.f;
inline constexpr float audioVolumeY = 118.f;
inline constexpr float audioStatusY = 140.f;
inline constexpr float audioButtonY = 121.f;
inline constexpr float audioButtonHeight = 34.f;
inline constexpr float audioTextX = 800.f;
inline constexpr float audioPercentX = 955.f;
inline constexpr float audioMinusX = 1011.f;
inline constexpr float audioPlayX = 1049.f;
inline constexpr float audioPlusX = 1199.f;
inline constexpr float audioSideWidth = 36.f;
inline constexpr float audioPlayWidth = 144.f;
inline constexpr float arenaPanelY = 168.f;
static_assert(audioVolumeY + 19.f < audioStatusY);
static_assert(audioPanelY + audioPanelHeight < arenaPanelY);
static_assert(audioStatusY + 18.f <= audioPanelY + audioPanelHeight);
static_assert(audioButtonY + audioButtonHeight + 3.f < audioPanelY + audioPanelHeight);
static_assert(audioTextX + 201.f < audioMinusX);
static_assert(audioPercentX + 46.f < audioMinusX);
static_assert(audioMinusX + audioSideWidth < audioPlayX);
static_assert(audioPlayX + audioPlayWidth < audioPlusX);
static_assert(audioPlusX + audioSideWidth < audioPanelX + audioPanelWidth);
static_assert(audioPanelX + audioPanelWidth < W);
inline const sf::Color navy(7, 15, 29);
inline const sf::Color navy2(12, 27, 48);
inline const sf::Color panel(21, 40, 67);
inline const sf::Color blue(65, 139, 250);
inline const sf::Color white(242, 248, 255);
inline const sf::Color muted(151, 175, 204);
inline const sf::Color green(64, 225, 177);
inline const sf::Color sky(125, 196, 255);
inline const sf::Color border(48, 82, 122);

inline sf::Color tokenColor(int player) {
    const array<sf::Color, 4> colors = {
        sf::Color(83, 164, 255), sf::Color(244, 194, 92),
        sf::Color(94, 224, 166), sf::Color(185, 147, 255)
    };
    return colors[static_cast<size_t>(std::clamp(player, 0, 3))];
}

enum class Screen { Menu, Count, Names, Confirm, Arena, Result, Scores, Help,
                    ConfirmNew, ConfirmLoad, ConfirmExit };
struct Button {
    string text;
    sf::FloatRect box;
    int action;
    bool enabled = true;
};


class App {
public:
    explicit App(const std::filesystem::path& executable) :
            window_(sf::VideoMode({1280u, 800u}), "JK AXIS | Vier Gewinnt - Gym Edition"),
            font_(gymui::systemFont()), audio_(executable) {
        window_.setFramerateLimit(60);
        resizeView();
        // Schullogo auch beim Start aus dem Build-Ordner suchen.
        const auto executableDir = std::filesystem::absolute(executable).parent_path();
        const auto asset = std::filesystem::path("assets/school/bernd-blindow-schulen.jpg");
        const array<std::filesystem::path, 4> candidates = {{
            std::filesystem::current_path() / asset,
            executableDir / asset,
            executableDir.parent_path() / asset,
            executableDir.parent_path().parent_path() / asset
        }};
        for (const auto& location : candidates) {
            if (std::filesystem::is_regular_file(location) &&
                schoolLogo_.loadFromFile(location)) {
                schoolLogoReady_ = true;
                break;
            }
        }
    }

    // Hauptschleife: SFML-Ereignisse abholen, Darstellung aktualisieren,
    // Audio passend zum Bildschirm wählen und einen Frame zeichnen.
    // maxFrames > 0 begrenzt den automatischen Fenster-Smoke-Test.
    void run(int maxFrames = -1);
private:
    sf::RenderWindow window_;
    sf::Font font_;
    sf::Texture schoolLogo_;
    bool schoolLogoReady_ = false;
    gymaudio::Director audio_;
    bool musicOn_ = false;
    int musicVolume_ = 40;
    float uiTime_ = 0.f;
    MatchSession match_;
    vector<pair<string, int>> scoreRows_; // Snapshot beim Öffnen, nicht pro Frame.
    Screen screen_ = Screen::Menu;
    Screen helpReturn_ = Screen::Menu;
    int number_ = 2;
    vector<string> names_;
    string input_;
    string notice_;
    bool animation_ = true;
    bool falling_ = false;
    int fallColumn_ = -1;
    int targetRow_ = -1;
    float fallRow_ = -1.2f;
    int selectedColumn_ = 0;

    void resizeView();

    void box(float x, float y, float w, float h, sf::Color fill,
             sf::Color border = sf::Color::Transparent);
    void roundedBox(float x, float y, float w, float h, float radius,
                    sf::Color fill, sf::Color outline = sf::Color::Transparent);
    void backdrop();
    void menuHero();
    void label(const string& value, float x, float y, unsigned size = 22,
               sf::Color color = white, bool bold = false);
    void dumbbell(float cx, float cy, float size, sf::Color color, float opacity = 1.f);
    void brandSymbol(float x, float y, float scale);
    void title(const string& subtitle);
    // Zentrale Button-Liste: dieselben Action-IDs werden von Maus und
    // Tastatur verwendet. Deaktivierte Aktionen sind nicht anklickbar.
    vector<Button> buttons() const;
    void drawButtons();
    void newSetup();
    // F9 steuert nur die Wiedergabe; die Audiodateien prüft der Director.
    void toggleMusic();
    // Die Oberfläche übersetzt Button-IDs in Bedienaktionen.
    // Echte Spielzüge gehen danach ausschließlich über MatchSession.
    void act(int choice);
    void load();
    void acceptName();
    struct Grid {float x, y, cell;};
    // Die Zellgröße wird an 2-, 3- oder 4-Spieler-Felder angepasst,
    // sodass die komplette Spielfläche in die vorgesehene Arena passt.
    Grid grid() const;
    // Eingabe erst auf gültige Spalte prüfen. Bei aktiver Animation werden
    // nur Start- und Zielposition gesetzt, nicht sofort das Board verändert.
    void move(int column);
    // Priorität: zuerst die UI-Schaltflächen, danach das Spielbrett.
    void click(sf::Vector2f point);
    void textInput(char32_t unicode);
    void keyDown(sf::Keyboard::Key key);
    // Zeichnet aus dem lesbaren Zustand der MatchSession.
    // Gewinnzellen werden durch die von Board berechnete winLine markiert.
    void renderBoard(bool finished);
    // Seitliche Match-Informationen bleiben unabhängig vom Spielfeld-Rendering.
    void arena(bool end);
    // Eine zentrale Zeichenfunktion für alle Screens vermeidet duplizierte
    // Fensterverwaltung und hält die Anzeigezustände konsistent.
    void render();
};

} // namespace gym2d_ui
