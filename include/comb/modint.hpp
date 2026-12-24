#pragma once
#include <algorithm>
#include <cstdint>
#include <cassert>
#include <iostream>
#include <optional>
#include <vector>
#include <stdexcept>
#include <utility>
#include <string>
#include <string_view>
#include <concepts>
#include <ranges>
#include <limits>

// 静态模整数。求逆前保证当前元素与模数互素。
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

// 已确认 p 为质数。只对规范化的模整数调用，奇质数时分解 p−1 的二次幂部分。
template <class M> std::optional<M> prime_sqrt(M x) {
    using U = std::uint64_t;
    const U p = M::mod();
    if (!x.val() || p == 2) return x;
    const U half = (p - 1) / 2;
    if (x.pow(half) != 1) return std::nullopt;
    U q = p - 1;
    int s = 0;
    while (!(q & 1)) q >>= 1, ++s;
    M r = x.pow((q + 1) / 2);
    if (s > 1) {
        U z = 2;
        while (M(z).pow(half) == 1) ++z;
        M c = M(z).pow(q), t = x.pow(q);
        while (t != 1) {
            M u = t;
            int i = 0;
            while (u != 1) u *= u, ++i;
            M b = c.pow(U(1) << (s - i - 1));
            r *= b;
            c = b * b;
            t *= c;
            s = i;
        }
    }
    return r.val() < (-r).val() ? r : -r;
}
}

template <int P = 998244353> class ModInt {
    static_assert(P > 1);
    using M = ModInt;
    using ll = long long;
    int v = 0;
    inline static std::vector<M> f, g;
public:
    // mod 返回当前类型的编译期模数 P。
    static constexpr int mod() { return P; }
    // 默认值为 0。整数构造自动归到 [0,P)，支持负数和 64 位无符号数。
    constexpr ModInt() = default;
    constexpr ModInt(ll x) : v(int(x % P)) { if(v < 0) v += P; }
    template <std::unsigned_integral T> requires (sizeof(T) >= 8)
    constexpr ModInt(T x) : v(int(x%P)) {}
    // decimal 逐位读取带可选正负号的十进制字符串，适用于超出 long long 的整数。
    static M decimal(std::string_view s) { return detail::parse_decimal<M>(s); }
    // is_prime 判断模数 P 是否为质数，可用于 if constexpr。
    static constexpr bool is_prime() { return detail::prime(P); }
    // val 取 [0,P) 内的整数代表元，用于下标、输出或与普通整数交互。
    constexpr int val() const { return v; }
    // to_string 将标准余数转为十进制字符串，供 dbg 和容器打印使用。
    std::string to_string() const { return std::to_string(v); }
    // 转为 bool 判断余数是否非零。合数模下非零也可能不可逆。
    explicit constexpr operator bool() const { return v != 0; }
    // 一元负号取加法逆元。加、减、乘及其复合赋值都会自动取模。
    constexpr M operator-() const { return v ? P - v : 0; }
    constexpr M &operator+=(M b) { v = detail::add_mod(v,b.v,P); return *this; }
    constexpr M &operator-=(M b) { v = detail::sub_mod(v,b.v,P); return *this; }
    constexpr M &operator*=(M b) { v = ll(v) * b.v % P; return *this; }
    // 除法等价于乘以除数的逆元，要求除数与 P 互素。
    M &operator/=(M b) { return *this *= b.inv(); }
    friend constexpr M operator+(M a, M b) { return a += b; }
    friend constexpr M operator-(M a, M b) { return a -= b; }
    friend constexpr M operator*(M a, M b) { return a *= b; }
    friend M operator/(M a, M b) { return a /= b; }
    // 相等比较判断是否同余，排序按 [0,P) 内的代表元比较。
    friend constexpr bool operator==(M a, M b) { return a.v == b.v; }
    friend constexpr bool operator!=(M a, M b) { return !(a == b); }
    friend constexpr bool operator<(M a, M b) { return a.v < b.v; }
    // 输出标准余数。输入读取 long long 后取模，超长输入改用 decimal。
    friend std::ostream &operator<<(std::ostream &s, M a) { return s << a.v; }
    friend std::istream &operator>>(std::istream &s, M &a) {
        ll x;
        if(s >> x) a = x;
        return s;
    }
    // try_inv 尝试求乘法逆元，不存在时返回 std::nullopt，合数模也能用。
    std::optional<M> try_inv() const { return detail::inverse_mod(*this); }
    // pow 用快速幂计算 x 的 k 次方，k 为 0 时返回 1，负指数要求 x 可逆。
    M pow(long long k) const { return detail::signed_power(*this,k); }
    // batch_inv 按原顺序返回每个元素的逆元。全部元素须可逆，只求逆一次。
    static std::vector<M> batch_inv(const std::vector<M> &a) { return detail::batch_inverse(a); }
    // inv 返回乘法逆元，优先查阶乘表。不可逆时抛出 std::bad_optional_access。
    M inv() const {
        if(v && v < int(f.size())) return f[v-1]*g[v];
        return try_inv().value();
    }
    // binomial_range 求 C(n,k)，质数模下 0 ≤ from ≤ k ≤ to < P，结果下标为 k−from。
    static std::vector<M> binomial_range(ll n, int from, int to) {
        if(from > to) return {};
        if(n < 0 || from < 0 || to >= P) throw std::invalid_argument("binomial_range: require n >= 0 and 0 <= from <= to < mod");
        std::vector<M> row(to-from+1);
        int a = int(n%P);
        if(from > a) return row;
        to = std::min(to,a);
        if(a < int(f.size())) {
            for (int k = from; k <= to; ++k) row[k-from] = f[a]*g[k]*g[a-k];
            return row;
        }
        int w = to-from, start = std::min(from,a-to);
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
        if(start != from) std::ranges::reverse(row | std::views::take(w+1));
        return row;
    }
    // sqrt 求质数模下的平方根，返回较小的非负根，无解返回 std::nullopt。
    std::optional<M> sqrt() const {
        if constexpr (!is_prime()) throw std::invalid_argument("sqrt: prime modulus required");
        return detail::prime_sqrt(*this);
    }
    // primitive_root 返回质数模下的最小正原根，可用于构造 NTT 单位根，首次计算后缓存。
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
    // reserve 预计算阶乘和逆阶乘至至少 n。要求 P 为质数且 0 ≤ n < P，同模数共享缓存。
    static void reserve(int n) {
        if(n < 0 || n >= P) throw std::out_of_range("factorial: require 0 <= n < mod");
        if constexpr (!is_prime()) throw std::invalid_argument("factorial: prime modulus required");
        int l = int(f.size());
        if(n < l) return;
        n = int(std::min<ll>(P - 1, std::max<ll>(n, 2LL * l - 1)));
        f.reserve(n+1); g.reserve(n+1);
        f.resize(n+1); g.resize(n+1);
        if(!l) f[0] = g[0] = 1, l = 1;
        for (int i = l; i <= n; ++i) f[i] = f[i - 1] * i;
        g[n] = f[n].try_inv().value();
        for (int i = n; i > l; --i) g[i - 1] = g[i] * i;
    }
    // cached_through 返回已缓存的最大下标，空表返回 -1。
    static int cached_through() { return int(f.size())-1; }
    // clear_cache 释放本模数的阶乘和逆阶乘表，不影响已有模整数的值。
    static void clear_cache() { std::vector<M>().swap(f); std::vector<M>().swap(g); }
    // fac 返回 n!，下标超出缓存时自动扩表。
    static M fac(int n) { reserve(n); return f[n]; }
    // ifac 返回 1/n!，用于抵消排列中重复计数的顺序。
    static M ifac(int n) { reserve(n); return g[n]; }
    // perm 排列数 A(n,k)，从 n 个不同元素中有序选 k 个，不放回。要求 n < P。
    static M perm(int n, int k) {
        if(k < 0 || k > n) return 0;
        reserve(n);
        return f[n] * g[n - k];
    }
    // C 组合数 C(n,k)，从 n 个不同元素中无序选 k 个。要求 n < P，k 越界返回 0。
    static M C(int n, int k) {
        if(k < 0 || k > n) return 0;
        reserve(n);
        return f[n] * g[k] * g[n - k];
    }
    // H 可重组合数，从 n 类中可重复地无序选 k 个，相当于 C(n+k−1,k)。H(0,0)=1。
    static M H(int n, int k) {
        if(n <= 0) return n == 0 && k == 0;
        return k < 0 ? M(0) : choose(1LL*n-1+k,k);
    }
    // C_large 适合 n 大、较短一侧 min(k,n−k) < P 的组合数。要求质数模，不扩表。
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
    // lucas 按 P 进制拆分组合数，逐位调用 C 扩表，适合小质数模和大 n、k。
    static M lucas(ll n, ll k) {
        if(k < 0 || k > n) return 0;
        M r = 1;
        for (; k; k /= P, n /= P) {
            if(k % P > n % P) return 0;
            r *= C(n % P, k % P);
        }
        return r;
    }
    // choose 通用质数模组合数。逐位选择查表或短边连乘，limit 限制触发扩表的下标。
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
    // multinomial_lucas 大计数多项式系数，求各类数量为 parts 的不同排列数，总数可达 P 以上。
    static M multinomial_lucas(const std::vector<ll> &parts) {
        ll n = 0;
        M r = 1;
        for (ll c : parts) {
            if(c < 0 || c > std::numeric_limits<ll>::max()-n) throw std::invalid_argument("invalid count");
            n += c; r *= choose(n,c);
        }
        return r;
    }
    // nonzero_count 统计第 n 行中 C(n,k) 模质数 P 非零的项数，k ∈ [0,n]。
    static unsigned long long nonzero_count(ll n) {
        if(n < 0 || !is_prime()) throw std::invalid_argument("nonzero_count: require n >= 0 and prime");
        unsigned long long r = 1;
        for (; n; n /= P) r *= n%P+1;
        return r;
    }
    // multinomial 多项式系数，求 (Σc)! / ∏c!，各类数量非负且总数小于质数 P。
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
    // generalized 广义组合数 C(x,k)，允许负数或模意义下的分数上标，要求质数模且 k < P。
    static M generalized(M x, int k) {
        if(k < 0) return 0;
        if(!(k < P)) throw std::invalid_argument("generalized: invalid index");
        M r = ifac(k);
        for (int i = 0; i < k; ++i) r *= x-i;
        return r;
    }
    // binomial_series 返回 (1+t)^x 的前 n 项系数，下标 k ∈ [0,n) 对应 C(x,k)，0 ≤ n ≤ P。
    static std::vector<M> binomial_series(M x, int n) {
        if(!(0 <= n && n <= P)) throw std::invalid_argument("binomial_series: invalid index");
        if(!n) return {};
        reserve(n-1);
        std::vector<M> a(n,1); for (int i = 1; i < n; ++i) a[i] = a[i-1]*(x-(i-1))/M(i);
        return a;
    }
    // falling 下降阶乘 x(x−1)…(x−k+1)，无需除法，k 为 0 时返回 1。
    static M falling(M x, int k) {
        if(!(k >= 0)) throw std::invalid_argument("falling: invalid index");
        M r = 1;
        for (int i = 0; i < k; ++i) r *= x-i;
        return r;
    }
};
// 类外重载，dbg 和容器打印可直接调用 to_string(x)，按标准余数输出。
template <int P> std::string to_string(ModInt<P> x) { return x.to_string(); }

// 常用模数。只保留一行生效，切换时也要注释掉默认行。
using mint = ModInt<>;  // 默认 998244353
// using mint = ModInt<998'244'353>;
// using mint = ModInt<1'000'000'007>;
// using mint = ModInt<1'000'000'009>;
// using mint = ModInt<1'004'535'809>;
// using mint = ModInt<469'762'049>;
// using mint = ModInt<167'772'161>;
}
