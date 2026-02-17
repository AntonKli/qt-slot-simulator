#include "qtss/core/Reel.h"

#include <limits>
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

    total_weight_ = 0;

    for (const auto& ws : weighted_symbols_) {
        if (ws.weight <= 0) {
            throw std::invalid_argument("WeightedSymbol weight must be > 0");
        }

        if (total_weight_ > (std::numeric_limits<std::int64_t>::max() - ws.weight)) {
            throw std::overflow_error("Total weight overflow");
        }
        total_weight_ += ws.weight;
    }

    // Rng currently provides only int bounds -> keep it safe.
    if (total_weight_ <= 0) {
        throw std::invalid_argument("Total weight must be > 0");
    }
    if (total_weight_ > std::numeric_limits<int>::max()) {
        throw std::overflow_error("Total weight too large for Rng::uniform_int");
    }
}

Symbol Reel::spin(Rng& rng) const
{
    if (!weighted_) {
        const auto last = static_cast<int>(symbols_.size()) - 1;
        const int idx = rng.uniform_int(0, last);
        return symbols_[static_cast<std::size_t>(idx)];
    }

    // Weighted sampling (deterministic): pick in [1, total_weight_] and walk cumulative weights.
    const int pick = rng.uniform_int(1, static_cast<int>(total_weight_));

    std::int64_t acc = 0;
    for (const auto& ws : weighted_symbols_) {
        acc += ws.weight;
        if (pick <= acc) {
            return ws.symbol;
        }
    }

    // Should never happen, but keep a safe fallback.
    return weighted_symbols_.back().symbol;
}

} 
