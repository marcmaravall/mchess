#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace MChess {

enum class UCIOptionType {
    CHECK,
    SPIN,
    COMBO,
    BUTTON,
    STRING,
};

struct UCIOption {
    std::string Name{};
    UCIOptionType Type;

    std::optional<std::string> Value;
    std::optional<std::string> DefaultValue;

    // spin
    std::optional<uint64_t> Min, Max;

    // combo
    std::optional<std::vector<std::string>> Combo;
};

class UCIOptions {
public:
    UCIOptions() = default;
    ~UCIOptions() = default;

public:
    std::string Name{}, Author{};

public:
    void Set(const std::string key, const UCIOption val);
    void SetValue(const std::string key, const std::string val);
    [[nodiscard]] UCIOption Get(const std::string key);

private:
    std::unordered_map<std::string, UCIOption> m_options;
};

}  // namespace MChess
