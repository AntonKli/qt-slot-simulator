#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "qtss/core/Game.h"
#include "qtss/Paytable.hpp"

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

TEST_CASE("Triple Cherry pays bet * 2 (default paytable)")
{
    Game g(1u, 1000, 10, { Symbol::Cherry });

    const auto r = g.spin();

    REQUIRE(r.status == SpinStatus::Ok);
    REQUIRE(r.payout == 20);
    REQUIRE(r.win_kind == WinKind::ThreeOfKind);
}

TEST_CASE("Triple Lemon pays bet * 3 (default paytable)")
{
    Game g(1u, 1000, 10, { Symbol::Lemon });

    const auto r = g.spin();

    REQUIRE(r.status == SpinStatus::Ok);
    REQUIRE(r.payout == 30);
    REQUIRE(r.win_kind == WinKind::ThreeOfKind);
}

TEST_CASE("Triple Seven pays bet * 10 (default paytable)")
{
    Game g(1u, 1000, 10, { Symbol::Seven });

    const auto r = g.spin();

    REQUIRE(r.status == SpinStatus::Ok);
    REQUIRE(r.payout == 100);
    REQUIRE(r.win_kind == WinKind::ThreeOfKind);
}

TEST_CASE("Paytable can be injected into Game")
{
    // Make the table intentionally different so we know we're not using defaults.
    Paytable pt;
    pt.set(Symbol::Seven, 1);    // instead of 10
    pt.set(Symbol::Cherry, 99);  // irrelevant for this test

    Game g(1u, 1000, 10, { Symbol::Seven }, pt);

    const auto r = g.spin();

    REQUIRE(r.status == SpinStatus::Ok);
    REQUIRE(r.payout == 10); // bet * 1
    REQUIRE(r.win_kind == WinKind::ThreeOfKind);
}

TEST_CASE("2-of-a-kind is disabled by default")
{
    // 3-symbol reel guarantees the first spin is a non-triple for seed=1 on typical mt19937,
    // but to keep this robust we only assert the pair case via a controlled reel setup.
    // We'll produce an exact pair by using reels with 2 symbols and deterministic seed,
    // then ensure payout stays 0 when rule is default (ThreeOfKindOnly).

    const std::vector<Symbol> symbols{ Symbol::Cherry, Symbol::Lemon };

    Game g(123u, 1000, 10, symbols); // default: ThreeOfKindOnly

    // Find a spin that results in exactly one pair (at most a few tries, deterministic).
    for (int i = 0; i < 50; ++i) {
        const auto r = g.spin();
        REQUIRE(r.status == SpinStatus::Ok);

        const bool three = (r.symbols[0] == r.symbols[1] && r.symbols[1] == r.symbols[2]);
        const bool pair =
            (!three) &&
            ((r.symbols[0] == r.symbols[1]) || (r.symbols[0] == r.symbols[2]) || (r.symbols[1] == r.symbols[2]));

        if (pair) {
            REQUIRE(r.payout == 0);
            REQUIRE(r.win_kind == WinKind::None);
            return;
        }
    }

    FAIL("Did not encounter a 2-of-a-kind within 50 spins (unexpected determinism issue).");
}

TEST_CASE("2-of-a-kind pays half of 3-of-a-kind when enabled")
{
    // Use a custom paytable to make the expected value obvious and stable.
    Paytable pt;
    pt.set(Symbol::Cherry, 10); // 3-of-kind would be bet*10, so 2-of-kind should be bet*10/2

    const std::vector<Symbol> symbols{ Symbol::Cherry, Symbol::Lemon };

    Game g(123u, 1000, 10, symbols, pt, WinRule::TwoOrThreeOfKind);

    for (int i = 0; i < 100; ++i) {
        const auto r = g.spin();
        REQUIRE(r.status == SpinStatus::Ok);

        const bool three = (r.symbols[0] == r.symbols[1] && r.symbols[1] == r.symbols[2]);
        const bool pair =
            (!three) &&
            ((r.symbols[0] == r.symbols[1]) || (r.symbols[0] == r.symbols[2]) || (r.symbols[1] == r.symbols[2]));

        if (pair) {
            REQUIRE(r.payout == 50); // bet=10, mult=10 => 100/2 = 50
            REQUIRE(r.win_kind == WinKind::TwoOfKind);
            return;
        }
    }

    FAIL("Did not encounter a 2-of-a-kind within 100 spins (unexpected determinism issue).");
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
