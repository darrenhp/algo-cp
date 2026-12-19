#pragma once
#include "ntt.hpp"
#include <utility>
#include <tuple>
#include <initializer_list>
#include <stdexcept>

namespace cp {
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
        if(n < 0) throw std::invalid_argument("FPS: negative precision");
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
        if(n < 0) throw std::invalid_argument("FPS: negative precision");
        if(!n) return {};
        V r = NTT<M>::multiply(V(this->begin(),this->begin()+std::min(n,len())),
                               V(b.begin(),b.begin()+std::min(n,b.len())));
        r.resize(n);
        return FPS(std::move(r));
    }
    // Balanced multiplication modulo x^n, empty product = 1.
    static FPS product(std::vector<FPS> factors, int n) {
        if(n < 0) throw std::invalid_argument("product: negative precision");
        if(factors.empty()) return FPS{1}.pre(n);
        for (auto &f : factors) if(f.len() > n) f.resize(n);
        for (int h = 1; h < int(factors.size()); h *= 2)
            for (int i = 0; i+h < int(factors.size()); i += 2*h) {
                auto &f = factors[i]; f *= std::move(factors[i+h]);
                if(f.len() > n) f.resize(n);
            }
        factors[0].resize(n);
        return std::move(factors[0]);
    }
    using Sparse = std::vector<std::pair<int,M>>;
    FPS mul_sparse(const Sparse &terms, int n) const {
        if(n < 0) throw std::invalid_argument("negative precision");
        FPS r(n);
        for (auto [j,c] : terms) {
            if(j < 0) throw std::invalid_argument("negative degree");
            for (int i = 0; i < std::min(len(),n-j); ++i) r[i+j] += c*(*this)[i];
        }
        return r;
    }
    FPS div_sparse(const Sparse &terms, int n) const {
        FPS r = pre(n);
        M c = 0;
        for (auto [j,x] : terms) {
            if(j < 0) throw std::invalid_argument("negative degree");
            if(!j) c += x;
        }
        c = c.inv();
        for (int i = 0; i < n; ++i) {
            for (auto [j,x] : terms) if(j && j <= i) r[i] -= x*r[i-j];
            r[i] *= c;
        }
        return r;
    }
    FPS diff() const {
        FPS r(std::max(0, len() - 1));
        for (int i = 1; i < len(); ++i) r[i - 1] = (*this)[i] * i;
        return r;
    }
    FPS integral() const {
        M::reserve(len());
        FPS r(len() + 1);
        for (int i = 0; i < len(); ++i) r[i + 1] = (*this)[i] / M(i + 1);
        return r;
    }
    FPS inv(int n) const {
        if(n < 0 || !at_or_zero(0)) throw std::invalid_argument("FPS: inv: require nonzero constant");
        if(!n) return {};
        FPS g{(*this)[0].inv()}, a, b;
        while (g.len() < n) {
            int k = g.len(), m = std::min(n,2*k);
            if(k < 32 || !NTT<M>::supports(2*k)) {
                g = g.mul_pre(FPS{2}-mul_pre(g,m),m);
                continue;
            }
            // Cyclic wraparound only affects [0,k). Keep the high half
            // of A*g, reuse the spectrum of g for the Newton correction.
            if(k == 32) {
                int cap = 2*k;
                while (cap < n && cap < (1<<29) && NTT<M>::supports(2*cap)) cap *= 2;
                a.reserve(cap); b.reserve(cap); g.reserve(std::min(n,cap));
            }
            a.assign(this->begin(),this->begin()+std::min(m,len())); a.resize(2*k);
            b.assign(g.begin(),g.end()); b.resize(2*k);
            NTT<M>::butterfly(a); NTT<M>::butterfly(b);
            for (int i = 0; i < 2*k; ++i) a[i] *= b[i];
            NTT<M>::butterfly(a,true);
            std::fill_n(a.begin(),k,M(0));
            NTT<M>::butterfly(a);
            for (int i = 0; i < 2*k; ++i) a[i] *= b[i];
            NTT<M>::butterfly(a,true);
            for (int i = k; i < m; ++i) g.push_back(-a[i]);
        }
        return g;
    }
    FPS log(int n) const {
        if(n < 0 || n > M::mod() || at_or_zero(0) != 1) throw std::invalid_argument("FPS: log: require constant one and valid precision");
        if(!n) return {};
        return pre(n).diff().mul_pre(inv(n-1),n-1).integral();
    }
private:
    // G' = F'G (exp) or FG' = alpha F'G (power). After normalization
    // each nonzero term j contributes (weight - i*scale)*G[i-j].
    template <bool Exp> FPS sparse_series(int n, M alpha, M constant) const {
        if(n > M::mod()) return {};
        struct Term { int j; M weight, scale; };
        std::vector<Term> terms;
        M unit = Exp ? M(1) : (*this)[0].inv();
        for (int j = 1; j < std::min(n,len()); ++j) if((*this)[j]) {
            if(terms.size() == 16) return {};
            M v = (*this)[j]*unit;
            terms.push_back({j,(alpha+1)*j*v,Exp ? M(0) : v});
        }
        FPS g(n); g[0] = constant;
        if(terms.empty()) return g;
        M::reserve(n-1);
        for (int i = 1; i < n; ++i) {
            M t = 0;
            for (auto &e : terms) {
                if(e.j > i) break;
                if constexpr (Exp) t += e.weight*g[i-e.j];
                else t += (e.weight-i*e.scale)*g[i-e.j];
            }
            g[i] = t/M(i);
        }
        return g;
    }
public:
    FPS exp(int n) const {
        if(n < 0 || n > M::mod() || at_or_zero(0)) throw std::invalid_argument("FPS: exp: require zero constant and valid precision");
        if(!n) return {};
        FPS g = sparse_series<true>(n,0,1);
        if(!g.empty()) return g;
        M::reserve(n-1);
        g = {1};
        while (g.len() < n) {
            int k = g.len(), m = std::min(n,2*k), h = m-k;
            // G*F'-G' starts at k-1, beyond the degree of G'. Only
            // h coefficients of 1/G are needed to recover F-log G.
            FPS error = NTT<M>::middle_product(g,pre(m).diff());
            error = error.mul_pre(g.inv(h),h);
            for (int j = 0; j < h; ++j) error[j] /= M(k+j);
            FPS high = g.mul_pre(error,h);
            g.insert(g.end(),high.begin(),high.end());
        }
        return g;
    }
    FPS pow(long long k, int n) const {
        if(k < 0 || n < 0) throw std::invalid_argument("FPS: pow: negative exponent or precision");
        if(!k) return FPS{1}.pre(n);
        int i = ord();
        if(i == len() || !n || i > (n - 1) / k) return FPS(n);
        int shift = int(i * k), m = n - shift;
        M c = (*this)[i];
        FPS u(this->begin()+i,this->begin()+i+std::min(m,len()-i));
        M lead = c.pow(k);
        FPS r = u.template sparse_series<false>(m,M(k),lead);
        if(r.empty()) r = ((u/c).log(m)*M(k)).exp(m)*lead;
        r <<= shift;
        return r;
    }
    std::optional<FPS> sqrt(int n) const {
        if(n < 0 || M::mod() == 2) throw std::invalid_argument("FPS: sqrt: invalid precision or characteristic");
        int i = 0;
        while (i < n && !at_or_zero(i)) ++i;
        if(i == n) return FPS(n);
        if(i & 1) return std::nullopt;
        auto c = (*this)[i].sqrt();
        if(!c) return std::nullopt;
        FPS u(this->begin()+i,this->begin()+std::min(n,len()));
        M half = M(2).inv();
        FPS g = u.template sparse_series<false>(n-i,half,*c);
        if(g.empty()) g = {*c};
        while (g.len() < n-i) {
            int k = g.len(), h = std::min(k,n-i-k);
            // (U-G^2)/(2G) starts at degree k.
            FPS residual = g*g;
            for (int j = 0; j < h; ++j) residual[j] = (u.at_or_zero(k+j)-residual.at_or_zero(k+j))*half;
            FPS high = residual.mul_pre(g.inv(h),h);
            g.insert(g.end(),high.begin(),high.end());
        }
        g <<= i/2; g.resize(n);
        return g;
    }
    std::pair<FPS, FPS> divmod(FPS d) const {
        FPS a = *this; a.trim(); d.trim();
        if(!d.len()) throw std::invalid_argument("divmod: zero polynomial");
        int n = a.len() - d.len() + 1;
        if(n <= 0) return {{}, a};
        // Euclid typically removes only one or two leading terms.
        if(std::min(n,d.len()) <= 24) {
            FPS q(n); M inv = d.back().inv();
            for (int i = n-1; i >= 0; --i) {
                q[i] = a[i+d.len()-1]*inv;
                if(q[i]) for (int j = 0; j < d.len(); ++j) a[i+j] -= q[i]*d[j];
            }
            a.trim();
            return {std::move(q),std::move(a)};
        }
        FPS q = a.rev().mul_pre(d.rev().inv(n),n).rev(), r = a - q * d;
        r.trim();
        return {q, r};
    }
private:
    // Rows represent two consecutive remainders in the original basis.
    struct Reduction {
        FPS x{1}, y, u, v{1};
        void step(const FPS &q) {
            x -= q*u; y -= q*v;
            x.swap(u); y.swap(v);
        }
        std::pair<FPS,FPS> apply(const FPS &a, const FPS &b) const {
            FPS c = x*a+y*b, d = u*a+v*b;
            c.trim(); d.trim();
            return {std::move(c),std::move(d)};
        }
        Reduction operator*(const Reduction &b) const {
            return {x*b.x+y*b.u, x*b.y+y*b.v, u*b.x+v*b.u, u*b.y+v*b.v};
        }
    };
    // Trimmed inputs, deg a > deg b. Stop at the first pair with
    // deg c >= m > deg d, where m = ceil(deg a / 2).
    static Reduction half_gcd(const FPS &a, const FPS &b) {
        int m = a.len()/2;
        if(b.len() <= m) return {};
        if(m <= 64) {
            Reduction r;
            FPS c = a, d = b;
            while (d.len() > m) {
                auto [q,t] = c.divmod(d);
                r.step(q);
                c = std::move(d); d = std::move(t);
            }
            return r;
        }
        Reduction r = half_gcd(a>>m,b>>m);
        auto [c,d] = r.apply(a,b);
        if(d.len() <= m) return r;
        auto [q,t] = c.divmod(d);
        r.step(q);
        if(t.len() <= m) return r;
        // Shift so halving deg(d)-shift lands exactly at m-shift.
        int shift = 2*m-(d.len()-1);
        return half_gcd(d>>shift,t>>shift)*r;
    }
    template <bool Extended> static std::tuple<FPS,FPS,FPS> euclid(FPS a, FPS b) {
        a.trim(); b.trim();
        // Finish the smaller problem first. Lift just its final Bezout
        // row, instead of updating two long rows at every small division.
        Reduction basis;
        constexpr int cutoff = Extended ? 1024 : 8192;
        if(!b.empty() && std::max(a.len(),b.len()) > cutoff) {
            if(a.len() > b.len() && b.len() > a.len()/2) {
                basis = half_gcd(a,b);
                std::tie(a,b) = basis.apply(a,b);
            }
            if(!b.empty()) {
                auto [q,t] = a.divmod(b);
                if constexpr (Extended) basis.step(q);
                a = std::move(b); b = std::move(t);
            }
            auto [g,x,y] = euclid<Extended>(std::move(a),std::move(b));
            if constexpr (Extended) {
                FPS u = x*basis.x+y*basis.u, v = x*basis.y+y*basis.v;
                u.trim(); v.trim();
                return {std::move(g),std::move(u),std::move(v)};
            }
            return {std::move(g),{},{}};
        }
        while (!b.empty()) {
            auto [q,r] = a.divmod(b);
            if constexpr (Extended) basis.step(q);
            a = std::move(b); b = std::move(r);
        }
        if(a.empty()) return {};
        M scale = a.back().inv(); a *= scale;
        if constexpr (Extended) {
            basis.x.trim(); basis.y.trim();
            basis.x *= scale; basis.y *= scale;
        }
        return {std::move(a),std::move(basis.x),std::move(basis.y)};
    }
public:
    // Field coefficients. The gcd is monic, and gcd(0,0) is empty.
    FPS gcd(FPS b) const { return std::get<0>(euclid<false>(*this,std::move(b))); }
    std::tuple<FPS,FPS,FPS> xgcd(FPS b) const { return euclid<true>(*this,std::move(b)); }
    FPS pow_mod(long long k, const FPS &d) const {
        if(k < 0 || d.deg() < 1) throw std::invalid_argument("pow_mod: invalid exponent or divisor");
        FPS r{1}, a = divmod(d).second;
        for (; k; k >>= 1) {
            if(k&1) r = (r*a).divmod(d).second;
            if(k > 1) a = (a*a).divmod(d).second;
        }
        return r;
    }
    std::optional<FPS> inv_mod(const FPS &d) const {
        if(d.deg() < 1) throw std::invalid_argument("inv_mod: positive degree required");
        auto [g,x,y] = xgcd(d);
        if(g.deg() != 0) return std::nullopt;
        return x.divmod(d).second;
    }
    // [d-1/d] Pade approximant from exactly 2d coefficients, Q(0)=1.
    std::optional<std::pair<FPS,FPS>> pade() const {
        if(!len() || len()%2) throw std::invalid_argument("pade: expected 2d coefficients, d > 0");
        FPS a(len()+1), b = *this; a.back() = 1; b.trim();
        Reduction r = half_gcd(a,b);
        FPS q = std::move(r.v); q.trim();
        if(!q.at_or_zero(0)) return std::nullopt;
        q /= q[0];
        FPS p = b.mul_pre(q,len()/2); p.trim();
        return std::make_pair(std::move(p),std::move(q));
    }
    // f(x+c)
    FPS shift(M c) const {
        FPS a(len()), b(len());
        M t = 1;
        for (int i = 0; i < len(); ++i, t *= c) {
            a[len() - 1 - i] = (*this)[i] * M::fac(i);
            b[i] = t * M::ifac(i);
        }
        FPS r = (a * b).pre(len()).rev();
        for (int i = 0; i < len(); ++i) r[i] *= M::ifac(i);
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
            if(i >= n) {
                y[i-n] = f.eval(-tree[i][0]);
                return;
            }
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
} // namespace cp
