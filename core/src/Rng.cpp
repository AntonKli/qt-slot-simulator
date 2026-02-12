#include "qtss/core/Rng.h"

#include <stdexcept>

namespace qtss::core {

int Rng::uniform_int(int min_inclusive, int max_inclusive)
{
    if (min_inclusive > max_inclusive) {
        throw std::invalid_argument("min_inclusive must be <= max_inclusive");
    }

    std::uniform_int_distribution<int> dist(min_inclusive, max_inclusive);
    return dist(engine_);
}

} // namespace qtss::core
