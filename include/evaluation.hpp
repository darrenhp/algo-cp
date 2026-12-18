#pragma once
#include "fps.hpp"

namespace comb {
template <class M = mint> struct Evaluation {
    using F = FPS<M>;
    int n;
    std::vector<F> tree;
    explicit Evaluation(const F &x) : n(x.len()), tree(2*n) {
        assert(n);
        for (int i = 0; i < n; ++i) tree[n+i] = {-x[i],1};
        for (int i = n-1; i; --i) tree[i] = tree[i*2]*tree[i*2+1];
    }
    F eval(const F &a) const {
        std::vector<F> r(2*n);
        r[1] = a.divmod(tree[1]).second;
        for (int i = 2; i < 2*n; ++i) r[i] = r[i/2].divmod(tree[i]).second;
        F y(n);
        for (int i = 0; i < n; ++i) y[i] = r[n+i].at_or_zero(0);
        return y;
    }
    F interpolate(const F &y) const {
        assert(y.len() == n);
        F d = eval(tree[1].diff());
        std::vector<F> a(2*n);
        for (int i = 0; i < n; ++i) a[n+i] = {y[i]/d[i]};
        for (int i = n-1; i; --i)
            a[i] = a[i*2]*tree[i*2+1]+a[i*2+1]*tree[i*2];
        return a[1].pre(n);
    }
    // f(a*q^i), i=0..m-1
    static F geometric(F f, M a, M q, int m) {
        int n = f.len();
        if (!m || !n) return F(m);
        if (!q) {
            F y(m,f[0]);
            y[0] = 0;
            for (int i = n-1; i >= 0; --i) y[0] = y[0]*a+f[i];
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
        F c = f.rev()*b, y(m);
        for (int i = 0; i < m; ++i) y[i] = c[n-1+i]*inv[i];
        return y;
    }
    // Convert ordinary coefficients to falling factorial coefficients and back.
    static F basis(const F &a, bool to_falling) {
        int n = a.len();
        if (!n) return {};
        F x(n), b(n), c(n);
        for (int i = 0; i < n; ++i) {
            x[i] = i;
            b[i] = to_falling && i%2 ? -M::ifac(i) : M::ifac(i);
        }
        Evaluation e(x);
        if (to_falling) {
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
