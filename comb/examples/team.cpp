#ifndef CP_COMB_SETS_HPP
#define CP_COMB_SETS_HPP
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
#include <limits>
#include <utility>

namespace cp {
template <class M = mint> struct Sets {
    using V = std::vector<M>;
    using Layers = std::vector<V>;
    enum Op { OR, AND, XOR };

    static int bits(std::size_t n) {
        if(!std::has_single_bit(n) || n > (1u<<30))
            throw std::invalid_argument("Sets: expected 2^k entries, 0 <= k <= 30");
        return std::countr_zero(n);
    }
    // OR sums over subsets, AND over supersets. Blocks avoid a branch per mask.
    template <class T> static void sums(std::vector<T> &a, bool upper, bool inverse) {
        bits(a.size());
        int n = int(a.size());
        for (int h = 1; h < n; h *= 2) {
            for (int l = 0; l < n; l += 2*h) {
                T *src = a.data()+l+(upper ? h : 0);
                T *dst = a.data()+l+(upper ? 0 : h);
                if(inverse) {
                    for (int j = 0; j < h; ++j) dst[j] -= src[j];
                } else {
                    for (int j = 0; j < h; ++j) dst[j] += src[j];
                }
            }
        }
    }
    static void subset_zeta(V &a) { sums(a,false,false); }
    static void subset_mobius(V &a) { sums(a,false,true); }
    static void superset_zeta(V &a) { sums(a,true,false); }
    static void superset_mobius(V &a) { sums(a,true,true); }

    static void transform(V &a, Op op = OR, bool inverse = false) {
        if(op != XOR) return sums(a,op==AND,inverse);
        bits(a.size());
        int n = int(a.size());
        for (int h = 1; h < n; h *= 2) {
            for (int l = 0; l < n; l += 2*h) {
                for (int i = l; i < l+h; ++i) {
                    M x = a[i], y = a[i+h];
                    a[i] = x+y;
                    a[i+h] = x-y;
                }
            }
        }
        if(inverse) {
            M scale = M(n).inv();
            for (M &x : a) x *= scale;
        }
    }
    static V convolve(V a, V b, Op op) {
        if(a.size() != b.size()) throw std::invalid_argument("Sets: size mismatch");
        transform(a,op); transform(b,op);
        for (auto &&[x,y] : std::views::zip(a,b)) x *= y;
        transform(a,op,true);
        return a;
    }
    // Frequency of each mask -> counts of nonempty indexed subsets by exact OR or AND.
    static V selections(std::vector<long long> freq, Op op = OR) {
        if(op == XOR) throw std::invalid_argument("selections: use OR or AND");
        long long total = 0;
        for (auto count : freq) {
            if(count < 0 || count > std::numeric_limits<long long>::max()-total)
                throw std::invalid_argument("Sets: invalid frequencies");
            total += count;
        }
        sums(freq,op==AND,false);
        V r(freq.size());
        for (int i = 0; i < int(r.size()); ++i) r[i] = M(2).pow(freq[i])-1;
        transform(r,op,true);
        return r;
    }
    // r[j][s] sums a[t] for t contained in s and |t|=j.
    static Layers ranked_zeta(const V &a) {
        int k = bits(a.size()), n = int(a.size());
        Layers r(k+1); for (auto &row : r) row.resize(n);
        for (int i = 0; i < n; ++i) r[std::popcount(unsigned(i))][i] = a[i];
        for (auto &row : r) subset_zeta(row);
        return r;
    }
    // Rank j lives at off[s]+j until multiplication. Afterwards that
    // slot holds degree |s|+j, the only degrees needed by supersets.
    class Workspace {
        friend struct Sets;
        std::vector<std::size_t> off;
        V x,y;
    public:
        void clear() { *this = Workspace{}; }
    };
    static V subset(const V &a, const V &b, Workspace &work) {
        if(a.size() != b.size()) throw std::invalid_argument("Sets: size mismatch");
        int k = bits(a.size()), n = int(a.size());
        auto &off = work.off;
        if(int(off.size()) != n+1) {
            off.resize(n+1);
            for (int s = 0; s < n; ++s) off[s+1] = off[s]+1+std::popcount(unsigned(s));
        }
        V &x = work.x, &y = work.y;
        x.assign(off[n],0); y.assign(off[n],0);
        for (int s = 0; s < n; ++s) {
            x[off[s+1]-1] = a[s];
            y[off[s+1]-1] = b[s];
        }
        for (int h = 1; h < n; h *= 2) {
            for (int l = 0; l < n; l += 2*h) {
                for (int s = l; s < l+h; ++s) {
                    auto i = off[s+h];
                    for (auto j = off[s]; j < off[s+1]; ++i, ++j) {
                        x[i] += x[j];
                        y[i] += y[j];
                    }
                }
            }
        }
        for (int s = 0; s < n; ++s) {
            int m = std::popcount(unsigned(s));
            M *u = x.data()+off[s], *v = y.data()+off[s];
            // Degree m+i reads only slots >= i, so overwrite in ascending order.
            for (int i = 0; i <= std::min(m,k-m); ++i) {
                M sum = 0;
                for (int j = i; j <= m; ++j) sum += u[j]*v[m+i-j];
                u[i] = sum;
            }
        }
        for (int h = 1; h < n; h *= 2) {
            for (int l = 0; l < n; l += 2*h) {
                for (int s = l; s < l+h; ++s) {
                    int m = std::popcount(unsigned(s));
                    M *dst = x.data()+off[s+h], *src = x.data()+off[s]+1;
                    for (int i = 0; i < std::min(m,k-m); ++i) dst[i] -= src[i];
                }
            }
        }
        V ans(n); for (int s = 0; s < n; ++s) ans[s] = x[off[s]];
        return ans;
    }
    static V subset(const V &a, const V &b) {
        Workspace work;
        return subset(a,b,work);
    }
    static V subset_compact(const V &a, const V &b) { return subset(a,b); }
    // Split by highest bit: exp(a + t*b) = exp(a) * (1+t*b), t^2=0.
    static V exp(const V &a) {
        bits(a.size());
        if(a[0] != 0) throw std::invalid_argument("Sets::exp needs a[0]=0");
        V r{1};
        for (int h = 1; h < int(a.size()); h *= 2) {
            V b = subset(r,V(a.begin()+h,a.begin()+2*h));
            r.insert(r.end(),b.begin(),b.end());
        }
        return r;
    }
    static V log(const V &a) {
        bits(a.size());
        if(a[0] != 1) throw std::invalid_argument("Sets::log needs a[0]=1");
        V r{0}, inv{1};
        for (int h = 1; h < int(a.size()); h *= 2) {
            V b = subset(inv,V(a.begin()+h,a.begin()+2*h));
            r.insert(r.end(),b.begin(),b.end());
            if(2*h == int(a.size())) break;
            V t = subset(inv,b); for (M x : t) inv.push_back(-x);
        }
        return r;
    }
    // d[j] = f^(j)(a[0]). Each new variable consumes one derivative.
    static V from_derivatives(const V &a, const V &d) {
        int k = bits(a.size());
        if(int(d.size()) <= k) throw std::invalid_argument("Sets: missing derivatives");
        Layers r(k+1); for (int j = 0; j <= k; ++j) r[j] = {d[j]};
        for (int h = 1; h < int(a.size()); h *= 2, --k) {
            V b(a.begin()+h,a.begin()+2*h);
            for (int j = 0; j < k; ++j) {
                V high = subset(r[j+1],b);
                r[j].insert(r[j].end(),high.begin(),high.end());
            }
            r.pop_back();
        }
        return std::move(r[0]);
    }
    static V inv(const V &a) {
        V d(bits(a.size())+1); d[0] = a[0].inv();
        for (int j = 1; j < int(d.size()); ++j) d[j] = -j*d[0]*d[j-1];
        return from_derivatives(a,d);
    }
    static V pow(const V &a, long long m) {
        if(m < 0) throw std::invalid_argument("Sets::pow needs a nonnegative exponent");
        V d(bits(a.size())+1);
        M falling = 1;
        for (int j = 0; j < int(d.size()) && j <= m; ++j) {
            d[j] = falling*a[0].pow(m-j);
            falling *= m-j;
        }
        return from_derivatives(a,d);
    }
    // Ordinary polynomial f in ascending order evaluated on a set series a.
    static V compose(const V &f, const V &a) {
        int k = bits(a.size());
        V d(k+1);
        for (M c : f | std::views::reverse) {
            for (int j = k; j; --j) d[j] = a[0]*d[j]+j*d[j-1];
            d[0] = a[0]*d[0]+c;
        }
        return from_derivatives(a,d);
    }
private:
    // Transpose of from_derivatives: coefficient of each formal derivative.
    static V derivative_weights(const V &a, V w) {
        Layers weights(1); weights[0] = std::move(w);
        for (int h = int(a.size())/2; h; h /= 2) {
            V b(a.begin()+h,a.begin()+2*h);
            Layers next(weights.size()+1,V(h));
            for (int j = 0; j < int(weights.size()); ++j) {
                const V &v = weights[j];
                // Complementing all low bits transposes multiplication by b.
                V z = subset(V(v.rbegin(),v.rbegin()+h),b);
                for (int i = 0; i < h; ++i) {
                    next[j][i] += v[i];
                    next[j+1][i] += z[h-1-i];
                }
            }
            weights.swap(next);
        }
        V r; r.reserve(weights.size()); for (auto &row : weights) r.push_back(row[0]);
        return r;
    }
public:
    // Unordered partitions of the full set by block count, without division by j!.
    static V partitions(const V &a) {
        bits(a.size());
        if(a[0] != 0) throw std::invalid_argument("partitions: blocks must be nonempty");
        V w(a.size()); w.back() = 1;
        return derivative_weights(a,std::move(w));
    }
    // Transpose of compose: r[i] = dot(w,a^i) for 0 <= i < m.
    static V project(const V &a, const V &w, int m) {
        int k = bits(a.size());
        if(w.size()!=a.size() || m < 0) throw std::invalid_argument("Sets::project: invalid size");
        if(!m) return {};
        V weights = derivative_weights(a,w);
        V d(k+1), r(m); d[0] = 1;
        for (M &x : r) {
            for (int j = 0; j <= k; ++j) x += d[j]*weights[j];
            for (int j = k; j; --j) d[j] = a[0]*d[j]+j*d[j-1];
            d[0] *= a[0];
        }
        return r;
    }
};

// One coefficient per subset of k labeled elements. Multiplication is disjoint union.
template <class M = mint> class SetFPS {
    using S = Sets<M>;
    using V = std::vector<M>;
    V a;
    static std::size_t length(int k) {
        if(k < 0 || k > 30) throw std::invalid_argument("SetFPS: dimension out of range");
        return std::size_t(1)<<k;
    }
    explicit SetFPS(V data) : a(std::move(data)) { S::bits(a.size()); }
    void check(const SetFPS &b) const {
        if(size() != b.size()) throw std::invalid_argument("SetFPS: dimension mismatch");
    }
public:
    using Workspace = typename S::Workspace;
    SetFPS multiply(const SetFPS &b, Workspace &work) const { return from_coeffs(S::subset(a,b.a,work)); }
    explicit SetFPS(int k = 0) : a(length(k)) {}
    static SetFPS from_coeffs(V data) { return SetFPS(std::move(data)); }
    static SetFPS one(int k) { SetFPS f(k); f[0] = 1; return f; }
    int bits() const { return S::bits(a.size()); }
    int size() const { return int(a.size()); }
    M &operator[](int mask) { return a[mask]; }
    const M &operator[](int mask) const { return a[mask]; }
    auto begin() { return a.begin(); }
    auto end() { return a.end(); }
    auto begin() const { return a.begin(); }
    auto end() const { return a.end(); }
    const V &coeffs() const & { return a; }
    V coeffs() && { return std::move(a); }
    friend bool operator==(const SetFPS &x, const SetFPS &y) { return x.a == y.a; }
    friend bool operator!=(const SetFPS &x, const SetFPS &y) { return !(x == y); }
    SetFPS &operator+=(const SetFPS &b) {
        check(b);
        for (int i = 0; i < size(); ++i) a[i] += b[i];
        return *this;
    }
    SetFPS &operator-=(const SetFPS &b) {
        check(b);
        for (int i = 0; i < size(); ++i) a[i] -= b[i];
        return *this;
    }
    friend SetFPS operator+(SetFPS x, const SetFPS &y) { x += y; return x; }
    friend SetFPS operator-(SetFPS x, const SetFPS &y) { x -= y; return x; }
    friend SetFPS operator*(const SetFPS &x, const SetFPS &y) {
        return from_coeffs(S::subset_compact(x.a,y.a));
    }
    friend SetFPS operator*(SetFPS x, M c) { for (M &v : x) v *= c; return x; }
    friend SetFPS operator*(M c, SetFPS x) { return std::move(x)*c; }
    SetFPS &operator*=(const SetFPS &b) { return *this = *this*b; }
    SetFPS inv() const { return from_coeffs(S::inv(a)); }
    SetFPS exp() const { return from_coeffs(S::exp(a)); }
    SetFPS log() const { return from_coeffs(S::log(a)); }
    SetFPS pow(long long m) const { return from_coeffs(S::pow(a,m)); }
    // Evaluate an ordinary polynomial on this set series.
    SetFPS compose(const V &f) const { return from_coeffs(S::compose(f,a)); }
    V project(const V &weights, int m) const { return S::project(a,weights,m); }
    V partitions() const { return S::partitions(a); }
};
} // namespace cp
#endif

using namespace cp;

// k skills, n candidates, target mask. Count nonempty teams by union or intersection.
int main() {
    int k, n, target;
    std::cin >> k >> n >> target;
    std::vector<long long> freq(1 << k);
    for (int i = 0, mask; i < n; ++i) {
        std::cin >> mask;
        ++freq[mask];
    }
    using S = Sets<>;
    auto by_union = S::selections(freq, S::OR);
    auto by_intersection = S::selections(freq, S::AND);
    std::cout << by_union[target] << ' ' << by_intersection[target] << '\n';
}
