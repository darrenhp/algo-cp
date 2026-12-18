#pragma once
#include "fps.hpp"

namespace comb {
template <class M = mint> struct Sequences {
    using F = FPS<M>;
    static F stirling2(int n) {
        F a(n + 1), b(n + 1);
        for (int i = 0; i <= n; ++i) {
            a[i] = M(i).pow(n) * M::ifac(i);
            b[i] = i % 2 ? -M::ifac(i) : M::ifac(i);
        }
        return (a * b).pre(n + 1);
    }
    // Unsigned first kind: rising factorial.
    static F stirling1(int n) {
        if (!n) return {1};
        if (n % 2) return stirling1(n - 1) * F{n - 1, 1};
        F a = stirling1(n / 2);
        return a * a.shift(n / 2);
    }
    static F bell(int n) {
        F a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = M::ifac(i);
        F r = a.exp(n + 1);
        for (int i = 1; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    static F partitions(int n) {
        F a(n + 1);
        a[0] = 1;
        for (long long i = 1; i * (3 * i - 1) / 2 <= n; ++i)
            for (int s : {-1, 1}) {
                long long j = i * (3 * i + s) / 2;
                if (j <= n) a[j] = i % 2 ? -1 : 1;
            }
        return a.inv(n + 1);
    }
};
} // namespace comb
