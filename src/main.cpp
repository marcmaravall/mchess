#include <iostream>

#include "core/uci_engine.hpp"

int main() {
    const char* args[] = {"stockfish", NULL};
    MChess::UCIEngine engine = MChess::UCIEngine(args);
    std::string cmd{};
    bool isReady = engine.IsReady();
    if (isReady) {
        std::cout << "IS READY\n";
    } else {
        std::cout << "IS NOT READY\n";
    }
    while (std::getline(std::cin, cmd)) {
        engine.SendCommand(cmd + "\n");
    }
    return 0;
}
