#pragma once
#include "fps.hpp"

namespace comb {
template <class M = mint> struct Series {
    using F = FPS<M>;
    // y' = a*y + b, y(0)=c
    static F ode(F a, F b, M c, int n) {
        if (!n) return {};
        F e = a.pre(n-1).integral().exp(n);
        return (e*(F{c}+(b.pre(n)*e.inv(n)).pre(n-1).integral())).pre(n);
    }
    // equation(y,m) returns (H(x,y), partial_y H(x,y)) modulo x^m.
    template <class Equation> static F implicit(M c, int n, Equation equation) {
        F g{c};
        while (g.len() < n) {
            int m = std::min(n,2*g.len());
            auto [h,d] = equation(g,m);
            g = (g-h.pre(m)*d.inv(m)).pre(m);
        }
        return g.pre(n);
    }
    static F bernoulli(int n) {
        F a(n+1);
        for (int i = 0; i <= n; ++i) a[i] = M::ifac(i+1);
        F b = a.inv(n+1);
        for (int i = 0; i <= n; ++i) b[i] *= M::fac(i);
        return b;
    }
    // Labeled simple connected graphs, by vertex count.
    static F connected(int n) {
        F g(n+1);
        M ways = 1, step = 1;
        for (int i = 0; i <= n; ++i) {
            g[i] = ways*M::ifac(i);
            ways *= step; step *= 2;
        }
        F r = g.log(n+1);
        for (int i = 0; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    static F forests(int n) {
        F a(n+1);
        for (int i = 1; i <= n; ++i) a[i] = M(i).pow(i-2)*M::ifac(i);
        F r = a.exp(n+1);
        for (int i = 0; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    // Strong tournaments: split off the unique source SCC.
    static F tournaments(int n) {
        F a(n+1);
        for (int i = 0; i <= n; ++i) a[i] = M(2).pow(1LL*i*(i-1)/2)*M::ifac(i);
        F r = F{1}-a.inv(n+1);
        for (int i = 1; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    // Bipartite graphs without a chosen coloring.
    static F bipartite(int n) {
        F a(n+1);
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= i; ++j)
                a[i] += M(2).pow(1LL*j*(i-j))*M::ifac(j)*M::ifac(i-j);
        F r = (a.log(n+1)*M(2).inv()).exp(n+1);
        for (int i = 0; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
};
} // namespace comb
