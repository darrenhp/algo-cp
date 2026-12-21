#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <ranges>
#include <vector>

// 每步最多选 k 堆减少石子。逐位统计二进制中 1 的个数。
namespace cp {

inline bool is_moore_nim_k_losing(const std::vector<unsigned long long> &piles, int k) {
    assert(k >= 1);
    return std::ranges::all_of(std::views::iota(0, 64), [&](int bit) {
        return std::ranges::count_if(piles, [bit](unsigned long long x) {
            return ((x >> bit) & 1ULL) != 0;
        }) % (k + 1) == 0;
    });
}

inline unsigned long long welter_grundy(const std::vector<unsigned long long> &pos) {
    int n = static_cast<int>(pos.size());
    std::vector<bool> used(n, false);
    unsigned long long res = 0;
    while (true) {
        int best_i = -1, best_j = -1, best_tz = -1;
        for (int i = 0; i < n; ++i) if (!used[i]) {
            for (int j = i + 1; j < n; ++j) if (!used[j]) {
                unsigned long long diff = pos[i] ^ pos[j];
                if (diff == 0) continue;
                int tz = __builtin_ctzll(diff);
                if (tz > best_tz) {
                    best_tz = tz;
                    best_i = i;
                    best_j = j;
                }
            }
        }
        if (best_i == -1) break;
        used[best_i] = used[best_j] = true;
        res ^= ((pos[best_i] ^ pos[best_j]) - 1ULL);
    }
    for (int i = 0; i < n; ++i) if (!used[i]) res ^= pos[i];
    return res;
}

inline unsigned long long silver_dollar_grundy(std::vector<unsigned long long> pos) {
    std::ranges::sort(pos);
    int n = static_cast<int>(pos.size());
    unsigned long long ans = 0;
    for (int i = n - 1; i >= 0; i -= 2) {
        unsigned long long left_bound = (i == 0) ? 0ULL : (pos[i - 1] + 1ULL);
        ans ^= (pos[i] - left_bound);
    }
    return ans;
}

}
