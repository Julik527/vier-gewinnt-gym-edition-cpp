/**
 * @file include/ScoreFile.h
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
 * @brief Validiert und koordiniert Highscore-Transaktionen.
 * @details Begrenzte Eingabe, Betriebssystem-Sperre und atomare Delta-Updates für alle aktuellen Spielvarianten.
 * @par Abhängigkeiten
 * C++17, Windows CreateFileW oder POSIX flock; keine GUI-Abhängigkeit.
 * @par Wichtige Randbedingungen
 * Nur kooperierende Prozesse im selben lokalen Datenordner; Sperrdatei nicht löschen.
 */

#pragma once

#include "AtomicFile.h"
#include <cerrno>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <istream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <thread>
#include <utility>
#ifndef _WIN32
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace gym {
inline constexpr std::size_t maxScoreBytes = 1024 * 1024;
inline constexpr std::size_t maxScoreLine = 512;
using ScoreMap = std::map<std::string, int>;

template <typename NameValidator>
bool parseScores(std::istream& input, ScoreMap& destination, NameValidator validName) {
    ScoreMap parsed;
    std::string line;
    const auto parseLine = [&]() {
        if (line.find_first_not_of(" \t\r") == std::string::npos) return true;
        const auto first = line.find_first_not_of(" \t");
        if (first == std::string::npos || line[first] != '"') return false;
        std::istringstream row(line);
        std::string name, extra;
        int victories = -1;
        return (row >> std::quoted(name) >> victories)
            && validName(name) && victories >= 0 && !(row >> extra)
            && parsed.emplace(name, victories).second;
    };
    char ch;
    std::size_t bytes = 0;
    while (input.get(ch)) {
        if (++bytes > maxScoreBytes) return false;
        if (ch == '\n') {
            if (!parseLine()) return false;
            line.clear();
        } else {
            if (line.size() == maxScoreLine) return false;
            line.push_back(ch);
        }
    }
    if (input.bad() || !input.eof() || !parseLine()) return false;
    destination.swap(parsed);
    return true;
}

// Lock the stable sidecar, not the replaced highscore inode. Never unlink it.
// OS handles are released even if the process terminates unexpectedly.
class ScoreLock {
public:
    explicit ScoreLock(const std::string& path,
                       std::chrono::milliseconds timeout = std::chrono::seconds(2)) {
        auto lockPath = std::filesystem::u8path(path);
        lockPath += ".lock";
        const auto deadline = std::chrono::steady_clock::now() + timeout;
#ifdef _WIN32
        do {
            handle_ = CreateFileW(lockPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
                                  nullptr, OPEN_ALWAYS, FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
            if (handle_ != INVALID_HANDLE_VALUE) {
                BY_HANDLE_FILE_INFORMATION info{};
                if (!GetFileInformationByHandle(handle_, &info)
                    || (info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))) {
                    CloseHandle(handle_);
                    handle_ = INVALID_HANDLE_VALUE;
                }
                return;
            }
            const auto error = GetLastError();
            if (error != ERROR_SHARING_VIOLATION && error != ERROR_LOCK_VIOLATION) return;
            if (std::chrono::steady_clock::now() >= deadline) return;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        } while (true);
#else
        fd_ = ::open(lockPath.c_str(), O_CREAT | O_RDWR | O_CLOEXEC | O_NOFOLLOW, 0600);
        if (fd_ < 0) return;
        struct stat info{};
        if (::fstat(fd_, &info) != 0 || !S_ISREG(info.st_mode)) {
            ::close(fd_); fd_ = -1; return;
        }
        do {
            if (::flock(fd_, LOCK_EX | LOCK_NB) == 0) return;
            if ((errno != EWOULDBLOCK && errno != EAGAIN && errno != EINTR)
                || std::chrono::steady_clock::now() >= deadline) {
                ::close(fd_); fd_ = -1; return;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        } while (true);
#endif
    }
    ScoreLock(const ScoreLock&) = delete;
    ScoreLock& operator=(const ScoreLock&) = delete;
    ~ScoreLock() {
#ifdef _WIN32
        if (handle_ != INVALID_HANDLE_VALUE) CloseHandle(handle_);
#else
        if (fd_ >= 0) ::close(fd_);
#endif
    }
    explicit operator bool() const {
#ifdef _WIN32
        return handle_ != INVALID_HANDLE_VALUE;
#else
        return fd_ >= 0;
#endif
    }
private:
#ifdef _WIN32
    HANDLE handle_ = INVALID_HANDLE_VALUE;
#else
    int fd_ = -1;
#endif
};

namespace score_detail {
template <typename NameValidator>
bool read(const std::string& path, ScoreMap& scores, bool& exists, NameValidator validName) {
    const auto target = std::filesystem::u8path(path);
    std::error_code error;
    const auto status = std::filesystem::symlink_status(target, error);
    if (status.type() == std::filesystem::file_type::not_found &&
        (!error || error == std::errc::no_such_file_or_directory)) {
        exists = false;
        return true;
    }
    if (error || !std::filesystem::is_regular_file(status)) return false;
    exists = true;
    std::ifstream in(target, std::ios::binary);
    return in && parseScores(in, scores, validName);
}
template <typename NameValidator>
bool write(const std::string& path, const ScoreMap& scores, NameValidator validName) {
    std::string payload;
    for (const auto& item : scores) {
        if (!validName(item.first) || item.second < 0) return false;
        std::ostringstream row;
        row << std::quoted(item.first) << ' ' << item.second << '\n';
        const auto record = row.str();
        if (record.size() > maxScoreLine + 1 || record.size() > maxScoreBytes - payload.size())
            return false;
        payload += record;
    }
    return writeSafely(path, [&](std::ostream& out) { out << payload; });
}
} // namespace score_detail

template <typename NameValidator>
bool readScoreSnapshot(const std::string& path, ScoreMap& destination, NameValidator validName) {
    try {
        ScoreLock lock(path);
        if (!lock) return false;
        ScoreMap next;
        bool exists = false;
        if (!score_detail::read(path, next, exists, validName) || !exists) return false;
        destination.swap(next);
        return true;
    } catch (...) { return false; }
}

// Serialize the entire read-modify-write cycle. Destination changes only
// after successful replacement; a failed retry cannot apply its delta twice.
template <typename NameValidator>
bool recordScoreWins(const std::string& path, const ScoreMap& delta,
                     ScoreMap& destination, NameValidator validName) {
    if (delta.empty()) return true;
    try {
        ScoreLock lock(path);
        if (!lock) return false;
        ScoreMap latest;
        bool exists = false;
        if (!score_detail::read(path, latest, exists, validName)) return false;
        for (const auto& item : delta) {
            if (!validName(item.first) || item.second <= 0) return false;
            auto& count = latest[item.first];
            const int room = std::numeric_limits<int>::max() - count;
            count += item.second > room ? room : item.second;
        }
        if (!score_detail::write(path, latest, validName)) return false;
        destination.swap(latest);
        return true;
    } catch (...) { return false; }
}

// Snapshot export is safe only to a new file or an identical existing one.
template <typename NameValidator>
bool exportScoreSnapshot(const std::string& path, const ScoreMap& scores, NameValidator validName) {
    try {
        ScoreLock lock(path);
        if (!lock) return false;
        ScoreMap latest;
        bool exists = false;
        if (!score_detail::read(path, latest, exists, validName)) return false;
        if (exists && latest != scores) return false;
        return score_detail::write(path, scores, validName);
    } catch (...) { return false; }
}
} // namespace gym
