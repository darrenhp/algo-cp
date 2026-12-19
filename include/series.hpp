#pragma once
#include "composition.hpp"

namespace cp {
template <class M = mint> struct Series {
    using F = FPS<M>;
    // y' = a*y + b, y(0)=c
    static F ode(F a, F b, M c, int n) {
        if(!n) return {};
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
        F a(n+1); for (int i = 0; i <= n; ++i) a[i] = M::ifac(i+1);
        F b = a.inv(n+1); for (int i = 0; i <= n; ++i) b[i] *= M::fac(i);
        return b;
    }
    // Counts <-> exponential generating function, both indexed from zero.
    static F egf(F counts) {
        for (int i = 0; i < counts.len(); ++i) counts[i] *= M::ifac(i);
        return counts;
    }
    static F counts(F egf) {
        for (int i = 0; i < egf.len(); ++i) egf[i] *= M::fac(i);
        return egf;
    }
    // Labeled blocks (a bridge counts as a two-vertex block).
    // R = x C'(x), B'(R) = log C'(x).
    static F blocks(int n) {
        if(n < 0 || n >= M::mod()) throw std::invalid_argument("blocks: invalid bound");
        if(n < 2) return F(n+1);
        F d = egf(connected(n)).diff();
        F x = Composition<M>::revert(d<<1,n);
        return counts(Composition<M>::compose(d.log(n),x,n).integral());
    }
    // Labeled simple connected graphs, by vertex count.
    static F connected(int n) {
        F g(n+1);
        M ways = 1, step = 1;
        for (int i = 0; i <= n; ++i) {
            g[i] = ways*M::ifac(i);
            ways *= step; step *= 2;
        }
        return counts(g.log(n+1));
    }
    static F forests(int n) {
        F a(n+1); for (int i = 1; i <= n; ++i) a[i] = M(i).pow(i-2)*M::ifac(i);
        F r = a.exp(n+1); for (int i = 0; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    // Strong tournaments: split off the unique source SCC.
    static F tournaments(int n) {
        F a(n+1); for (int i = 0; i <= n; ++i) a[i] = M(2).pow(1LL*i*(i-1)/2)*M::ifac(i);
        F r = F{1}-a.inv(n+1); for (int i = 1; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
    // Bipartite graphs without a chosen coloring.
    static F bipartite(int n) {
        F a(n+1);
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= i; ++j) a[i] += M(2).pow(1LL*j*(i-j))*M::ifac(j)*M::ifac(i-j);
        F r = (a.log(n+1)*M(2).inv()).exp(n+1);
        for (int i = 0; i <= n; ++i) r[i] *= M::fac(i);
        return r;
    }
};
} // namespace cp
