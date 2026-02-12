#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "qtss/core/Game.h"

using namespace qtss::core;

TEST_CASE("Game is deterministic for same seed")
{
    const std::vector<Symbol> symbols{
        Symbol::Cherry,
        Symbol::Lemon,
        Symbol::Bell,
        Symbol::Seven
    };

    Game g1(123u, 1000, 10, symbols);
    Game g2(123u, 1000, 10, symbols);

    const auto r1 = g1.spin();
    const auto r2 = g2.spin();

    REQUIRE(r1.status == SpinStatus::Ok);
    REQUIRE(r2.status == SpinStatus::Ok);
    REQUIRE(r1.symbols == r2.symbols);
    REQUIRE(r1.payout == r2.payout);
}

TEST_CASE("Insufficient funds returns status")
{
    Game g(42u, 5, 10, { Symbol::Cherry, Symbol::Lemon });

    const auto r = g.spin();

    REQUIRE(r.status == SpinStatus::InsufficientFunds);
}

TEST_CASE("Triple Cherry pays bet * 2")
{
    Game g(1u, 1000, 10, { Symbol::Cherry });

    const auto r = g.spin();

    REQUIRE(r.status == SpinStatus::Ok);
    REQUIRE(r.payout == 20);
}

TEST_CASE("Triple Lemon pays bet * 3")
{
    Game g(1u, 1000, 10, { Symbol::Lemon });

    const auto r = g.spin();

    REQUIRE(r.status == SpinStatus::Ok);
    REQUIRE(r.payout == 30);
}

TEST_CASE("Triple Seven pays bet * 10")
{
    Game g(1u, 1000, 10, { Symbol::Seven });

    const auto r = g.spin();

    REQUIRE(r.status == SpinStatus::Ok);
    REQUIRE(r.payout == 100);
}

TEST_CASE("Stats are tracked correctly")
{
    // Single symbol -> always win (Seven multiplier 10)
    Game g(1u, 1000, 10, { Symbol::Seven });

    (void)g.spin();
    (void)g.spin();

    REQUIRE(g.total_spins() == 2);
    REQUIRE(g.total_wins() == 2);
    REQUIRE(g.total_bet() == 20);
    REQUIRE(g.total_payout() == 200);

    // RTP = total_payout / total_bet = 200 / 20 = 10.0
    REQUIRE(g.rtp() == Catch::Approx(10.0));
}

TEST_CASE("RTP sanity check for default symbol set (Monte Carlo)")
{
    // Default paytable: Cherry=2, Lemon=3, Bell=5, Seven=10
    // With 4 symbols uniform on each reel (same set), P(triple) = 4*(1/4)^3 = 1/16
    // Expected multiplier on a triple:
    //   avg = (2 + 3 + 5 + 10)/4 = 5
    // Expected RTP = P(triple) * avg = (1/16) * 5 = 0.3125
    //
    // This is a sanity check (not a tight statistical test) -> use generous tolerance.

    const std::vector<Symbol> symbols{
        Symbol::Cherry,
        Symbol::Lemon,
        Symbol::Bell,
        Symbol::Seven
    };

    constexpr std::int64_t bet = 10;
    constexpr int spins = 20000;

    // Ensure we never hit insufficient funds:
    // worst case if no payouts: need spins * bet
    const std::int64_t starting_balance = static_cast<std::int64_t>(spins) * bet;

    Game g(1337u, starting_balance, bet, symbols);

    for (int i = 0; i < spins; ++i) {
        const auto r = g.spin();
        REQUIRE(r.status == SpinStatus::Ok);
    }

    const double expected_rtp = 0.3125;
    const double measured_rtp = g.rtp();

    // Very generous tolerance to avoid flaky tests across platforms/stdlib implementations.
    REQUIRE(measured_rtp == Catch::Approx(expected_rtp).margin(0.05));
}
