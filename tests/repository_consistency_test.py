#!/usr/bin/env python3
# Projekt: Vier Gewinnt | Gym Edition
# Datei:   tests/repository_consistency_test.py
# Autor:   Julian Krauß
# Schule:  Bernd-Blindow-Schule Ravensburg
# Klasse:  ITA25/9
# Fach:    Programmiertechnik (C++)
# Lehrer:  Dr. Litera
# Stand:   12.11.2026 (Dokumentation)
# Aufgabe: Prüft die Konsistenz der Dateistruktur und Projektverweise.
# ------------------------------------------------------------

"""Static consistency checks for current setup documentation and GUI structure.

This intentionally makes no claim about human Windows/visual/audio acceptance.
"""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


class RepositoryConsistencyTests(unittest.TestCase):
    def read(self, name: str) -> str:
        return (ROOT / name).read_text(encoding="utf-8")

    def frontend(self, name: str) -> str:
        modules = {
            "src/gui/Main.cpp": ("App2D.h", "App2D.cpp", "App2DWidgets.cpp", "App2DRender.cpp"),
            "src/gui/Main3D.cpp": ("Arena3D.h", "Arena3D.cpp", "Arena3DWorld.cpp", "Arena3DHud.cpp"),
        }
        return "\n".join([self.read(name)] + [self.read("src/gui/" + item) for item in modules[name]])

    def test_all_three_frontends_exist(self):
        for name in ("src/main.cpp", "src/gui/Main.cpp", "src/gui/Main3D.cpp"):
            with self.subTest(name=name):
                self.assertTrue((ROOT / name).is_file())

    def test_readme_has_current_quickstart(self):
        readme = self.read("README.md")
        self.assertIn("Die Konsole ist die Schulabgabe", readme)
        self.assertIn("vier F5-Profilen", readme)
        self.assertIn("cmake --preset console", readme)
        self.assertIn("milestones/2026-12-02/README.md", readme)
        self.assertIn("docs/RELEASE_ABNAHME.md", readme)

    def test_windows_guide_has_no_obsolete_branch_switch(self):
        guide = self.read("docs/WINDOWS_QUICKSTART.md")
        self.assertIn("git switch main", guide)
        self.assertNotIn("Draft-PR #1", guide)
        self.assertNotIn("git switch --track origin/quality/gameplay-persistence-2026-10-28", guide)
        self.assertIn("Test-Path .\\src\\gui\\Main3D.cpp", guide)

    def test_shared_platform_services(self):
        shared = self.read("src/gui/GymPlatform.h")
        gui2d = self.frontend("src/gui/Main.cpp")
        gui3d = self.frontend("src/gui/Main3D.cpp")
        self.assertIn("GetModuleFileNameW", shared)
        self.assertIn("gymui::systemFont()", gui2d)
        self.assertIn("gymui::systemFont()", gui3d)
        self.assertIn("gymui::executablePath(", gui2d)

    def test_shared_hud(self):
        header = self.read("src/gui/GymHud.h")
        for name in ("src/gui/Main.cpp", "src/gui/Main3D.cpp"):
            source = self.frontend(name)
            self.assertIn('#include "GymHud.h"', source)
            for function in ("fitViewport", "rectangle", "text", "brandSymbol"):
                self.assertIn("gymui::" + function + "(", source)
                self.assertIn(function + "(", header)
            self.assertIn("gymui::viewportSelfTest()", source)
            self.assertNotIn("const array<sf::Vector2f, 12> j", source)
            self.assertNotIn("const array<sf::Vector2f,12> j", source)

    def test_audio_panel_has_separate_rows(self):
        arena = self.frontend("src/gui/Main3D.cpp")
        self.assertIn("backButtonY + buttonHeight < audioDividerY", arena)
        self.assertIn("audioVolumeY + 20.f < audioStatusY", arena)
        self.assertIn("audioStatusY + 18.f < audioButtonY", arena)
        self.assertIn("audioButtonY + buttonHeight < H", arena)
        self.assertIn("audio_.statusLabel(),1100,audioStatusY", arena)
        self.assertIn("false,300.f", arena)
        self.assertIn('"/8 vorhanden"', self.read("src/gui/GymAudio.h"))

    def test_2d_audio_panel_has_reserved_space(self):
        gui = self.frontend("src/gui/Main.cpp")
        for condition in (
            "audioVolumeY + 19.f < audioStatusY",
            "audioPanelY + audioPanelHeight < arenaPanelY",
            "audioStatusY + 18.f <= audioPanelY + audioPanelHeight",
            "audioTextX + 201.f < audioMinusX",
            "audioPlusX + audioSideWidth < audioPanelX + audioPanelWidth",
        ):
            self.assertIn("static_assert(" + condition + ");", gui)
        self.assertIn("audio_.statusLabel(), audioTextX, audioStatusY", gui)
        self.assertNotIn("audio_.statusLabel(), 957, 768", gui)

    def test_open_gl_primitives_are_separated(self):
        header = self.read("src/gui/Gym3DRender.h")
        arena = self.frontend("src/gui/Main3D.cpp")
        for method in ("cube", "disc", "dumbbellRelief", "ring", "cameraGL"):
            with self.subTest(method=method):
                self.assertIn("inline void " + method + "(", header)
                self.assertIn("using gym3d_render::" + method + ";", arena)
        self.assertNotIn("void cube(", arena)
        self.assertNotIn("MatchSession", header)


if __name__ == "__main__":
    unittest.main(verbosity=2)
