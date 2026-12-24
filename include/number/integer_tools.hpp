#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <functional>
#include <numeric>
#include <limits>
#include <tuple>
#include <utility>

// 整数根、幂和与整除分块 · 整数根 O(k log n)，快速幂 O(log n)
// 试除候选根避免连乘溢出。二进制倍增同时维护底数幂和前缀幂和。另提供组合数对数、二次方程实根和区间异或。
// interval_xor 与 quotient_ranges 使用闭区间 [from,to]。power_sum 的指数范围为 [0,n)。
#include <vector>
namespace cp {
// 反求使 floor(n/x)=q 的整数除数闭区间 [from,to]。bound>0 查 [1,bound]，
// bound<0 查 [bound,−1]，无解返回 {1,0}。O(1)。参考并致谢 suisen-cp 的 find_denominators.hpp。
namespace detail {
inline std::pair<long long, long long> divisor_bounds(__int128 n, __int128 q, long long bound) {
    if (!bound)
        return {1, 0};
    if (bound < 0)
        n = -n;
    // 对正 d 有 floor(−a/d)=−1−floor((a−1)/d)。提升位宽后再取反以容纳最小负数。
    if (n < 0) {
        n = -1 - n;
        q = -1 - q;
    }
    if (q < 0)
        return {1, 0};
    __int128 from = n / (q + 1) + 1, to = bound < 0 ? -__int128(bound) : bound;
    if (q)
        to = std::min(to, n / q);
    if (from > to)
        return {1, 0};
    if (bound < 0)
        return {-to, -from};
    return {from, to};
}
} // namespace detail
inline std::pair<long long, long long>
floor_denominators(long long n, long long q, long long bound = std::numeric_limits<long long>::max()) {
    return detail::divisor_bounds(n, q, bound);
}
// 同上，改查 ceil(n/x)=q。仍以 from>to 表示空区间。
inline std::pair<long long, long long>
ceil_denominators(long long n, long long q, long long bound = std::numeric_limits<long long>::max()) {
    return detail::divisor_bounds(-__int128(n), -__int128(q), bound);
}


// 枚举使 l≤(x xor mask)<r 的不交半开区间，O(64)。mask=0 时为原区间的二进制分解。
// 输入允许 r=2⁶⁴，回调接收 128 位端点，顺序不保证递增，返回 false 提前结束。
template<class Emit>
void xor_intervals(std::uint64_t mask,__uint128_t l,__uint128_t r,Emit emit) {
    using W=__uint128_t;
    assert(l<=r && r<=(W(1)<<64));
    while(l<r){
        W len=l?(l&-l):(W(1)<<64);
        while(len>r-l)len>>=1;
        // 整块的低位遍历全部取值，只需异或高位。
        W a=(l^mask)&-len;
        if(!emit(a,a+len))return;
        l+=len;
    }
}
// 非负整数进制转换，数位按高位在前，前导零折叠。零返回 {0}。O(输入长度 × 输出长度)。
inline std::vector<unsigned> convert_base(const std::vector<unsigned>&digits,unsigned from,unsigned to) {
    assert(from>=2&&to>=2);
    std::vector<unsigned>out{0};
    for(unsigned d:digits){
        assert(d<from);
        std::uint64_t carry=d;
        for(auto &v:out){
            carry+=std::uint64_t(v)*from;
            v=carry%to;
            carry/=to;
        }
        while(carry){out.push_back(carry%to);carry/=to;}
    }
    std::ranges::reverse(out);
    return out;
}
// n 非负，k 正，返回向下取整的 k 次根。乘法前比较商，避免溢出。
inline std::uint64_t kth_root(std::uint64_t n, unsigned k) {
    assert(k);
    if (k == 1 || n < 2)
        return n;
    if (k >= 64)
        return 1;
    std::uint64_t a = 1, b = std::uint64_t(1) << ((std::bit_width(n) + k - 1) / k);
    while (a + 1 < b) {
        auto m = std::midpoint(a, b);
        auto x = n;
        for (unsigned i = 0; i < k && x; ++i)
            x /= m;
        (x ? a : b) = m;
    }
    return a;
}
inline std::uint64_t binary_gcd(std::uint64_t a, std::uint64_t b) {
    if (!a || !b)
        return a | b;
    int k = std::countr_zero(a | b);
    a >>= std::countr_zero(a);
    while (b) {
        b >>= std::countr_zero(b);
        if (a > b)
            std::swap(a, b);
        b -= a;
    }
    return a << k;
}
// 闭区间 [from,to] 逐项异或。
inline std::uint64_t interval_xor(std::uint64_t from, std::uint64_t to) {
    assert(from <= to);
    auto pref = [](std::uint64_t x) { return std::array<std::uint64_t, 4>{x, 1, x + 1, 0}[x % 4]; };
    return pref(to) ^ (from ? pref(from - 1) : 0);
}
// 枚举 [1,n] 内商相同的极大闭区间，回调参数为 from、to、商。
inline void quotient_ranges(long long n, auto visit) {
    for (long long l = 1; l <= n;) {
        auto q = n / l, r = n / q;
        visit(l, r, q);
        if (r == n)
            break;
        l = r + 1;
    }
}
template <class T, class Op = std::multiplies<>>
T power_op(T a, unsigned long long n, T one = T(1), Op op = {}) {
    for (; n; n >>= 1) {
        if (n & 1)
            one = op(one, a);
        if (n > 1)
            a = op(a, a);
    }
    return one;
}
// 返回 a^n 和从 a^0 到 a^(n-1) 的和，不要求除法。
template <class T> std::pair<T, T> power_sum(T a, unsigned long long n) {
    T x = 1, s = 0, p = 1;
    for (; n; n >>= 1) {
        if (n & 1) {
            s += x * p;
            x *= a;
        }
        if (n > 1) {
            p += a * p;
            a *= a;
        }
    }
    return {x, s};
}
inline long double log_binomial(long long n, long long k) {
    assert(0 <= k && k <= n);
    k = std::min(k, n - k);
    if (k < 10000) {
        long double s = 0;
        for (int i = 1; i <= k; ++i)
            s += std::log((n - k + i) / (long double)i);
        return s;
    }
    return std::lgamma(n + 1.L) - std::lgamma(k + 1.L) - std::lgamma(n - k + 1.L);
}
// 返回不同实根的个数和排序后的根，恒等式返回 -1。
inline std::tuple<int, long double, long double> quadratic_roots(long double a, long double b,
                                                                 long double c) {
    if (a == 0) {
        if (b == 0)
            return {c == 0 ? -1 : 0, 0, 0};
        return {1, -c / b, -c / b};
    }
    auto d = std::fma(-4 * a, c, b * b);
    if (d < 0)
        return {0, 0, 0};
    if (d == 0)
        return {1, -b / (2 * a), -b / (2 * a)};
    auto q = -(b + std::copysign(std::sqrt(d), b)) / 2;
    auto x = q / a, y = c / q;
    return {2, std::min(x, y), std::max(x, y)};
}
} // namespace cp
