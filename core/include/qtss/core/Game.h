#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "qtss/core/Paytable.h"
#include "qtss/core/Reel.h"
#include "qtss/core/Rng.h"
#include "qtss/core/Symbols.h"

namespace qtss::core {

enum class SpinStatus {
    Ok,
    InsufficientFunds
};

struct SpinResult final {
    SpinStatus status = SpinStatus::Ok;
    std::array<Symbol, 3> symbols{};
    std::int64_t payout = 0;

    [[nodiscard]] bool is_win() const noexcept { return payout > 0; }
};

class Game final {
public:
    Game(std::uint32_t seed,
         std::int64_t starting_balance,
         std::int64_t bet,
         std::vector<Symbol> reel_symbols);

    [[nodiscard]] std::int64_t balance() const noexcept { return balance_; }
    [[nodiscard]] std::int64_t bet() const noexcept { return bet_; }

    void set_bet(std::int64_t bet);
    SpinResult spin();

    // --- Stats ---
    [[nodiscard]] std::int64_t total_spins() const noexcept { return total_spins_; }
    [[nodiscard]] std::int64_t total_wins() const noexcept { return total_wins_; }
    [[nodiscard]] std::int64_t total_bet() const noexcept { return total_bet_; }
    [[nodiscard]] std::int64_t total_payout() const noexcept { return total_payout_; }

    [[nodiscard]] double rtp() const noexcept
    {
        if (total_bet_ == 0) {
            return 0.0;
        }
        return static_cast<double>(total_payout_) / static_cast<double>(total_bet_);
    }

private:
    [[nodiscard]] std::int64_t compute_payout(const std::array<Symbol, 3>& s) const noexcept;

    Rng rng_;
    std::int64_t balance_;
    std::int64_t bet_;

    Paytable paytable_;

    // --- Stats ---
    std::int64_t total_spins_ = 0;
    std::int64_t total_wins_ = 0;
    std::int64_t total_bet_ = 0;
    std::int64_t total_payout_ = 0;

    Reel reel1_;
    Reel reel2_;
    Reel reel3_;
};

} // namespace qtss::core
