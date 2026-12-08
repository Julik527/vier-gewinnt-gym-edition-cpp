/**
 * @file src/GameViews.cpp
 * @brief Zeigt Hilfe, Rundeninformationen und Bestenliste.
 * @details Nur lesende Ansichten der Schulkonsole.
 * @par Abhängigkeiten
 * Game.h, ConsoleUI.h, C++17.
 * @par Wichtige Randbedingungen
 * Keine Veränderung der Spielregeln oder Zugfolge.
 */
#include "Game.h"
#include "ConsoleUI.h"
#include <algorithm>
#include <iostream>
#include <sstream>

using namespace std;

// Die Hilfe funktioniert im Hauptmenue und waehrend einer Spielrunde.
void Game::showHelp() const {
    cout << "\n  +-----------------------------------------------------+\n"
              << "  | JK AXIS  /  GYM EDITION  /  ANLEITUNG            |\n"
              << "  +-----------------------------------------------------+\n"
              << "  ZIEL: Vier eigene Hanteln in einer Reihe platzieren.\n"
              << "  Das geht waagerecht, senkrecht oder diagonal.\n\n"
              << "  1-7 / 1-9 / 1-11   Hantel in die gewaehlte Spalte setzen\n"
              << "  V 4                Vorschau fuer die vierte Spalte\n"
              << "  U                  Letzten Zug rueckgaengig machen\n"
              << "  S                  Spielstand speichern\n"
              << "  I                  Infos zur laufenden Runde\n"
              << "  A                  Kleine Animation ein/aus\n"
              << "  H                  Diese Anleitung anzeigen\n"
              << "  M                  Zum Hauptmenue (Runde bleibt erhalten)\n\n"
              << "  [R] [B] [G] [Y] = Hanteln deiner Spieler\n"
              << "  (R) = Vorschau  |  {R} = Hantel der Gewinnreihe\n"
              << "  +-----------------------------------------------------+\n";
}

// Hier sieht man auf einen Blick, wer spielt und wie weit die Runde ist.
void Game::showInfo() const {
    cout << "\n  JK AXIS  /  TRAININGS-INFORMATIONEN\n"
              << "  Runde " << round_ << "  |  "
              << board_.columns() << " Spalten x " << board_.rows()
              << " Reihen  |  " << board_.tokenCount()
              << " von " << board_.rows() * board_.columns() << " Feldern belegt\n";
    for (size_t i = 0; i < players_.size(); ++i) {
        const auto& player = players_[i];
        const auto found = highscores_.find(player.getName());
        const int wins = found == highscores_.end() ? 0 : found->second;
        cout << (static_cast<int>(i) == current_ ? "  >> " : "     ")
                  << "[" << player.getSymbol() << "] " << player.getName()
                  << "  |  " << wins << (wins == 1 ? " Sieg" : " Siege")
                  << (static_cast<int>(i) == current_ ? " (am Zug)" : "") << '\n';
    }
}

// Die meisten Siege sollen in der Liste ganz oben stehen.
void Game::showHighscores() const {
    vector<pair<string, int>> order(highscores_.begin(), highscores_.end());
    std::sort(order.begin(), order.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    ostringstream screen;
    screen << "\n  +-----------------------------------------------------+\n"
           << "  | JK AXIS  /  GYM EDITION  /  BESTENLISTE          |\n"
           << "  +-----------------------------------------------------+\n";
    if (order.empty()) {
        screen << "  Noch keine Siege gespeichert.\n"
               << "  Spiele eine Runde und hol dir Platz 1!\n";
    }
    int rank = 1;
    for (const auto& item : order) {
        screen << "  " << rank++ << ". " << item.first << ": " << item.second
               << (item.second == 1 ? " Sieg\n" : " Siege\n");
    }
    screen << "  -----------------------------------------------------\n";
    console_ui::present(screen.str());
}
