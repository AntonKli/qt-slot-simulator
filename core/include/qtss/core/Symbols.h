#pragma once

#include <string_view>
#include <cstdint>
#include <functional>

namespace qtss::core {

enum class Symbol : std::uint8_t {
    Cherry,
    Lemon,
    Bell,
    Seven
};

constexpr std::string_view to_string(Symbol s) noexcept
{
    switch (s) {
        case Symbol::Cherry: return "Cherry";
        case Symbol::Lemon:  return "Lemon";
        case Symbol::Bell:   return "Bell";
        case Symbol::Seven:  return "Seven";
    }

    return "Unknown";
}

} // namespace qtss::core

// 🔹 Hash-Spezialisierung für unordered_map
namespace std {

template<>
struct hash<qtss::core::Symbol>
{
    std::size_t operator()(qtss::core::Symbol s) const noexcept
    {
        return static_cast<std::size_t>(s);
    }
};

}
