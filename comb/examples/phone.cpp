#ifndef CP_COMB_HOLONOMIC_HPP
#define CP_COMB_HOLONOMIC_HPP
#ifndef CP_COMB_RECURRENCE_HPP
#define CP_COMB_RECURRENCE_HPP
#ifndef CP_COMB_FPS_HPP
#define CP_COMB_FPS_HPP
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
#include <utility>
#include <tuple>
#include <initializer_list>
#include <stdexcept>

namespace cp {
// Coefficients in ascending order. Precision n means modulo x^n.
template <class M = mint> struct FPS : std::vector<M> {
    using V = std::vector<M>;
    using V::V;
    FPS(V v) : V(std::move(v)) {}
    int len() const { return int(this->size()); }
    M at_or_zero(int i) const { return i >= 0 && i < len() ? (*this)[i] : M(0); }
    M eval(M x) const {
        M y = 0;
        for (M c : *this | std::views::reverse) y = y*x+c;
        return y;
    }
    FPS eval(const V &xs) const;
    FPS eval(std::initializer_list<M> xs) const { return eval(V(xs)); }
    static FPS interpolate(const V &xs, const V &ys);
    FPS pre(int n) const {
        if(n < 0) throw std::invalid_argument("FPS: negative precision");
        FPS r(this->begin(), this->begin() + std::min(n, len())); r.resize(n);
        return r;
    }
    FPS rev() const { return FPS(this->rbegin(), this->rend()); }
    // Keep trailing zeroes as precision until trim() is explicitly requested.
    int deg() const {
        int d = len()-1;
        while (d >= 0 && !(*this)[d]) --d;
        return d;
    }
    int ord() const {
        int i = 0;
        while (i < len() && !(*this)[i]) ++i;
        return i;
    }
    void trim() { this->resize(deg()+1); }
    FPS &operator+=(const FPS &b) {
        if(len() < b.len()) this->resize(b.len());
        for (int i = 0; i < b.len(); ++i) (*this)[i] += b[i];
        return *this;
    }
    FPS &operator-=(const FPS &b) {
        if(len() < b.len()) this->resize(b.len());
        for (int i = 0; i < b.len(); ++i) (*this)[i] -= b[i];
        return *this;
    }
    FPS &operator*=(FPS b) {
        *this = NTT<M>::multiply(std::move(*this),std::move(b));
        return *this;
    }
    FPS &operator*=(M c) { for (M &x : *this) x *= c; return *this; }
    FPS &operator/=(M c) { return *this *= c.inv(); }
    FPS &operator<<=(int k) {
        if(k < 0) throw std::invalid_argument("FPS: negative shift");
        this->insert(this->begin(),k,M(0));
        return *this;
    }
    FPS &operator>>=(int k) {
        if(k < 0) throw std::invalid_argument("FPS: negative shift");
        this->erase(this->begin(),this->begin()+std::min(k,len()));
        return *this;
    }
    friend FPS operator+(FPS a, const FPS &b) { a += b; return a; }
    friend FPS operator-(FPS a, const FPS &b) { a -= b; return a; }
    friend FPS operator*(FPS a, M c) { a *= c; return a; }
    friend FPS operator*(M c, FPS a) { a *= c; return a; }
    friend FPS operator/(FPS a, M c) { a /= c; return a; }
    friend FPS operator<<(FPS a, int k) { a <<= k; return a; }
    friend FPS operator>>(FPS a, int k) { a >>= k; return a; }
    friend FPS operator*(FPS a, FPS b) { return NTT<M>::multiply(std::move(a), std::move(b)); }
    FPS mul_pre(const FPS &b, int n) const {
        if(n < 0) throw std::invalid_argument("FPS: negative precision");
        if(!n) return {};
        V r = NTT<M>::multiply(V(this->begin(),this->begin()+std::min(n,len())),
                               V(b.begin(),b.begin()+std::min(n,b.len())));
        r.resize(n);
        return FPS(std::move(r));
    }
    // Balanced multiplication modulo x^n, empty product = 1.
    static FPS product(std::vector<FPS> factors, int n) {
        if(n < 0) throw std::invalid_argument("product: negative precision");
        if(factors.empty()) return FPS{1}.pre(n);
        for (auto &f : factors) if(f.len() > n) f.resize(n);
        for (int h = 1; h < int(factors.size()); h *= 2)
            for (int i = 0; i+h < int(factors.size()); i += 2*h) {
                auto &f = factors[i]; f *= std::move(factors[i+h]);
                if(f.len() > n) f.resize(n);
            }
        factors[0].resize(n);
        return std::move(factors[0]);
    }
    using Sparse = std::vector<std::pair<int,M>>;
    FPS mul_sparse(const Sparse &terms, int n) const {
        if(n < 0) throw std::invalid_argument("negative precision");
        FPS r(n);
        for (auto [j,c] : terms) {
            if(j < 0) throw std::invalid_argument("negative degree");
            for (int i = 0; i < std::min(len(),n-j); ++i) r[i+j] += c*(*this)[i];
        }
        return r;
    }
    FPS div_sparse(const Sparse &terms, int n) const {
        FPS r = pre(n);
        M c = 0;
        for (auto [j,x] : terms) {
            if(j < 0) throw std::invalid_argument("negative degree");
            if(!j) c += x;
        }
        c = c.inv();
        for (int i = 0; i < n; ++i) {
            for (auto [j,x] : terms) if(j && j <= i) r[i] -= x*r[i-j];
            r[i] *= c;
        }
        return r;
    }
    FPS diff() const {
        FPS r(std::max(0, len() - 1));
        for (int i = 1; i < len(); ++i) r[i - 1] = (*this)[i] * i;
        return r;
    }
    FPS integral() const {
        M::reserve(len());
        FPS r(len() + 1);
        for (int i = 0; i < len(); ++i) r[i + 1] = (*this)[i] / M(i + 1);
        return r;
    }
    FPS inv(int n) const {
        if(n < 0 || !at_or_zero(0)) throw std::invalid_argument("FPS: inv: require nonzero constant");
        if(!n) return {};
        FPS g{(*this)[0].inv()}, a, b;
        while (g.len() < n) {
            int k = g.len(), m = std::min(n,2*k);
            if(k < 32 || !NTT<M>::supports(2*k)) {
                g = g.mul_pre(FPS{2}-mul_pre(g,m),m);
                continue;
            }
            // Cyclic wraparound only affects [0,k). Keep the high half
            // of A*g, reuse the spectrum of g for the Newton correction.
            if(k == 32) {
                int cap = 2*k;
                while (cap < n && cap < (1<<29) && NTT<M>::supports(2*cap)) cap *= 2;
                a.reserve(cap); b.reserve(cap); g.reserve(std::min(n,cap));
            }
            a.assign(this->begin(),this->begin()+std::min(m,len())); a.resize(2*k);
            b.assign(g.begin(),g.end()); b.resize(2*k);
            NTT<M>::butterfly(a); NTT<M>::butterfly(b);
            for (int i = 0; i < 2*k; ++i) a[i] *= b[i];
            NTT<M>::butterfly(a,true);
            std::fill_n(a.begin(),k,M(0));
            NTT<M>::butterfly(a);
            for (int i = 0; i < 2*k; ++i) a[i] *= b[i];
            NTT<M>::butterfly(a,true);
            for (int i = k; i < m; ++i) g.push_back(-a[i]);
        }
        return g;
    }
    FPS log(int n) const {
        if(n < 0 || n > M::mod() || at_or_zero(0) != 1) throw std::invalid_argument("FPS: log: require constant one and valid precision");
        if(!n) return {};
        return pre(n).diff().mul_pre(inv(n-1),n-1).integral();
    }
private:
    // G' = F'G (exp) or FG' = alpha F'G (power). After normalization
    // each nonzero term j contributes (weight - i*scale)*G[i-j].
    template <bool Exp> FPS sparse_series(int n, M alpha, M constant) const {
        if(n > M::mod()) return {};
        struct Term { int j; M weight, scale; };
        std::vector<Term> terms;
        M unit = Exp ? M(1) : (*this)[0].inv();
        for (int j = 1; j < std::min(n,len()); ++j) if((*this)[j]) {
            if(terms.size() == 16) return {};
            M v = (*this)[j]*unit;
            terms.push_back({j,(alpha+1)*j*v,Exp ? M(0) : v});
        }
        FPS g(n); g[0] = constant;
        if(terms.empty()) return g;
        M::reserve(n-1);
        for (int i = 1; i < n; ++i) {
            M t = 0;
            for (auto &e : terms) {
                if(e.j > i) break;
                if constexpr (Exp) t += e.weight*g[i-e.j];
                else t += (e.weight-i*e.scale)*g[i-e.j];
            }
            g[i] = t/M(i);
        }
        return g;
    }
public:
    FPS exp(int n) const {
        if(n < 0 || n > M::mod() || at_or_zero(0)) throw std::invalid_argument("FPS: exp: require zero constant and valid precision");
        if(!n) return {};
        FPS g = sparse_series<true>(n,0,1);
        if(!g.empty()) return g;
        M::reserve(n-1);
        g = {1};
        while (g.len() < n) {
            int k = g.len(), m = std::min(n,2*k), h = m-k;
            // G*F'-G' starts at k-1, beyond the degree of G'. Only
            // h coefficients of 1/G are needed to recover F-log G.
            FPS error = NTT<M>::middle_product(g,pre(m).diff());
            error = error.mul_pre(g.inv(h),h);
            for (int j = 0; j < h; ++j) error[j] /= M(k+j);
            FPS high = g.mul_pre(error,h);
            g.insert(g.end(),high.begin(),high.end());
        }
        return g;
    }
    FPS pow(long long k, int n) const {
        if(k < 0 || n < 0) throw std::invalid_argument("FPS: pow: negative exponent or precision");
        if(!k) return FPS{1}.pre(n);
        int i = ord();
        if(i == len() || !n || i > (n - 1) / k) return FPS(n);
        int shift = int(i * k), m = n - shift;
        M c = (*this)[i];
        FPS u(this->begin()+i,this->begin()+i+std::min(m,len()-i));
        M lead = c.pow(k);
        FPS r = u.template sparse_series<false>(m,M(k),lead);
        if(r.empty()) r = ((u/c).log(m)*M(k)).exp(m)*lead;
        r <<= shift;
        return r;
    }
    std::optional<FPS> sqrt(int n) const {
        if(n < 0 || M::mod() == 2) throw std::invalid_argument("FPS: sqrt: invalid precision or characteristic");
        int i = 0;
        while (i < n && !at_or_zero(i)) ++i;
        if(i == n) return FPS(n);
        if(i & 1) return std::nullopt;
        auto c = (*this)[i].sqrt();
        if(!c) return std::nullopt;
        FPS u(this->begin()+i,this->begin()+std::min(n,len()));
        M half = M(2).inv();
        FPS g = u.template sparse_series<false>(n-i,half,*c);
        if(g.empty()) g = {*c};
        while (g.len() < n-i) {
            int k = g.len(), h = std::min(k,n-i-k);
            // (U-G^2)/(2G) starts at degree k.
            FPS residual = g*g;
            for (int j = 0; j < h; ++j) residual[j] = (u.at_or_zero(k+j)-residual.at_or_zero(k+j))*half;
            FPS high = residual.mul_pre(g.inv(h),h);
            g.insert(g.end(),high.begin(),high.end());
        }
        g <<= i/2; g.resize(n);
        return g;
    }
    std::pair<FPS, FPS> divmod(FPS d) const {
        FPS a = *this; a.trim(); d.trim();
        if(!d.len()) throw std::invalid_argument("divmod: zero polynomial");
        int n = a.len() - d.len() + 1;
        if(n <= 0) return {{}, a};
        // Euclid typically removes only one or two leading terms.
        if(std::min(n,d.len()) <= 24) {
            FPS q(n); M inv = d.back().inv();
            for (int i = n-1; i >= 0; --i) {
                q[i] = a[i+d.len()-1]*inv;
                if(q[i]) for (int j = 0; j < d.len(); ++j) a[i+j] -= q[i]*d[j];
            }
            a.trim();
            return {std::move(q),std::move(a)};
        }
        FPS q = a.rev().mul_pre(d.rev().inv(n),n).rev(), r = a - q * d;
        r.trim();
        return {q, r};
    }
private:
    // Rows represent two consecutive remainders in the original basis.
    struct Reduction {
        FPS x{1}, y, u, v{1};
        void step(const FPS &q) {
            x -= q*u; y -= q*v;
            x.swap(u); y.swap(v);
        }
        std::pair<FPS,FPS> apply(const FPS &a, const FPS &b) const {
            FPS c = x*a+y*b, d = u*a+v*b;
            c.trim(); d.trim();
            return {std::move(c),std::move(d)};
        }
        Reduction operator*(const Reduction &b) const {
            return {x*b.x+y*b.u, x*b.y+y*b.v, u*b.x+v*b.u, u*b.y+v*b.v};
        }
    };
    // Trimmed inputs, deg a > deg b. Stop at the first pair with
    // deg c >= m > deg d, where m = ceil(deg a / 2).
    static Reduction half_gcd(const FPS &a, const FPS &b) {
        int m = a.len()/2;
        if(b.len() <= m) return {};
        if(m <= 64) {
            Reduction r;
            FPS c = a, d = b;
            while (d.len() > m) {
                auto [q,t] = c.divmod(d);
                r.step(q);
                c = std::move(d); d = std::move(t);
            }
            return r;
        }
        Reduction r = half_gcd(a>>m,b>>m);
        auto [c,d] = r.apply(a,b);
        if(d.len() <= m) return r;
        auto [q,t] = c.divmod(d);
        r.step(q);
        if(t.len() <= m) return r;
        // Shift so halving deg(d)-shift lands exactly at m-shift.
        int shift = 2*m-(d.len()-1);
        return half_gcd(d>>shift,t>>shift)*r;
    }
    template <bool Extended> static std::tuple<FPS,FPS,FPS> euclid(FPS a, FPS b) {
        a.trim(); b.trim();
        // Finish the smaller problem first. Lift just its final Bezout
        // row, instead of updating two long rows at every small division.
        Reduction basis;
        constexpr int cutoff = Extended ? 1024 : 8192;
        if(!b.empty() && std::max(a.len(),b.len()) > cutoff) {
            if(a.len() > b.len() && b.len() > a.len()/2) {
                basis = half_gcd(a,b);
                std::tie(a,b) = basis.apply(a,b);
            }
            if(!b.empty()) {
                auto [q,t] = a.divmod(b);
                if constexpr (Extended) basis.step(q);
                a = std::move(b); b = std::move(t);
            }
            auto [g,x,y] = euclid<Extended>(std::move(a),std::move(b));
            if constexpr (Extended) {
                FPS u = x*basis.x+y*basis.u, v = x*basis.y+y*basis.v;
                u.trim(); v.trim();
                return {std::move(g),std::move(u),std::move(v)};
            }
            return {std::move(g),{},{}};
        }
        while (!b.empty()) {
            auto [q,r] = a.divmod(b);
            if constexpr (Extended) basis.step(q);
            a = std::move(b); b = std::move(r);
        }
        if(a.empty()) return {};
        M scale = a.back().inv(); a *= scale;
        if constexpr (Extended) {
            basis.x.trim(); basis.y.trim();
            basis.x *= scale; basis.y *= scale;
        }
        return {std::move(a),std::move(basis.x),std::move(basis.y)};
    }
public:
    // Field coefficients. The gcd is monic, and gcd(0,0) is empty.
    FPS gcd(FPS b) const { return std::get<0>(euclid<false>(*this,std::move(b))); }
    std::tuple<FPS,FPS,FPS> xgcd(FPS b) const { return euclid<true>(*this,std::move(b)); }
    FPS pow_mod(long long k, const FPS &d) const {
        if(k < 0 || d.deg() < 1) throw std::invalid_argument("pow_mod: invalid exponent or divisor");
        FPS r{1}, a = divmod(d).second;
        for (; k; k >>= 1) {
            if(k&1) r = (r*a).divmod(d).second;
            if(k > 1) a = (a*a).divmod(d).second;
        }
        return r;
    }
    std::optional<FPS> inv_mod(const FPS &d) const {
        if(d.deg() < 1) throw std::invalid_argument("inv_mod: positive degree required");
        auto [g,x,y] = xgcd(d);
        if(g.deg() != 0) return std::nullopt;
        return x.divmod(d).second;
    }
    // [d-1/d] Pade approximant from exactly 2d coefficients, Q(0)=1.
    std::optional<std::pair<FPS,FPS>> pade() const {
        if(!len() || len()%2) throw std::invalid_argument("pade: expected 2d coefficients, d > 0");
        FPS a(len()+1), b = *this; a.back() = 1; b.trim();
        Reduction r = half_gcd(a,b);
        FPS q = std::move(r.v); q.trim();
        if(!q.at_or_zero(0)) return std::nullopt;
        q /= q[0];
        FPS p = b.mul_pre(q,len()/2); p.trim();
        return std::make_pair(std::move(p),std::move(q));
    }
    // f(x+c)
    FPS shift(M c) const {
        FPS a(len()), b(len());
        M t = 1;
        for (int i = 0; i < len(); ++i, t *= c) {
            a[len() - 1 - i] = (*this)[i] * M::fac(i);
            b[i] = t * M::ifac(i);
        }
        FPS r = (a * b).pre(len()).rev();
        for (int i = 0; i < len(); ++i) r[i] *= M::ifac(i);
        return r;
    }
};
// Reuse the product tree when several polynomials share the same points.
template <class M = mint> struct ProductTree {
    using F = FPS<M>;
    using V = std::vector<M>;
    int n;
    std::vector<F> tree;
private:
    mutable V weights;
public:
    explicit ProductTree(const V &xs) : n(int(xs.size())), tree(2*n) {
        for (int i = 0; i < n; ++i) tree[n+i] = {-xs[i],1};
        for (int i = n-1; i > 0; --i) tree[i] = tree[2*i]*tree[2*i+1];
    }
    F eval(const F &a) const {
        F y(n);
        if(!n) return y;
        // Keep only the current path of remainders, then use Horner near the leaves.
        auto visit = [&](auto &&self, int i, const F &f) -> void {
            if(i >= n) {
                y[i-n] = f.eval(-tree[i][0]);
                return;
            }
            if(f.len() <= 32 || f.len() < tree[i].len()) {
                self(self,2*i,f);
                self(self,2*i+1,f);
            } else {
                F r = f.divmod(tree[i]).second;
                self(self,2*i,r);
                self(self,2*i+1,r);
            }
        };
        visit(visit,1,a);
        return y;
    }
    F interpolate(const V &y) const {
        if(y.size() != std::size_t(n)) throw std::invalid_argument("interpolate: size mismatch");
        if(!n) return {};
        if(weights.empty()) {
            F d = eval(tree[1].diff());
            for (M x : d) if(!x) throw std::invalid_argument("interpolate: duplicate points");
            weights = M::batch_inv(d);
        }
        auto combine = [&](auto &&self, int i) -> F {
            if(i >= n) return F{y[i-n]*weights[i-n]};
            return self(self,2*i)*tree[2*i+1]+self(self,2*i+1)*tree[2*i];
        };
        return combine(combine,1).pre(n);
    }
};
template <class M> FPS<M> FPS<M>::eval(const V &xs) const {
    if(len() > 32 && xs.size() > 4) return ProductTree<M>(xs).eval(*this);
    FPS y; y.reserve(xs.size()); for (M x : xs) y.push_back(eval(x));
    return y;
}
template <class M> FPS<M> FPS<M>::interpolate(const V &xs, const V &ys) {
    if(xs.size() != ys.size()) throw std::invalid_argument("interpolate: size mismatch");
    return ProductTree<M>(xs).interpolate(ys);
}
using Poly = FPS<>;
} // namespace cp
#endif

namespace cp {
template <class M> class LinearRecurrence;
template <class M = mint> struct Recurrence {
    using F = FPS<M>;
    // Shortest relation a[i] = sum c[j-1] a[i-j] consistent with the samples.
    static F infer(const F &a) {
        F p{1}, b{1};
        int l = 0, gap = 1;
        M last = 1;
        for (int i = 0; i < a.len(); ++i) {
            M err = a[i];
            for (int j = 1; j <= l; ++j) err += p[j] * a[i - j];
            if(!err) { ++gap; continue; }
            F old = p;
            p.resize(std::max(p.len(), gap + b.len()));
            M scale = err / last;
            for (int j = 0; j < b.len(); ++j) p[j + gap] -= scale * b[j];
            if(2 * l <= i) {
                b = old;
                last = err;
                l = i + 1 - l;
                gap = 1;
            } else ++gap;
        }
        F c(l); for (int j = 0; j < l; ++j) c[j] = -p[j + 1];
        return c;
    }
private:
    friend class LinearRecurrence<M>;
    static F reflect(F a) {
        for (int i = 1; i < a.len(); i += 2) a[i] = -a[i];
        return a;
    }
    static F parity(F a, int bit) {
        int n = (a.len()+1-bit)/2;
        for (int i = 0; i < n; ++i) a[i] = a[2*i+bit];
        a.resize(n);
        return a;
    }
    // DIF order pairs w and -w. Q(w)Q(-w) is already sampled at w^2.
    static bool spectral_step(F &p, F &q, int bit) {
        if(std::min(p.len(),q.len()) <= 32 || std::max(p.len(),q.len()) > (1<<29)) return false;
        int lp = p.len()+q.len()-1, lq = q.len(), size = 1;
        while (size < std::max(lp,2*lq-1)) size *= 2;
        if(!NTT<M>::supports(size)) return false;
        p.resize(size); q.resize(size);
        NTT<M>::butterfly(p); NTT<M>::butterfly(q);
        for (int i = 0; i < size; i += 2) {
            p[i] *= q[i+1]; p[i+1] *= q[i];
            q[i/2] = q[i]*q[i+1];
        }
        q.resize(size/2);
        NTT<M>::butterfly(p,true); NTT<M>::butterfly(q,true);
        p.resize(lp); q.resize(lq);
        p = parity(std::move(p),bit);
        return true;
    }
    static F denominator(const F &c) {
        F q(c.len()+1); q[0] = 1;
        for (int i = 0; i < c.len(); ++i) q[i+1] = -c[i];
        return q;
    }
public:
    // Bostan-Mori: [x^n] p/q
    static M coeff(F p, F q, long long n) {
        if(n < 0 || !q.at_or_zero(0)) throw std::invalid_argument("coeff: invalid index or denominator");
        for (; n; n >>= 1) {
            if(spectral_step(p,q,n&1)) continue;
            F b = reflect(q);
            p = parity(std::move(p)*b,n&1);
            q = parity(std::move(q)*std::move(b),0);
        }
        return p.at_or_zero(0)/q[0];
    }
    static M nth(const F &a, const F &c, long long n) {
        if(n < 0 || a.len() < c.len()) throw std::invalid_argument("nth: invalid index or initial terms");
        if(n < c.len()) return a[n];
        F q = denominator(c), p = a.mul_pre(q,c.len());
        return coeff(std::move(p),std::move(q),n);
    }
    // Kitamasa: x^n modulo x^d - c[0]x^(d-1) - ... - c[d-1].
    static M kitamasa(const F &a, const F &c, long long n) {
        int d = c.len();
        if(d <= 0 || a.len() < d || n < 0) throw std::invalid_argument("kitamasa: invalid terms or index");
        auto mul = [&](const F &u, const F &v) {
            F z(2*d-1);
            for (int i = 0; i < d; ++i)
                for (int j = 0; j < d; ++j) z[i+j] += u[i]*v[j];
            for (int i = 2*d-2; i >= d; --i)
                for (int j = 1; j <= d; ++j) z[i-j] += z[i]*c[j-1];
            return z.pre(d);
        };
        F x(d), r(d); r[0] = 1;
        if(d == 1) x[0] = c[0];
        else x[1] = 1;
        for (; n; n >>= 1, x = mul(x,x)) if(n&1) r = mul(r,x);
        M ans = 0;
        for (int i = 0; i < d; ++i) ans += a[i]*r[i];
        return ans;
    }
    // sum_j p[j](i) a[i-j] = 0 from i = initial.size().
    static F polynomial(F initial, const std::vector<F> &p, int n) {
        if(p.empty() || initial.len()+1 < int(p.size()) || n < 0) throw std::invalid_argument("polynomial: invalid recurrence");
        for (int i = initial.len(); i < n; ++i) {
            M s = 0;
            for (int j = 1; j < int(p.size()); ++j) s -= initial[i-j]*p[j].eval(i);
            initial.push_back(s/p[0].eval(i));
        }
        return initial.pre(n);
    }
};

// Many queries on the same sequence. Level i stores Q_i(-x), independent
// of the index bits. The denominator constant remains 1 at every level.
template <class M = mint> class LinearRecurrence {
    using R = Recurrence<M>;
    using F = FPS<M>;
    F initial, c, numerator;
    mutable std::vector<F> reflected;
public:
    LinearRecurrence(const F &a, F coefficients) : c(std::move(coefficients)) {
        if(a.len() < order()) throw std::invalid_argument("LinearRecurrence: missing initial terms");
        initial = a.pre(order());
        if(!order()) return;
        F q = R::denominator(c);
        numerator = initial.mul_pre(q,order());
        reflected.push_back(R::reflect(std::move(q)));
    }
    static LinearRecurrence infer(const F &samples) { return {samples,R::infer(samples)}; }
    int order() const { return c.len(); }
    const F &coefficients() const { return c; }
    M nth(long long n) const {
        if(n < 0) throw std::invalid_argument("nth: negative index");
        if(!order()) return 0;
        if(n < order()) return initial[n];
        F p = numerator;
        for (int i = 0; n; n >>= 1, ++i) {
            if(i == int(reflected.size())) {
                const F &b = reflected.back();
                F q = R::parity(b*R::reflect(b),0);
                reflected.push_back(R::reflect(std::move(q)));
            }
            p = R::parity(std::move(p)*reflected[i],n&1);
        }
        return p[0];
    }
    // Half-open intervals. Prefix sums have denominator (1-x)Q.
    M prefix(long long end) const {
        if(end < 0) throw std::invalid_argument("prefix: negative end");
        return end && order() ? R::coeff(numerator,R::denominator(c)*F{1,-1},end-1) : M(0);
    }
    M sum(long long l, long long r) const {
        if(l < 0 || l > r) throw std::invalid_argument("sum: invalid interval");
        return prefix(r)-prefix(l);
    }
    // Sample x^start (x^step)^i in the characteristic quotient ring.
    F stride(long long start, long long step, int count) const {
        if(start < 0 || step < 0 || count < 0) throw std::invalid_argument("stride: negative parameter");
        F out(count);
        if(!order() || !count) return out;
        F d = R::denominator(c).rev(), x{0,1};
        F a = x.pow_mod(start,d), b = x.pow_mod(step,d);
        for (int i = 0; i < count; ++i) {
            for (int j = 0; j < a.len(); ++j) out[i] += a[j]*initial[j];
            if(i+1 < count) a = (a*b).divmod(d).second;
        }
        return out;
    }
    M kitamasa(long long n) const {
        if(n < 0) throw std::invalid_argument("kitamasa: negative index");
        return order() ? R::kitamasa(initial,c,n) : M(0);
    }
};
} // namespace cp
#endif

namespace cp {
// p[0](i) a_i + ... + p[r](i) a_{i-r} = 0 from i = initial.size().
template <class M = mint> struct Holonomic {
    using F = FPS<M>;
    using Matrix = std::vector<std::vector<F>>;
    // B(x,h) = A(x+h-1)...A(x). h must be a power of two.
    static Matrix block(Matrix a, int h) {
        int r = int(a.size());
        if(h <= 0 || (h&(h-1))) throw std::invalid_argument("block length");
        for (const auto &row : a) if(int(row.size()) != r) throw std::invalid_argument("square matrix required");
        for (int len = 1; len < h; len *= 2) {
            Matrix b(r,std::vector<F>(r));
            for (int i = 0; i < r; ++i) {
                for (int k = 0; k < r; ++k) if(!a[i][k].empty()) {
                    F left = a[i][k].shift(len);
                    for (int j = 0; j < r; ++j) if(!a[k][j].empty()) b[i][j] += left*a[k][j];
                }
            }
            a.swap(b);
        }
        return a;
    }
    static M nth(const F &initial, std::vector<F> p, long long n) {
        int r = int(p.size())-1, start = initial.len();
        if(n < 0 || r < 1 || r > start) throw std::invalid_argument("invalid recurrence");
        if(n < start) return initial[n];
        int d = 0;
        for (auto &f : p) {
            f.trim();
            d = std::max(d,f.deg());
        }
        if(!d) {
            F c(r);
            for (int j = 0; j < r; ++j) c[j] = -p[j+1].at_or_zero(0)/p[0].at_or_zero(0);
            return Recurrence<M>::nth(F(initial.end()-r,initial.end()),c,n-(start-r));
        }
        long long steps = n-start+1;
        int h = 1;
        while (h < (1<<29) && 1LL*h*h < steps/d) h *= 2;
        if(steps/h >= (1<<29) || 1LL*d*h >= std::min(M::mod(),1<<29))
            throw std::length_error("Holonomic: block degree or count too large");
        int count = int(steps/h);
        Matrix a(r,std::vector<F>(r));
        for (int j = 0; j < r; ++j) a[0][j] = p[j+1]*M(-1);
        for (int i = 1; i < r; ++i) a[i][i-1] = p[0];
        a = block(std::move(a),h);
        F den = block({{p[0]}},h)[0][0], points(count);
        for (int i = 0; i < count; ++i) points[i] = start+1LL*i*h;
        ProductTree<M> tree(points);
        for (auto &row : a)
            for (F &f : row) f = tree.eval(f);
        den = tree.eval(den);
        F v(initial.rbegin(),initial.rbegin()+r), w(r);
        M scale = 1;
        for (int t = 0; t < count; ++t) {
            std::ranges::fill(w,M(0));
            for (int i = 0; i < r; ++i)
                for (int j = 0; j < r; ++j) w[i] += a[i][j][t]*v[j];
            v.swap(w); scale *= den[t];
        }
        for (long long t = 1LL*h*count; t < steps; ++t) {
            M x = start+t, q = p[0].eval(x);
            w[0] = 0;
            for (int j = 0; j < r; ++j) w[0] -= p[j+1].eval(x)*v[j];
            for (int i = 1; i < r; ++i) w[i] = q*v[i-1];
            v.swap(w); scale *= q;
        }
        if(!scale) throw std::domain_error("Holonomic: singular leading coefficient");
        return v[0]/scale;
    }
};
} // namespace cp
#endif

using namespace cp;

int main() {
    int n;
    std::cin >> n;
    mint older = 1, last = 1;
    for (int i = 2; i <= n; ++i) {
        mint cur = last+(i-1)*older;
        older = last; last = cur;
    }
    mint pairs = 1, sum = 1;
    for (int j = 1; 2*j <= n; ++j) {
        pairs *= 2*j-1;
        sum += mint::C(n,2*j)*pairs;
    }
    auto block = Holonomic<>::nth({1,1},{{1},{-1},{1,-1}},n);
    std::cout << last << ' ' << sum << ' ' << block << '\n';
}
