/**
 * @file src/gui/ArenaMain.cpp
 * @brief Startet das grafische Programm.
 * @details Startparameter und Fehlerbehandlung; die Oberfläche liegt in eigenen Modulen.
 * @par Abhängigkeiten
 * C++17, ArenaApp.h.
 * @par Wichtige Randbedingungen
 * Vorhandene Self-Test- und Smoke-Test-Parameter bleiben gültig.
 */
#include "ArenaApp.h"

using namespace gymarena_ui;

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
