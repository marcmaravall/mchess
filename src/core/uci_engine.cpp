#include "uci_engine.hpp"

#include <assert.h>

#include <chrono>
#include <cstring>
#include <iostream>
#include <thread>

#include "reproc++/reproc.hpp"

namespace MChess {

// TODO do not use assert

UCIEngine::UCIEngine(const char* args[]) {
    m_process = reproc::process();
    reproc::options options;
    options.redirect.out.type = reproc::redirect::type::pipe;
    options.redirect.in.type = reproc::redirect::type::pipe;
    auto result = m_process.start(args, options);
    assert(result.value() >= 0);
    m_reader = std::thread(&UCIEngine::ReadStdOut, this);
}

UCIEngine::~UCIEngine() {
    auto result = m_process.terminate();
    assert(result.value());
    m_running = false;
    if (m_reader.joinable()) {
        m_reader.join();
    }
}

void UCIEngine::ReadStdOut() {
    std::pair<size_t, std::error_code> result;
    while (m_running) {
        uint8_t buffer[4096];
        result = m_process.read(reproc::stream::out, buffer, sizeof buffer);
        if (result.second.value() != 0) {
            m_running = false;
            break;
        }
        size_t bytesRead = result.first;
        char* c =
            (char*)realloc(m_processOut, m_processOutSize + bytesRead + 1);
        m_processOut = (uint8_t*)c;
        memcpy((m_processOut) + m_processOutSize, buffer, bytesRead);
        m_processOutSize += bytesRead;
        m_processOut[m_processOutSize] = '\0';
        // std::cout << buffer;
    }
}

void UCIEngine::SendCommand(std::string_view cmd) {
    m_process.write((const uint8_t*)cmd.data(), cmd.size());
}

void UCIEngine::ReadLine(std::string& out) const {
    // skip last \n
    int last = m_processOutSize - 2;
    while (last >= 0 && m_processOut[last] != '\n') {
        last--;
    }
    int i = out.size();
    size_t newSize = out.size() + m_processOutSize - ++last;
    out.resize(newSize);
    for (int j = last; j < m_processOutSize; j++, i++) {
        out[i] = m_processOut[j];
    }
}

bool UCIEngine::IsReady() {
    // FIXME: what the fuck

    // std::this_thread::sleep_for(std::chrono::milliseconds(10));
    SendCommand("isready\n");
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    std::string response{};
    ReadLine(response);
    // std::cout << "RESPONSE: " << response;
    return response == "readyok\n";
}

}  // namespace MChess
