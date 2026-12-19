#ifndef CP_COMB_PROBABILITY_HPP
#define CP_COMB_PROBABILITY_HPP
#include <stdexcept>
#ifndef CP_COMB_MODINT_HPP
#define CP_COMB_MODINT_HPP
#include <algorithm>
#include <cassert>
#include <iostream>
#include <optional>
#include <vector>
#include <stdexcept>
#include <utility>

namespace comb {
namespace detail {
constexpr int add_mod(int a, int b, int p) { return a >= p-b ? a-(p-b) : a+b; }
constexpr int sub_mod(int a, int b, int p) { return a < b ? a+(p-b) : a-b; }

template <class M> std::optional<M> inverse_mod(M value) {
    long long a = value.val(), b = M::mod(), x = 1, y = 0;
    while (b) {
        long long q = a/b;
        a -= q*b; std::swap(a,b);
        x -= q*y; std::swap(x,y);
    }
    if(a != 1) return std::nullopt;
    return M(x);
}
template <class M> M signed_power(M a, long long k) {
    if(k < 0) a = a.inv();
    unsigned long long n = k < 0 ? 0ULL-k : k;
    M r = 1;
    for (; n; n >>= 1, a *= a) if(n&1) r *= a;
    return r;
}
// One inversion of the total product. All entries must be units.
template <class M> std::vector<M> batch_inverse(const std::vector<M> &a) {
    std::vector<M> r(a.size());
    M p = 1;
    for (std::size_t i = 0; i < a.size(); ++i) r[i] = p, p *= a[i];
    p = p.inv();
    for (std::size_t i = a.size(); i--;) r[i] *= p, p *= a[i];
    return r;
}
} // namespace detail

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
    constexpr M &operator+=(M b) { v = detail::add_mod(v,b.v,P); return *this; }
    constexpr M &operator-=(M b) { v = detail::sub_mod(v,b.v,P); return *this; }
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
    std::optional<M> try_inv() const { return detail::inverse_mod(*this); }
    M pow(long long k) const { return detail::signed_power(*this,k); }
    static std::vector<M> batch_inv(const std::vector<M> &a) { return detail::batch_inverse(a); }
    M inv() const {
        if(v && v < int(f.size())) return f[v-1]*g[v];
        return try_inv().value();
    }
    // Prime P, 0 <= l <= r < P. No factorial table growth.
    static std::vector<M> binomial_range(ll n, int l, int r) {
        if(l > r) return {};
        if(n < 0 || l < 0 || r >= P) throw std::invalid_argument("binomial_range: require n >= 0 and 0 <= l <= r < mod");
        std::vector<M> row(r-l+1);
        int a = int(n%P); // Lucas: k has just one base-P digit.
        if(l > a) return row;
        r = std::min(r,a);
        if(a < int(f.size())) {
            for (int k = l; k <= r; ++k) row[k-l] = f[a]*g[k]*g[a-k];
            return row;
        }
        int w = r-l, start = std::min(l,a-r);
        // Store numerator prefixes. Walk back from the last denominator
        // so even a narrow middle interval needs no extra arrays.
        M num = 1, den = 1;
        for (int k = 1; k <= start; ++k) num *= a-k+1, den *= k;
        row[0] = num;
        for (int i = 1; i <= w; ++i) {
            row[i] = row[i-1]*(a-start-i+1);
            den *= start+i;
        }
        M inv = den.inv();
        for (int i = w; i > 0; --i) row[i] *= inv, inv *= start+i;
        row[0] *= inv;
        if(start != l) std::reverse(row.begin(),row.begin()+w+1);
        return row;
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
        if(n < 0 || n >= P) throw std::out_of_range("factorial: require 0 <= n < mod");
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
    // Huge n, small k. Reuse cached factorials without growing the tables.
    static M C_large(ll n, ll k) {
        if(k < 0 || k > n) return 0;
        k = std::min(k, n - k);
        if(k >= P) throw std::out_of_range("C_large: use Lucas when both sides reach mod");
        int a = int(n%P);
        if(k > a) return 0;
        if(a < int(f.size())) return f[a]*g[k]*g[a-k];
        int j = std::min(int(k),a-int(k));
        if(j < int(g.size())) return falling(a,j)*g[j];
        M num = 1, den = 1;
        for (int i = 1; i <= j; ++i) num *= a-i+1, den *= i;
        return num/den;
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

namespace comb {
template <class M = mint> struct Probability {
    using V = std::vector<M>;
    static V successes(const V &p) {
        V f{1};
        for (M x : p) {
            f.push_back(0);
            for (int i = int(f.size())-1; i; --i) f[i] = f[i]*(1-x)+f[i-1]*x;
            f[0] *= 1-x;
        }
        return f;
    }
    static M mean(const V &p) {
        M r = 0;
        for (int i = 1; i < int(p.size()); ++i) r += i*p[i];
        return r;
    }
    // Expected draws until k distinct types, possibly a blank outcome.
    static M collect(const V &p, int k) {
        int n = int(p.size());
        assert(n < 31 && 0 <= k && k <= n);
        if(!k) return 0;
        int d = n-k+1;
        V sum(1<<n);
        M r = 0;
        for (int s = 1; s < (1<<n); ++s) {
            sum[s] = sum[s&(s-1)]+p[__builtin_ctz(s)];
            if(int j = __builtin_popcount(s); j >= d) {
                M t = M::C(j-1,d-1)/sum[s];
                r += (j-d)%2 ? -t : t;
            }
        }
        return r;
    }
    // Absorbing walk: probability of reaching n before 0, expected exit time.
    static std::pair<M,M> walk(int i, int n, M p) {
        assert(0 <= i && i <= n && n > 0);
        if(i == 0) return {0,0};
        if(i == n) return {1,0};
        if(!p) return {0,i};
        if(p+p == 1) return {M(i)/n,M(i)*(n-i)};
        M r = (1-p)/p;
        M hit = (1-r.pow(i))/(1-r.pow(n));
        return {hit,(n*hit-i)/(p+p-1)};
    }
    static M moment(const V &p, int k) {
        assert(k >= 0);
        M r = 0;
        for (int i = 0; i < int(p.size()); ++i) r += p[i]*M(i).pow(k);
        return r;
    }
    static M variance(const V &p) {
        M m = mean(p);
        return moment(p,2)-m*m;
    }
    // Q contains only transitions between transient states. Missing mass exits.
    // Return E[T^k] for k=0..order. Invert I-Q once.
    static std::vector<V> exit_moments(std::vector<V> q, int order) {
        int n = int(q.size());
        assert(order >= 0 && order < M::mod());
        std::vector<V> inv(n,V(n)), f(order+1,V(n));
        for (int i = 0; i < n; ++i) {
            if(int(q[i].size()) != n) throw std::invalid_argument("expected square Q");
            for (int j = 0; j < n; ++j) q[i][j] = M(i==j)-q[i][j];
            inv[i][i] = f[0][i] = 1;
        }
        for (int i = 0; i < n; ++i) {
            int p = i;
            while (p < n && !q[p][i]) ++p;
            if(p == n) throw std::domain_error("singular I-Q");
            q[i].swap(q[p]); inv[i].swap(inv[p]);
            M t = q[i][i].inv();
            for (int j = 0; j < n; ++j) q[i][j] *= t, inv[i][j] *= t;
            for (int j = 0; j < n; ++j) if(i != j) {
                M v = q[j][i];
                for (int l = 0; l < n; ++l) {
                    q[j][l] -= v*q[i][l];
                    inv[j][l] -= v*inv[i][l];
                }
            }
        }
        // Q f[k] = f[k] - rhs[k].
        std::vector<V> rhs(order+1,V(n,1));
        for (int k = 1; k <= order; ++k) {
            for (int j = 1; j < k; ++j) {
                M c = M::C(k,j);
                for (int i = 0; i < n; ++i) rhs[k][i] += c*(f[j][i]-rhs[j][i]);
            }
            for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) f[k][i] += inv[i][j]*rhs[k][j];
        }
        return f;
    }
};
} // namespace comb
#endif
