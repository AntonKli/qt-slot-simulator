// core/src/Game.cpp
#include "qtss/core/Game.h"

#include <stdexcept>
#include <utility>

namespace qtss::core {

Game::Game(std::uint32_t seed,
           std::int64_t starting_balance,
           std::int64_t bet,
           std::vector<Symbol> reel_symbols)
    : Game(seed,
           starting_balance,
           bet,
           std::move(reel_symbols),
           default_paytable(),
           WinRule::ThreeOfKindOnly)
{
}

Game::Game(std::uint32_t seed,
           std::int64_t starting_balance,
           std::int64_t bet,
           std::vector<Symbol> reel_symbols,
           WinRule win_rule)
    : Game(seed,
           starting_balance,
           bet,
           std::move(reel_symbols),
           default_paytable(),
           win_rule)
{
}

Game::Game(std::uint32_t seed,
           std::int64_t starting_balance,
           std::int64_t bet,
           std::vector<Symbol> reel_symbols,
           Paytable paytable)
    : Game(seed,
           starting_balance,
           bet,
           std::move(reel_symbols),
           std::move(paytable),
           WinRule::ThreeOfKindOnly)
{
}

Game::Game(std::uint32_t seed,
           std::int64_t starting_balance,
           std::int64_t bet,
           std::vector<Symbol> reel_symbols,
           Paytable paytable,
           WinRule win_rule)
    : rng_(seed)
    , balance_(starting_balance)
    , bet_(bet)
    , paytable_(std::move(paytable))
    , win_rule_(win_rule)
    , reel1_(reel_symbols)
    , reel2_(reel_symbols)
    , reel3_(reel_symbols)
{
    if (starting_balance < 0) {
        throw std::invalid_argument("starting_balance must be >= 0");
    }
    if (bet_ <= 0) {
        throw std::invalid_argument("bet must be > 0");
    }
    if (reel_symbols.empty()) {
        throw std::invalid_argument("reel_symbols must not be empty");
    }
}

Game::Game(std::uint32_t seed,
           std::int64_t starting_balance,
           std::int64_t bet,
           std::vector<Symbol> reel1_symbols,
           std::vector<Symbol> reel2_symbols,
           std::vector<Symbol> reel3_symbols,
           Paytable paytable,
           WinRule win_rule)
    : rng_(seed)
    , balance_(starting_balance)
    , bet_(bet)
    , paytable_(std::move(paytable))
    , win_rule_(win_rule)
    , reel1_(std::move(reel1_symbols))
    , reel2_(std::move(reel2_symbols))
    , reel3_(std::move(reel3_symbols))
{
    if (starting_balance < 0) {
        throw std::invalid_argument("starting_balance must be >= 0");
    }
    if (bet_ <= 0) {
        throw std::invalid_argument("bet must be > 0");
    }
    // Reel ctor already validates non-empty, but keep a clear error message here too.
    if (reel1_.symbols().empty() || reel2_.symbols().empty() || reel3_.symbols().empty()) {
        throw std::invalid_argument("reel symbols must not be empty");
    }
}

void Game::set_bet(std::int64_t bet)
{
    if (bet <= 0) {
        throw std::invalid_argument("bet must be > 0");
    }
    bet_ = bet;
}

SpinResult Game::spin()
{
    SpinResult r{};

    if (balance_ < bet_) {
        r.status = SpinStatus::InsufficientFunds;
        return r;
    }

    ++total_spins_;
    total_bet_ += bet_;

    balance_ -= bet_;

    r.status = SpinStatus::Ok;
    r.symbols = { reel1_.spin(rng_), reel2_.spin(rng_), reel3_.spin(rng_) };

    r.win_kind = WinKind::None;
    r.payout = compute_payout(r.symbols, r.win_kind);

    balance_ += r.payout;

    total_payout_ += r.payout;
    if (r.payout > 0) {
        ++total_wins_;
    }

    return r;
}

std::int64_t Game::compute_payout(const std::array<Symbol, 3>& s, WinKind& out_kind) const noexcept
{
    out_kind = WinKind::None;

    // 3-of-a-kind
    if (s[0] == s[1] && s[1] == s[2]) {
        const auto mult = paytable_.multiplier(s[0]);
        const auto payout = bet_ * mult;

        if (payout > 0) {
            out_kind = WinKind::ThreeOfKind;
        }
        return payout;
    }

    // Optional: 2-of-a-kind (exactly two equal)
    if (win_rule_ == WinRule::TwoOrThreeOfKind) {
        Symbol match{};
        bool has_pair = false;

        if (s[0] == s[1] && s[1] != s[2]) {
            match = s[0];
            has_pair = true;
        } else if (s[0] == s[2] && s[0] != s[1]) {
            match = s[0];
            has_pair = true;
        } else if (s[1] == s[2] && s[0] != s[1]) {
            match = s[1];
            has_pair = true;
        }

        if (has_pair) {
            const auto mult = paytable_.multiplier(match);
            const auto payout = (bet_ * mult) / 2; // floor
            if (payout > 0) {
                out_kind = WinKind::TwoOfKind;
            }
            return payout;
        }
    }

    return 0;
}

} 
