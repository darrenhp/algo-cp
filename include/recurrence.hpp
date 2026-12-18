#pragma once
#include "fps.hpp"

namespace comb {
template <class M = mint> struct Recurrence {
    using F = FPS<M>;
    // Shortest relation a[i] = sum c[j-1] a[i-j] consistent with the samples.
    static F infer(const F &a) {
        F p{1}, b{1};
        int l = 0, gap = 1;
        M last = 1;
        for (int i = 0; i < a.len(); ++i) {
            M err = a[i];
            for (int j = 1; j <= l; ++j) err += p[j] * a[i - j];
            if (!err) { ++gap; continue; }
            F old = p;
            p.resize(std::max(p.len(), gap + b.len()));
            M scale = err / last;
            for (int j = 0; j < b.len(); ++j) p[j + gap] -= scale * b[j];
            if (2 * l <= i) {
                b = old; last = err; l = i + 1 - l; gap = 1;
            } else ++gap;
        }
        F c(l);
        for (int j = 0; j < l; ++j) c[j] = -p[j + 1];
        return c;
    }
    // Bostan-Mori: [x^n] p/q
    static M coeff(F p, F q, long long n) {
        assert(n >= 0 && q.at_or_zero(0));
        auto parity = [](const F &a, int bit) {
            F r;
            for (int i = bit; i < a.len(); i += 2) r.push_back(a[i]);
            return r;
        };
        for (; n; n >>= 1) {
            F b = q;
            for (int i = 1; i < b.len(); i += 2) b[i] = -b[i];
            p = parity(p * b, n & 1);
            q = parity(q * b, 0);
        }
        return p.at_or_zero(0) / q[0];
    }
    static M nth(F a, F c, long long n) {
        assert(a.len() >= c.len());
        F q{1};
        for (M x : c) q.push_back(-x);
        return coeff((a.pre(c.len()) * q).pre(c.len()), q, n);
    }
    // Kitamasa: x^n modulo x^d - c[0]x^(d-1) - ... - c[d-1].
    static M kitamasa(const F &a, const F &c, long long n) {
        int d = c.len();
        assert(d > 0 && a.len() >= d && n >= 0);
        auto mul = [&](const F &u, const F &v) {
            F z(2*d-1);
            for (int i = 0; i < d; ++i)
                for (int j = 0; j < d; ++j) z[i+j] += u[i]*v[j];
            for (int i = 2*d-2; i >= d; --i)
                for (int j = 1; j <= d; ++j) z[i-j] += z[i]*c[j-1];
            return z.pre(d);
        };
        F x(d), r(d);
        r[0] = 1;
        if (d == 1) x[0] = c[0];
        else x[1] = 1;
        for (; n; n >>= 1, x = mul(x,x)) if (n&1) r = mul(r,x);
        M ans = 0;
        for (int i = 0; i < d; ++i) ans += a[i]*r[i];
        return ans;
    }
    // sum_j p[j](i) a[i-j] = 0 from i = initial.size().
    static F polynomial(F initial, const std::vector<F> &p, int n) {
        assert(!p.empty() && initial.len()+1 >= int(p.size()));
        for (int i = initial.len(); i < n; ++i) {
            auto eval = [i](const F &f) {
                M r = 0;
                for (int k = f.len()-1; k >= 0; --k) r = r*i + f[k];
                return r;
            };
            M s = 0;
            for (int j = 1; j < int(p.size()); ++j) s -= initial[i-j]*eval(p[j]);
            initial.push_back(s/eval(p[0]));
        }
        return initial.pre(n);
    }
};
} // namespace comb
