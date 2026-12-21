#ifndef CP_COMB_PRIME_POWER_HPP
#define CP_COMB_PRIME_POWER_HPP
#include <cassert>
#include <vector>
#include <tuple>
#include <limits>
#ifndef CP_COMB_MODINT_HPP
#define CP_COMB_MODINT_HPP
#include <algorithm>
#include <cassert>
#include <iostream>
#include <optional>
#include <vector>
#include <stdexcept>
#include <utility>
#include <string_view>
#include <concepts>
#include <ranges>
#include <limits>

namespace cp {
namespace detail {
template <class M> M parse_decimal(std::string_view s) {
    bool minus = !s.empty() && s.front() == '-';
    if(minus || (!s.empty() && s.front() == '+')) s.remove_prefix(1);
    if(s.empty()) throw std::invalid_argument("missing digits");
    M r = 0;
    for (char c : s) {
        if(c < '0' || c > '9') throw std::invalid_argument("invalid decimal");
        r = r*10+(c-'0');
    }
    return minus ? -r : r;
}
constexpr bool prime(int p) {
    for (int i = 2; i <= p/i; ++i) if(p%i == 0) return false;
    return p >= 2;
}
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
    auto pairs = std::views::zip(r,a);
    for (auto &&[out,x] : pairs) {
        out = p;
        p *= x;
    }
    p = p.inv();
    for (auto &&[out,x] : pairs | std::views::reverse) {
        out *= p;
        p *= x;
    }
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
    template <std::unsigned_integral T> requires (sizeof(T) >= 8)
    constexpr ModInt(T x) : v(int(x%P)) {}
    static M decimal(std::string_view s) { return detail::parse_decimal<M>(s); }
    static constexpr bool is_prime() { return detail::prime(P); }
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
        // Only mirror the valid prefix. Entries beyond n % P stay zero.
        if(start != l) std::ranges::reverse(row | std::views::take(w+1));
        return row;
    }
    // Tonelli-Shanks. Return the smaller root, if it exists.
    std::optional<M> sqrt() const {
        if constexpr (!is_prime()) throw std::invalid_argument("sqrt: prime modulus required");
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
        if constexpr (!is_prime()) throw std::invalid_argument("primitive_root: prime modulus required");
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
        if constexpr (!is_prime()) throw std::invalid_argument("factorial: prime modulus required");
        int l = int(f.size());
        if(n < l) return;
        n = int(std::min<ll>(P - 1, std::max<ll>(n, 2LL * l - 1)));
        // Reserve both buffers before publishing a larger logical size.
        f.reserve(n+1); g.reserve(n+1);
        f.resize(n+1); g.resize(n+1);
        if(!l) f[0] = g[0] = 1, l = 1;
        for (int i = l; i <= n; ++i) f[i] = f[i - 1] * i;
        g[n] = f[n].try_inv().value();
        for (int i = n; i > l; --i) g[i - 1] = g[i] * i;
    }
    static int cached_through() { return int(f.size())-1; }
    static void clear_cache() { std::vector<M>().swap(f); std::vector<M>().swap(g); }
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
        return k < 0 ? M(0) : choose(1LL*n-1+k,k);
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
    // Use an existing table, a bounded new table, or short products per Lucas digit.
    static M choose(ll n, ll k, int limit = 1000000) {
        if constexpr (!is_prime()) throw std::invalid_argument("choose: prime modulus required");
        if(k < 0 || k > n) return 0;
        M r = 1;
        for (; k; n /= P, k /= P) {
            int a = n%P, b = k%P;
            if(b > a) return 0;
            if(b && b != a) {
                bool table = a <= cached_through() || (a <= limit && std::min(b,a-b) > 32);
                r *= table ? C(a,b) : C_large(a,b);
            }
        }
        return r;
    }
    static M multinomial_lucas(const std::vector<ll> &parts) {
        ll n = 0;
        M r = 1;
        for (ll c : parts) {
            if(c < 0 || c > std::numeric_limits<ll>::max()-n) throw std::invalid_argument("invalid count");
            n += c; r *= choose(n,c);
        }
        return r;
    }
    // Exact count, including both ends of the row.
    static unsigned long long nonzero_count(ll n) {
        if(n < 0 || !is_prime()) throw std::invalid_argument("nonzero_count: require n >= 0 and prime");
        unsigned long long r = 1;
        for (; n; n /= P) r *= n%P+1;
        return r;
    }
    static M multinomial(const std::vector<int> &counts) {
        M r = 1;
        int n = 0;
        for (int c : counts) {
            if(!(c >= 0 && c < P - n)) throw std::invalid_argument("multinomial: invalid index");
            n += c;
            r *= C(n, c);
        }
        return r;
    }
    // Generalized upper argument in F_P. Distinct from C(-1,k)=0.
    static M generalized(M x, int k) {
        if(k < 0) return 0;
        if(!(k < P)) throw std::invalid_argument("generalized: invalid index");
        M r = ifac(k);
        for (int i = 0; i < k; ++i) r *= x-i;
        return r;
    }
    static std::vector<M> binomial_series(M x, int n) {
        if(!(0 <= n && n <= P)) throw std::invalid_argument("binomial_series: invalid index");
        if(!n) return {};
        reserve(n-1);
        std::vector<M> a(n,1); for (int i = 1; i < n; ++i) a[i] = a[i-1]*(x-(i-1))/M(i);
        return a;
    }
    static M falling(M x, int k) {
        if(!(k >= 0)) throw std::invalid_argument("falling: invalid index");
        M r = 1;
        for (int i = 0; i < k; ++i) r *= x-i;
        return r;
    }
};
using mint = ModInt<>;
} // namespace cp
#endif

namespace cp {
// Unit factorials modulo q=p^e. Both static and runtime moduli use this table.
class PrimePowerTable {
    using ll = long long;
    int p, q, exponent = 0;
    std::vector<int> f, inv;
    int power(ll a, int n) const {
        ll r = 1;
        for (; n; n >>= 1, a = a*a%q) if(n&1) r = r*a%q;
        return int(r);
    }
    // Strip powers of p before dividing. Only the smaller side is visited.
    int product_C(ll n, ll k) const {
        k = std::min(k,n-k);
        int v = 0;
        ll num = 1, den = 1;
        for (ll i = 1; i <= k; ++i) {
            ll a = n-i+1, b = i;
            while (a%p == 0) a /= p, ++v;
            while (b%p == 0) b /= p, --v;
            num = num*(a%q)%q;
            den = den*(b%q)%q;
        }
        if(v >= exponent) return 0;
        return int(num*inverse(int(den))%q*power(p,v)%q);
    }
public:
    PrimePowerTable(int prime, int modulus, int table_limit = std::numeric_limits<int>::max()) : p(prime), q(modulus) {
        assert(p >= 2 && q >= p);
        int t = q;
        while (t%p == 0) t /= p, ++exponent;
        assert(t == 1);
        if(q > table_limit) return;
        f.resize(q); inv.resize(q); f[0] = 1;
        for (int i = 1; i < q; ++i) f[i] = ll(f[i-1])*(i%p ? i : 1)%q;
        inv.back() = inverse(f.back());
        for (int i = q-1; i; --i) inv[i-1] = ll(inv[i])*(i%p ? i : 1)%q;
    }
    // a must be coprime to q.
    int inverse(int a) const { return power(a,q-q/p-1); }
    int C(ll n, ll k) const {
        if(k < 0 || k > n) return 0;
        if(f.empty()) return product_C(n,k);
        ll r = n-k, result = 1;
        int v = 0;
        while (n) {
            // Full blocks contribute f[q-1]^(floor(n/q)-floor(k/q)-floor(r/q)).
            ll x = n/q, y = k/q, z = r/q;
            if(x != y+z) result = result*f.back()%q;
            result = result*f[n-x*q]%q*inv[k-y*q]%q*inv[r-z*q]%q;
            n /= p; k /= p; r /= p;
            v += int(n-k-r);
            if(v >= exponent) return 0;
        }
        return int(result*power(p,v)%q);
    }
};

template <int P, int Q> struct PrimePower : PrimePowerTable {
    static_assert(P >= 2 && Q >= P);
    static constexpr int modulus = Q;
    PrimePower() : PrimePowerTable(P,Q) {}
    static long long valuation(long long n) {
        long long r = 0;
        while (n) r += (n /= P);
        return r;
    }
};

// Factor m once. Each CRT weight is 1 in its own factor and 0 in the others.
class BinomialMod {
    int m;
    std::vector<PrimePowerTable> tables;
    std::vector<int> weights;
public:
    // Larger factors use the small-k product. Pass 0 to disable tables.
    explicit BinomialMod(int modulus, int table_limit = std::numeric_limits<int>::max()) : m(modulus) {
        if(m < 1 || table_limit < 0) throw std::invalid_argument("BinomialMod: invalid modulus or table limit");
        auto add = [&](int p, int q) {
            tables.emplace_back(p,q,table_limit);
            int a = m/q;
            weights.push_back(a*tables.back().inverse(a%q));
        };
        int rest = m;
        for (int p = 2; p <= rest/p; ++p) if(rest%p == 0) {
            int q = 1;
            do { rest /= p; q *= p; } while (rest%p == 0);
            add(p,q);
        }
        if(rest > 1) add(rest,rest);
    }
    int C(long long n, long long k) const {
        long long r = 0;
        for (auto [w,table] : std::views::zip(weights,tables)) r = (r+1LL*w*table.C(n,k))%m;
        return int(r);
    }
};

// Pairwise coprime prime powers; the product must fit in a signed long long.
template <class... Factors> struct ExLucas {
    std::tuple<Factors...> tables;
    long long C(long long n, long long k) const {
        long long x = 0, prod = 1;
        auto merge = [&](const auto &table) {
            constexpr int q = std::decay_t<decltype(table)>::modulus;
            using M = ModInt<q>;
            assert(prod <= std::numeric_limits<long long>::max()/q);
            int t = ((M(table.C(n,k))-x)/M(prod)).val();
            x += prod*t;
            prod *= q;
        };
        std::apply([&](const auto &...table) { (merge(table),...); }, tables);
        return x;
    }
};
} // namespace cp
#endif

using namespace cp;

int main() {
    long long n;
    int k, m;
    std::cin >> n >> k >> m;
    std::cout << BinomialMod(m).C(n + (k - 1), k - 1) << std::endl;
}
