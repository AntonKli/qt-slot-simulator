#pragma once

#include <cstdint>
#include <unordered_map>

#include "qtss/core/Symbols.h"

namespace qtss::core {

struct SymbolHash {
    std::size_t operator()(Symbol s) const noexcept {
        return static_cast<std::size_t>(s);
    }
};

class Paytable final {
public:
    Paytable() = default;

    void set(Symbol symbol, std::int64_t multiplier);

    [[nodiscard]] std::int64_t multiplier(Symbol symbol) const noexcept;

private:
    std::unordered_map<Symbol, std::int64_t, SymbolHash> table_;
};

[[nodiscard]] Paytable default_paytable();

}
