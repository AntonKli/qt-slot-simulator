#include <catch2/catch_test_macros.hpp>
#include <vector>
#include <stdexcept>
#include "qtss/core/Reel.h"
#include "qtss/core/Rng.h"

using namespace qtss::core;

TEST_CASE("Weighted reel is deterministic for same seed", "[core]")
{
    const std::vector<WeightedSymbol> ws{
        { Symbol::Cherry, 1 },
        { Symbol::Lemon,  2 },
        { Symbol::Bell,   3 },
        { Symbol::Seven,  4 }
    };

    Reel r(ws);

    Rng rng1(123u);
    Rng rng2(123u);

    for (int i = 0; i < 50; ++i) {
        REQUIRE(r.spin(rng1) == r.spin(rng2));
    }
}

TEST_CASE("Weighted reel rejects non-positive weights", "[core]")
{
    // Korrektur: Den erwarteten Exception-Typ als zweites Argument hinzugefügt
    REQUIRE_THROWS_AS(Reel(std::vector<WeightedSymbol>{{ Symbol::Cherry, 0 }}), std::invalid_argument);
    REQUIRE_THROWS_AS(Reel(std::vector<WeightedSymbol>{{ Symbol::Cherry, -1 }}), std::invalid_argument);
}

TEST_CASE("Weighted reel roughly follows weights (sanity check)", "[core]")
{
    // Keep this robust and non-flaky:
    // - strong skew (Seven dominates)
    // - enough samples
    // - very generous assertions

    const std::vector<WeightedSymbol> ws{
        { Symbol::Cherry, 1 },
        { Symbol::Lemon,  1 },
        { Symbol::Bell,   1 },
        { Symbol::Seven,  20 }
    };

    Reel r(ws);
    Rng rng(1337u);

    constexpr int spins = 20000;

    int cherry = 0;
    int lemon = 0;
    int bell = 0;
    int seven = 0;

    for (int i = 0; i < spins; ++i) {
        switch (r.spin(rng)) {
            case Symbol::Cherry: ++cherry; break;
            case Symbol::Lemon:  ++lemon;  break;
            case Symbol::Bell:   ++bell;   break;
            case Symbol::Seven:  ++seven;  break;
        }
    }

    // With 20 vs 1, Seven should clearly dominate.
    REQUIRE(seven > cherry);
    REQUIRE(seven > lemon);
    REQUIRE(seven > bell);

    // Also should be a big margin, but keep it generous.
    REQUIRE(seven > spins / 2);
}