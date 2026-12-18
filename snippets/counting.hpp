#ifndef CP_COMB_COUNTING_HPP
#define CP_COMB_COUNTING_HPP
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
    constexpr ModInt(ll x) : v(int(x % P)) { if (v < 0) v += P; }
    constexpr int val() const { return v; }
    explicit constexpr operator bool() const { return v != 0; }
    constexpr M operator-() const { return v ? P - v : 0; }
    constexpr M &operator+=(M b) {
        v = v >= P - b.v ? v - (P - b.v) : v + b.v;
        return *this;
    }
    constexpr M &operator-=(M b) {
        if ((v -= b.v) < 0) v += P;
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
        if (s >> x) a = x;
        return s;
    }
    std::optional<M> try_inv() const {
        ll a = v, b = P, x = 1, y = 0;
        while (b) {
            ll q = a / b;
            a -= q * b; std::swap(a, b);
            x -= q * y; std::swap(x, y);
        }
        if (a != 1) return std::nullopt;
        return M(x);
    }
    M inv() const {
        if (v && v < int(f.size())) return f[v - 1] * g[v];
        return try_inv().value();
    }
    M pow(ll k) const {
        M a = k < 0 ? inv() : *this, r = 1;
        unsigned long long n = k < 0 ? 0ULL - k : k;
        for (; n; n >>= 1, a *= a) if (n & 1) r *= a;
        return r;
    }
    // Tonelli-Shanks. Return the smaller root, if it exists.
    std::optional<M> sqrt() const {
        if (!v || P == 2) return *this;
        if (pow((P - 1) / 2) != 1) return std::nullopt;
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
            for (int i = 2; i <= n / i; ++i) if (n % i == 0) {
                primes.push_back(i);
                while (n % i == 0) n /= i;
            }
            if (n > 1) primes.push_back(n);
            for (int a = 1; ; ++a) {
                bool ok = true;
                for (int p : primes) if (M(a).pow((P - 1) / p) == 1) ok = false;
                if (ok) return M(a);
            }
        }();
        return root;
    }
    // Cache up to n inclusive. Each specialization owns its tables.
    static void reserve(int n) {
        assert(0 <= n && n < P);
        if (f.empty()) f = g = {1};
        int l = int(f.size());
        if (n < l) return;
        n = int(std::min<ll>(P - 1, std::max<ll>(n, 2LL * l - 1)));
        f.resize(n + 1); g.resize(n + 1);
        for (int i = l; i <= n; ++i) f[i] = f[i - 1] * i;
        g[n] = f[n].try_inv().value();
        for (int i = n; i > l; --i) g[i - 1] = g[i] * i;
    }
    static M fac(int n) { reserve(n); return f[n]; }
    static M ifac(int n) { reserve(n); return g[n]; }
    static M perm(int n, int k) {
        if (k < 0 || k > n) return 0;
        reserve(n);
        return f[n] * g[n - k];
    }
    static M C(int n, int k) {
        if (k < 0 || k > n) return 0;
        reserve(n);
        return f[n] * g[k] * g[n - k];
    }
    static M H(int n, int k) {
        if (n <= 0) return n == 0 && k == 0;
        return k < 0 ? M(0) : C(n - 1 + k, k);
    }
    // Huge n, small k. Cache only min(k,n-k).
    static M C_large(ll n, ll k) {
        if (k < 0 || k > n) return 0;
        k = std::min(k, n - k);
        assert(k < P);
        M r = ifac(int(k));
        for (ll i = 0; i < k; ++i) r *= n - i;
        return r;
    }
    static M lucas(ll n, ll k) {
        if (k < 0 || k > n) return 0;
        M r = 1;
        for (; k; k /= P, n /= P) {
            if (k % P > n % P) return 0;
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
        if (k < 0) return 0;
        assert(k < P);
        M r = ifac(k);
        for (int i = 0; i < k; ++i) r *= x-i;
        return r;
    }
    static std::vector<M> binomial_series(M x, int n) {
        assert(0 <= n && n <= P);
        if (!n) return {};
        reserve(n-1);
        std::vector<M> a(n,1);
        for (int i = 1; i < n; ++i) a[i] = a[i-1]*(x-(i-1))/M(i);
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
template <class M = mint> struct Counting {
    static M catalan(int n) { return M::C(2*n, n) - M::C(2*n, n-1); }
    static M ballot(int up, int down) {
        return up < down ? M(0) : M::C(up+down, down) - M::C(up+down, down-1);
    }
    static M narayana(int n, int peaks) {
        if (!n) return peaks == 0;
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
        if (!k) return sum == 0;
        if (sum < 0 || 1LL * k * cap < sum) return 0;
        M r = 0;
        for (int j = 0; j <= k && j * (cap + 1LL) <= sum; ++j) {
            M t = M::C(k,j) * M::H(k, sum - j * (cap + 1LL));
            r += j % 2 ? -t : t;
        }
        return r;
    }
    // a[j] counts ways to mark j true events, not ways with >= j events.
    static M exactly(const std::vector<M> &a, int k) {
        if (k < 0) return 0;
        M r = 0;
        for (int j = k; j < int(a.size()); ++j) {
            M t = M::C(j,k) * a[j];
            r += (j-k) % 2 ? -t : t;
        }
        return r;
    }
    // Number of strictly positive rotations, counting starts with multiplicity.
    static int cycle_lemma(const std::vector<int> &steps) {
        int s = 0;
        for (int x : steps) { assert(x <= 1); s += x; }
        return std::max(0,s);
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
        for (int s = 0; s < (1<<n); ++s)
            r += __builtin_parity(s) ? -intersection[s] : intersection[s];
        return r;
    }
    // Different inclusive bounds per labeled box, O(2^m) after factorials.
    static M ranges(int sum, const std::vector<int> &lo, const std::vector<int> &hi) {
        assert(lo.size()==hi.size());
        int n = int(lo.size());
        long long rem = sum;
        for (int i = 0; i < n; ++i) {
            assert(lo[i] >= 0);
            if (hi[i] < lo[i]) return 0;
            rem -= lo[i];
        }
        if (rem < 0) return 0;
        assert(!n || rem+n-1 < M::mod());
        auto dfs = [&](auto &&self, int i, long long s) -> M {
            if (s < 0) return 0;
            if (i == n) return M::H(n,int(s));
            return self(self,i+1,s)-self(self,i+1,s-(hi[i]-lo[i])-1);
        };
        return dfs(dfs,0,rem);
    }
    // Same model, huge sum. Do not allocate a factorial table up to sum.
    static M ranges_large(long long sum, const std::vector<long long> &hi) {
        int n = int(hi.size());
        assert(n < M::mod());
        if (!n) return sum == 0;
        auto dfs = [&](auto &&self, int i, long long s) -> M {
            if (s < 0) return 0;
            if (i == n) {
                // C(s+n-1,n-1), even when s+n-1 exceeds LLONG_MAX.
                M ways = M::ifac(n-1), base = s;
                for (int j = 1; j < n; ++j) ways *= base+j;
                return ways;
            }
            assert(hi[i] >= 0);
            M r = self(self,i+1,s);
            if (s > hi[i]) r -= self(self,i+1,s-hi[i]-1);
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
    static M moment(long long n, int d) {
        assert(n >= 0 && d >= 0 && d < M::mod());
        int power = d;
        d = int(std::min<long long>(n,d));
        std::vector<M> y(d+1);
        for (int i = 0; i <= d; ++i) y[i] = M(i).pow(power);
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
        if (!k) return 1;
        long long limit = n-1LL*(gap-1)*(k-1);
        return limit < k ? M(0) : M::C(int(limit),k);
    }
};
} // namespace comb
#endif
