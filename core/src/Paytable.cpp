#include "qtss/core/Paytable.h"

#include <stdexcept>

namespace qtss::core {

void Paytable::set(Symbol symbol, std::int64_t multiplier)
{
    if (multiplier < 0) {
        throw std::invalid_argument("multiplier must be >= 0");
    }

    table_[symbol] = multiplier;
}

std::int64_t Paytable::multiplier(Symbol symbol) const noexcept
{
    const auto it = table_.find(symbol);
    return (it != table_.end()) ? it->second : 0;
}

} // namespace qtss::core
