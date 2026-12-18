#pragma once
#include "modint.hpp"

namespace comb {
template <class M = mint> struct Probability {
    using V = std::vector<M>;
    static V successes(const V &p) {
        V f{1};
        for (M x : p) {
            f.push_back(0);
            for (int i = int(f.size())-1; i; --i) f[i] = f[i]*(1-x)+f[i-1]*x;
            f[0] *= 1-x;
        }
        return f;
    }
    static M mean(const V &p) {
        M r = 0;
        for (int i = 1; i < int(p.size()); ++i) r += i*p[i];
        return r;
    }
    // Expected draws until k distinct types, possibly a blank outcome.
    static M collect(const V &p, int k) {
        int n = int(p.size());
        assert(n < 31 && 0 <= k && k <= n);
        if (!k) return 0;
        int d = n-k+1;
        V sum(1<<n);
        M r = 0;
        for (int s = 1; s < (1<<n); ++s) {
            sum[s] = sum[s&(s-1)]+p[__builtin_ctz(s)];
            int j = __builtin_popcount(s);
            if (j < d) continue;
            M t = M::C(j-1,d-1)/sum[s];
            r += (j-d)%2 ? -t : t;
        }
        return r;
    }
    // Absorbing walk: probability of reaching n before 0, expected exit time.
    static std::pair<M,M> walk(int i, int n, M p) {
        assert(0 <= i && i <= n && n > 0);
        if (i == 0) return {0,0};
        if (i == n) return {1,0};
        if (!p) return {0,i};
        if (p+p == 1) return {M(i)/n,M(i)*(n-i)};
        M r = (1-p)/p;
        M hit = (1-r.pow(i))/(1-r.pow(n));
        return {hit,(n*hit-i)/(p+p-1)};
    }
};
} // namespace comb
