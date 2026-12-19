#pragma once
#include <cassert>
#include <utility>

namespace cp {
// F is integer discrete convex on consecutive counts, k feasible.
// solve(p) = {min_x F(x)+p*x, smallest minimizing x}.
// [lo,hi] contains a supporting penalty at k and solve(hi).second <= k.
template <class Solve>
long long aliens(int k, long long lo, long long hi, Solve solve) {
    assert(lo <= hi && solve(hi).second <= k);
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (solve(mid).second <= k) hi = mid;
        else lo = mid + 1;
    }
    return solve(lo).first - lo * k;
}
} // namespace cp
