/**
 * @file src/gui/Main3D.cpp
 * @brief Startet das grafische Programm.
 * @details Startparameter und Fehlerbehandlung; die Oberfläche liegt in eigenen Modulen.
 * @par Abhängigkeiten
 * C++17, Arena3D.h.
 * @par Wichtige Randbedingungen
 * Vorhandene Self-Test- und Smoke-Test-Parameter bleiben gültig.
 */
#include "Arena3D.h"
#include "GymAudioCheck.h"

using namespace std;
using namespace gym3d_ui;

int main(int argc,char** argv) {
    try {
        if (argc > 1 && string(argv[1]) == "--audio-check")
            return gymui::audioCheck(gymui::executablePath(argc > 0 ? argv[0] : ""), "3D");
        if(argc>1 && string(argv[1])=="--self-test") {
            if (!gymui::viewportSelfTest()) return 2;
            MatchSession sample;
            if(!sample.begin({"Ada","Ben"})||!sample.drop(0)||
                sample.board().tokenCount()!=1)return 1;
            const auto projection=gym3d::project({0,0,0},{0,.1f,16.f},{540,480},780);
            if(!projection.visible||!isfinite(projection.x))return 2;
            cout<<"Gym Edition 3D scene and shared match core: OK\n";
            return 0;
        }
        Arena3D app(gymui::executablePath(argc>0?argv[0]:""));
        if(argc>1&&string(argv[1])=="--window-smoke")app.run(12);
        else app.run();
        return 0;
    } catch(const exception& error) {
        cerr<<"Gym Edition 3D: "<<error.what()<<'\n';
        return 1;
    }
}
