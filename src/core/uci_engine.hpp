#pragma once

#include <atomic>
#include <condition_variable>
#include <deque>
#include <reproc++/run.hpp>
#include <thread>

#include "uci_options.hpp"

namespace MChess {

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

public:
    bool SendCommand(std::string_view cmd);

    std::optional<std::string> NextLine(
        std::optional<std::chrono::milliseconds> timeout = std::nullopt);

    bool UCINewGame();
    [[nodiscard]] bool IsReady();
    // [[nodsicard]] UCIOptions GetUCIOptions();
    [[nodiscard]] bool IsRunning() const { return m_running; }

public:
    explicit UCIEngine(const char* args[]);
    ~UCIEngine();

    UCIEngine(const UCIEngine&) = delete;
    UCIEngine& operator=(const UCIEngine&) = delete;
};

}  // namespace MChess
