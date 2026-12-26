#pragma once
#include <cassert>
#include <cstdint>
#include <utility>

// 威佐夫博弈与斐波那契取石。
namespace cp {

// 判断 K 阶威佐夫博弈是否先手必败。除单堆取石外，还可从两堆各取正数颗，取量之差的绝对值须小于 K。
inline bool is_k_wythoff_losing(long long a, long long b, long long K) {
    assert(K >= 1);
    if (a < 0 || b < 0) return false;
    if (a > b) std::swap(a, b);
    if ((b - a) % K != 0) return false;
    // 设 m = (b-a)/K。必败时 a-m 是方程 t(t+b-a) = m² 的非负根向下取整。
    // 用相邻两个整数夹住根，因子均不超过 2⁶³，乘积可用有符号 128 位数精确表示。
    __int128 m = (b - a) / K, x = a - m, y = b - m;
    return x >= 0 && x * y <= m * m && m * m < (x + 1) * (y + 1);
}

// 判断普通威佐夫博弈是否先手必败。每步可取一堆或从两堆等量取，空局面 (0,0) 必败。
inline bool is_wythoff_losing(long long a, long long b) {
    return is_k_wythoff_losing(a, b, 1);
}

// 求斐波那契取石的最小必胜首取量，无必胜走法返回 0。首步不能取完，此后最多取上一步的两倍。
inline long long fibonacci_nim_winning_move(long long n) {
    if (n <= 1) return 0;
    long long f1 = 1, f2 = 1;
    // 只生成不超过 n 的项，避免计算下一项时溢出。
    while (f1 <= n - f2) {
        long long next = f1 + f2;
        f1 = f2;
        f2 = next;
    }
    long long last_taken = 0, orig = n;
    // 从大到小做不相邻斐波那契分解，最后选中的最小项就是首取候选。
    while (n > 0) {
        if (f2 <= n) {
            n -= f2;
            last_taken = f2;
        }
        long long prev = f2 - f1;
        f2 = f1;
        f1 = prev;
    }
    return (last_taken == orig) ? 0 : last_taken;
}

}
