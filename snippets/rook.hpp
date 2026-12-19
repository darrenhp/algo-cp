#ifndef CP_COMB_ROOK_HPP
#define CP_COMB_ROOK_HPP
#ifndef CP_COMB_MODINT_HPP
#define CP_COMB_MODINT_HPP
#include <algorithm>
#include <cassert>
#include <iostream>
#include <optional>
#include <vector>

namespace comb {
// Arithmetic works for any modulus. Combinatorics, sqrt and primitive_root require prime P.
template <int P = 998244353> class ModInt {
    static_assert(P > 1);
    using M = ModInt;
    using ll = long long;
    int v = 0;
    inline static std::vector<M> f, g;
public:
    static constexpr int mod() { return P; }
    constexpr ModInt() = default;
    constexpr ModInt(ll x) : v(int(x % P)) { if(v < 0) v += P; }
    constexpr int val() const { return v; }
    explicit constexpr operator bool() const { return v != 0; }
    constexpr M operator-() const { return v ? P - v : 0; }
    constexpr M &operator+=(M b) {
        v = v >= P - b.v ? v - (P - b.v) : v + b.v;
        return *this;
    }
    constexpr M &operator-=(M b) {
        if((v -= b.v) < 0) v += P;
        return *this;
    }
    constexpr M &operator*=(M b) { v = ll(v) * b.v % P; return *this; }
    M &operator/=(M b) { return *this *= b.inv(); }
    friend constexpr M operator+(M a, M b) { return a += b; }
    friend constexpr M operator-(M a, M b) { return a -= b; }
    friend constexpr M operator*(M a, M b) { return a *= b; }
    friend M operator/(M a, M b) { return a /= b; }
    friend constexpr bool operator==(M a, M b) { return a.v == b.v; }
    friend constexpr bool operator!=(M a, M b) { return !(a == b); }
    friend constexpr bool operator<(M a, M b) { return a.v < b.v; }
    friend std::ostream &operator<<(std::ostream &s, M a) { return s << a.v; }
    friend std::istream &operator>>(std::istream &s, M &a) {
        ll x;
        if(s >> x) a = x;
        return s;
    }
    std::optional<M> try_inv() const {
        ll a = v, b = P, x = 1, y = 0;
        while (b) {
            ll q = a / b;
            a -= q * b; std::swap(a, b);
            x -= q * y; std::swap(x, y);
        }
        if(a != 1) return std::nullopt;
        return M(x);
    }
    // One inversion of the total product. All entries must be units.
    static std::vector<M> batch_inv(const std::vector<M> &a) {
        std::vector<M> r(a.size());
        M p = 1;
        for (std::size_t i = 0; i < a.size(); ++i) r[i] = p, p *= a[i];
        p = p.inv();
        for (std::size_t i = a.size(); i--;) r[i] *= p, p *= a[i];
        return r;
    }
    // C(n,l),...,C(n,r), including zero padding past n. Prime P, r < P.
    static std::vector<M> binomial_range(ll n, int l, int r) {
        if(l > r) return {};
        assert(n >= 0 && l >= 0 && r < P);
        std::vector<M> row(r-l+1);
        if(l <= n) {
            reserve(r);
            row[0] = C_large(n,l);
            for (int k = l; k < r && k < n; ++k) row[k+1-l] = row[k-l]*(n-k)/(k+1);
        }
        return row;
    }
    M inv() const {
        if(v && v < int(f.size())) return f[v - 1] * g[v];
        return try_inv().value();
    }
    M pow(ll k) const {
        M a = k < 0 ? inv() : *this, r = 1;
        unsigned long long n = k < 0 ? 0ULL - k : k;
        for (; n; n >>= 1, a *= a) if(n & 1) r *= a;
        return r;
    }
    // Tonelli-Shanks. Return the smaller root, if it exists.
    std::optional<M> sqrt() const {
        if(!v || P == 2) return *this;
        if(pow((P - 1) / 2) != 1) return std::nullopt;
        int q = P - 1, s = 0, z = 2;
        while (!(q & 1)) q >>= 1, ++s;
        while (M(z).pow((P - 1) / 2) == 1) ++z;
        M c = M(z).pow(q), t = pow(q), r = pow((q + 1) / 2);
        while (t != 1) {
            M u = t;
            int i = 0;
            while (u != 1) u *= u, ++i;
            M b = c.pow(1LL << (s - i - 1));
            r *= b; c = b * b; t *= c; s = i;
        }
        return std::min(r, -r);
    }
    static M primitive_root() {
        static const M root = [] {
            int n = P - 1;
            std::vector<int> primes;
            for (int i = 2; i <= n / i; ++i) if(n % i == 0) {
                primes.push_back(i);
                while (n % i == 0) n /= i;
            }
            if(n > 1) primes.push_back(n);
            for (int a = 1; ; ++a) {
                bool ok = true;
                for (int p : primes) if(M(a).pow((P - 1) / p) == 1) ok = false;
                if(ok) return M(a);
            }
        }();
        return root;
    }
    // Cache up to n inclusive. Each specialization owns its tables.
    static void reserve(int n) {
        assert(0 <= n && n < P);
        if(f.empty()) f = g = {1};
        int l = int(f.size());
        if(n < l) return;
        n = int(std::min<ll>(P - 1, std::max<ll>(n, 2LL * l - 1)));
        f.resize(n + 1); g.resize(n + 1);
        for (int i = l; i <= n; ++i) f[i] = f[i - 1] * i;
        g[n] = f[n].try_inv().value();
        for (int i = n; i > l; --i) g[i - 1] = g[i] * i;
    }
    static M fac(int n) { reserve(n); return f[n]; }
    static M ifac(int n) { reserve(n); return g[n]; }
    static M perm(int n, int k) {
        if(k < 0 || k > n) return 0;
        reserve(n);
        return f[n] * g[n - k];
    }
    static M C(int n, int k) {
        if(k < 0 || k > n) return 0;
        reserve(n);
        return f[n] * g[k] * g[n - k];
    }
    static M H(int n, int k) {
        if(n <= 0) return n == 0 && k == 0;
        return k < 0 ? M(0) : C(n - 1 + k, k);
    }
    // Huge n, small k. Cache only min(k,n-k).
    static M C_large(ll n, ll k) {
        if(k < 0 || k > n) return 0;
        k = std::min(k, n - k);
        assert(k < P);
        M r = ifac(int(k));
        for (ll i = 0; i < k; ++i) r *= n - i;
        return r;
    }
    static M lucas(ll n, ll k) {
        if(k < 0 || k > n) return 0;
        M r = 1;
        for (; k; k /= P, n /= P) {
            if(k % P > n % P) return 0;
            r *= C(n % P, k % P);
        }
        return r;
    }
    static M multinomial(const std::vector<int> &counts) {
        M r = 1;
        int n = 0;
        for (int c : counts) {
            assert(c >= 0 && c < P - n);
            n += c;
            r *= C(n, c);
        }
        return r;
    }
    // Generalized upper argument in F_P. Distinct from C(-1,k)=0.
    static M generalized(M x, int k) {
        if(k < 0) return 0;
        assert(k < P);
        M r = ifac(k);
        for (int i = 0; i < k; ++i) r *= x-i;
        return r;
    }
    static std::vector<M> binomial_series(M x, int n) {
        assert(0 <= n && n <= P);
        if(!n) return {};
        reserve(n-1);
        std::vector<M> a(n,1); for (int i = 1; i < n; ++i) a[i] = a[i-1]*(x-(i-1))/M(i);
        return a;
    }
    static M falling(M x, int k) {
        assert(k >= 0);
        M r = 1;
        for (int i = 0; i < k; ++i) r *= x-i;
        return r;
    }
};
using mint = ModInt<>;
} // namespace comb
#endif
#include <stdexcept>
#include <utility>

namespace comb {
// Row i encodes forbidden columns as set bits. Build once for all hit counts.
template <class M = mint> class RookBoard {
    using V = std::vector<M>;
    V r, exact;
public:
    explicit RookBoard(const std::vector<unsigned> &board) {
        int n = int(board.size());
        if(n >= 31) throw std::length_error("rook board too large");
        int size = 1<<n;
        V f(size); f[0] = 1; r.resize(n+1);
        for (unsigned row : board) {
            if(row >= unsigned(size)) throw std::invalid_argument("column outside board");
            for (int s = size-1; s >= 0; --s) if(f[s])
                for (unsigned u = row & ~unsigned(s); u; u &= u-1) f[s|(u&-u)] += f[s];
        }
        for (int s = 0; s < size; ++s) r[__builtin_popcount(s)] += f[s];
        // B(x) = sum_j r[j] (n-j)! (x-1)^j. Horner needs no inverses.
        exact.resize(n+1);
        M fac = 1;
        for (int j = n; j >= 0; --j) {
            for (int k = n-j; k > 0; --k) exact[k] = exact[k-1]-exact[k];
            exact[0] = r[j]*fac-exact[0];
            fac *= n-j+1;
        }
    }
    const V &rooks() const & { return r; }
    V rooks() && { return std::move(r); }
    const V &distribution() const & { return exact; }
    V distribution() && { return std::move(exact); }
    M hits(int k = 0) const { return k < 0 || k >= int(exact.size()) ? M(0) : exact[k]; }
};
} // namespace comb
#endif
