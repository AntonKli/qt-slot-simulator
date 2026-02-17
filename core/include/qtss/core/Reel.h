#pragma once

#include <cstdint>
#include <span>
#include <utility>
#include <vector>

#include "qtss/core/Rng.h"
#include "qtss/core/Symbols.h"

namespace qtss::core {

struct WeightedSymbol final {
    Symbol symbol{};
    std::int64_t weight = 0; // must be > 0
};

class Reel final {
public:
    // Unweighted: each entry has equal probability
    explicit Reel(std::vector<Symbol> symbols);

    // Weighted: probability proportional to weight
    explicit Reel(std::vector<WeightedSymbol> symbols);

    Symbol spin(Rng& rng) const;

    [[nodiscard]] bool is_weighted() const noexcept { return weighted_; }

    // Valid only for unweighted reels
    std::span<const Symbol> symbols() const noexcept { return symbols_; }

    // Valid only for weighted reels
    std::span<const WeightedSymbol> weighted_symbols() const noexcept { return weighted_symbols_; }

private:
    bool weighted_ = false;
    std::vector<Symbol> symbols_;
    std::vector<WeightedSymbol> weighted_symbols_;

       std::int64_t total_weight_ = 0;
};

} 
