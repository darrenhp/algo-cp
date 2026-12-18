#pragma once
#include "modint.hpp"

namespace comb {
template <class M = mint> struct Interpolation {
    // y[i] = f(i), deg f < y.size()
    static M eval(const std::vector<M> &y, M x) {
        int n = int(y.size());
        if (x.val() < n) return y[x.val()];
        std::vector<M> pre(n+1,1);
        for (int i = 0; i < n; ++i) pre[i+1] = pre[i] * (x-i);
        M suffix = 1, r = 0;
        for (int i = n-1; i >= 0; --i) {
            M t = y[i] * pre[i] * suffix * M::ifac(i) * M::ifac(n-1-i);
            r += (n-1-i)%2 ? -t : t;
            suffix *= x-i;
        }
        return r;
    }
    static M power_sum(long long n, int k) {
        assert(k >= 0 && k < M::mod()-1);
        std::vector<M> y(k+2);
        for (int i = 1; i <= k+1; ++i) y[i] = y[i-1] + M(i).pow(k);
        return eval(y,n);
    }
};
} // namespace comb
