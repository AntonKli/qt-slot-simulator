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

private:
    std::mt19937 engine_;
};

} // namespace qtss::core
