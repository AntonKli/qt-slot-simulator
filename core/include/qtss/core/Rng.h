#pragma once

#include <cstdint>
#include <random>

namespace qtss::core {

class Rng final {
public:
    explicit Rng(std::uint32_t seed) noexcept
        : engine_(seed)
    {
    }

    // inclusive bounds [min_inclusive, max_inclusive]
    [[nodiscard]] int uniform_int(int min_inclusive, int max_inclusive);

    // Access to underlying engine (needed for advanced distributions)
    [[nodiscard]] std::mt19937& engine() noexcept { return engine_; }
    [[nodiscard]] const std::mt19937& engine() const noexcept { return engine_; }

private:
    std::mt19937 engine_;
};

} 
