#include <assert.h>

#include <iostream>

#include "core/position.hpp"
#include "core/uci/engine.hpp"
#include "core/uci/options.hpp"

int main() {
    /* const auto startPosFen =
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    MChess::Position position = MChess::Position(startPosFen);
    std::string fen = position.ToFen();
    assert(fen == startPosFen);
    */
    const char* args[] = {"stockfish", NULL};
    try {
        MChess::UCIEngine engine(args);
        std::string cmd{};
        assert(engine.IsReady());
        MChess::UCIOptions options = engine.GetUCIOptions();
        std::cout << options.Name << "\n" << options.Author << "\n";
        assert(engine.SetOption("Threads", "6"));
        assert(engine.Quit());
    } catch (const std::system_error& e) {
        std::cerr << "Engine error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
