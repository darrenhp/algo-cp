#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <ranges>
#include <utility>
#include <vector>

// 博弈方案计数与异或卷积。
namespace cp {

// 原地做异或卷积所需的变换，数组长度须为 2 的幂。invert 为真时做逆变换，要求 MOD 为奇质数。
template <long long MOD = 998244353LL>
inline void fwt_xor(std::vector<long long> &a, bool invert) {
    int n = static_cast<int>(a.size());
    assert((n & (n - 1)) == 0);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            for (int j = 0; j < len; ++j) {
                long long u = a[i + j];
                long long v = a[i + j + len];
                a[i + j] = (u + v) % MOD;
                a[i + j + len] = (u - v + MOD) % MOD;
            }
        }
    }
    if (invert) {
        // 计算模幂，用模逆元消去逆变换带来的长度倍数。
        auto mod_pow = [](long long base, long long exp) {
            long long res = 1;
            base %= MOD;
            while (exp > 0) {
                if (exp & 1) res = res * base % MOD;
                base = base * base % MOD;
                exp >>= 1;
            }
            return res;
        };
        long long inv_n = mod_pow(n, MOD - 2);
        for (auto &x : a) x = x * inv_n % MOD;
    }
}

// 从有限 SG 表猜测最短尾周期，返回 {0 基起点, 周期长度}。未发现时返回 {序列长度, 0}，不保证后续仍重复。
inline std::pair<int, int> detect_sg_period(const std::vector<int> &seq) {
    int n = static_cast<int>(seq.size());
    int check_len = std::max(8, n / 4);
    for (int period = 1; period <= n / 2; ++period) {
        int lo = std::max(period, n - check_len - period);
        // 检查样本末尾是否逐项等于向前平移一个候选周期的值。
        if (std::ranges::all_of(std::views::iota(lo, n), [&](int i) { return seq[i] == seq[i - period]; })) {
            int mu = n - period;
            while (mu > 0 && seq[mu - 1] == seq[mu - 1 + period]) --mu;
            return {mu, period};
        }
    }
    return {n, 0};
}

}
