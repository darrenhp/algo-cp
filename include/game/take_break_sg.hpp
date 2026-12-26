#pragma once
#include <algorithm>
#include <functional>
#include <map>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

// 取石与拆分博弈。独立子局面的 SG 值按位异或。
namespace cp {

// 求堆大小 0 到 max_n 的 SG 表。take_rule(n) 枚举剩余堆大小，split_rule(n) 枚举两堆大小，均须小于 n。
template <class TakeRule, class SplitRule>
std::vector<int> compute_take_break_sg(int max_n, TakeRule take_rule, SplitRule split_rule) {
    std::vector<int> sg(max_n + 1, 0);
    std::vector<int> seen(max_n * 2 + 16, -1);
    for (int n : std::views::iota(1, max_n + 1)) {
        for (int nxt : take_rule(n)) if (sg[nxt] < static_cast<int>(seen.size())) seen[sg[nxt]] = n;
        for (auto [a, b] : split_rule(n)) {
            int x = sg[a] ^ sg[b];
            if (x < static_cast<int>(seen.size())) seen[x] = n;
        }
        int mex = 0;
        while (mex < static_cast<int>(seen.size()) && seen[mex] == n) ++mex;
        sg[n] = mex;
    }
    return sg;
}

// 按反常 Nim 的判据判断先手胜负，取走最后一颗者输。仅适用于满足该判据的游戏，不能任意套用正常玩法的 SG 值。
inline bool anti_icg_first_wins(const std::vector<int> &g) {
    int xor_sum = std::ranges::fold_left(g, 0, std::bit_xor<>{});
    // 只剩大小为 0 或 1 的堆时，改按单石堆数量的奇偶性判断。
    bool has_gt1 = std::ranges::any_of(g, [](int v) { return v > 1; });
    return has_gt1 ? (xor_sum != 0) : (xor_sum == 0);
}

// 判断 CF1194D 中先手能否取胜。每步从 n 颗石子中取 1、2 或 k 颗，取完者胜。
inline bool cf1194d_first_wins(long long n, long long k) {
    if (k % 3 != 0) return n % 3 != 0;
    long long r = n % (k + 1);
    return r == k || r % 3 != 0;
}

// 求 ARC091F 中单堆 a 的 SG 值，每步最多取当前数量除以正整数 k 后向下取整的颗数。
inline long long arc091f_sg(long long a, long long k) {
    while (a >= k) {
        if (a % k == 0) return a / k;
        long long q = a / k, r = a % k, step = q + 1;
        a -= std::max(1LL, r / step) * step;
    }
    return 0;
}

// 判断 ABC255G 多堆取石游戏的先手胜负。forb 中的 {X,Y} 表示禁止从 X 变成 Y，Y 是剩余数量。
inline bool abc255g_first_wins(const std::vector<long long> &a,
                               std::vector<std::pair<long long, long long>> forb) {
    std::ranges::sort(forb);
    std::vector<long long> dup_x;
    std::map<long long, long long> special, extra;
    // 查询单堆 x 的 SG 值，跳过此前重复使用 SG 值的特殊堆大小。
    auto query = [&](long long x) {
        if (auto it = special.find(x); it != special.end()) return it->second;
        return x - static_cast<long long>(std::ranges::lower_bound(dup_x, x) - dup_x.begin());
    };
    for (int i = 0; i < static_cast<int>(forb.size());) {
        long long X = forb[i].first, def_v = X - static_cast<long long>(dup_x.size());
        std::map<long long, long long> blk;
        int j = i;
        while (j < static_cast<int>(forb.size()) && forb[j].first == X) {
            if (j == i || forb[j].second != forb[j - 1].second) ++blk[query(forb[j].second)];
            ++j;
        }
        long long gx = def_v;
        // 只有某个 SG 值对应的所有后继都被禁用时，它才会重新成为最小缺失值。
        for (auto [v, c] : blk) if (v < def_v && c == 1 + extra[v]) { gx = v; break; }
        if (gx < def_v) { ++extra[gx]; dup_x.push_back(X); special[X] = gx; }
        i = j;
    }
    long long xsum = std::ranges::fold_left(a | std::views::transform(query), 0LL, std::bit_xor<>{});
    return xsum != 0;
}

// 求 CF768E 中初始大小为 s 的单堆 SG 值，同一堆每次取走的数量不能重复。
inline int cf768e_sg(long long s) {
    long long k = 0;
    while ((k + 1) * (k + 2) / 2 <= s) ++k;
    return static_cast<int>(k);
}

}
