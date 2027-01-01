#include "engine.hpp"

// #define PRINT_STDOUT

#include <core/utils.hpp>
#include <iostream>

#include "core/uci/options.hpp"
#include "reproc++/reproc.hpp"

namespace MChess {

bool UCIEngine::UCINewGame() {
    if (!SendCommand("ucinewgame\n")) {
        return false;
    }
    return true;
}

bool UCIEngine::SetOption(const std::string& name,
                          const std::optional<std::string>& val) {
    std::string cmd = "setoption " + name;
    if (val) {
        cmd += " value ";
        cmd += *val;
    }
    cmd += "\n";
    if (val) {
        m_uciOptions.SetValue(cmd, *val);
    }
    return SendCommand(cmd);
}

bool UCIEngine::ReadDefaultUCIOptions() {
    if (!SendCommand("uci\n")) {
        return false;
    }
    constexpr auto kReadyTimeout = std::chrono::seconds(5);
    const auto deadline = std::chrono::steady_clock::now() + kReadyTimeout;
    for (;;) {
        const auto now = std::chrono::steady_clock::now();
        if (now > deadline) {
            return false;
        }
        const auto remaining =
            std::chrono::duration_cast<std::chrono::milliseconds>(deadline -
                                                                  now);
        auto line = NextLine(remaining);
        if (!line) {
            return false;
        }
        if (line == "uciok") {
            return true;
        }
        std::stringstream ss(*line);
        std::string token{};
        while (ss >> token) {
            if (token == "id") {
                ss >> token;
                if (token == "name") {
                    while (ss >> token) {
                        m_uciOptions.Name += token;
                        m_uciOptions.Name += ' ';
                    }
                    m_uciOptions.Name.pop_back();
                } else if (token == "author") {
                    while (ss >> token) {
                        m_uciOptions.Author += token;
                        m_uciOptions.Author += ' ';
                    }
                    m_uciOptions.Author.pop_back();
                } else {
                    // non standard id type
                }
            } else if (token == "option") {
                ss >> token;
                UCIOption option;
                if (token != "name") {
                    continue;
                }
                std::string name{};
                while (ss >> token) {
                    if (token == "type") {
                        break;
                    }
                    name += token;
                    name += ' ';
                }
                name.pop_back();
                std::string type{};
                ss >> type;
                if (type == "button") {
                    option.Type = UCIOptionType::BUTTON;
                } else if (type == "string") {
                    option.Type = UCIOptionType::STRING;
                } else if (type == "spin") {
                    option.Type = UCIOptionType::SPIN;
                } else if (type == "check") {
                    option.Type = UCIOptionType::CHECK;
                } else if (type == "combo") {
                    option.Type = UCIOptionType::COMBO;
                }
                // TODO: parse default, min and max
                option.Name = name;
                std::cout << option.Name << " : " << (int)option.Type << " \n";
                m_uciOptions.Set(name, option);
            }
        }
    }
}

bool UCIEngine::Quit() { return SendCommand("quit\n"); }

bool UCIEngine::Stop() { return SendCommand("stop\n"); }

bool UCIEngine::PonderHit() { return SendCommand("ponderhit\n"); }

// TODO: set m_uciOptions to default values
UCIEngine::UCIEngine(const char* args[]) {
    // ignore sigpipe
#ifdef SIGPIPE
    std::signal(SIGPIPE, SIG_IGN);
#endif
    reproc::options options;
    options.redirect.out.type = reproc::redirect::type::pipe;
    options.redirect.in.type = reproc::redirect::type::pipe;
    auto result = m_process.start(args, options);
    if (result.value()) {
        throw std::system_error(result, "Failed to start UCI engine");
    }
    m_reader = std::thread(&UCIEngine::ReadStdOut, this);

    if (!ReadDefaultUCIOptions()) {
    }
}

UCIEngine::~UCIEngine() {
    m_running = false;
    m_process.stop((reproc::stop_actions){
        {reproc::stop::terminate, std::chrono::milliseconds(1000)},
        {reproc::stop::kill, std::chrono::milliseconds(1000)},
        {reproc::stop::noop, std::chrono::milliseconds(0)},
    });
    if (m_reader.joinable()) {
        m_reader.join();
    }
}

void UCIEngine::ReadStdOut() {
    uint8_t buffer[4096]{};
    while (m_running) {
        auto [bytesRead, ec] =
            m_process.read(reproc::stream::out, buffer, sizeof buffer);
        if (ec) {
            if (ec == std::errc::operation_would_block) {
                continue;
            }
            break;
        }
        if (bytesRead == 0) {
            break;
        }
#ifdef PRINT_STDOUT
        std::cout << (const char*)buffer;
#endif
        m_partial.append((const char*)buffer, bytesRead);
        bool hasLine = false;
        {
            std::lock_guard lock(m_mutex);
            for (size_t pos = m_partial.find('\n'); pos != std::string::npos;
                 pos = m_partial.find('\n')) {
                std::string line = m_partial.substr(0, pos);
                m_partial.erase(0, pos + 1);
                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }
                m_lines.push_back(std::move(line));
                hasLine = true;
            }
        }
        if (hasLine) {
            m_cv.notify_all();
        }
    }
    {
        std::lock_guard lock(m_mutex);
        if (!m_partial.empty()) {
            if (m_partial.back() == '\r') {
                m_partial.pop_back();
            }
            m_lines.push_back(std::move(m_partial));
        }
        m_eof = true;
    }
    m_cv.notify_all();
}

bool UCIEngine::SendCommand(std::string_view cmd) {
    size_t offset = 0;
    while (offset < cmd.size()) {
        auto [written, ec] = m_process.write(
            reinterpret_cast<const uint8_t*>(cmd.data()) + offset,
            cmd.size() - offset);
        if (ec || written == 0) {
            return false;
        }
        offset += written;
    }
    return true;
}

std::optional<std::string> UCIEngine::NextLine(
    std::optional<std::chrono::milliseconds> timeout) {
    std::unique_lock lock(m_mutex);
    auto ready = [&] { return !m_lines.empty() || m_eof; };
    if (timeout && !m_cv.wait_for(lock, *timeout, ready)) {
        return std::nullopt;
    } else {
        m_cv.wait(lock, ready);
    }
    if (m_lines.empty()) {
        return std::nullopt;
    }
    std::string res = std::move(m_lines.front());
    m_lines.pop_front();
    return res;
}

bool UCIEngine::IsReady() {
    if (!SendCommand("isready\n")) {
        return false;
    }
    constexpr auto kReadyTimeout = std::chrono::seconds(5);
    const auto deadline = std::chrono::steady_clock::now() + kReadyTimeout;
    for (;;) {
        const auto now = std::chrono::steady_clock::now();
        if (now > deadline) {
            return false;
        }
        const auto remaining =
            std::chrono::duration_cast<std::chrono::milliseconds>(deadline -
                                                                  now);
        auto line = NextLine(remaining);
        if (!line) {
            return false;
        }
        if (*line == "readyok") {
            return true;
        }
    }
}

bool UCIEngine::SetStartPosition() {
    return SendCommand("position startpos\n");
}

bool UCIEngine::SetPosition(const std::string_view uciPos,
                            const std::vector<Move>& moves) {
    std::string cmd{"position "};
    cmd += uciPos;
    cmd += ' ';
    for (const auto& move : moves) {
        cmd += Utils::MoveToUCIString(move);
        cmd += " ";
    }
    cmd.back() = '\n';
    return SendCommand(cmd);
}

}  // namespace MChess
