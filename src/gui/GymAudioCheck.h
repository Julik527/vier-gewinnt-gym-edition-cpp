/**
 * @file src/gui/GymAudioCheck.h
 * @brief Gemeinsamer Audiocheck der grafischen Programme.
 * @details Prüft OGG-Dateien und gibt den bisherigen Status aus.
 * @par Abhängigkeiten
 * GymAudio.h, C++17.
 * @par Wichtige Randbedingungen
 * Rückgabecodes 0 und 3 entsprechen den bisherigen Programmen.
 */
#pragma once
#include "GymAudio.h"
#include <filesystem>
#include <iostream>

namespace gymui {
inline int audioCheck(const std::filesystem::path& executable, const char* mode) {
    const auto result = gymaudio::inspectAssets(executable);
    std::cout << "JK AXIS SCI-FI AUDIO CHECK V2 / " << mode << '\n'
              << "Audio-Ordner: " << result.folder << '\n'
              << "Gueltige OGG-Dateien: " << result.found << "/8\n";
    for (const auto* name : gymaudio::requiredOgg)
        std::cout << (gymaudio::isOgg(result.folder / name) ? "[OK] " : "[FEHLT] ")
                  << name << '\n';
    std::cout << (result.complete() ? "SCI-FI BEREIT\n"
                                  : "SCI-FI NICHT VOLLSTAENDIG - ALTE MUSIK MOEGLICH\n");
    return result.complete() ? 0 : 3;
}
} // namespace gymui
