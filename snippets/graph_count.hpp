#ifndef CP_COMB_GRAPH_COUNT_HPP
#define CP_COMB_GRAPH_COUNT_HPP
#ifndef CP_COMB_TREES_HPP
#define CP_COMB_TREES_HPP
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
#include <utility>

namespace comb {
template <class M = mint> struct Trees {
    using Matrix = std::vector<std::vector<M>>;
    Matrix minor;
    explicit Trees(int n) {
        assert(n >= 1);
        minor.assign(n-1, std::vector<M>(n-1));
    }
    void edge(int i, int j, M w = 1) {
        int last = int(minor.size());
        assert(0 <= i && i <= last && 0 <= j && j <= last);
        if (i != last) minor[i][i] += w;
        if (j != last) minor[j][j] += w;
        if (i != last && j != last) minor[i][j] -= w, minor[j][i] -= w;
    }
    static M det(Matrix a) {
        int n = int(a.size());
        M ans = 1;
        for (int i = 0; i < n; ++i) {
            int j = i;
            while (j < n && !a[j][i]) ++j;
            if (j == n) return 0;
            if (i != j) std::swap(a[i], a[j]), ans = -ans;
            ans *= a[i][i];
            M inv = a[i][i].inv();
            for (int r = i+1; r < n; ++r) {
                M t = a[r][i] * inv;
                for (int c = i; c < n; ++c) a[r][c] -= a[i][c] * t;
            }
        }
        return ans;
    }
    M count() const { return det(minor); }
    static M cayley(int n) { return n == 1 ? M(1) : M(n).pow(n-2); }
    static M degrees(std::vector<int> d) {
        if (d.size() == 1) return d[0] == 0;
        long long sum = 0;
        for (int &v : d) {
            if (v < 1) return 0;
            sum += --v;
        }
        return sum == int(d.size()) - 2 ? M::multinomial(d) : M(0);
    }
    // Count by degree of the last vertex. Interpolate n evaluations at 0..n-1.
    static std::vector<M> degree_distribution(int n, const std::vector<std::pair<int,int>> &edges) {
        assert(n > 0 && n < M::mod());
        std::vector<M> y(n), ans(n), basis{1};
        for (int x = 0; x < n; ++x) {
            Trees g(n);
            for (auto [i,j] : edges) g.edge(i,j,(i == n-1 || j == n-1) ? x : 1);
            y[x] = g.count();
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= i; ++j) ans[j] += basis[j]*y[i];
            for (int j = n-1; j > i; --j) y[j] -= y[j-1];
            basis.push_back(0);
            for (int j = i+1; j >= 0; --j)
                basis[j] = ((j ? basis[j-1] : M(0))-i*basis[j])/M(i+1);
        }
        return ans;
    }
};
} // namespace comb
#endif
#include <random>
#include <numeric>

namespace comb {
template <class M = mint> struct GraphCount {
    using Edges = std::vector<std::pair<int,int>>;
    using Matrix = typename Trees<M>::Matrix;
    // Directed in-arborescences toward root, parallel edges are distinct.
    static M rooted(int n, const Edges &e, int root) {
        assert(0 <= root && root < n);
        Matrix a(n-1,std::vector<M>(n-1));
        auto id = [root](int i) { return i-(i>root); };
        for (auto [u,v] : e) if (u != root) {
            a[id(u)][id(u)] += 1;
            if (v != root) a[id(u)][id(v)] -= 1;
        }
        return Trees<M>::det(a);
    }
    // Count cyclic Euler tours on active vertices, with a specified first edge.
    static M best(int n, const Edges &e) {
        if (e.empty()) return 1;
        std::vector<int> out(n), in(n), id(n);
        for (auto [u,v] : e) ++out[u], ++in[v];
        if (in != out) return 0;
        int m = 0;
        M r = 1;
        for (int i = 0; i < n; ++i) if (out[i]) {
            id[i] = m++;
            r *= M::fac(out[i]-1);
        }
        Edges active;
        for (auto [u,v] : e) active.emplace_back(id[u],id[v]);
        return r*rooted(m,active,active[0].first);
    }
    // Randomized one-sided test for general graph perfect matching.
    static bool tutte(int n, const Edges &e, unsigned seed = std::random_device{}()) {
        if (n%2) return false;
        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> dist(0,M::mod()-1);
        Matrix a(n,std::vector<M>(n));
        for (auto [u,v] : e) if (u != v) {
            M x = dist(rng);
            a[u][v] += x;
            a[v][u] -= x;
        }
        return bool(Trees<M>::det(a));
    }
    // Binary cycle space, including the empty subgraph.
    static M even(int n, const Edges &edges) {
        std::vector<int> p(n,-1);
        auto find = [&](auto &&self, int u) -> int {
            return p[u] < 0 ? u : p[u] = self(self,p[u]);
        };
        M r = 1;
        for (auto [u,v] : edges) {
            u = find(find,u); v = find(find,v);
            if (u == v) r += r;
            else {
                if (p[u] > p[v]) std::swap(u,v);
                p[u] += p[v]; p[v] = u;
            }
        }
        return r;
    }
    // Tutte polynomial at (x,y) for a matroid on n elements.
    template <class Rank> static M tutte_value(int n, Rank rank, M x, M y) {
        assert(n >= 0 && n < 31);
        int r = rank((1<<n)-1);
        M ans = 0;
        for (int s = 0; s < (1<<n); ++s) {
            int t = rank(s);
            ans += (x-1).pow(r-t)*(y-1).pow(__builtin_popcount(s)-t);
        }
        return ans;
    }
};
} // namespace comb
#endif
