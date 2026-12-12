/**
 * @file src/gui/Main.cpp
 * @brief Startet das grafische Programm.
 * @details Startparameter und Fehlerbehandlung; die Oberfläche liegt in eigenen Modulen.
 * @par Abhängigkeiten
 * C++17, App2D.h.
 * @par Wichtige Randbedingungen
 * Vorhandene Self-Test- und Smoke-Test-Parameter bleiben gültig.
 */
#include "App2D.h"
#include "GymAudioCheck.h"

using namespace std;
using namespace gym2d_ui;

int main(int argc, char** argv) {
    try {
        if (argc > 1 && string(argv[1]) == "--audio-check")
            return gymui::audioCheck(gymui::executablePath(argc > 0 ? argv[0] : ""), "2D");
        if (argc > 1 && string(argv[1]) == "--path-self-test") {
            const auto executable = gymui::executablePath(argc > 0 ? argv[0] : "");
            error_code error;
            if (!std::filesystem::is_regular_file(executable, error) || error)
                return 1;
            const auto directory = std::filesystem::current_path();
            if (directory.empty()) return 1;
            cout << "Unicode-safe executable path: OK\n";
            return 0;
        }
        if (argc > 1 && string(argv[1]) == "--audio-devices") {
            const auto devices = sf::PlaybackDevice::getAvailableDevices();
            cout << "Erkannte Ausgabegeraete: " << devices.size() << '\n';
            for (const auto& device : devices)
                cout << " - " << device << '\n';
            if (devices.empty()) {
                cerr << "Kein aktives Windows-Audiogeraet. Lautsprecher, "
                             "Mixer und Windows-Ausgabe pruefen.\n";
                return 2;
            }
            return 0;
        }
        if (argc > 1 && string(argv[1]) == "--self-test") {
            if (!gymui::viewportSelfTest()) return 2;
            MatchSession test;
            if (!test.begin({"Ada", "Ben"})) return 1;
            if (!test.drop(0) || test.board().tokenCount() != 1) return 1;
            cout << "GUI match core: OK\n";
            return 0;
        }
        if (argc > 1 && string(argv[1]) == "--window-smoke") {
            App app(gymui::executablePath(argc > 0 ? argv[0] : ""));
            app.run(12);
            cout << "GUI graphical window: 12 frames rendered and closed.\n";
            return 0;
        }
        App app(gymui::executablePath(argc > 0 ? argv[0] : ""));
        app.run();
        return 0;
    } catch (const exception& error) {
        cerr << "Gym Edition GUI: " << error.what() << '\n';
        return 1;
    }
}
