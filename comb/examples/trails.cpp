#ifndef CP_COMB_GRAPH_COUNT_HPP
#define CP_COMB_GRAPH_COUNT_HPP
#include <bit>
#ifndef CP_COMB_TREES_HPP
#define CP_COMB_TREES_HPP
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
#include <utility>
#include <stdexcept>

namespace cp {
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
    // Weighted sum over trees using this specific undirected edge.
    M through(int i, int j, M weight = 1) const {
        Trees without = *this;
        without.edge(i,j,-weight);
        return count()-without.count();
    }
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
                    for (auto *m : {&a,&b})
                        for (auto &row : *m) std::swap(row[i],row[col]);
                }
                scale *= b[i][i];
                M inv = b[i][i].inv();
                for (int j = 0; j < n; ++j) a[i][j] *= inv, b[i][j] *= inv;
                break;
            }
        }
        for (int i = n-1; i >= 0; --i)
            for (int j = 0; j < i; ++j)
                for (int l = 0; l < n; ++l) a[j][l] -= b[j][i]*a[i][l];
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

// Keep the full Laplacian by deleting a dummy isolated vertex.
// Every non-root chooses one outgoing arc toward its component root.
template <class M = mint> class RootedForests {
    using T = Trees<M>;
    using Matrix = typename T::Matrix;
    T lap;
    int n;
    void check(int i) const {
        if(i < 0 || i >= n) throw std::out_of_range("RootedForests: vertex");
    }
public:
    explicit RootedForests(int size) : lap(size+1), n(size) {}
    void arc(int i, int j, M w = 1) { check(i); check(j); lap.arc(i,j,w); }
    void edge(int i, int j, M w = 1) { check(i); check(j); lap.edge(i,j,w); }
    // Raw (unsigned) complementary minor. Row and column sets are unordered.
    M minor(const std::vector<int> &rows, const std::vector<int> &cols) const {
        if(rows.size() != cols.size()) throw std::invalid_argument("minor: unequal deletion counts");
        auto keep = [&](const std::vector<int> &drop) {
            std::vector<bool> erased(n);
            for (int i : drop) {
                check(i);
                if(erased[i]) throw std::invalid_argument("minor: duplicate vertex");
                erased[i] = true;
            }
            std::vector<int> ids;
            for (int i = 0; i < n; ++i) if(!erased[i]) ids.push_back(i);
            return ids;
        };
        auto r = keep(rows), c = keep(cols);
        int d = int(r.size());
        Matrix a(d,std::vector<M>(d));
        for (int i = 0; i < d; ++i)
            for (int j = 0; j < d; ++j) a[i][j] = lap.minor[r[i]][c[j]];
        return T::det(std::move(a));
    }
    M fixed(const std::vector<int> &roots) const { return minor(roots,roots); }
    // Coefficient k counts forests with k chosen roots, including root weights.
    std::vector<M> distribution(const std::vector<M> &weights = {}) const {
        if(!weights.empty() && int(weights.size()) != n) throw std::invalid_argument("RootedForests: weights");
        Matrix b(n,std::vector<M>(n));
        for (int i = 0; i < n; ++i) b[i][i] = weights.empty() ? M(1) : weights[i];
        return T::pencil(lap.minor,std::move(b));
    }
};
} // namespace cp
#endif
#include <random>
#include <numeric>

namespace cp {
template <class M = mint> struct GraphCount {
    using Edges = std::vector<std::pair<int,int>>;
    using Matrix = typename Trees<M>::Matrix;
    // Directed in-arborescences toward root, parallel edges are distinct.
    static M rooted(int n, const Edges &e, int root) {
        Trees<M> tree(n,root);
        for (auto [u,v] : e) tree.arc(u,v);
        return Trees<M>::det(std::move(tree.minor));
    }
    // Count cyclic Euler tours on active vertices, with a specified first edge.
    static M best(int n, const Edges &e) {
        if(e.empty()) return 1;
        std::vector<int> out(n), in(n), id(n); for (auto [u,v] : e) ++out[u], ++in[v];
        if(in != out) return 0;
        int m = 0;
        M r = 1;
        for (int i = 0; i < n; ++i) if(out[i]) {
            id[i] = m++;
            if(out[i]-1 >= M::mod()) return 0;
            r *= M::fac(out[i]-1);
        }
        Trees<M> tree(m,id[e.front().first]);
        for (auto [u,v] : e) tree.arc(id[u],id[v]);
        return r*Trees<M>::det(std::move(tree.minor));
    }
    // A distinguished t -> s edge closes the trail, even when s == t.
    static M trails(int n, const Edges &e, int s, int t) {
        assert(0 <= s && s < n && 0 <= t && t < n);
        Edges closed; closed.reserve(e.size()+1);
        closed.emplace_back(t,s);
        closed.insert(closed.end(),e.begin(),e.end());
        return best(n,closed);
    }
    // Randomized one-sided test for general graph perfect matching.
    static bool tutte(int n, const Edges &e, unsigned seed = std::random_device{}()) {
        if(n%2) return false;
        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> dist(0,M::mod()-1);
        Matrix a(n,std::vector<M>(n));
        for (auto [u,v] : e) if(u != v) {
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
            if(u == v) r += r;
            else {
                if(p[u] > p[v]) std::swap(u,v);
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
            ans += (x-1).pow(r-t)*(y-1).pow(std::popcount(unsigned(s))-t);
        }
        return ans;
    }
};
} // namespace cp
#endif

using namespace cp;

int main() {
    int n, m, s, t;
    std::cin >> n >> m >> s >> t;
    GraphCount<>::Edges edges(m); for (auto &[u,v] : edges) std::cin >> u >> v;
    std::cout << GraphCount<>::trails(n,edges,s,t) << '\n';
}
