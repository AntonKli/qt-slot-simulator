#include "qtss/core/Game.h"

#include <stdexcept>

namespace qtss::core {

Game::Game(std::uint32_t seed,
           std::int64_t starting_balance,
           std::int64_t bet,
           std::vector<Symbol> reel_symbols)
    : rng_(seed)
    , balance_(starting_balance)
    , bet_(bet)
    , paytable_()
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

    // Default paytable (MVP)
    paytable_.set(Symbol::Cherry, 2);
    paytable_.set(Symbol::Lemon, 3);
    paytable_.set(Symbol::Bell, 5);
    paytable_.set(Symbol::Seven, 10);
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
    r.payout = compute_payout(r.symbols);

    balance_ += r.payout;

    // Stats
    total_payout_ += r.payout;
    if (r.payout > 0) {
        ++total_wins_;
    }

    return r;
}

std::int64_t Game::compute_payout(const std::array<Symbol, 3>& s) const noexcept
{
    if (s[0] == s[1] && s[1] == s[2]) {
        const auto mult = paytable_.multiplier(s[0]);
        return bet_ * mult;
    }
    return 0;
}

} // namespace qtss::core
