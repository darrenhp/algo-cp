#pragma once
#include "modint.hpp"
#include <numeric>

namespace comb {
template <class M = mint> struct Burnside {
    // Number of colorings of a cycle up to rotation, optionally reflection.
    static M necklaces(int n, M colors, bool reflect = false) {
        assert(n > 0);
        M s = 0;
        for (int i = 0; i < n; ++i) s += colors.pow(std::gcd(n,i));
        if (!reflect) return s / n;
        if (n % 2) s += n * colors.pow(n/2+1);
        else s += (n/2) * (colors.pow(n/2) + colors.pow(n/2+1));
        return s / n / 2;
    }
    // Fixed inventory: exactly k black beads on an n-cycle.
    static M binary(int n, int k) {
        assert(n > 0 && k >= 0 && k <= n);
        M r = 0;
        for (int i = 0; i < n; ++i) {
            int d = std::gcd(n,i), len = n/d;
            if (k%len == 0) r += M::C(d,k/len);
        }
        return r/n;
    }
    // Unlabeled simple graphs via cycle types of vertex permutations.
    static M graphs(int n) {
        assert(0 <= n && n < M::mod());
        M r = 0;
        std::vector<int> parts;
        auto dfs = [&](auto &&self, int rem, int lo, int rep, M w, long long orbits) -> void {
            if (!rem) { r += w*M(2).pow(orbits); return; }
            for (int d = lo; d <= rem; ++d) {
                int cnt = d == lo ? rep+1 : 1;
                long long extra = d/2;
                for (int t : parts) extra += std::gcd(t,d);
                parts.push_back(d);
                self(self,rem-d,d,cnt,w/M(d)/M(cnt),orbits+extra);
                parts.pop_back();
            }
        };
        dfs(dfs,n,1,0,1,0);
        return r;
    }
};
} // namespace comb
