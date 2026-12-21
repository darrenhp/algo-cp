#ifndef CP_COMB_COUNTING_HPP
#define CP_COMB_COUNTING_HPP
#include <bit>
#ifndef CP_COMB_DP_HPP
#define CP_COMB_DP_HPP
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
#include <string>
#include <map>
#include <stdexcept>
#include <limits>

namespace cp {
template <class M = mint> struct DP {
    using V = std::vector<M>;
    using Matrix = std::vector<V>;
    static V knapsack(const std::vector<int> &weights, int s, bool repeat = false) {
        V a(s+1); a[0] = 1;
        for (int x : weights) {
            assert(x > 0);
            if(repeat) {
                for (int i = x; i <= s; ++i) a[i] += a[i-x];
            } else {
                for (int i = s; i >= x; --i) a[i] += a[i-x];
            }
        }
        return a;
    }
private:
    // Multiply by 1+x+...+x^cap. Entries above the reachable degree are zero.
    static void window(V &a, std::size_t cap, std::size_t &degree) {
        if(!cap) return;
        degree = std::min(a.size()-1, degree+cap);
        for (std::size_t j = 1; j <= degree; ++j) a[j] += a[j-1];
        for (std::size_t j = degree; j > cap; --j) a[j] -= a[j-cap-1];
    }
public:
    // Count lo[i] <= x[i] <= hi[i]. Use the closer endpoint as the origin.
    static M ranges(long long sum, const std::vector<int> &lo, const std::vector<int> &hi) {
        if(lo.size() != hi.size()) throw std::invalid_argument("ranges: size mismatch");
        long long low = 0, high = 0;
        auto bounds = std::views::zip(lo,hi);
        for (auto [l,h] : bounds) {
            if(l > h) return 0;
            low += l;
            high += h;
        }
        if(sum < low || sum > high) return 0;
        long long target = std::min(sum-low, high-sum);
        if(!target) return 1;
        V a(target+1); a[0] = 1;
        std::size_t degree = 0;
        for (auto [l,h] : bounds) window(a,1LL*h-l,degree);
        return a.back();
    }
    static V inversions(int n, int k) {
        assert(n >= 0 && k >= 0);
        V a(std::size_t(k)+1); a[0] = 1;
        std::size_t degree = 0;
        for (int i = 1; i < n; ++i) window(a, i, degree);
        return a;
    }
    // One coefficient. Reversing a permutation complements its inversion count.
    static M inversion_count(int n, long long k) {
        assert(n >= 0);
        long long total = 1LL*n*(n-1)/2;
        if(k < 0 || k > total) return 0;
        k = std::min(k,total-k);
        if(!k) return 1;
        if(k > std::numeric_limits<int>::max()) throw std::length_error("inversion_count: degree too large");
        return inversions(n,int(k)).back();
    }
    // signs[i] compares p[i] to p[i+1]. The new last rank is zero-based.
    static M inequalities(const std::string &signs) {
        V a{1}; a.reserve(signs.size()+1);
        for (char c : signs) {
            if(c != '<' && c != '>') throw std::invalid_argument("expected < or >");
            M total = 0;
            for (M x : a) total += x;
            M prefix = 0;
            a.push_back(0);
            for (M &x : a) {
                M old = x;
                x = c == '<' ? prefix : total-prefix;
                prefix += old;
            }
        }
        M ans = 0;
        for (M x : a) ans += x;
        return ans;
    }
    // Distribution of digit sums mod d for [0, bound].
    static V digits(const std::string &bound, int d) {
        assert(d > 0);
        V a(d);
        int eq = 0;
        for (char c : bound) {
            assert('0' <= c && c <= '9');
            V b(d);
            for (int i = 0; i < d; ++i)
                for (int j = 0; j < 10; ++j) b[(i+j)%d] += a[i];
            for (int j = 0; j < c-'0'; ++j) b[(eq+j)%d] += 1;
            eq = (eq+c-'0')%d;
            a.swap(b);
        }
        a[eq] += 1;
        return a;
    }
    static Matrix power(Matrix a, long long n) {
        int d = int(a.size());
        assert(n >= 0);
        Matrix r(d,V(d)); for (int i = 0; i < d; ++i) r[i][i] = 1;
        auto mul = [d](const Matrix &x, const Matrix &y) {
            Matrix z(d,V(d));
            for (int i = 0; i < d; ++i)
                for (int k = 0; k < d; ++k)
                    for (int j = 0; j < d; ++j) z[i][j] += x[i][k]*y[k][j];
            return z;
        };
        for (; n; n >>= 1, a = mul(a,a)) if(n&1) r = mul(r,a);
        return r;
    }
    // Number of connected nonempty vertex subsets by size. parent[0]=-1.
    static V connected(const std::vector<int> &parent) {
        int n = int(parent.size());
        std::vector<V> dp(n,V{0,1});
        V ans(n+1);
        for (int i = n-1; i >= 0; --i) {
            V &a = dp[i];
            for (int j = 1; j < int(a.size()); ++j) ans[j] += a[j];
            if(!i) break;
            assert(0 <= parent[i] && parent[i] < i);
            V &b = dp[parent[i]];
            int m = int(b.size());
            b.resize(m+a.size()-1);
            for (int j = m-1; j; --j)
                for (int k = 1; k < int(a.size()); ++k) b[j+k] += b[j]*a[k];
            V().swap(a);
        }
        return ans;
    }
    // Number of surjective proper colorings of an n-vertex tree.
    static M tree_colors(int n, int k) {
        assert(n > 0);
        M ans = 0;
        for (int i = 1; i <= k; ++i) {
            M t = M::C(k,i)*i*M(i-1).pow(n-1);
            ans += (k-i)%2 ? -t : t;
        }
        return ans;
    }
    // Count distinct nonempty subsequences by value, not by position.
    static M distinct(const std::vector<int> &a) {
        std::map<int,M> last; M total = 1;
        for (int x : a) {
            M old = total;
            total = total+total-last[x];
            last[x] = old;
        }
        return total-1;
    }
};
} // namespace cp
#endif

namespace cp {
template <class M = mint> struct Counting {
    // intersection(mask) counts objects in every event selected by mask.
    template <class Count> static M union_size(int n, Count intersection) {
        if (n < 0 || n >= 64) throw std::invalid_argument("event count");
        M total = 0;
        for (auto mask = 1ULL; mask < (1ULL << n); ++mask) {
            M value = intersection(mask);
            if (std::popcount(mask) % 2) total += value;
            else total -= value;
        }
        return total;
    }
    static M catalan(int n) { return M::choose(2LL*n,n)-M::choose(2LL*n,1LL*n-1); }
    static M ballot(int up, int down) {
        return up < down ? M(0) : M::choose(1LL*up+down,down)-M::choose(1LL*up+down,1LL*down-1);
    }
    static M narayana(int n, int peaks) {
        if(!n) return peaks == 0;
        return M::C(n, peaks) * M::C(n, peaks-1) / n;
    }
    static M derange(int n) {
        M d = 1;
        for (int i = 1; i <= n; ++i) d = d * i + (i % 2 ? -1 : 1);
        return d;
    }
    static M fixed_points(int n, int k) {
        return k < 0 || k > n ? M(0) : M::C(n,k) * derange(n-k);
    }
    // k nonnegative parts, each <= cap.
    static M bounded(int sum, int k, int cap) {
        if(!k) return sum == 0;
        if(sum < 0 || 1LL * k * cap < sum) return 0;
        M r = 0;
        for (int j = 0; j <= k && j * (cap + 1LL) <= sum; ++j) {
            M t = M::C(k,j) * M::H(k, sum - j * (cap + 1LL));
            r += j % 2 ? -t : t;
        }
        return r;
    }
    // a[j] counts ways to mark j true events, not ways with >= j events.
    static M exactly(const std::vector<M> &a, int k) {
        if(k < 0) return 0;
        M r = 0;
        for (int j = k; j < int(a.size()); ++j) {
            M t = M::C(j,k) * a[j];
            r += (j-k) % 2 ? -t : t;
        }
        return r;
    }
    // Number of strictly positive rotations, counting starts with multiplicity.
    static int cycle_lemma(const std::vector<int> &steps) {
        long long s = 0;
        for (int x : steps) {
            if(x > 1) throw std::invalid_argument("cycle_lemma: step exceeds one");
            s += x;
        }
        return int(std::max(0LL,s));
    }
    static M circular(int n) { return n == 0 ? M(1) : M::fac(n-1); }
    static M onto(int n, int m) {
        M r = 0;
        for (int i = 0; i <= m; ++i) {
            M t = M::C(m,i)*M(i).pow(n);
            r += (m-i)%2 ? -t : t;
        }
        return r;
    }
    static M avoid_events(int n, const std::vector<M> &intersection) {
        assert(n >= 0 && n < 31 && int(intersection.size()) == (1<<n));
        M r = 0;
        for (int s = 0; s < (1<<n); ++s) r += (std::popcount(unsigned(s))&1) ? -intersection[s] : intersection[s];
        return r;
    }
    // Different inclusive bounds per labeled box, O(2^m) after factorials.
    static M ranges(int sum, const std::vector<int> &lo, const std::vector<int> &hi) {
        if(lo.size() != hi.size()) throw std::invalid_argument("ranges: size mismatch");
        int n = int(lo.size());
        long long rem = sum;
        for (auto [l,h] : std::views::zip(lo,hi)) {
            assert(l >= 0);
            if(h < l) return 0;
            rem -= l;
        }
        if(rem < 0) return 0;
        assert(!n || rem+n-1 < M::mod());
        auto dfs = [&](auto &&self, int i, long long s) -> M {
            if(s < 0) return 0;
            if(i == n) return M::H(n,int(s));
            return self(self,i+1,s)-self(self,i+1,s-(hi[i]-lo[i])-1);
        };
        return dfs(dfs,0,rem);
    }
    // Same model, huge sum. Do not allocate a factorial table up to sum.
    static M ranges_large(long long sum, const std::vector<long long> &hi) {
        int n = int(hi.size());
        assert(n < M::mod());
        if(!n) return sum == 0;
        auto dfs = [&](auto &&self, int i, long long s) -> M {
            if(s < 0) return 0;
            if(i == n) {
                // C(s+n-1,n-1), even when s+n-1 exceeds LLONG_MAX.
                M ways = M::ifac(n-1), base = s;
                for (int j = 1; j < n; ++j) ways *= base+j;
                return ways;
            }
            assert(hi[i] >= 0);
            M r = self(self,i+1,s);
            if(s > hi[i]) r -= self(self,i+1,s-hi[i]-1);
            return r;
        };
        return dfs(dfs,0,sum);
    }
    // Coefficients of f(x) in the binomial basis, given f(0),...,f(d).
    static std::vector<M> differences(std::vector<M> y) {
        for (int k = 1; k < int(y.size()); ++k)
            for (int j = int(y.size())-1; j >= k; --j) y[j] -= y[j-1];
        return y;
    }
    // Sum f(i) for 0 <= i < n using samples at 0,...,d.
    static M discrete_sum(std::vector<M> values, long long n) {
        if(n < 0) throw std::invalid_argument("negative upper bound");
        auto a = differences(std::move(values));
        M r = 0;
        for (int j = 0; j < int(a.size()); ++j) r += a[j]*M::choose(n,j+1);
        return r;
    }
    // Words over steps (dx,dy) ending in a prescribed pair of residue classes.
    static M residue_pair(long long n, const std::vector<std::pair<int,int>> &steps,
                          int d, int e, int r, int s) {
        if(n < 0 || d <= 0 || e <= 0 || (M::mod()-1)%d || (M::mod()-1)%e)
            throw std::invalid_argument("residue_pair: unavailable root");
        M g = M::primitive_root(), w = g.pow((M::mod()-1)/d), z = g.pow((M::mod()-1)/e);
        M a = 1, sum = 0;
        for (int i = 0; i < d; ++i, a *= w) {
            M b = 1;
            for (int j = 0; j < e; ++j, b *= z) {
                M t = 0;
                for (auto [x,y] : steps) t += a.pow(x)*b.pow(y);
                sum += t.pow(n)*a.pow(-1LL*r)*b.pow(-1LL*s);
            }
        }
        return sum/d/e;
    }
    static M moment(long long n, int d) {
        assert(n >= 0 && d >= 0 && d < M::mod());
        int power = d;
        d = int(std::min<long long>(n,d));
        std::vector<M> y(d+1); for (int i = 0; i <= d; ++i) y[i] = M(i).pow(power);
        auto c = differences(y);
        M r = 0;
        for (int i = 0; i <= d; ++i) r += c[i]*M::C_large(n,i)*M(2).pow(n-i);
        return r;
    }
    // Sum C(n,k) over k = r (mod d), d | P-1.
    static M residue(long long n, int d, int r) {
        assert(n >= 0 && d > 0 && (M::mod()-1)%d == 0);
        M w = M::primitive_root().pow((M::mod()-1)/d);
        M z = w.pow(-1LL*r), a = 1, b = 1, sum = 0;
        for (int j = 0; j < d; ++j, a *= w, b *= z) sum += b*(1+a).pow(n);
        return sum/d;
    }
    // k positions among n, distance between successive choices at least gap.
    static M spaced(int n, int k, int gap) {
        assert(n >= 0 && k >= 0 && gap >= 1);
        if(!k) return 1;
        long long limit = n-1LL*(gap-1)*(k-1);
        return limit < k ? M(0) : M::C(int(limit),k);
    }
    // Prime modulus. Remove fixed variables before comparing work estimates.
    static M ranges_auto(long long s, const std::vector<int> &lo, const std::vector<int> &hi) {
        if(lo.size() != hi.size()) throw std::invalid_argument("ranges: size mismatch");
        std::vector<long long> caps;
        long long l = 0, h = 0;
        for (auto [low,high] : std::views::zip(lo,hi)) {
            if(low > high) return 0;
            l += low;
            h += high;
            if(low != high) caps.push_back(1LL*high-low);
        }
        if(s < l || s > h) return 0;
        long long d = std::min(s-l,h-s);
        int n = int(caps.size());
        if(d == 0 || n == 1) return 1;
        if(n < M::mod()) {
            auto [small,large] = std::ranges::minmax(caps);
            if(small >= d) return M::C_large(d+n-1,n-1);
            if(small == large) {
                M r = 0;
                long long w = small+1;
                for (int j = 0; j <= d/w; ++j) {
                    long long u = d-j*w+n-1;
                    M t = M::C(n,j)*(u < std::min(2000000,M::mod()) ? M::C(int(u),n-1) : M::C_large(u,n-1));
                    r += j%2 ? -t : t;
                }
                return r;
            }
            if(n < 31 && (1LL<<n) <= d) return ranges_large(d,caps);
        }
        return DP<M>::ranges(s,lo,hi);
    }
    // Raney numbers, with p-ary trees and r ordered roots.
    static M raney(int n, int p, int r = 1) {
        if(n < 0 || p < 1 || r < 1 || 1LL*p*n+r >= M::mod()) throw std::invalid_argument("raney: invalid parameters");
        return M::C(p*n+r,n)*r/(p*n+r);
    }
    // Sum of all subarray sums.
    static M interval_sum(const std::vector<M> &a) {
        M ans = 0;
        for (int i = 0; i < int(a.size()); ++i) ans += a[i]*(i+1)*(int(a.size())-i);
        return ans;
    }
};

// Save one checkpoint per block instead of populating M's full factorial cache.
template <class M = mint> class BlockFactorials {
    int n, block;
    std::vector<M> checkpoint{M(1)};
public:
    explicit BlockFactorials(int n, int block = 1024) : n(n), block(block) {
        if (n < 0 || n >= M::mod() || block <= 0) throw std::invalid_argument("factorial bound");
        M f = 1;
        for (int i = 1; i <= n; ++i) {
            f *= i;
            if (i % block == 0) checkpoint.push_back(f);
        }
    }
    M fac(int x) const {
        if (x < 0 || x > n) throw std::out_of_range("factorial index");
        M f = checkpoint[x / block];
        for (int i = x - x % block + 1; i <= x; ++i) f *= i;
        return f;
    }
    M C(int x, int k) const {
        return k < 0 || k > x ? M(0) : fac(x) / (fac(k) * fac(x-k));
    }
};
} // namespace cp
#endif

using namespace cp;

int main() {
    int n, k;
    std::cin >> n >> k;
    mint labeled = Counting<>::onto(n, k);
    // 每盒先放一个球。余量拆成至多 k 份，转置后每份至多 k。
    std::vector<mint> dp(n - k + 1); dp[0] = 1;
    for (int part = 1; part <= k; ++part)
        for (int s = part; s <= n - k; ++s) dp[s] += dp[s - part];
    std::cout << mint::C(n - 1, k - 1) << ' ' << labeled << ' '
              << labeled * mint::ifac(k) << ' ' << dp.back() << std::endl;
}
