#include "options.hpp"

namespace MChess {

void UCIOptions::Set(const std::string key, const std::string val) {
    m_options[key] = val;
}

std::string UCIOptions::Get(const std::string key) { return m_options[key]; }

}  // namespace MChess
