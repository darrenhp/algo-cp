#pragma once
#include "fps.hpp"

namespace comb {
// Compatibility entry point for repeated evaluation and specialized point sets.
template <class M = mint> struct Evaluation : ProductTree<M> {
    using F = FPS<M>;
    using ProductTree<M>::ProductTree;
    explicit Evaluation(std::initializer_list<M> x) : ProductTree<M>(F(x)) {}
    // f(a*q^i), i=0..m-1
    static F geometric(F f, M a, M q, int m) {
        int n = f.len();
        if(!m || !n) return F(m);
        if(!q) {
            F y(m,f[0]); y[0] = f.eval(a);
            return y;
        }
        F b(n+m-1,1), inv(n+m-1,1);
        M t = 1, u = 1, qi = q.inv();
        for (int i = 1; i < b.len(); ++i) {
            b[i] = b[i-1]*t; inv[i] = inv[i-1]*u;
            t *= q; u *= qi;
        }
        t = 1;
        for (int i = 0; i < n; ++i, t *= a) f[i] *= t*inv[i];
        F c = f.rev()*b, y(m); for (int i = 0; i < m; ++i) y[i] = c[n-1+i]*inv[i];
        return y;
    }
    static F to_falling(const F &a) { return basis(a,true); }
    static F to_ordinary(const F &a) { return basis(a,false); }
    // Convert ordinary coefficients to falling factorial coefficients and back.
    static F basis(const F &a, bool to_falling) {
        int n = a.len();
        if(!n) return {};
        F x(n), b(n), c(n);
        for (int i = 0; i < n; ++i) {
            x[i] = i;
            b[i] = to_falling && i%2 ? -M::ifac(i) : M::ifac(i);
        }
        Evaluation e(x);
        if(to_falling) {
            c = e.eval(a);
            for (int i = 0; i < n; ++i) c[i] *= M::ifac(i);
            return (b*c).pre(n);
        }
        c = (a*b).pre(n);
        for (int i = 0; i < n; ++i) c[i] *= M::fac(i);
        return e.interpolate(c);
    }
};
} // namespace comb
