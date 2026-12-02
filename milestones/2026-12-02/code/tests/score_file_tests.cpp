/**
 * @file tests/score_file_tests.cpp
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
 * @brief Prüft die strenge Einlesung von Highscore-Daten.
 * @details Testet gültige Datensätze und verwirft beschädigte, doppelte oder unzulässige Einträge.
 * @par Abhängigkeiten
 * ScoreFile.h, C++17-Strings und Stringstreams; ohne GUI.
 * @par Wichtige Randbedingungen
 * Eine ungültige Zeile darf die zuvor vorhandene Bestenliste nicht teilweise überschreiben.
 */

#include "ScoreFile.h"
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;
namespace {
void check(bool ok, const char* why) { if (!ok) throw runtime_error(why); }
bool valid(const string& name) { return !name.empty() && name.size() <= 24 && name.find_first_not_of(' ') != string::npos; }
void reject(const string& content, const char* why) {
    istringstream stream(content);
    map<string, int> scores{{"Existing", 3}};
    check(!gym::parseScores(stream, scores, valid), why);
    check(scores.size() == 1 && scores.at("Existing") == 3, "transactional scores");
}
}
int main(int argc, char** argv) {
    try {
        if (argc == 3 && string(argv[1]) == "--worker") {
            map<string, int> scores;
            for (int i = 0; i < 20; ++i)
                check(gym::recordScoreWins("data/highscore.txt", {{argv[2], 1}}, scores, valid),
                      "concurrent worker write");
            return 0;
        }
        if (argc == 2 && string(argv[1]) == "--hold-lock") {
            gym::ScoreLock lock("data/highscore.txt");
            check(static_cast<bool>(lock), "hold lock");
            cout << "LOCKED" << endl;
            std::this_thread::sleep_for(std::chrono::seconds(30));
            return 0;
        }
        istringstream good("\"Ada\" 2\n\"Ben\" 0\n\n");
        map<string, int> scores;
        check(gym::parseScores(good, scores, valid), "valid file");
        check(scores.size() == 2 && scores.at("Ada") == 2, "correct scores");
        istringstream maximumScore(
            string(R"("Ada" )") +
            to_string(numeric_limits<int>::max()) + "\n");
        check(gym::parseScores(maximumScore, scores, valid), "INT_MAX highscore is valid");
        check(scores.at("Ada") == numeric_limits<int>::max(), "maximum parsed");
        reject("\"Ada\" 2\n\"Ben\"", "truncated score");
        reject("\"Ada\" 2\n\"Ada\" 8\n", "duplicate");
        reject("\"Ada\" -1\n", "negative");
        reject("\"Ada\" 1 extra\n", "trailing token");
        reject("\"Ada\" 999999999999999999999\n", "overflow");
        reject(string(513, ' ') + "\n", "oversized empty row");
        reject(string(513, '\t') + "\n", "oversized blank row");
        reject("Ada 2\n", "unquoted");
        reject("\"\" 1\n", "empty name");
        reject(string(gym::maxScoreBytes + 1, '\n'), "oversized total");
        reject(string(1024 * 1024, 'x'), "oversized single record");
        istringstream failed("\"Ada\" 2\n");
        failed.setstate(ios::failbit);
        check(!gym::parseScores(failed, scores, valid), "failed stream rejected");
        check(scores.at("Ada") == numeric_limits<int>::max(), "failed stream preserves state");
        cout << "Highscores: strict loading and failure preservation OK.\n";
        return 0;
    } catch (const exception& e) {
        cerr << "ScoreFile test: " << e.what() << '\n';
        return 1;
    }
}
