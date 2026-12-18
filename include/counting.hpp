#pragma once
#include "modint.hpp"

namespace comb {
template <class M = mint> struct Counting {
    static M catalan(int n) { return M::C(2*n, n) - M::C(2*n, n-1); }
    static M ballot(int up, int down) {
        return up < down ? M(0) : M::C(up+down, down) - M::C(up+down, down-1);
    }
    static M narayana(int n, int peaks) {
        if (!n) return peaks == 0;
        return M::C(n, peaks) * M::C(n, peaks-1) / n;
    }
    static M derange(int n) {
        M d = 1;
        for (int i = 1; i <= n; ++i) d = d * i + (i % 2 ? -1 : 1);
        return d;
    }
    static M fixed_points(int n, int k) {
        return k < 0 || k > n ? M(0) : M::C(n,k) * derange(n-k);
    }
    // k nonnegative parts, each <= cap.
    static M bounded(int sum, int k, int cap) {
        if (!k) return sum == 0;
        if (sum < 0 || 1LL * k * cap < sum) return 0;
        M r = 0;
        for (int j = 0; j <= k && j * (cap + 1LL) <= sum; ++j) {
            M t = M::C(k,j) * M::H(k, sum - j * (cap + 1LL));
            r += j % 2 ? -t : t;
        }
        return r;
    }
    // a[j] counts ways to mark j true events, not ways with >= j events.
    static M exactly(const std::vector<M> &a, int k) {
        M r = 0;
        for (int j = k; j < int(a.size()); ++j) {
            M t = M::C(j,k) * a[j];
            r += (j-k) % 2 ? -t : t;
        }
        return r;
    }
};
} // namespace comb
