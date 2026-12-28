#include <iostream>

#include "core/uci_engine.hpp"

int main() {
    const char* args[] = {"stockfish", NULL};
    try {
        MChess::UCIEngine engine(args);
        std::string cmd{};
        bool isReady = engine.IsReady();
        if (isReady) {
            std::cout << "IS READY\n";
        } else {
            std::cout << "IS NOT READY\n";
        }
        if (engine.UCINewGame()) {
            std::cout << "NEW GAME\n";
        }
    } catch (const std::system_error& e) {
        std::cerr << "Engine error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
