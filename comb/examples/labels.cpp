#ifndef CP_COMB_ARITHMETIC_HPP
#define CP_COMB_ARITHMETIC_HPP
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
#include <unordered_map>
#include <cmath>
#include <utility>

namespace cp {
// Index 0 is ignored. Reuse the same prime list across transforms.
class DivisorTransform {
    friend struct Arithmetic;
    int n;
    std::vector<int> primes;
    template <class T> void apply(std::vector<T> &a, bool multiples, bool inverse) const {
        assert(int(a.size()) == n+1);
        for (int p : primes) {
            int last = n/p;
            for (int j = 1; j <= last; ++j) {
                int i = multiples != inverse ? last-j+1 : j;
                T &x = multiples ? a[i] : a[i*p], &y = multiples ? a[i*p] : a[i];
                if(inverse) x -= y;
                else x += y;
            }
        }
    }
    template <class T> std::vector<T> convolve(std::vector<T> a, std::vector<T> b, bool gcd) const {
        apply(a,gcd,false); apply(b,gcd,false);
        a[0] = T(0);
        for (int i = 1; i <= n; ++i) a[i] *= b[i];
        apply(a,gcd,true);
        return a;
    }
public:
    explicit DivisorTransform(int bound) : n(bound) {
        assert(n >= 0);
        std::vector<bool> composite(n+1);
        for (int p = 2; p <= n; ++p) if(!composite[p]) {
            primes.push_back(p);
            for (long long j = 1LL*p*p; j <= n; j += p) composite[j] = true;
        }
    }
    template <class T> void divisor_zeta(std::vector<T> &a) const { apply(a,false,false); }
    template <class T> void divisor_mobius(std::vector<T> &a) const { apply(a,false,true); }
    template <class T> void multiple_zeta(std::vector<T> &a) const { apply(a,true,false); }
    template <class T> void multiple_mobius(std::vector<T> &a) const { apply(a,true,true); }
    template <class T> std::vector<T> gcd_convolution(std::vector<T> a, std::vector<T> b) const {
        return convolve(std::move(a),std::move(b),true);
    }
    template <class T> std::vector<T> lcm_convolution(std::vector<T> a, std::vector<T> b) const {
        return convolve(std::move(a),std::move(b),false);
    }
    // Choose k distinct indices from a histogram of positive values.
    template <class M = mint> std::vector<M> gcd_subsets(std::vector<int> freq, int k) const {
        assert(k > 0);
        multiple_zeta(freq);
        std::vector<M> r(n+1); for (int d = 1; d <= n; ++d) r[d] = M::C(freq[d],k);
        multiple_mobius(r);
        return r;
    }
};

struct Arithmetic {
    using ll = long long;
    std::vector<ll> prefix;
    std::unordered_map<ll,ll> memo;
    explicit Arithmetic(int bound) : prefix(bound+1) {
        for (int i = 1; i <= bound; ++i) prefix[i] = i;
        for (int i = 2; i <= bound; ++i) if(prefix[i] == i)
            for (int j = i; j <= bound; j += i) prefix[j] -= prefix[j]/i;
        for (int i = 1; i <= bound; ++i) prefix[i] += prefix[i-1];
    }
    ll totient_sum(ll n) {
        assert(n >= 0 && n <= 3000000000LL);
        if(n < ll(prefix.size())) return prefix[n];
        if(auto it = memo.find(n); it != memo.end()) return it->second;
        ll r = n*(n+1)/2;
        for (ll l = 2, h; l <= n; l = h+1) {
            h = n/(n/l);
            r -= (h-l+1)*totient_sum(n/l);
        }
        return memo[n] = r;
    }
    // Min_25 prime-sum stage for f(p)=1.
    static ll prime_count(ll n) {
        if(n < 2) return 0;
        ll m = ll(std::sqrt(n));
        while ((m+1) <= n/(m+1)) ++m;
        while (m > n/m) --m;
        std::vector<ll> small(m+1), large(m+1);
        for (ll i = 1; i <= m; ++i) small[i] = i-1, large[i] = n/i-1;
        for (ll p = 2; p <= m; ++p) if(small[p] != small[p-1]) {
            for (ll i = 1; i <= m && n/i >= p*p; ++i) {
                ll x = n/i/p;
                large[i] -= (x <= m ? small[x] : large[i*p])-small[p-1];
            }
            for (ll i = m; i >= p*p; --i) small[i] -= small[i/p]-small[p-1];
        }
        return large[1];
    }
    template <class T> static std::vector<T> dirichlet(const std::vector<T> &a,
                                                       const std::vector<T> &b) {
        assert(a.size() == b.size());
        int n = int(a.size())-1;
        std::vector<T> r(n+1);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n/i; ++j) r[i*j] += a[i]*b[j];
        return r;
    }
    // Compatibility with the original flag-based API.
    template <class T> static void zeta(std::vector<T> &a, bool multiples, bool inverse = false) {
        assert(!a.empty());
        DivisorTransform(int(a.size())-1).apply(a,multiples,inverse);
    }
    template <class T> static std::vector<T> lattice(std::vector<T> a, std::vector<T> b, bool g) {
        assert(!a.empty());
        DivisorTransform plan(int(a.size())-1);
        return plan.convolve(std::move(a),std::move(b),g);
    }
};
} // namespace cp
#endif

using namespace cp;

int main() {
    int n;
    std::cin >> n;
    std::vector<mint> a(n + 1); for (int i = 1; i <= n; ++i) std::cin >> a[i];
    std::vector<mint> b(n + 1); for (int i = 1; i <= n; ++i) std::cin >> b[i];
    auto print = [&](const std::vector<mint> &row) {
        for (int i = 1; i <= n; ++i) std::cout << (i > 1 ? " " : "") << row[i];
        std::cout << std::endl;
    };
    print(Arithmetic::dirichlet(a, b));
    print(Arithmetic::lattice(a, b, true));
    print(Arithmetic::lattice(a, b, false));
}
