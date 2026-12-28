#include <assert.h>

#include <iostream>

#include "core/uci_engine.hpp"
#include "core/uci_options.hpp"

int main() {
    const char* args[] = {"stockfish", NULL};
    try {
        MChess::UCIEngine engine(args);
        std::string cmd{};
        assert(engine.IsReady());
        MChess::UCIOptions options = engine.GetUCIOptions();
        assert(engine.SetOption("Threads", "6"));
        assert(engine.Quit());
    } catch (const std::system_error& e) {
        std::cerr << "Engine error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
