#include "options.hpp"

namespace MChess {

void UCIOptions::Set(const std::string key, const UCIOption val) {
    m_options[key] = val;
}

void UCIOptions::SetValue(const std::string key, const std::string val) {
    m_options[key].Value = val;
}

UCIOption UCIOptions::Get(const std::string key) { return m_options[key]; }

}  // namespace MChess
