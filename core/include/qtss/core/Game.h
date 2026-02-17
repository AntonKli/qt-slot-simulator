// core/include/qtss/core/Game.h
#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "qtss/Paytable.hpp"
#include "qtss/core/Reel.h"
#include "qtss/core/Rng.h"
#include "qtss/core/Symbols.h"

namespace qtss::core {

enum class SpinStatus {
    Ok,
    InsufficientFunds
};

enum class WinRule {
    ThreeOfKindOnly,
    TwoOrThreeOfKind
};

enum class WinKind {
    None,
    TwoOfKind,
    ThreeOfKind
};

struct SpinResult final {
    SpinStatus status = SpinStatus::Ok;
    std::array<Symbol, 3> symbols{};
    std::int64_t payout = 0;
    WinKind win_kind = WinKind::None;

    [[nodiscard]] bool is_win() const noexcept { return payout > 0; }
};

class Game final {
public:
    // Uses default_paytable(), WinRule::ThreeOfKindOnly, same symbols for all 3 reels
    Game(std::uint32_t seed,
         std::int64_t starting_balance,
         std::int64_t bet,
         std::vector<Symbol> reel_symbols);

    // Uses default_paytable(), explicit win rule, same symbols for all 3 reels
    Game(std::uint32_t seed,
         std::int64_t starting_balance,
         std::int64_t bet,
         std::vector<Symbol> reel_symbols,
         WinRule win_rule);

    // Dependency Injection: explicit paytable, WinRule::ThreeOfKindOnly, same symbols for all 3 reels
    Game(std::uint32_t seed,
         std::int64_t starting_balance,
         std::int64_t bet,
         std::vector<Symbol> reel_symbols,
         Paytable paytable);

    // Dependency Injection: explicit paytable + win rule, same symbols for all 3 reels
    Game(std::uint32_t seed,
         std::int64_t starting_balance,
         std::int64_t bet,
         std::vector<Symbol> reel_symbols,
         Paytable paytable,
         WinRule win_rule);

    // NEW: per-reel symbols (test-friendly)
    Game(std::uint32_t seed,
         std::int64_t starting_balance,
         std::int64_t bet,
         std::vector<Symbol> reel1_symbols,
         std::vector<Symbol> reel2_symbols,
         std::vector<Symbol> reel3_symbols,
         Paytable paytable,
         WinRule win_rule);

    [[nodiscard]] std::int64_t balance() const noexcept { return balance_; }
    [[nodiscard]] std::int64_t bet() const noexcept { return bet_; }
    [[nodiscard]] WinRule win_rule() const noexcept { return win_rule_; }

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
    [[nodiscard]] std::int64_t compute_payout(const std::array<Symbol, 3>& s, WinKind& out_kind) const noexcept;

    Rng rng_;
    std::int64_t balance_;
    std::int64_t bet_;

    Paytable paytable_;
    WinRule win_rule_ = WinRule::ThreeOfKindOnly;

    // --- Stats ---
    std::int64_t total_spins_ = 0;
    std::int64_t total_wins_ = 0;
    std::int64_t total_bet_ = 0;
    std::int64_t total_payout_ = 0;

    Reel reel1_;
    Reel reel2_;
    Reel reel3_;
};

} 
