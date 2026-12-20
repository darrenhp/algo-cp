#ifndef CP_COMB_CONVOLUTION_HPP
#define CP_COMB_CONVOLUTION_HPP
#ifndef CP_COMB_NTT_HPP
#define CP_COMB_NTT_HPP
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

namespace cp {
namespace detail {
inline std::vector<int> crt_convolution(std::vector<int> a, std::vector<int> b, int mod);
}

template <class M = mint> struct NTT {
    using V = std::vector<M>;
    // Direct transforms need a prime field and an n-th root of unity.
    static bool supports(std::size_t n) {
        static constexpr bool prime = detail::prime(M::mod());
        return prime && std::has_single_bit(n) && (M::mod()-1)%n == 0;
    }
    // Forward DIF emits bit-reversed frequencies. Inverse DIT consumes
    // them in that order, avoiding permutations inside convolutions.
    static void butterfly(V &a, bool inverse = false) {
        if(!supports(a.size())) throw std::invalid_argument("NTT: unsupported modulus or transform length");
        int n = int(a.size());
        // Stage h uses roots[h+j] = omega_(2h)^j. Inversion uses the
        // same forward transform, with frequency indices negated.
        static thread_local V roots{0,1};
        while (int(roots.size()) < n) {
            int h = int(roots.size());
            M w = M::primitive_root().pow((M::mod()-1)/(2*h));
            roots.resize(2*h);
            for (int j = h; j < 2*h; j += 2) {
                roots[j] = roots[j/2];
                roots[j+1] = roots[j/2]*w;
            }
        }
        if(!inverse) {
            for (int h = n/2; h; h /= 2) {
                for (int i = 0; i < n; i += 2*h) {
                    for (int j = i; j < i+h; ++j) {
                        M x = a[j], y = a[j+h];
                        a[j] = x+y;
                        a[j+h] = (x-y)*roots[h+j-i];
                    }
                }
            }
            return;
        }
        for (int h = 1; h < n; h *= 2) {
            for (int i = 0; i < n; i += 2 * h) {
                for (int j = i; j < i + h; ++j) {
                    M x = a[j], y = roots[h+j-i] * a[j + h];
                    a[j] = x + y;
                    a[j + h] = x - y;
                }
            }
        }
        std::ranges::reverse(a | std::views::drop(1));
        M scale = M(n).inv();
        for (M &x : a) x *= scale;
    }
    // Public point values are always in natural frequency order.
    static void transform(V &a, bool inverse = false) {
        if(!supports(a.size())) throw std::invalid_argument("NTT: unsupported modulus or transform length");
        if(!inverse) butterfly(a);
        int n = int(a.size());
        for (int i = 1, j = 0; i < n; ++i) {
            int b = n >> 1;
            while (j & b) j ^= b, b >>= 1;
            j ^= b;
            if(i < j) std::swap(a[i], a[j]);
        }
        if(inverse) butterfly(a,true);
    }
    // Natural-order n-point evaluations -> 2n, assuming degree < n.
    static V doubling(const V &values) {
        if(!supports(2*values.size())) throw std::invalid_argument("doubling: unsupported length");
        int n = int(values.size());
        V odd = values, out(2*n); transform(odd,true);
        M w = M::primitive_root().pow((M::mod()-1)/(2*n)), t = 1;
        for (auto &x : odd) x *= t, t *= w;
        transform(odd);
        for (int i = 0; i < n; ++i) out[2*i] = values[i], out[2*i+1] = odd[i];
        return out;
    }
    // Fixed left operand. Cache a transform only when the modulus supports it.
    class Kernel {
        V data;
        int len, cap;
        bool fast;
    public:
        Kernel(V a, int max_length) : data(std::move(a)), len(int(data.size())), cap(max_length), fast(false) {
            if(cap < 0 || 1LL*len+cap > (1LL<<30)) throw std::invalid_argument("kernel: invalid length");
            if(std::min(len,cap) <= 24) return;
            int n = 1;
            while (n < len+cap-1) n *= 2;
            fast = supports(n);
            if(fast) {
                data.resize(n);
                butterfly(data);
            }
        }
        V operator()(V b) const {
            if(int(b.size()) > cap) throw std::length_error("kernel: operand too long");
            if(!fast || b.empty()) return multiply(data,std::move(b));
            int size = len+int(b.size())-1;
            b.resize(data.size()); butterfly(b);
            for (int i = 0; i < int(b.size()); ++i) b[i] *= data[i];
            butterfly(b,true); b.resize(size);
            return b;
        }
    };
private:
    static void cyclic_product(V &a, V &b, int n) {
        a.resize(n); b.resize(n);
        if(a == b) {
            V().swap(b);
            butterfly(a);
            for (M &x : a) x *= x;
        } else {
            butterfly(a); butterfly(b);
            for (int i = 0; i < n; ++i) a[i] *= b[i];
        }
        butterfly(a,true);
    }
public:
    // Coefficients min(lenA,lenB)-1 through max(lenA,lenB)-1 of A*B.
    static V middle_product(V a, V b) {
        if(a.empty() || b.empty()) return {};
        if(a.size() > b.size()) a.swap(b);
        if(b.size() > (1u<<30)) throw std::length_error("NTT: result too long");
        int l = int(a.size())-1, r = int(b.size()), n = 1;
        while (n < r) n *= 2;
        // Wraparound stops at degree l-1.
        if(l >= 24 && supports(n)) cyclic_product(a,b,n);
        else a = multiply(std::move(a),std::move(b));
        return V(a.begin()+l,a.begin()+r);
    }
    static V multiply(V a, V b) {
        if(a.empty() || b.empty()) return {};
        if(a.size()+b.size()-1 > (1u<<30)) throw std::length_error("NTT: result too long");
        int len = int(a.size()+b.size()-1);
        if(std::min(a.size(), b.size()) <= 24) {
            V c(len);
            for (int i = 0; i < int(a.size()); ++i)
                for (int j = 0; j < int(b.size()); ++j) c[i + j] += a[i] * b[j];
            return c;
        }
        int n = 1;
        while (n < len) n *= 2;
        if(!supports(n)) {
            if(n > (1<<24)) throw std::length_error("CRT: need padded length <= 2^24");
            auto values = [](V &v) {
                std::vector<int> r; r.reserve(v.size());
                for (M x : v) r.push_back(x.val());
                V().swap(v);
                return r;
            };
            auto c = detail::crt_convolution(values(a),values(b),M::mod());
            return V(c.begin(),c.end());
        }
        cyclic_product(a,b,n);
        a.resize(len);
        return a;
    }
};
namespace detail {
template <int P> inline std::vector<int> residue(const std::vector<int> &a, const std::vector<int> &b) {
    using M = ModInt<P>;
    auto c = NTT<M>::multiply({a.begin(),a.end()},{b.begin(),b.end()});
    std::vector<int> ans; for (M x : c) ans.push_back(x.val());
    return ans;
}
// Nonnegative residues, padded length <= 2^24. Reconstruct in mixed radix.
inline std::vector<int> crt_convolution(std::vector<int> a, std::vector<int> b, int mod) {
    if(mod <= 0) throw std::invalid_argument("CRT: modulus must be positive");
    if(a.empty() || b.empty()) return {};
    if(a.size()+b.size()-1 > (1<<24)) throw std::length_error("CRT: need padded length <= 2^24");
    for (auto *v : {&a,&b}) {
        for (int &x : *v) {
            x %= mod;
            if(x < 0) x += mod;
        }
    }
    constexpr int P = 167772161, Q = 469762049, R = 754974721;
    using B = ModInt<Q>;
    using C = ModInt<R>;
    auto x = residue<P>(a,b), y = residue<Q>(a,b), z = residue<R>(a,b);
    B u = B(P).inv();
    C v = (C(P)*Q).inv();
    for (int i = 0; i < int(x.size()); ++i) {
        int j = ((B(y[i])-x[i])*u).val();
        int k = ((C(z[i])-x[i]-C(P)*j)*v).val();
        x[i] = (x[i]+1LL*P*((j+1LL*Q*k)%mod))%mod;
    }
    return x;
}
} // namespace detail
} // namespace cp
#endif

namespace cp {
struct Convolution {
    template <int P> static std::vector<int> residue(const std::vector<int> &a, const std::vector<int> &b) {
        return detail::residue<P>(a,b);
    }
    static std::vector<int> any(std::vector<int> a, std::vector<int> b, int mod) {
        return detail::crt_convolution(std::move(a),std::move(b),mod);
    }
    using Matrix = std::vector<std::vector<mint>>;
    static Matrix bivariate(const Matrix &a, const Matrix &b) {
        if(a.empty() || b.empty() || a[0].empty() || b[0].empty()) return {};
        int w = int(a[0].size()+b[0].size()-1);
        auto pack = [w](const Matrix &m) {
            std::vector<mint> f((m.size()-1)*w+m[0].size());
            for (int i = 0; i < int(m.size()); ++i) {
                assert(m[i].size() == m[0].size());
                std::ranges::copy(m[i],f.begin()+i*w);
            }
            return f;
        };
        auto c = NTT<>::multiply(pack(a),pack(b));
        Matrix r;
        for (int i = 0; i < int(c.size()); i += w) r.emplace_back(c.begin()+i,c.begin()+i+w);
        return r;
    }
};
} // namespace cp
#endif
