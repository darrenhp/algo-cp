#pragma once
#include <algorithm>
#include <cmath>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {
// Closed interval [l,r]. flags[i] corresponds to l+i.
inline std::vector<bool> segmented_sieve(long long l, long long r) {
    assert(0 <= l && l <= r);
    std::vector<bool> flags(r - l + 1ULL, true);
    for (long long x = l; x < 2 && x <= r; ++x) flags[x - l] = false;
    long long bound = std::sqrt((long double)r);
    while (bound + 1 <= r / (bound + 1)) ++bound;
    std::vector<bool> composite(bound + 1);
    for (long long p = 2; p <= r / p; ++p) {
        if (composite[p]) continue;
        for (long long x = p * p; x <= bound; x += p)
            composite[x] = true;
        long long start = std::max(p * p - l, (p - l % p) % p);
        for (auto i = (unsigned long long)start; i < flags.size(); i += p) flags[i] = false;
    }
    return flags;
}
} // namespace cp
