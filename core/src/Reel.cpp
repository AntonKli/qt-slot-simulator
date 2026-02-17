#include "qtss/core/Reel.h"

#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>

namespace qtss::core {

Reel::Reel(std::vector<Symbol> symbols)
    : weighted_(false)
    , symbols_(std::move(symbols))
{
    if (symbols_.empty()) {
        throw std::invalid_argument("Reel requires at least one symbol");
    }
}

Reel::Reel(std::vector<WeightedSymbol> symbols)
    : weighted_(true)
    , weighted_symbols_(std::move(symbols))
{
    if (weighted_symbols_.empty()) {
        throw std::invalid_argument("Reel requires at least one weighted symbol");
    }

    for (const auto& ws : weighted_symbols_) {
        if (ws.weight <= 0) {
            throw std::invalid_argument("WeightedSymbol weight must be > 0");
        }
    }
}

Symbol Reel::spin(Rng& rng) const
{
    if (!weighted_) {
        const auto last = static_cast<int>(symbols_.size()) - 1;
        const int idx = rng.uniform_int(0, last);
        return symbols_[static_cast<std::size_t>(idx)];
    }

    // Weighted sampling (deterministic for a given RNG seed)
    std::vector<double> weights;
    weights.reserve(weighted_symbols_.size());
    for (const auto& ws : weighted_symbols_) {
        weights.push_back(static_cast<double>(ws.weight));
    }

    std::discrete_distribution<std::size_t> dist(weights.begin(), weights.end());
    const std::size_t idx = dist(rng.engine());
    return weighted_symbols_[idx].symbol;
}

} 
