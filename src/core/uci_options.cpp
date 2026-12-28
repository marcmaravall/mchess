#include "uci_options.hpp"

namespace MChess {

void UCIOptions::Set(const std::string key, const std::string val) {
    m_map[key] = val;
}

std::string UCIOptions::Get(const std::string key) { return m_map[key]; }

}  // namespace MChess
