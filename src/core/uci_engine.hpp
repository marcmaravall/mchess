#pragma once

#include <atomic>
#include <reproc++/run.hpp>
#include <thread>

namespace MChess {

class UCIEngine {
private:
    reproc::process m_process;
    std::atomic_bool m_running{true};

    uint8_t* m_processOut = NULL;
    size_t m_processOutSize = 0;

    std::thread m_reader;

private:
    void ReadStdOut();
    void ReadLine(std::string& out) const;

public:
    void SendCommand(std::string_view cmd);

    [[nodiscard]] bool IsReady();
    [[nodiscard]] bool IsRunning() const { return m_running; }

public:
    UCIEngine(const char* args[]);
    ~UCIEngine();
};

}  // namespace MChess
