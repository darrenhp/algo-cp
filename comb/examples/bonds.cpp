#ifndef CP_COMB_STRUCTURES_HPP
#define CP_COMB_STRUCTURES_HPP
#ifndef CP_COMB_ROOK_HPP
#define CP_COMB_ROOK_HPP
#include <bit>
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
#include <stdexcept>
#include <utility>

namespace cp {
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
        for (int s = 0; s < size; ++s) r[std::popcount(unsigned(s))] += f[s];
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
} // namespace cp
#endif
#include <string>
#include <stdexcept>

namespace cp {
template <class M = mint> struct Structures {
    using V = std::vector<M>;
    // Compatibility helpers for one-shot queries.
    static V rooks(const std::vector<unsigned> &board) { return RookBoard<M>(board).rooks(); }
    static M hits(const std::vector<unsigned> &board, int k = 0) {
        if(k < 0 || k > int(board.size())) return 0;
        return RookBoard<M>(board).hits(k);
    }
    // Number of permutations with l left and r right records.
    static M records(int n, int l, int r) {
        if(!n) return l == 0 && r == 0;
        if(l <= 0 || r <= 0 || l > n || r > n-l+1) return 0;
        int k = l+r-2;
        V a(k+1); a[0] = 1;
        for (int i = 1; i < n; ++i) {
            for (int j = std::min(i,k); j > 0; --j) a[j] = a[j-1]+(i-1)*a[j];
            a[0] = 0;
        }
        return a[k]*M::C(k,l-1);
    }
    // Maximal constant runs. allowed contains distinct positive lengths.
    static V runs(int n, M colors, const std::vector<int> &allowed) {
        V a(n+1); a[0] = 1;
        for (int i = 1; i <= n; ++i) {
            for (int d : allowed) {
                assert(d > 0);
                if(i >= d) a[i] += i == d ? colors : (colors-1)*a[i-d];
            }
        }
        return a;
    }
    // Inclusion-exclusion on bonds between successive copies of each symbol.
    static M separated(const std::vector<int> &counts) {
        V a{1};
        for (int c : counts) if(c) {
            assert(c > 0);
            V b(a.size()+c);
            for (int j = 1; j <= c; ++j) {
                M t = M::C(c-1,j-1)*M::ifac(j);
                if((c-j)%2) t = -t;
                for (int i = 0; i < int(a.size()); ++i) b[i+j] += t*a[i];
            }
            a.swap(b);
        }
        M ans = 0;
        for (int j = 0; j < int(a.size()); ++j) ans += a[j]*M::fac(j);
        return ans;
    }
    // Goulden-Jackson for one nonempty word over the given alphabet.
    // Weight each occurrence by z. z=0 forbids the word.
    static V cluster(int n, M alphabet, const std::string &word, M z = 0) {
        int m = int(word.size());
        if(!m) throw std::invalid_argument("empty word");
        std::vector<int> pi(m), offsets;
        for (int i = 1; i < m; ++i) {
            int j = pi[i-1];
            while (j && word[j] != word[i]) j = pi[j-1];
            pi[i] = j+(word[i]==word[j]);
        }
        for (int j = pi.back(); j; j = pi[j-1]) offsets.push_back(m-j);
        V f(n+1), tail(n+1); f[0] = 1;
        for (int i = 1; i <= n; ++i) {
            if(i >= m) {
                tail[i] = f[i-m];
                for (int d : offsets) tail[i] += tail[i-d];
                tail[i] *= z-1;
            }
            f[i] = alphabet*f[i-1]+tail[i];
        }
        return f;
    }
    // Position 0 means absent. Otherwise first ending or last starting position (1-based).
    static V occurrence(int n, M alphabet, const std::string &word, bool last = false) {
        V a = cluster(n,alphabet,word), result(n+1);
        result[0] = a[n];
        M free = 1;
        for (int i = n; i >= 1; --i) {
            result[last ? n-i+1 : i] = (alphabet*a[i-1]-a[i])*free;
            free *= alphabet;
        }
        return result;
    }
    // Rooted unlabeled trees: (n-1)r[n] = sum b[j]r[n-j].
    static V rooted(int n) {
        V r(n+1), b(n+1); if(n) r[1] = 1;
        for (int i = 1; i <= n; ++i) {
            if(i > 1) {
                for (int j = 1; j < i; ++j) r[i] += b[j]*r[i-j];
                r[i] /= i-1;
            }
            for (int j = i; j <= n; j += i) b[j] += i*r[i];
        }
        return r;
    }
    static V unrooted(int n) {
        V r = rooted(n), u = r;
        for (int i = 2; i <= n; ++i) {
            M t = i%2 ? M(0) : -r[i/2];
            for (int j = 1; j < i; ++j) t += r[j]*r[i-j];
            u[i] -= t/2;
        }
        return u;
    }
    // Dyck word <-> preorder of a plane rooted tree (parent indices).
    static std::vector<int> parents(const std::string &s) {
        std::vector<int> p{-1};
        int u = 0;
        for (char c : s) {
            if(c == '(') {
                p.push_back(u);
                u = int(p.size())-1;
            } else if(c == ')' && u) u = p[u];
            else throw std::invalid_argument("invalid Dyck word");
        }
        if(u) throw std::invalid_argument("unclosed edge");
        return p;
    }
    static std::string dyck(const std::vector<int> &p) {
        if(p.empty() || p[0] != -1) throw std::invalid_argument("root required");
        int u = 0;
        std::string s;
        for (int i = 1; i < int(p.size()); ++i) {
            while (u != p[i]) {
                if(!u) throw std::invalid_argument("not preorder");
                s += ')';
                u = p[u];
            }
            s += '(';
            u = i;
        }
        while (u) s += ')', u = p[u];
        return s;
    }
};
} // namespace cp
#endif

using namespace cp;

int main() {
    int n;
    std::cin >> n;
    std::vector<int> counts(n); for (int &c : counts) std::cin >> c;
    std::cout << Structures<>::separated(counts) << std::endl;
}
