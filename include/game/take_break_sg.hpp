#pragma once
#include <algorithm>
#include <functional>
#include <map>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

// 取石与拆分博弈的 SG 表、反常 Nim 判胜（anti_icg_first_wins）。
namespace cp {

// 正常玩法下，独立子局面的 SG 值按位异或。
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

// 反常 Nim 判先手胜负。每步从一堆取任意正数颗，取走最后一颗者输。
// g 存各堆石子数，允许空堆。其他游戏的普通 SG 值不能直接套用这个判据。
// 若堆大小改用 64 位，异或初值用 0LL，xor_sum 和下方的 v 也要用 64 位。
inline bool anti_icg_first_wins(const std::vector<int> &g) {
    int xor_sum = std::ranges::fold_left(g, 0, std::bit_xor<>{});
    // 大堆指至少有 2 颗的堆。设有 k 个单石堆，它们的异或和为 k % 2。
    bool has_gt1 = std::ranges::any_of(g, [](int v) { return v > 1; });
    // 没有大堆时只剩 k 步，k 为偶数时先手胜，等价于 xor_sum == 0。
    // 恰有一个大堆 x 时，x ^ (k % 2) 只可能改变最低位，必非零。
    // k 为奇数就取空大堆，为偶数就留 1 颗，总能给对方留下奇数个单石堆。
    // 至少两个大堆时按普通 Nim 判胜。一步只能改一堆，异或归零后仍至少有两个大堆。
    // 异或和为 0 时，把任意一堆从 a 减到 b，异或和都会变成非零的 a ^ b。
    // 所以后两种情况都用 xor_sum != 0，只需判断有没有大堆。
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
