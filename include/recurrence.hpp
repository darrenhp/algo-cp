#pragma once
#include "fps.hpp"

namespace cp {
template <class M> class LinearRecurrence;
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
            if(!err) { ++gap; continue; }
            F old = p;
            p.resize(std::max(p.len(), gap + b.len()));
            M scale = err / last;
            for (int j = 0; j < b.len(); ++j) p[j + gap] -= scale * b[j];
            if(2 * l <= i) {
                b = old;
                last = err;
                l = i + 1 - l;
                gap = 1;
            } else ++gap;
        }
        F c(l); for (int j = 0; j < l; ++j) c[j] = -p[j + 1];
        return c;
    }
private:
    friend class LinearRecurrence<M>;
    static F reflect(F a) {
        for (int i = 1; i < a.len(); i += 2) a[i] = -a[i];
        return a;
    }
    static F parity(F a, int bit) {
        int n = (a.len()+1-bit)/2;
        for (int i = 0; i < n; ++i) a[i] = a[2*i+bit];
        a.resize(n);
        return a;
    }
    // DIF order pairs w and -w. Q(w)Q(-w) is already sampled at w^2.
    static bool spectral_step(F &p, F &q, int bit) {
        if(std::min(p.len(),q.len()) <= 32 || std::max(p.len(),q.len()) > (1<<29)) return false;
        int lp = p.len()+q.len()-1, lq = q.len(), size = 1;
        while (size < std::max(lp,2*lq-1)) size *= 2;
        if(!NTT<M>::supports(size)) return false;
        p.resize(size); q.resize(size);
        NTT<M>::butterfly(p); NTT<M>::butterfly(q);
        for (int i = 0; i < size; i += 2) {
            p[i] *= q[i+1]; p[i+1] *= q[i];
            q[i/2] = q[i]*q[i+1];
        }
        q.resize(size/2);
        NTT<M>::butterfly(p,true); NTT<M>::butterfly(q,true);
        p.resize(lp); q.resize(lq);
        p = parity(std::move(p),bit);
        return true;
    }
    static F denominator(const F &c) {
        F q(c.len()+1); q[0] = 1;
        for (int i = 0; i < c.len(); ++i) q[i+1] = -c[i];
        return q;
    }
public:
    // Bostan-Mori: [x^n] p/q
    static M coeff(F p, F q, long long n) {
        if(n < 0 || !q.at_or_zero(0)) throw std::invalid_argument("coeff: invalid index or denominator");
        for (; n; n >>= 1) {
            if(spectral_step(p,q,n&1)) continue;
            F b = reflect(q);
            p = parity(std::move(p)*b,n&1);
            q = parity(std::move(q)*std::move(b),0);
        }
        return p.at_or_zero(0)/q[0];
    }
    static M nth(const F &a, const F &c, long long n) {
        if(n < 0 || a.len() < c.len()) throw std::invalid_argument("nth: invalid index or initial terms");
        if(n < c.len()) return a[n];
        F q = denominator(c), p = a.mul_pre(q,c.len());
        return coeff(std::move(p),std::move(q),n);
    }
    // Kitamasa: x^n modulo x^d - c[0]x^(d-1) - ... - c[d-1].
    static M kitamasa(const F &a, const F &c, long long n) {
        int d = c.len();
        if(d <= 0 || a.len() < d || n < 0) throw std::invalid_argument("kitamasa: invalid terms or index");
        auto mul = [&](const F &u, const F &v) {
            F z(2*d-1);
            for (int i = 0; i < d; ++i)
                for (int j = 0; j < d; ++j) z[i+j] += u[i]*v[j];
            for (int i = 2*d-2; i >= d; --i)
                for (int j = 1; j <= d; ++j) z[i-j] += z[i]*c[j-1];
            return z.pre(d);
        };
        F x(d), r(d); r[0] = 1;
        if(d == 1) x[0] = c[0];
        else x[1] = 1;
        for (; n; n >>= 1, x = mul(x,x)) if(n&1) r = mul(r,x);
        M ans = 0;
        for (int i = 0; i < d; ++i) ans += a[i]*r[i];
        return ans;
    }
    // sum_j p[j](i) a[i-j] = 0 from i = initial.size().
    static F polynomial(F initial, const std::vector<F> &p, int n) {
        if(p.empty() || initial.len()+1 < int(p.size()) || n < 0) throw std::invalid_argument("polynomial: invalid recurrence");
        for (int i = initial.len(); i < n; ++i) {
            M s = 0;
            for (int j = 1; j < int(p.size()); ++j) s -= initial[i-j]*p[j].eval(i);
            initial.push_back(s/p[0].eval(i));
        }
        return initial.pre(n);
    }
};

// Many queries on the same sequence. Level i stores Q_i(-x), independent
// of the index bits. The denominator constant remains 1 at every level.
template <class M = mint> class LinearRecurrence {
    using R = Recurrence<M>;
    using F = FPS<M>;
    F initial, c, numerator;
    mutable std::vector<F> reflected;
public:
    LinearRecurrence(const F &a, F coefficients) : c(std::move(coefficients)) {
        if(a.len() < order()) throw std::invalid_argument("LinearRecurrence: missing initial terms");
        initial = a.pre(order());
        if(!order()) return;
        F q = R::denominator(c);
        numerator = initial.mul_pre(q,order());
        reflected.push_back(R::reflect(std::move(q)));
    }
    static LinearRecurrence infer(const F &samples) { return {samples,R::infer(samples)}; }
    int order() const { return c.len(); }
    const F &coefficients() const { return c; }
    M nth(long long n) const {
        if(n < 0) throw std::invalid_argument("nth: negative index");
        if(!order()) return 0;
        if(n < order()) return initial[n];
        F p = numerator;
        for (int i = 0; n; n >>= 1, ++i) {
            if(i == int(reflected.size())) {
                const F &b = reflected.back();
                F q = R::parity(b*R::reflect(b),0);
                reflected.push_back(R::reflect(std::move(q)));
            }
            p = R::parity(std::move(p)*reflected[i],n&1);
        }
        return p[0];
    }
    // Half-open intervals. Prefix sums have denominator (1-x)Q.
    M prefix(long long end) const {
        if(end < 0) throw std::invalid_argument("prefix: negative end");
        return end && order() ? R::coeff(numerator,R::denominator(c)*F{1,-1},end-1) : M(0);
    }
    M sum(long long l, long long r) const {
        if(l < 0 || l > r) throw std::invalid_argument("sum: invalid interval");
        return prefix(r)-prefix(l);
    }
    // Sample x^start (x^step)^i in the characteristic quotient ring.
    F stride(long long start, long long step, int count) const {
        if(start < 0 || step < 0 || count < 0) throw std::invalid_argument("stride: negative parameter");
        F out(count);
        if(!order() || !count) return out;
        F d = R::denominator(c).rev(), x{0,1};
        F a = x.pow_mod(start,d), b = x.pow_mod(step,d);
        for (int i = 0; i < count; ++i) {
            for (int j = 0; j < a.len(); ++j) out[i] += a[j]*initial[j];
            if(i+1 < count) a = (a*b).divmod(d).second;
        }
        return out;
    }
    M kitamasa(long long n) const {
        if(n < 0) throw std::invalid_argument("kitamasa: negative index");
        return order() ? R::kitamasa(initial,c,n) : M(0);
    }
};
} // namespace cp
