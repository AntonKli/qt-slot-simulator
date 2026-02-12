#include "qtss/core/Reel.h"

#include <stdexcept>
#include <utility>

namespace qtss::core {

Reel::Reel(std::vector<Symbol> symbols)
    : symbols_(std::move(symbols))
{
    if (symbols_.empty()) {
        throw std::invalid_argument("Reel requires at least one symbol");
    }
}

Symbol Reel::spin(Rng& rng) const
{
    const auto last = static_cast<int>(symbols_.size()) - 1;
    const int idx = rng.uniform_int(0, last);
    return symbols_[static_cast<std::size_t>(idx)];
}

} // namespace qtss::core
