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

    // Stats: count only actual paid spins
    ++total_spins_;
    total_bet_ += bet_;

    balance_ -= bet_;

    r.status = SpinStatus::Ok;
    r.symbols = { reel1_.spin(rng_), reel2_.spin(rng_), reel3_.spin(rng_) };

    const auto pr = compute_payout(r.symbols);
    r.payout = pr.payout;
    r.win_kind = pr.win_kind;

    balance_ += r.payout;

    // Stats
    total_payout_ += r.payout;
    if (r.payout > 0) {
        ++total_wins_;
    }

    return r;
}

SpinResult Game::compute_payout(const std::array<Symbol, 3>& s) const noexcept
{
    SpinResult out{};
    out.status = SpinStatus::Ok;
    out.symbols = s;
    out.payout = 0;
    out.win_kind = WinKind::None;

    // 3-of-a-kind
    if (s[0] == s[1] && s[1] == s[2]) {
        const auto mult = paytable_.multiplier(s[0]);
        out.payout = bet_ * mult;
        out.win_kind = (out.payout > 0) ? WinKind::ThreeOfKind : WinKind::None;
        return out;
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
            // 2-of-kind pays half of the 3-of-kind payout (floor). Keeps it simple & stable.
            out.payout = (bet_ * mult) / 2;
            out.win_kind = (out.payout > 0) ? WinKind::TwoOfKind : WinKind::None;
        }
    }

    return out;
}

} 
