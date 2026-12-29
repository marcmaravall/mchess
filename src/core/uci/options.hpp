#pragma once

#include <string>
#include <unordered_map>

namespace MChess {

class UCIOptions {
public:
    UCIOptions() = default;
    ~UCIOptions() = default;

public:
    void Set(const std::string key, const std::string val);
    [[nodiscard]] std::string Get(const std::string key);

private:
    std::unordered_map<std::string, std::string> m_map;
};

}  // namespace MChess
