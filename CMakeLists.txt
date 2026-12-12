# Projekt: Vier Gewinnt | Gym Edition
# Datei:   CMakeLists.txt
# Autor:   Julian Krauß
# Schule:  Bernd-Blindow-Schule Ravensburg
# Klasse:  ITA25/9
# Fach:    Programmiertechnik (C++)
# Lehrer:  Dr. Litera
# Stand:   12.11.2026 (Dokumentation)
# Aufgabe: Konfiguriert die C++17-Buildziele, Tests und optionalen grafischen Anwendungen.
# ------------------------------------------------------------

cmake_minimum_required(VERSION 3.16)
project(VierGewinntGymEdition LANGUAGES CXX)

# Wir nutzen C++17, damit der Code mit den geforderten Sprachfunktionen laeuft.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Die kleine Fall-Animation braucht die Thread-Bibliothek.
find_package(Threads REQUIRED)

# Board ist eine eigene Bibliothek. So koennen Spiel und Tests sie gemeinsam nutzen.
add_library(gym_board STATIC src/Board.cpp)
target_include_directories(gym_board PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(gym_board PUBLIC Threads::Threads)

# Hier entsteht das eigentliche Konsolenspiel.
add_executable(vier-gewinnt src/main.cpp src/Game.cpp src/GameViews.cpp src/GameStorage.cpp src/ConsoleUI.cpp)
target_link_libraries(vier-gewinnt PRIVATE gym_board)

# Dieses zweite Programm testet nur die Regeln des Spielfelds.
add_executable(board_tests tests/board_tests.cpp)
target_link_libraries(board_tests PRIVATE gym_board)

# Referenzmodell: 360 deterministische Testbretter fuer 2 bis 4 Spieler.
add_executable(board_property_tests tests/board_property_tests.cpp)
target_link_libraries(board_property_tests PRIVATE gym_board)

# Das zweite Testprogramm kontrolliert die Textoberflaeche.
add_executable(console_ui_tests tests/console_ui_tests.cpp src/ConsoleUI.cpp)
target_link_libraries(console_ui_tests PRIVATE gym_board)

# GUI-unabhaengiger Spielzustand: kann auch ohne grafisches Display getestet werden.
add_library(gym_match STATIC src/MatchSession.cpp)
target_link_libraries(gym_match PUBLIC gym_board)
target_include_directories(gym_match PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
add_executable(match_session_tests tests/match_session_tests.cpp)
target_link_libraries(match_session_tests PRIVATE gym_match)
add_executable(school_demo_fixture_tests tests/school_demo_fixture_tests.cpp)
target_link_libraries(school_demo_fixture_tests PRIVATE gym_match)
add_executable(score_file_tests tests/score_file_tests.cpp)
target_link_libraries(score_file_tests PRIVATE gym_board)

# Pure C++ soundtrack renderer can be tested without SFML or a sound device.
add_executable(soundtrack_tests tests/soundtrack_tests.cpp)
target_include_directories(soundtrack_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/gui")

# Audio scene decisions can be tested without SFML or sound hardware.
add_executable(audio_scene_tests tests/audio_scene_tests.cpp)
target_include_directories(audio_scene_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/gui")

add_executable(audio_asset_tests tests/audio_asset_tests.cpp)
target_include_directories(audio_asset_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/gui")

# Mathematische 3D-Funktionen brauchen weder Grafiktreiber noch SFML.
add_executable(scene3d_tests tests/scene3d_tests.cpp)
target_include_directories(scene3d_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/gui")

# Optionaler KI-Gegner und Replay: separate Ziele, ohne die Pflicht-Konsole zu aendern.
option(GYM_BUILD_AI "Build optional two-player AI and replay console" OFF)
option(GYM_BUILD_GUI "Build the standalone SFML 3.1 graphical Gym Edition" OFF)
option(GYM_BUILD_3D "Build the optional true OpenGL 3D Gym Edition" OFF)
if(GYM_BUILD_3D)
    set(GYM_BUILD_GUI ON CACHE BOOL "Build 2D and 3D graphical Gym Edition" FORCE)
endif()
if(GYM_BUILD_AI OR GYM_BUILD_GUI)
    add_library(gym_extras STATIC src/GymAi.cpp src/GymReplay.cpp)
    target_link_libraries(gym_extras PUBLIC gym_board)
    target_include_directories(gym_extras PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
    add_library(gym_arena STATIC src/ArenaSession.cpp)
    target_link_libraries(gym_arena PUBLIC gym_extras)
    add_executable(arena_session_tests tests/arena_session_tests.cpp)
    target_link_libraries(arena_session_tests PRIVATE gym_arena)
    foreach(arena_target gym_extras gym_arena arena_session_tests)
        if(MSVC)
            target_compile_options(${arena_target} PRIVATE /W4)
        else()
            target_compile_options(${arena_target} PRIVATE -Wall -Wextra -Wpedantic)
        endif()
    endforeach()
endif()
if(GYM_BUILD_AI)
    # Die KI nutzt die gleichen Terminalfarben wie die Pflichtkonsole,
    # bleibt jedoch ein eigenstaendiges Programm ohne Speicherzugriffe.
    add_library(gym_ai_console_ui STATIC src/AiConsoleUI.cpp src/ConsoleUI.cpp)
    target_link_libraries(gym_ai_console_ui PUBLIC gym_board)
    target_include_directories(gym_ai_console_ui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
    add_executable(vier-gewinnt-ki src/ai_main.cpp)
    target_link_libraries(vier-gewinnt-ki PRIVATE gym_extras gym_ai_console_ui)
    add_executable(ai_console_ui_tests tests/ai_console_ui_tests.cpp)
    target_link_libraries(ai_console_ui_tests PRIVATE gym_ai_console_ui)
    add_executable(ai_replay_tests tests/ai_replay_tests.cpp)
    target_link_libraries(ai_replay_tests PRIVATE gym_extras)
    add_executable(ai_performance_tests tests/ai_performance_tests.cpp tests/ai_reference_v83.cpp)
    target_link_libraries(ai_performance_tests PRIVATE gym_extras)
    foreach(extra_target gym_ai_console_ui vier-gewinnt-ki ai_console_ui_tests ai_replay_tests ai_performance_tests)
        if(MSVC)
            target_compile_options(${extra_target} PRIVATE /W4)
        else()
            target_compile_options(${extra_target} PRIVATE -Wall -Wextra -Wpedantic)
        endif()
    endforeach()
endif()

# Die GUI ist optional, damit das vorhandene Konsolenspiel ohne SFML baubar bleibt.
if(GYM_BUILD_GUI)
    # Installed third-party audio is an optional external resource, never mandatory.
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets/audio/sci-fi/title.ogg")
        file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/assets/audio/sci-fi"
             DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/assets/audio")
    endif()
    if(CMAKE_VERSION VERSION_LESS 3.28)
        message(FATAL_ERROR "The SFML 3.1 GUI build requires CMake 3.28 or later.")
    endif()
    find_package(SFML 3.1 COMPONENTS Graphics Audio QUIET)
    if(NOT SFML_FOUND)
        include(FetchContent)
        set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)
        set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
        set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(SFML
            GIT_REPOSITORY https://github.com/SFML/SFML.git
            GIT_TAG 3.1.0
            GIT_SHALLOW ON
            EXCLUDE_FROM_ALL
            SYSTEM)
        FetchContent_MakeAvailable(SFML)
    endif()
    add_executable(vier-gewinnt-gui src/gui/Main.cpp src/gui/App2D.cpp src/gui/App2DWidgets.cpp src/gui/App2DRender.cpp)
    target_link_libraries(vier-gewinnt-gui PRIVATE gym_match SFML::Graphics SFML::Audio)
    add_executable(vier-gewinnt-arena src/gui/ArenaMain.cpp src/gui/ArenaApp.cpp src/gui/ArenaRender.cpp)
    target_link_libraries(vier-gewinnt-arena PRIVATE gym_arena SFML::Graphics)
    if(MSVC)
        target_compile_options(vier-gewinnt-arena PRIVATE /W4 /utf-8)
    else()
        target_compile_options(vier-gewinnt-arena PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    if(WIN32 AND BUILD_SHARED_LIBS)
        add_custom_command(TARGET vier-gewinnt-arena POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy -t
                "$<TARGET_FILE_DIR:vier-gewinnt-arena>"
                $<TARGET_RUNTIME_DLLS:vier-gewinnt-arena>
            COMMAND_EXPAND_LISTS)
    endif()
    if(GYM_BUILD_3D)
        # OpenGL is only requested when the separate 3D executable is enabled.
        find_package(OpenGL REQUIRED)
        add_executable(vier-gewinnt-3d src/gui/Main3D.cpp src/gui/Arena3D.cpp src/gui/Arena3DWorld.cpp src/gui/Arena3DHud.cpp)
        target_include_directories(vier-gewinnt-3d PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/src/gui")
        target_link_libraries(vier-gewinnt-3d PRIVATE
            gym_match SFML::Graphics SFML::Audio OpenGL::GL)
        if(MSVC)
            target_compile_options(vier-gewinnt-3d PRIVATE /W4 /utf-8)
        else()
            target_compile_options(vier-gewinnt-3d PRIVATE -Wall -Wextra -Wpedantic)
        endif()
        if(WIN32)
            set_target_properties(vier-gewinnt-3d PROPERTIES WIN32_EXECUTABLE FALSE)
            if(BUILD_SHARED_LIBS)
                add_custom_command(TARGET vier-gewinnt-3d POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy -t
                        "$<TARGET_FILE_DIR:vier-gewinnt-3d>"
                        $<TARGET_RUNTIME_DLLS:vier-gewinnt-3d>
                    COMMAND_EXPAND_LISTS)
            endif()
        endif()
    endif()

    if(MSVC)
        target_compile_options(vier-gewinnt-gui PRIVATE /W4 /utf-8)
    else()
        target_compile_options(vier-gewinnt-gui PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    # Das originale, unveraenderte Logo ist nicht Teil des C++-Quellcodes.
    # Falls es lokal nicht vorhanden ist, beim GUI-Build von Wikimedia Commons
    # laden. Die Schule wird auch ohne Netzwerk als Text angezeigt.
    set(GYM_SCHOOL_LOGO_LOCAL "${CMAKE_CURRENT_SOURCE_DIR}/assets/school/bernd-blindow-schulen.jpg")
    set(GYM_SCHOOL_LOGO_DOWNLOAD "${CMAKE_CURRENT_BINARY_DIR}/downloaded-school-logo.jpg")
    set(GYM_SCHOOL_LOGO "")
    if(EXISTS "${GYM_SCHOOL_LOGO_LOCAL}")
        file(SIZE "${GYM_SCHOOL_LOGO_LOCAL}" GYM_LOCAL_LOGO_BYTES)
        file(READ "${GYM_SCHOOL_LOGO_LOCAL}" GYM_LOCAL_LOGO_HEADER LIMIT 3 HEX)
        if(GYM_LOCAL_LOGO_BYTES GREATER 10000 AND GYM_LOCAL_LOGO_HEADER STREQUAL "ffd8ff")
            set(GYM_SCHOOL_LOGO "${GYM_SCHOOL_LOGO_LOCAL}")
        else()
            message(WARNING "Lokale Schullogo-Datei ist ungueltig; nutze den Download-Fallback.")
        endif()
    endif()
    if(NOT GYM_SCHOOL_LOGO)
        # Zuerst eine alternative, abrufbare Fassung desselben Schulkennzeichens.
        # Wikimedia begrenzt automatisierte Direkt-Downloads mit HTTP 429.
        if(NOT EXISTS "${GYM_SCHOOL_LOGO_DOWNLOAD}")
            set(GYM_SCHOOL_LOGO_SOURCES
                "https://storage.googleapis.com/media-ossnar82/media/images/Logo_BBS_standard_quer.max-1200x1200.jpg"
                "https://upload.wikimedia.org/wikipedia/commons/7/7e/Logo_BBS_standard_quer.jpg")
            foreach(GYM_SCHOOL_LOGO_URL IN LISTS GYM_SCHOOL_LOGO_SOURCES)
                file(DOWNLOAD "${GYM_SCHOOL_LOGO_URL}"
                    "${GYM_SCHOOL_LOGO_DOWNLOAD}"
                    STATUS GYM_SCHOOL_LOGO_STATUS
                    TIMEOUT 25)
                list(GET GYM_SCHOOL_LOGO_STATUS 0 GYM_SCHOOL_LOGO_CODE)
                if(GYM_SCHOOL_LOGO_CODE EQUAL 0 AND EXISTS "${GYM_SCHOOL_LOGO_DOWNLOAD}")
                    file(SIZE "${GYM_SCHOOL_LOGO_DOWNLOAD}" GYM_SCHOOL_LOGO_BYTES)
                    file(READ "${GYM_SCHOOL_LOGO_DOWNLOAD}" GYM_SCHOOL_LOGO_HEADER LIMIT 3 HEX)
                    if(GYM_SCHOOL_LOGO_BYTES GREATER 10000
                       AND GYM_SCHOOL_LOGO_HEADER STREQUAL "ffd8ff")
                        # Das Original aus Wikimedia ist mit der veroeffentlichten SHA-1 gesichert.
                        if(GYM_SCHOOL_LOGO_URL MATCHES "wikimedia\\.org")
                            file(SHA1 "${GYM_SCHOOL_LOGO_DOWNLOAD}" GYM_SCHOOL_LOGO_HASH)
                            if(NOT GYM_SCHOOL_LOGO_HASH STREQUAL "71bc2f41e221b85e09907cedaeecb861b025b047")
                                file(REMOVE "${GYM_SCHOOL_LOGO_DOWNLOAD}")
                                continue()
                            endif()
                        endif()
                        break()
                    endif()
                endif()
                file(REMOVE "${GYM_SCHOOL_LOGO_DOWNLOAD}")
            endforeach()
        endif()
        if(EXISTS "${GYM_SCHOOL_LOGO_DOWNLOAD}")
            set(GYM_SCHOOL_LOGO "${GYM_SCHOOL_LOGO_DOWNLOAD}")
        else()
            message(WARNING
                "Schullogo-Download nicht verfuegbar. "
                "Die GUI zeigt den Schulnamen als Text. "
                "Du kannst das Logo mit scripts/install-school-logo.ps1 lokal installieren.")
        endif()
    endif()
    if(GYM_SCHOOL_LOGO)
        add_custom_command(TARGET vier-gewinnt-gui POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:vier-gewinnt-gui>/assets/school"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${GYM_SCHOOL_LOGO}"
                "$<TARGET_FILE_DIR:vier-gewinnt-gui>/assets/school/bernd-blindow-schulen.jpg"
            VERBATIM)
    endif()

    if(WIN32)
        # Keep a console for initial error diagnostics and headless CI.
        set_target_properties(vier-gewinnt-gui PROPERTIES WIN32_EXECUTABLE FALSE)
        # Dynamically linked SFML DLLs must travel with the resulting EXE.
        if(BUILD_SHARED_LIBS)
            add_custom_command(TARGET vier-gewinnt-gui POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy -t
                    "$<TARGET_FILE_DIR:vier-gewinnt-gui>"
                    $<TARGET_RUNTIME_DLLS:vier-gewinnt-gui>
                COMMAND_EXPAND_LISTS)
        endif()
    endif()
endif()

foreach(target gym_board vier-gewinnt board_tests board_property_tests console_ui_tests gym_match match_session_tests score_file_tests soundtrack_tests school_demo_fixture_tests scene3d_tests)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()

# Mit CTest lassen sich alle eingetragenen Tests zusammen starten.
include(CTest)
if(BUILD_TESTING)
    if(TARGET arena_session_tests)
        add_test(NAME arena_session_unit_tests COMMAND arena_session_tests)
        set_tests_properties(arena_session_unit_tests PROPERTIES TIMEOUT 30)
    endif()
    if(GYM_BUILD_AI)
        add_test(NAME ai_replay_unit_tests COMMAND ai_replay_tests)
        add_test(NAME ai_performance_regression COMMAND ai_performance_tests)
        set_tests_properties(ai_performance_regression PROPERTIES TIMEOUT 120)
        add_test(NAME ai_console_ui_unit_tests COMMAND ai_console_ui_tests)
    endif()
    add_test(NAME board_unit_tests COMMAND board_tests)
    add_test(NAME board_property_tests COMMAND board_property_tests)
    add_test(NAME match_session_unit_tests COMMAND match_session_tests)
    add_test(NAME school_demo_fixture_tests
        COMMAND school_demo_fixture_tests
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/school-near-win-2p.txt"
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/school-four-players.txt")
    add_test(NAME score_file_unit_tests COMMAND score_file_tests)
    add_test(NAME soundtrack_unit_tests COMMAND soundtrack_tests)
    add_test(NAME audio_scene_unit_tests COMMAND audio_scene_tests)
    add_test(NAME audio_asset_unit_tests COMMAND audio_asset_tests)
    add_test(NAME scene3d_math_tests COMMAND scene3d_tests)
    if(GYM_BUILD_3D)
        add_test(NAME scene3d_core_smoke COMMAND vier-gewinnt-3d --self-test)
        if(UNIX AND NOT APPLE)
            find_program(XVFB_RUN_3D_EXECUTABLE xvfb-run)
            if(XVFB_RUN_3D_EXECUTABLE)
                add_test(NAME scene3d_window_smoke COMMAND
                    "${XVFB_RUN_3D_EXECUTABLE}" -a "$<TARGET_FILE:vier-gewinnt-3d>" --window-smoke)
                set_tests_properties(scene3d_window_smoke PROPERTIES TIMEOUT 30)
            endif()
        endif()
    endif()
    if(GYM_BUILD_GUI)
        add_test(NAME arena_core_smoke COMMAND vier-gewinnt-arena --self-test)
        if(UNIX AND NOT APPLE)
            find_program(XVFB_RUN_ARENA_EXECUTABLE xvfb-run)
            if(XVFB_RUN_ARENA_EXECUTABLE)
                add_test(NAME arena_window_smoke COMMAND
                    "${XVFB_RUN_ARENA_EXECUTABLE}" -a "$<TARGET_FILE:vier-gewinnt-arena>" --window-smoke)
                set_tests_properties(arena_window_smoke PROPERTIES TIMEOUT 30)
            endif()
        endif()
        add_test(NAME gui_core_smoke COMMAND vier-gewinnt-gui --self-test)
        add_test(NAME gui_path_smoke COMMAND vier-gewinnt-gui --path-self-test)
        if(UNIX AND NOT APPLE)
            find_program(XVFB_RUN_EXECUTABLE xvfb-run)
            if(XVFB_RUN_EXECUTABLE)
                add_test(NAME gui_window_smoke
                    COMMAND "${XVFB_RUN_EXECUTABLE}" -a "$<TARGET_FILE:vier-gewinnt-gui>" --window-smoke)
                set_tests_properties(gui_window_smoke PROPERTIES TIMEOUT 25)
            endif()
        endif()
    endif()
    add_test(NAME console_ui_unit_tests COMMAND console_ui_tests)
    find_package(Python3 COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        if(GYM_BUILD_AI)
            add_test(NAME ai_console_flow_tests
                COMMAND "${Python3_EXECUTABLE}"
                        "${CMAKE_CURRENT_SOURCE_DIR}/tests/ai_console_flow_test.py"
                        "$<TARGET_FILE:vier-gewinnt-ki>")
            set_tests_properties(ai_console_flow_tests PROPERTIES TIMEOUT 60)
        endif()
        add_test(NAME score_concurrency_process_tests
            COMMAND "${Python3_EXECUTABLE}"
                    "${CMAKE_CURRENT_SOURCE_DIR}/tests/score_concurrency_test.py"
                    "$<TARGET_FILE:score_file_tests>" "$<TARGET_FILE:vier-gewinnt>")
        set_tests_properties(score_concurrency_process_tests PROPERTIES TIMEOUT 90)
        add_test(NAME audio_pack_installer_tests
            COMMAND "${Python3_EXECUTABLE}"
                    "${CMAKE_CURRENT_SOURCE_DIR}/tests/install_sci_fi_audio_test.py")
        add_test(NAME gym_phonk_v4_installer_tests
            COMMAND "${Python3_EXECUTABLE}"
                    "${CMAKE_CURRENT_SOURCE_DIR}/tests/install_gym_phonk_v4_test.py")
        add_test(NAME windows_release_verifier_unit_tests
            COMMAND "${Python3_EXECUTABLE}"
                    "${CMAKE_CURRENT_SOURCE_DIR}/tests/windows_release_test.py")
        add_test(
            NAME game_integration_tests
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/integration_smoke.py" "$<TARGET_FILE:vier-gewinnt>"
        )
        set_tests_properties(game_integration_tests PROPERTIES TIMEOUT 60)
        add_test(
            NAME game_adversarial_tests
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/integration_adversarial.py" "$<TARGET_FILE:vier-gewinnt>"
        )
        set_tests_properties(game_adversarial_tests PROPERTIES TIMEOUT 90)
        # Verhindert kaputte F5-Konfigurationen nach neuen Quelldateien.
        add_test(
            NAME vscode_config_tests
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/vscode_config_test.py" "${CMAKE_CURRENT_SOURCE_DIR}"
        )
    else()
        message(WARNING "Python3 missing: interactive integration test not registered")
    endif()
endif()
