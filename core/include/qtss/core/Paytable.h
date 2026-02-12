#pragma once

#include <cstdint>
#include <unordered_map>

#include "qtss/core/Symbols.h"

namespace qtss::core {

class Paytable final {
public:
    // multiplier >= 0 (0 means no payout)
    void set(Symbol symbol, std::int64_t multiplier);

    // returns 0 if symbol not in table
    std::int64_t multiplier(Symbol symbol) const noexcept;

private:
    std::unordered_map<Symbol, std::int64_t> table_;
};

} // namespace qtss::core
