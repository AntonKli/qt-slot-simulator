#pragma once

#include <span>
#include <vector>

#include "qtss/core/Symbols.h"
#include "qtss/core/Rng.h"

namespace qtss::core {

class Reel final {
public:
    explicit Reel(std::vector<Symbol> symbols);

    Symbol spin(Rng& rng) const;

    std::span<const Symbol> symbols() const noexcept
    {
        return symbols_;
    }

private:
    std::vector<Symbol> symbols_;
};

} // namespace qtss::core
