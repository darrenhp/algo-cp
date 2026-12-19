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
    // Keep trailing zeroes as precision until trim() is explicitly requested.
    int deg() const {
        int d = len()-1;
        while (d >= 0 && !(*this)[d]) --d;
        return d;
    }
    int ord() const {
        int i = 0;
        while (i < len() && !(*this)[i]) ++i;
        return i;
    }
    void trim() { this->resize(deg()+1); }
    FPS &operator+=(const FPS &b) {
        if(len() < b.len()) this->resize(b.len());
        for (int i = 0; i < b.len(); ++i) (*this)[i] += b[i];
        return *this;
    }
    FPS &operator-=(const FPS &b) {
        if(len() < b.len()) this->resize(b.len());
        for (int i = 0; i < b.len(); ++i) (*this)[i] -= b[i];
        return *this;
    }
    FPS &operator*=(FPS b) {
        *this = NTT<M>::multiply(std::move(*this),std::move(b));
        return *this;
    }
    FPS &operator*=(M c) { for (M &x : *this) x *= c; return *this; }
    FPS &operator/=(M c) { return *this *= c.inv(); }
    FPS &operator<<=(int k) {
        if(k < 0) throw std::invalid_argument("FPS: negative shift");
        this->insert(this->begin(),k,M(0));
        return *this;
    }
    FPS &operator>>=(int k) {
        if(k < 0) throw std::invalid_argument("FPS: negative shift");
        this->erase(this->begin(),this->begin()+std::min(k,len()));
        return *this;
    }
    friend FPS operator+(FPS a, const FPS &b) { a += b; return a; }
    friend FPS operator-(FPS a, const FPS &b) { a -= b; return a; }
    friend FPS operator*(FPS a, M c) { a *= c; return a; }
    friend FPS operator*(M c, FPS a) { a *= c; return a; }
    friend FPS operator/(FPS a, M c) { a /= c; return a; }
    friend FPS operator<<(FPS a, int k) { a <<= k; return a; }
    friend FPS operator>>(FPS a, int k) { a >>= k; return a; }
    friend FPS operator*(FPS a, FPS b) { return NTT<M>::multiply(std::move(a), std::move(b)); }
    FPS mul_pre(const FPS &b, int n) const {
        assert(n >= 0);
        if(!n) return {};
        V r = NTT<M>::multiply(V(this->begin(),this->begin()+std::min(n,len())),
                               V(b.begin(),b.begin()+std::min(n,b.len())));
        r.resize(n);
        return FPS(std::move(r));
    }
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
        if(!n) return {};
        FPS g{1};
        while (g.len() < n) {
            int m = std::min(n, 2 * g.len());
            g = g.mul_pre(FPS{1} + pre(m) - g.log(m),m);
        }
        return g;
    }
    FPS pow(long long k, int n) const {
        assert(k >= 0);
        if(!k) return FPS{1}.pre(n);
        int i = ord();
        if(i == len() || !n || i > (n - 1) / k) return FPS(n);
        int shift = int(i * k), m = n - shift;
        M c = (*this)[i];
        FPS u(this->begin()+i,this->begin()+i+std::min(m,len()-i)); u /= c;
        FPS r = (u.log(m)*M(k)).exp(m)*c.pow(k); r <<= shift;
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
        FPS u(this->begin()+i,this->begin()+std::min(n,len())), g{*c};
        M half = M(2).inv();
        while (g.len() < n - i) {
            int m = std::min(n - i, g.len() * 2);
            g += u.mul_pre(g.inv(m),m);
            g *= half;
        }
        g <<= i/2; g.resize(n);
        return g;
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
private:
    mutable V weights;
public:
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
        if(weights.empty()) {
            F d = eval(tree[1].diff());
            for (M x : d) if(!x) throw std::invalid_argument("interpolate: duplicate points");
            weights = M::batch_inv(d);
        }
        auto combine = [&](auto &&self, int i) -> F {
            if(i >= n) return F{y[i-n]*weights[i-n]};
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
