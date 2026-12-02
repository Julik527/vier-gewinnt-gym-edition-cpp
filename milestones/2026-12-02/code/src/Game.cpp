/**
 * @file src/Game.cpp
 * @author Julian Krauß
 * @date 2026-11-12 (Dokumentationsstand)
 * @par Projekt
 * Vier Gewinnt | Gym Edition (C++17)
 * @par Schule
 * Bernd-Blindow-Schule Ravensburg
 * @par Klasse
 * ITA25/9
 * @par Unterricht
 * Programmiertechnik (C++)
 * @par Fachlehrer
 * Dr. Litera
 * @brief Implementiert das Menü und den Spielablauf der Schulkonsole.
 * @details Verarbeitet Eingaben, Spielerwechsel, Undo, Revanche, GYM1-Speicherung und Highscores.
 * @par Abhängigkeiten
 * Game.h, Board, ConsoleUI, AtomicFile, ScoreFile und GameFileLimits; C++17 ohne SFML.
 * @par Wichtige Randbedingungen
 * Beim Laden werden Züge nachgespielt und verifiziert, bevor der aktive Zustand ersetzt wird.
 */

#include "Game.h"
#include "ConsoleUI.h"
#include "AtomicFile.h"
#include "GameFileLimits.h"
#include "ScoreFile.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace std;

namespace {
using gym::playerSymbols;

// Entfernt Leerzeichen am Anfang und Ende einer Eingabe.
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Prüft auf eine vollständige Ganzzahl: "3abc" und "3 4" sind ungültig.
// Dadurch können Menüs keine teilweise interpretierten Zahlen übernehmen.
bool wholeInt(const string& raw, int& result) {
    istringstream in(trim(raw));
    char extra;
    return (in >> result) && !(in >> extra);
}

// Holt eine ganze Zeile vom Benutzer und bereinigt sie.
string ask(const string& message) {
    cout << message;
    string line;
    if (!getline(cin, line)) throw runtime_error("Eingabe wurde beendet.");
    return trim(line);
}

// Namen dürfen nicht leer oder zu lang sein.
bool validName(const string& name) {
    return gym::validPlayerName(name);
}

// Fuer Sicherheitsabfragen zaehlen nur J oder JA als Zustimmung.
bool confirmed(const string& answer) {
    string lower = trim(answer);
    for (char& letter : lower) {
        letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
    }
    return lower == "j" || lower == "ja";
}
}

// Standardmäßig startet das Projekt mit zwei Spielern.
Game::Game() : board_(2) {
    chosenNames_.resize(2);
    error_code error;
    std::filesystem::create_directories("data", error);
    if (error) cerr << "Warnung: Datenordner nicht verfuegbar: " << error.message() << "\n";
    loadHighscores();
}

// Schritt 1: Spielerzahl auswaehlen. Mit 0 kann man zum Menue zurueck.
bool Game::configurePlayers(int& playerCount) {
    cout << "\n  NEUES SPIEL  |  SCHRITT 1 VON 2\n"
              << "  -----------------------------\n"
              << "  Wie viele Spieler machen mit? (2, 3 oder 4)\n"
              << "  0 = Abbrechen\n\n";
    for (;;) {
        int number = 0;
        if (wholeInt(ask("  Spieleranzahl [2-4]: "), number)) {
            if (number == 0) return false;
            if (number >= 2 && number <= 4) {
                playerCount = number;
                return true;
            }
        }
        cout << "  Bitte 2, 3 oder 4 eingeben. Mit 0 abbrechen.\n";
    }
}

// Schritt 2: Namen nacheinander eingeben. Die alte Runde bleibt bis
// zum fertigen Spielstart unveraendert.
bool Game::configureNames(int playerCount, vector<string>& names) {
    cout << "\n  NEUES SPIEL  |  SCHRITT 2 VON 2\n"
              << "  -----------------------------\n"
              << "  Bitte fuer jeden Spieler einen Namen eingeben.\n"
              << "  0 = Abbrechen\n\n";
    names.clear();
    names.reserve(static_cast<size_t>(playerCount));
    for (int i = 0; i < playerCount; ++i) {
        for (;;) {
            const string name = ask("  Spieler " + to_string(i + 1)
                + " [" + playerSymbols[i] + "]: ");
            if (name == "0") return false;
            if (!validName(name)) {
                cout << "  Bitte einen Namen mit 1 bis 24 Zeichen eingeben.\n";
                continue;
            }
            if (std::find(names.begin(), names.end(), name) != names.end()) {
                cout << "  Dieser Name wird schon verwendet.\n";
                continue;
            }
            names.push_back(name);
            break;
        }
    }
    return true;
}

// Neues Spiel ist ein zusammenhaengender Ablauf, kein weiteres Untermenue.
void Game::newGame() {
    // Eine unterbrochene Runde nicht einfach ohne Rueckfrage verwerfen.
    if (active_ && !confirmed(ask(
        "\n  Eine Runde laeuft noch. Neue Runde starten? [j/N]: "))) {
        cout << "  Die bisherige Runde bleibt erhalten.\n";
        console_ui::pauseForReading();
        return;
    }

    int nextCount = 2;
    vector<string> nextNames;
    if (!configurePlayers(nextCount) || !configureNames(nextCount, nextNames)) {
        cout << "\n  Spielstart abgebrochen. Zurueck zum Hauptmenue.\n";
        console_ui::pauseForReading();
        return;
    }

    // Beide Dialoge laufen zuerst in lokalen Variablen.
    // Abbruch bewahrt die aktuelle Partie: Commit erst nach gültigem Setup.
    chosenPlayers_ = nextCount;
    chosenNames_ = nextNames;
    players_.clear();
    for (int i = 0; i < chosenPlayers_; ++i) {
        players_.emplace_back(chosenNames_[i], playerSymbols[i]);
    }
    board_ = Board(chosenPlayers_);
    history_.clear();
    current_ = 0;
    active_ = true;
    resultPending_ = false;
    lastWinner_.clear();
    lastWinningCells_.clear();
    round_ = 1;

    cout << "\n  SPIEL BEREIT\n"
              << "  " << chosenPlayers_ << " Spieler | "
              << board_.columns() << " Spalten x " << board_.rows()
              << " Reihen\n";
    for (const auto& player : players_) {
        cout << "  [" << player.getSymbol() << "] " << player.getName() << "\n";
    }
    cout << "\n  Los geht's!\n";
    play();
}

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

// Nach jeder abgeschlossenen Runde stehen Revanche, Neues Spiel und Hauptmenue bereit.
// Die Auswahl wird im Hauptprogramm behandelt, damit kein Spiel ins naechste verschachtelt wird.
void Game::rematch() {
    board_ = Board(static_cast<int>(players_.size()));
    history_.clear();
    current_ = 0;
    active_ = true;
    resultPending_ = false;
    lastWinner_.clear();
    lastWinningCells_.clear();
    ++round_;
    cout << "\n  REVANCHE  |  Gleiche Spieler, neues leeres Feld.\n";
    showInfo();
}

// Die Ergebnisse erscheinen nur nach Sieg oder Remis, nicht beim Verlassen mit M.
int Game::showResultMenu() const {
    console_ui::present(console_ui::result(
        board_, players_, highscores_, lastWinner_, round_, lastWinningCells_));
    for (;;) {
        int choice = -1;
        if (wholeInt(ask("  Deine Auswahl: "), choice)
            && (choice == 0 || choice == 1 || choice == 2)) return choice;
        cout << "  Bitte 0, 1 oder 2 eingeben.\n";
    }
}

// Das Spielfeld wird nur nach einer Aenderung neu gezeichnet.
// Hilfe oder Fehlermeldungen brauchen keinen kompletten Neudruck.
// Ereignisschleife der Konsole: Befehle verändern den Zustand, ConsoleUI
// zeigt ihn an. Die angezeigte Spaltennummer beginnt bei 1, Board bei 0.
void Game::play() {
    cout << "\n  SPIELFELD  |  " << players_.size()
              << " Spieler  |  H = Hilfe  |  M = Hauptmenue\n";
    bool redraw = true;
    while (active_) {
        if (redraw) {
            console_ui::present(console_ui::arena(
                board_, players_, current_, round_, highscores_));
            redraw = false;
        }
        string command = ask("Spalte oder Befehl (H=Hilfe): ");
        string upper = command;
        for (char& ch : upper) {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        if (upper == "H") { showHelp(); continue; }
        if (upper == "I") { showInfo(); continue; }
        if (upper == "M") { cout << "Zurueck zum Hauptmenue.\n"; return; }
        if (upper == "A") {
            animation_ = !animation_;
            cout << "Animation " << (animation_ ? "an" : "aus") << ".\n";
            continue;
        }
        if (upper == "S") {
            cout << (saveGame() ? "Spiel gespeichert.\n" : "Speichern fehlgeschlagen.\n");
            continue;
        }
        // Undo ist nur fuer den obersten Stein moeglich.
        if (upper == "U") {
            if (history_.empty()) { cout << "Kein Zug vorhanden.\n"; continue; }
            if (gym::undoMove(board_, history_, current_)) {
                cout << "Letzter Zug entfernt.\n";
                redraw = true;
            } else {
                cout << "Zug konnte nicht entfernt werden.\n";
            }
            continue;
        }
        // Vorschau veraendert den Spielstand nicht; danach erscheint das echte Feld.
        if (upper.size() >= 2 && upper[0] == 'V' && upper[1] == ' ') {
            int col;
            if (!wholeInt(upper.substr(2), col) || col < 1 || col > board_.columns()
                || board_.nextFreeRow(col - 1) == -1) {
                cout << "Vorschau nicht moeglich. Beispiel: V 4\n";
            } else {
                console_ui::present(console_ui::arena(
                    board_, players_, current_, round_, highscores_,
                    col - 1, players_[current_].getSymbol()));
                cout << "Nur Vorschau: Feld wurde NICHT veraendert.\n";
                // Die Vorschau bleibt bis zur naechsten Eingabe sichtbar.
                redraw = false;
            }
            continue;
        }
        int col;
        if (!wholeInt(command, col) || col < 1 || col > board_.columns()) {
            cout << "Ungueltige Eingabe. Bitte eine Spalte waehlen.\n";
            continue;
        }
        // Nutzereingabe (1..N) in den nullbasierten Board-Index umrechnen.
        int zeroCol = col - 1;
        int landing = board_.nextFreeRow(zeroCol);
        if (landing == -1) {
            cout << "Spalte ist voll. Erneut waehlen.\n";
            continue;
        }
        char symbol = players_[current_].getSymbol();
        if (animation_) console_ui::animateDrop(board_, players_, current_, round_,
                                                highscores_, zeroCol, landing, symbol);
        const auto result = gym::playMove(board_, players_, history_, current_, zeroCol);
        if (result == gym::TurnResult::Invalid) continue;
        if (result == gym::TurnResult::Win) {
            const auto& last = history_.back();
            lastWinningCells_ = board_.winningCells(last.row, last.column, symbol);
            addWin(players_[current_].getName());
            lastWinner_ = players_[current_].getName();
            active_ = false;
            resultPending_ = true;
            return;
        }
        if (result == gym::TurnResult::Draw) {
            lastWinner_.clear();
            lastWinningCells_.clear();
            active_ = false;
            resultPending_ = true;
            return;
        }

        redraw = true;
    }
}

// Speichert den Spielstand als Textdatei, damit man später weiterspielen kann.
bool Game::saveGame(const string& path) const {
    return active_ && gym::writeGame(path, board_, players_, history_, current_);
}

bool Game::loadGame(const string& path) {
    gym::SavedGame saved;
    if (!gym::readGame(path, saved)) return false;

    board_ = std::move(saved.board);
    players_ = std::move(saved.players);
    history_ = std::move(saved.history);
    current_ = saved.current;
    chosenPlayers_ = static_cast<int>(players_.size());
    chosenNames_.clear();
    for (const auto& player : players_) chosenNames_.push_back(player.getName());
    active_ = true;
    resultPending_ = false;
    lastWinner_.clear();
    lastWinningCells_.clear();
    round_ = 1; // GYM1 speichert keine Rundennummer.
    return true;
}

// Liest nur einen vollständig geprüften Snapshot.
void Game::loadHighscores() {
    if (gym::readScoreSnapshot("data/highscore.txt", highscores_, validName)) return;
    error_code error;
    if (std::filesystem::exists("data/highscore.txt", error) || error)
        cerr << "Warnung: Beschaedigte oder nicht lesbare Bestenliste wird ignoriert.\n";
}

// Nur noch nicht gesicherte Siege hinzufügen; kein veralteter Gesamtstand.
bool Game::saveHighscores() {
    if (pendingWins_.empty()) return true;
    if (!gym::recordScoreWins("data/highscore.txt", pendingWins_, highscores_, validName))
        return false;
    pendingWins_.clear();
    return true;
}

void Game::addWin(const string& name) {
    auto& victories = highscores_[name];
    if (victories < numeric_limits<int>::max()) ++victories;
    auto& pending = pendingWins_[name];
    if (pending < numeric_limits<int>::max()) ++pending;
    if (!saveHighscores())
        cerr << "Warnung: Highscore konnte nicht gespeichert werden. Erneuter Versuch beim naechsten Sieg, Bestenliste oder Beenden.\n";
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

// Das Hauptmenue bleibt bewusst einfach: ein Spiel starten, fortsetzen,
// laden oder die Ergebnisse ansehen. Die Vorbereitung passiert bei Neues Spiel.
void Game::run() {
    while (true) {
        // Das Ergebnis wird erst nach Rückkehr aus play() bearbeitet.
        // Kein rekursiver Spielstart: Auch viele Revanchen wachsen nicht im Callstack.
        if (resultPending_) {
            const int action = showResultMenu();
            resultPending_ = false;
            if (action == 1) {
                rematch();
                play();
                continue;
            }
            if (action == 2) {
                newGame();
                continue;
            }
        }
        console_ui::present(console_ui::mainMenu(
            players_, board_, active_, current_, round_));
        int option = -1;
        if (!wholeInt(ask("  Deine Auswahl: "), option)) option = -1;
        switch (option) {
        case 1:
            newGame();
            break;
        case 2:
            if (active_) {
                cout << "\n  Deine Runde wird fortgesetzt.\n";
                play();
            } else {
                cout << "\n  Keine Runde aktiv. Starte mit 1 ein neues Spiel.\n";
                console_ui::pauseForReading();
            }
            break;
        case 3:
            if (active_ && !confirmed(ask(
                "\n  Laufende Runde durch Speicherstand ersetzen? [j/N]: "))) {
                cout << "  Die bisherige Runde bleibt erhalten.\n";
                console_ui::pauseForReading();
                break;
            }
            if (loadGame()) {
                cout << "\n  Spielstand geladen. Viel Erfolg!\n";
                play();
            } else {
                cout << "\n  Keine gueltige Speicherdatei gefunden.\n"
                          << "  Eine laufende Runde wurde nicht veraendert.\n";
                console_ui::pauseForReading();
            }
            break;
        case 4:
            if (!saveHighscores()) cerr << "Warnung: Highscore noch nicht gespeichert.\n";
            else loadHighscores();
            showHighscores();
            console_ui::pauseForReading();
            break;
        case 5:
            showHelp();
            console_ui::pauseForReading();
            break;
        case 0:
            if (active_ && !confirmed(ask(
                "\n  Die laufende Runde verlassen? Ungespeicherte Zuege gehen verloren. [j/N]: "))) {
                cout << "  Zurueck zum Hauptmenue.\n";
                break;
            }
            if (!saveHighscores() && !confirmed(ask(
                "\n  Highscores noch nicht gesichert. Trotzdem beenden? [j/N]: "))) {
                cout << "  Zurueck zum Hauptmenue.\n";
                break;
            }
            cout << "\n  Programm beendet. Bis zum naechsten Spiel!\n";
            return;
        default:
            cout << "\n  Bitte 0 bis 5 eingeben.\n";
            console_ui::pauseForReading();
        }
    }
}
