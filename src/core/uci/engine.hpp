#pragma once

#include <atomic>
#include <condition_variable>
#include <core/move.hpp>
#include <deque>
#include <reproc++/run.hpp>
#include <thread>

#include "options.hpp"

namespace MChess {

// TODO: Implement commands (+ means implemented):
// - quit                   +
// - uci
// - setoption              +
// - position               +
// - ucinewgame             +
// - isready                +
// - go
// - stop                   +
// - ponderhit              +

class UCIEngine {
private:
    reproc::process m_process;
    std::atomic_bool m_running{true};

private:
    std::string m_partial;

    std::mutex m_mutex;
    std::condition_variable m_cv;

private:
    std::deque<std::string> m_lines;
    bool m_eof = false;

private:
    std::thread m_reader;

private:
    void ReadStdOut();

    UCIOptions m_uciOptions;

    bool ReadDefaultUCIOptions();

public:
    bool SendCommand(std::string_view cmd);

    std::optional<std::string> NextLine(
        std::optional<std::chrono::milliseconds> timeout = std::nullopt);

    bool Quit();
    bool Stop();
    bool PonderHit();

    bool UCINewGame();
    bool SetOption(const std::string& name,
                   const std::optional<std::string>& val);
    [[nodiscard]] UCIOptions GetUCIOptions() const { return m_uciOptions; }

    [[nodiscard]] bool IsReady();
    [[nodiscard]] bool IsRunning() const { return m_running; }

    bool SetStartPosition();
    bool SetPosition(const std::string_view uci,
                     const std::vector<Move>& moves);

public:
    explicit UCIEngine(const char* args[]);
    ~UCIEngine();

    UCIEngine(const UCIEngine&) = delete;
    UCIEngine& operator=(const UCIEngine&) = delete;
};

}  // namespace MChess
