#pragma once
#include <cassert>
#include <cmath>
#include <cstdint>
#include <utility>

// 威佐夫博弈与斐波那契取石。
namespace cp {

// 判断威佐夫博弈的非终局是否先手必败，每步可取一堆或两堆等量取。空局面 (0,0) 需另判为败。
inline bool is_wythoff_losing(long long a, long long b) {
    if (a > b) std::swap(a, b);
    long long k = b - a;
    static const long double PHI = (1.0L + std::sqrt(5.0L)) / 2.0L;
    long long expected_a = static_cast<long long>(PHI * static_cast<long double>(k));
    // 浮点估算只用于筛选候选位置，最后用整数平方比较。输入须保证转换及中间乘积不溢出。
    for (long long dk = -1; dk <= 1; ++dk) if (expected_a + dk == a) {
        __int128 lhs = static_cast<__int128>(2) * a - k;
        __int128 rhs = static_cast<__int128>(2) * a + 2 - k;
        __int128 five_k2 = static_cast<__int128>(5) * k * k;
        if ((lhs < 0 || lhs * lhs < five_k2) && rhs > 0 && five_k2 < rhs * rhs) return true;
    }
    return false;
}

// 判断 K 阶威佐夫博弈是否先手必败。除单堆取石外，还可从两堆各取正数颗，取量之差的绝对值须小于 K。
inline bool is_k_wythoff_losing(long long a, long long b, long long K) {
    assert(K >= 1);
    if (a < 0 || b < 0) return false;
    if (a > b) std::swap(a, b);
    if ((b - a) % K != 0) return false;
    long long m = (b - a) / K;
    if (m == 0) return a == 0;
    using i128 = __int128;
    using u128 = unsigned __int128;
    i128 lhs = static_cast<i128>(2) * a - static_cast<i128>(m) * (2 - K);
    i128 rhs = lhs + 2;
    if (rhs <= 0) return false;
    u128 mk = static_cast<u128>(m) * static_cast<u128>(K);
    u128 mu = static_cast<u128>(m);
    u128 prod = mk * mk + static_cast<u128>(4) * mu * mu;
    u128 r_u = static_cast<u128>(rhs);
    if (!(prod < r_u * r_u)) return false;
    if (lhs <= 0) return true;
    u128 l_u = static_cast<u128>(lhs);
    return l_u * l_u < prod;
}

// 求斐波那契取石的最小必胜首取量，无必胜走法返回 0。首步不能取完，此后最多取上一步的两倍。
inline long long fibonacci_nim_winning_move(long long n) {
    long long f1 = 1, f2 = 2;
    while (f2 <= n) {
        long long nxt = f1 + f2;
        f1 = f2;
        f2 = nxt;
    }
    long long last_taken = 0;
    long long orig = n;
    // 从大到小做不相邻斐波那契分解，最后选中的最小项就是首取候选。
    while (n > 0) {
        if (f1 <= n) {
            n -= f1;
            last_taken = f1;
        }
        long long prev = f2 - f1;
        f2 = f1;
        f1 = prev;
    }
    return (last_taken == orig) ? 0 : last_taken;
}

}
