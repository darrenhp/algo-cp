#ifndef CP_COMB_PATHS_HPP
#define CP_COMB_PATHS_HPP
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
#include <utility>

namespace comb {
template <class M = mint> struct Trees {
    using Matrix = std::vector<std::vector<M>>;
    Matrix minor;
private:
    int root;
    int id(int i) const { return i-(i>root); }
public:
    explicit Trees(int n) : Trees(n,n-1) {}
    Trees(int n, int r) : root(r) {
        assert(0 <= r && r < n);
        minor.assign(n-1,std::vector<M>(n-1));
    }
    // Outgoing Laplacian: each non-root chooses one arc toward the root.
    void arc(int i, int j, M w = 1) {
        assert(0 <= i && i <= int(minor.size()) && 0 <= j && j <= int(minor.size()));
        if(i == root || i == j) return;
        auto &row = minor[id(i)];
        row[id(i)] += w;
        if(j != root) row[id(j)] -= w;
    }
    void edge(int i, int j, M w = 1) { arc(i,j,w); arc(j,i,w); }
    static M det(Matrix a) {
        int n = int(a.size());
        M ans = 1;
        for (int i = 0; i < n; ++i) {
            int j = i;
            while (j < n && !a[j][i]) ++j;
            if(j == n) return 0;
            if(i != j) std::swap(a[i], a[j]), ans = -ans;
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
        if(d.size() == 1) return d[0] == 0;
        long long sum = 0;
        for (int &v : d) {
            if(v < 1) return 0;
            sum += --v;
        }
        return sum == int(d.size()) - 2 ? M::multinomial(d) : M(0);
    }
    // det(A+xB). Normalize the leading matrix one row at a time.
    static std::vector<M> pencil(Matrix a, Matrix b) {
        int n = int(a.size()), shift = 0;
        assert(int(b.size()) == n);
        M scale = 1;
        for (int i = 0; i < n; ++i) {
            for (;;) {
                for (int j = 0; j < i; ++j) if(M t = b[i][j]) {
                    for (int l = 0; l < n; ++l) {
                        a[i][l] -= t*a[j][l];
                        b[i][l] -= t*b[j][l];
                    }
                }
                int col = i;
                while (col < n && !b[i][col]) ++col;
                if(col == n) {
                    // Multiplying this constant row by x adds one known factor.
                    if(++shift > n) return std::vector<M>(n+1);
                    a[i].swap(b[i]);
                    continue;
                }
                if(col != i) {
                    scale = -scale;
                    for (auto *m : {&a,&b}) for (auto &row : *m) std::swap(row[i],row[col]);
                }
                scale *= b[i][i];
                M inv = b[i][i].inv();
                for (int j = 0; j < n; ++j) a[i][j] *= inv, b[i][j] *= inv;
                break;
            }
        }
        for (int i = n-1; i >= 0; --i)
            for (int j = 0; j < i; ++j) for (int l = 0; l < n; ++l) a[j][l] -= b[j][i]*a[i][l];
        // Similarity reductions preserve det(xI+A). Zero below the subdiagonal.
        for (int i = 1; i < n; ++i) {
            int p = i;
            while (p < n && !a[p][i-1]) ++p;
            if(p == n) continue;
            if(p != i) {
                a[p].swap(a[i]);
                for (auto &row : a) std::swap(row[p],row[i]);
            }
            M inv = a[i][i-1].inv();
            for (int j = i+1; j < n; ++j) {
                M t = a[j][i-1]*inv;
                for (int l = i-1; l < n; ++l) a[j][l] -= t*a[i][l];
                for (auto &row : a) row[i] += t*row[j];
            }
        }
        // Expand the last column of each leading principal minor.
        Matrix f(n+1); f[0] = {scale};
        for (int i = 0; i < n; ++i) {
            f[i+1].resize(i+2);
            for (int j = 0; j <= i; ++j) f[i+1][j+1] = f[i][j];
            M prod = 1;
            for (int j = i; j >= 0; --j) {
                M t = prod*a[j][i];
                for (int k = 0; k <= j; ++k) f[i+1][k] += t*f[j][k];
                if(j) prod *= -a[j][j-1];
            }
        }
        auto &r = f.back();
        r.erase(r.begin(),r.begin()+shift);
        r.resize(n+1);
        return r;
    }
    static std::vector<M> degree_distribution(int n, const std::vector<std::pair<int,int>> &edges) {
        Trees a(n), b(n);
        for (auto [i,j] : edges) (i == n-1 || j == n-1 ? b : a).edge(i,j);
        return pencil(std::move(a.minor),std::move(b.minor));
    }
};
} // namespace comb
#endif
#include <utility>

namespace comb {
template <class M = mint> struct Paths {
    using Point = std::pair<int,int>;
    static M ways(Point a, Point b) {
        int x = b.first-a.first, y = b.second-a.second;
        return x < 0 || y < 0 ? M(0) : M::C(x+y,x);
    }
    static M avoid(Point end, std::vector<Point> blocked) {
        blocked.erase(std::remove_if(blocked.begin(), blocked.end(), [&](Point p) {
            return p.first < 0 || p.second < 0 || p.first > end.first || p.second > end.second;
        }), blocked.end());
        std::sort(blocked.begin(), blocked.end());
        blocked.erase(std::unique(blocked.begin(), blocked.end()), blocked.end());
        blocked.push_back(end);
        std::vector<M> dp;
        for (Point p : blocked) {
            M r = ways({0,0},p);
            for (int j = 0; j < int(dp.size()); ++j) r -= dp[j] * ways(blocked[j],p);
            dp.push_back(r);
        }
        return dp.back();
    }
    // lo[x] <= y <= hi[x] in column x; steps right or up.
    static M corridor(int height, const std::vector<int> &lo, const std::vector<int> &hi) {
        assert(height >= 0 && !lo.empty() && lo.size()==hi.size());
        std::vector<M> f(height+1); f[0] = 1;
        for (std::size_t x = 0; x < lo.size(); ++x) for (int y = 0; y <= height; ++y) {
            if(y < lo[x] || y > hi[x]) f[y] = 0; else if(y) f[y] += f[y-1];
        }
        return f.back();
    }
    // LGV gives the signed sum. To count directly require compatible endpoints.
    static M lgv(const std::vector<Point> &from, const std::vector<Point> &to,
                 const std::vector<Point> &blocked = {}) {
        assert(from.size()==to.size());
        int n = int(from.size());
        typename Trees<M>::Matrix a(n,std::vector<M>(n));
        for (int i = 0; i < n; ++i) {
            auto translate = [&](Point p) { return Point{p.first-from[i].first,p.second-from[i].second}; };
            std::vector<Point> obs; for (auto p : blocked) obs.push_back(translate(p));
            for (int j = 0; j < n; ++j) a[i][j] = avoid(translate(to[j]),obs);
        }
        return Trees<M>::det(std::move(a));
    }
};
} // namespace comb
#endif
