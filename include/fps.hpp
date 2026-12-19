#pragma once
#include "ntt.hpp"
#include <utility>
#include <initializer_list>
#include <stdexcept>

namespace comb {
// Coefficients in ascending order. Precision n means modulo x^n.
template <class M = mint> struct FPS : std::vector<M> {
    using V = std::vector<M>;
    using V::V;
    FPS(V v) : V(std::move(v)) {}
    int len() const { return int(this->size()); }
    M at_or_zero(int i) const { return i >= 0 && i < len() ? (*this)[i] : M(0); }
    M eval(M x) const {
        M y = 0;
        for (auto it = this->rbegin(); it != this->rend(); ++it) y = y*x+*it;
        return y;
    }
    FPS eval(const V &xs) const;
    FPS eval(std::initializer_list<M> xs) const { return eval(V(xs)); }
    static FPS interpolate(const V &xs, const V &ys);
    FPS pre(int n) const {
        assert(n >= 0);
        FPS r(this->begin(), this->begin() + std::min(n, len())); r.resize(n);
        return r;
    }
    FPS rev() const { return FPS(this->rbegin(), this->rend()); }
    void trim() { while (len() && !this->back()) this->pop_back(); }
    friend FPS operator+(FPS a, const FPS &b) {
        if(a.len() < b.len()) a.resize(b.len());
        for (int i = 0; i < b.len(); ++i) a[i] += b[i];
        return a;
    }
    friend FPS operator-(FPS a, const FPS &b) {
        if(a.len() < b.len()) a.resize(b.len());
        for (int i = 0; i < b.len(); ++i) a[i] -= b[i];
        return a;
    }
    friend FPS operator*(FPS a, FPS b) { return NTT<M>::multiply(std::move(a), std::move(b)); }
    FPS mul_pre(const FPS &b, int n) const {
        assert(n >= 0);
        if(!n) return {};
        V r = NTT<M>::multiply(V(this->begin(),this->begin()+std::min(n,len())),
                               V(b.begin(),b.begin()+std::min(n,b.len())));
        r.resize(n);
        return FPS(std::move(r));
    }
    friend FPS operator*(FPS a, M c) { for (M &x : a) x *= c; return a; }
    FPS diff() const {
        FPS r(std::max(0, len() - 1)); for (int i = 1; i < len(); ++i) r[i - 1] = (*this)[i] * i;
        return r;
    }
    FPS integral() const {
        M::reserve(len());
        FPS r(len() + 1); for (int i = 0; i < len(); ++i) r[i + 1] = (*this)[i] / M(i + 1);
        return r;
    }
    FPS inv(int n) const {
        assert(n >= 0 && at_or_zero(0));
        if(!n) return {};
        FPS g{(*this)[0].inv()};
        while (g.len() < n) {
            int k = g.len(), m = std::min(n,2*k);
            if(k < 32 || !NTT<M>::supports(2*k)) {
                g = g.mul_pre(FPS{2}-mul_pre(g,m),m);
                continue;
            }
            // Cyclic wraparound only affects [0,k). Keep the high half
            // of A*g, reuse the spectrum of g for the Newton correction.
            FPS a = pre(m), b = g; a.resize(2*k); b.resize(2*k);
            NTT<M>::transform(a); NTT<M>::transform(b);
            for (int i = 0; i < 2*k; ++i) a[i] *= b[i];
            NTT<M>::transform(a,true);
            std::fill_n(a.begin(),k,M(0));
            NTT<M>::transform(a);
            for (int i = 0; i < 2*k; ++i) a[i] *= b[i];
            NTT<M>::transform(a,true);
            g.reserve(m);
            for (int i = k; i < m; ++i) g.push_back(-a[i]);
        }
        return g;
    }
    FPS log(int n) const {
        assert(at_or_zero(0) == 1);
        if(!n) return {};
        return pre(n).diff().mul_pre(inv(n-1),n-1).integral();
    }
    FPS exp(int n) const {
        assert(!at_or_zero(0));
        FPS g{1};
        while (g.len() < n) {
            int m = std::min(n, 2 * g.len());
            g = g.mul_pre(FPS{1} + pre(m) - g.log(m),m);
        }
        return g.pre(n);
    }
    FPS pow(long long k, int n) const {
        assert(k >= 0);
        if(!k) return FPS{1}.pre(n);
        int i = 0;
        while (i < len() && !(*this)[i]) ++i;
        if(i == len() || !n || i > (n - 1) / k) return FPS(n);
        int shift = int(i * k), m = n - shift;
        M c = (*this)[i];
        FPS u(this->begin() + i, this->end());
        FPS r = ((u * c.inv()).log(m) * M(k)).exp(m) * c.pow(k); r.insert(r.begin(), shift, M(0));
        return r;
    }
    std::optional<FPS> sqrt(int n) const {
        assert(M::mod() != 2);
        int i = 0;
        while (i < n && !at_or_zero(i)) ++i;
        if(i == n) return FPS(n);
        if(i & 1) return std::nullopt;
        auto c = (*this)[i].sqrt();
        if(!c) return std::nullopt;
        FPS u(this->begin() + i, this->end()), g{*c};
        while (g.len() < n - i) {
            int m = std::min(n - i, g.len() * 2);
            g = (g + (u.pre(m) * g.inv(m)).pre(m)) * M(2).inv();
        }
        g.insert(g.begin(), i / 2, M(0));
        return g.pre(n);
    }
    std::pair<FPS, FPS> divmod(FPS d) const {
        FPS a = *this; a.trim(); d.trim();
        assert(d.len());
        int n = a.len() - d.len() + 1;
        if(n <= 0) return {{}, a};
        FPS q = (a.rev().pre(n) * d.rev().inv(n)).pre(n).rev(), r = a - q * d;
        r.trim();
        return {q, r};
    }
    // f(x+c)
    FPS shift(M c) const {
        FPS a(len()), b(len());
        M t = 1;
        for (int i = 0; i < len(); ++i, t *= c) {
            a[len() - 1 - i] = (*this)[i] * M::fac(i);
            b[i] = t * M::ifac(i);
        }
        FPS r = (a * b).pre(len()).rev(); for (int i = 0; i < len(); ++i) r[i] *= M::ifac(i);
        return r;
    }
};
// Reuse the product tree when several polynomials share the same points.
template <class M = mint> struct ProductTree {
    using F = FPS<M>;
    using V = std::vector<M>;
    int n;
    std::vector<F> tree;
    explicit ProductTree(const V &xs) : n(int(xs.size())), tree(2*n) {
        for (int i = 0; i < n; ++i) tree[n+i] = {-xs[i],1};
        for (int i = n-1; i > 0; --i) tree[i] = tree[2*i]*tree[2*i+1];
    }
    F eval(const F &a) const {
        F y(n);
        if(!n) return y;
        // Keep only the current path of remainders, then use Horner near the leaves.
        auto visit = [&](auto &&self, int i, const F &f) -> void {
            if(i >= n) { y[i-n] = f.eval(-tree[i][0]); return; }
            if(f.len() <= 32 || f.len() < tree[i].len()) {
                self(self,2*i,f);
                self(self,2*i+1,f);
            } else {
                F r = f.divmod(tree[i]).second;
                self(self,2*i,r);
                self(self,2*i+1,r);
            }
        };
        visit(visit,1,a);
        return y;
    }
    F interpolate(const V &y) const {
        if(y.size() != std::size_t(n)) throw std::invalid_argument("interpolate: size mismatch");
        if(!n) return {};
        F d = eval(tree[1].diff());
        for (M x : d) if(!x) throw std::invalid_argument("interpolate: duplicate points");
        auto inv = M::batch_inv(d);
        auto combine = [&](auto &&self, int i) -> F {
            if(i >= n) return F{y[i-n]*inv[i-n]};
            return self(self,2*i)*tree[2*i+1]+self(self,2*i+1)*tree[2*i];
        };
        return combine(combine,1).pre(n);
    }
};
template <class M> FPS<M> FPS<M>::eval(const V &xs) const {
    if(len() > 32 && xs.size() > 4) return ProductTree<M>(xs).eval(*this);
    FPS y; y.reserve(xs.size()); for (M x : xs) y.push_back(eval(x));
    return y;
}
template <class M> FPS<M> FPS<M>::interpolate(const V &xs, const V &ys) {
    if(xs.size() != ys.size()) throw std::invalid_argument("interpolate: size mismatch");
    return ProductTree<M>(xs).interpolate(ys);
}
using Poly = FPS<>;
} // namespace comb
