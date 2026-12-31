#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <utility>
#include <vector>

// 矩阵博弈的策略与博弈值计算。
namespace cp {

// CF794E 从两端逐个丢数，先手要让最后的数最大，后手相反。ans[k] 为先手额外先走 k 步时的结果，0≤k<n。
inline std::vector<long long> cf794e_choosing_carrot(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    assert(n >= 1);
    std::vector<long long> ans(n, 0);
    std::vector<long long> best_even(n + 1, 0), best_odd(n + 1, 0);
    for (int i = 0; i + 1 < n; ++i) {
        best_even[i] = std::max(a[i], a[i + 1]);
        best_odd[i] = std::min(a[i], a[i + 1]);
    }
    ans[n - 1] = std::ranges::max(a);
    long long even_cur = 0, odd_cur = 0;
    for (int m = 2; m <= n; ++m) {
        int k = n - m;
        if (m % 2 == 0) {
            int l = m / 2 - 1;
            int r = l + k;
            if (m == 2) {
                even_cur = 0;
                for (int i = l; i <= r; ++i) even_cur = std::max(even_cur, best_even[i]);
            } else {
                (void)even_cur;
            }
        }
        (void)odd_cur;
    }
    // 剩余长度为偶数时看中间两数的较大值。k 每增加 2，只需补看左右新露出的相邻对。
    long long cur_e = std::numeric_limits<long long>::min();
    for (int k = (n % 2 == 0 ? 0 : 1); k <= n - 2; k += 2) {
        int m = n - k;
        int l = m / 2 - 1;
        int r = l + k;
        if (k <= 1) {
            for (int i = l; i <= r; ++i) cur_e = std::max(cur_e, best_even[i]);
        } else {
            cur_e = std::max({cur_e, best_even[l], best_even[r]});
        }
        ans[k] = cur_e;
    }
    // 剩余长度为大于 1 的奇数时，看中间三数中两个相邻对各自的较小值，取其中较大者。
    long long cur_o = std::numeric_limits<long long>::min();
    for (int k = (n % 2 == 1 ? 0 : 1); k <= n - 3; k += 2) {
        int m = n - k;
        int l = (m - 3) / 2;
        int r = l + k + 1;
        if (k <= 1) {
            for (int i = l; i <= r; ++i) cur_o = std::max(cur_o, best_odd[i]);
        } else {
            cur_o = std::max({cur_o, best_odd[l], best_odd[r]});
        }
        ans[k] = cur_o;
    }
    return ans;
}

// CF1451F 判断矩阵清零博弈的先手能否获胜。存在一条 i+j 相同的反对角线异或和非零即为先手胜。
inline bool cf1451f_nullify_matrix(const std::vector<std::vector<long long>> &g) {
    if (g.empty() || g[0].empty()) return false;
    int n = static_cast<int>(g.size()), m = static_cast<int>(g[0].size());
    std::vector<long long> diag(n + m, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) diag[i + j] ^= g[i][j];
    }
    for (long long x : diag) if (x != 0) return true;
    return false;
}

// CF1147C 给定偶数堆石子，判断先手能否获胜。最小堆数量不超过总堆数的一半即胜。
inline bool cf1147c_thanos_nim(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    assert(n >= 2 && n % 2 == 0);
    long long mn = std::ranges::min(a);
    int cnt = static_cast<int>(std::ranges::count(a, mn));
    return cnt <= n / 2;
}

// CF1537D 每次减去一个大于 1 且小于 n 的因子，判断先手能否获胜。奇数和 2 的奇次幂是必败态。
inline bool cf1537d_deleting_divisors(long long n) {
    assert(n >= 1);
    if (n % 2 == 1) return false;
    if ((n & (n - 1)) != 0) return true;
    int k = 0;
    while ((n >> k) > 1) ++k;
    return (k % 2 == 0);
}

// CF2006A 从根 0 开始，双方轮流将问号填成 0 或 1，求先手最大化、后手最小化时与根异色的叶子数。
inline int cf2006a_tree_game(int n, const std::vector<std::pair<int, int>> &edges, const std::string &s) {
    assert(n >= 2 && static_cast<int>(s.size()) == n);
    std::vector<int> deg(n, 0);
    for (auto [u, v] : edges) {
        ++deg[u];
        ++deg[v];
    }
    int c0 = 0, c1 = 0, cq = 0, int_q = 0;
    for (int u = 1; u < n; ++u) if (deg[u] == 1) {
        if (s[u] == '0') ++c0;
        else if (s[u] == '1') ++c1;
        else ++cq;
    } else if (s[u] == '?') ++int_q;
    if (s[0] == '0') return c1 + (cq + 1) / 2;
    if (s[0] == '1') return c0 + (cq + 1) / 2;
    if (c0 != c1) return std::max(c0, c1) + cq / 2;
    return c0 + (int_q % 2 == 1 ? (cq + 1) / 2 : cq / 2);
}

// CF1383B 双方轮流选数并比较各自的异或和，返回先手胜 1、平 0、负 −1。
inline int cf1383b_gamegame(const std::vector<uint32_t> &a) {
    uint32_t xr = std::ranges::fold_left(a, 0U, std::bit_xor<>{});
    if (xr == 0) return 0;
    int hb = 31 - __builtin_clz(xr);
    // 双方异或和的大小由最高不同位决定，只需统计这一位为 1 的数有几个。
    int cnt1 = static_cast<int>(std::ranges::count_if(a, [hb](uint32_t v) { return ((v >> hb) & 1U) != 0; }));
    int cnt0 = static_cast<int>(a.size()) - cnt1;
    if (cnt1 % 4 == 1) return +1;
    return (cnt0 % 2 == 1) ? +1 : -1;
}

// AGC010D 在正整数序列上每步将一项减 1 后全体除以最大公约数，判断先手能否获胜。初始最大公约数为 1。
inline bool agc010d_decrementing(std::vector<long long> a) {
    while (true) {
        int even_cnt = 0, odd_gt1_idx = -1, odd_gt1_cnt = 0;
        for (int i = 0; i < static_cast<int>(a.size()); ++i) {
            if (a[i] % 2 == 0) ++even_cnt;
            else if (a[i] > 1) { odd_gt1_idx = i; ++odd_gt1_cnt; }
        }
        if (even_cnt % 2 == 1) return true;
        int odd_cnt = static_cast<int>(a.size()) - even_cnt;
        if (odd_cnt != 1 || odd_gt1_cnt == 0) return false;
        --a[odd_gt1_idx];
        // 唯一的奇数减一后，全体同除最大公约数再交给对手。
        long long g = std::ranges::fold_left(a, 0LL, [](long long x, long long y) { return std::gcd(x, y); });
        for (long long &v : a) v /= g;
        return !agc010d_decrementing(std::move(a));
    }
}

// AGC029D 先手向下、后手向右，均可停步。返回最优对抗下先手的行动次数，含停步。障碍坐标从 0 开始。
inline int agc029d_grid_game(int H, int W, std::vector<std::pair<int, int>> obstacles) {
    std::ranges::sort(obstacles);
    int cur_y = 0;
    int idx = 0, m = static_cast<int>(obstacles.size());
    for (int r = 1; r < H; ++r) {
        bool shift_blocked = false;
        while (idx < m && obstacles[idx].first < r) ++idx;
        int k = idx;
        while (k < m && obstacles[k].first == r) {
            int c = obstacles[k].second;
            if (c <= cur_y) return r;
            if (c == cur_y + 1) shift_blocked = true;
            ++k;
        }
        if (!shift_blocked && cur_y + 1 < W) ++cur_y;
        idx = k;
    }
    return H;
}

// AGC043C 求三图笛卡尔积的最大独立集权值模 998244353。顶点从 0 编号，权重指数按 1 基编号计算。
inline uint64_t agc043c_giant_graph(int n,
                                    const std::vector<std::pair<int, int>> &e1,
                                    const std::vector<std::pair<int, int>> &e2,
                                    const std::vector<std::pair<int, int>> &e3) {
    static constexpr uint64_t MOD = 998244353ULL;
    // 快速求模幂，用于构造顶点权重的公比 10¹⁸。
    auto mod_pow = [](uint64_t b, uint64_t e) {
        uint64_t r = 1;
        b %= MOD;
        while (e > 0) {
            if (e & 1) r = r * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        return r;
    };
    const uint64_t BASE = mod_pow(10ULL, 18ULL);
    std::vector<uint64_t> pw(n + 1, 1); for (int i = 1; i <= n; ++i) pw[i] = pw[i - 1] * BASE % MOD;

    // 从小编号向大编号连边，逆序求 SG 值并按值汇总权重，避免显式构造三图的笛卡尔积。
    auto compute_sums = [&](const std::vector<std::pair<int, int>> &edges) {
        std::vector<std::vector<int>> adj(n);
        for (auto [u, v] : edges) {
            if (u < v) adj[u].push_back(v);
            else if (v < u) adj[v].push_back(u);
        }
        std::vector<int> sg(n, 0);
        int max_sg = 0;
        std::vector<int> mark(n + 2, -1);
        for (int u = n - 1; u >= 0; --u) {
            for (int v : adj[u]) mark[sg[v]] = u;
            int g = 0;
            while (mark[g] == u) ++g;
            sg[u] = g;
            max_sg = std::max(max_sg, g);
        }
        std::vector<uint64_t> sums(max_sg + 1, 0);
        for (int u = 0; u < n; ++u) {
            sums[sg[u]] = (sums[sg[u]] + pw[u + 1]) % MOD;
        }
        return sums;
    };

    auto s1 = compute_sums(e1), s2 = compute_sums(e2), s3 = compute_sums(e3);
    int mx = static_cast<int>(std::max({s1.size(), s2.size(), s3.size()}));
    uint64_t ans = 0;
    for (size_t g1 = 0; g1 < s1.size(); ++g1) if (s1[g1]) {
        for (size_t g2 = 0; g2 < s2.size(); ++g2) if (s2[g2]) {
            size_t g3 = g1 ^ g2;
            if (static_cast<int>(g3) < mx && g3 < s3.size() && s3[g3]) {
                ans = (ans + s1[g1] * s2[g2] % MOD * s3[g3]) % MOD;
            }
        }
    }
    return ans;
}

// ARC087E 给定无前缀冲突的二进制串集合，轮流加入长度不超过 L 的串并保持无冲突，判断先手能否获胜。
inline bool arc087e_prefix_free_game(const std::vector<std::string> &strings, uint64_t L) {
    struct Node {
        int ch[2] = {-1, -1};
        bool end = false;
    };
    std::vector<Node> trie(1);
    for (const auto &s : strings) {
        int cur = 0;
        for (char c : s) {
            int b = c - '0';
            if (trie[cur].ch[b] == -1) {
                trie[cur].ch[b] = static_cast<int>(trie.size());
                trie.emplace_back();
            }
            cur = trie[cur].ch[b];
        }
        trie[cur].end = true;
    }
    uint64_t xr = 0;
    // 已用串封住整棵子树，每条缺失的子边贡献剩余高度 L−depth 的最低有效位所代表的值。
    auto dfs = [&](this auto &&self, int u, uint64_t depth) -> void {
        if (trie[u].end) return;
        for (int b = 0; b < 2; ++b) if (trie[u].ch[b] == -1) {
            uint64_t h = L - depth;
            xr ^= (h & (~h + 1ULL));
        } else {
            self(trie[u].ch[b], depth + 1);
        }
    };
    dfs(0, 0);
    return xr != 0;
}

// ARC168B 求使先手必胜的最大单次取石上限 k。无可行 k 返回 0，无上界返回 −1。
inline long long arc168b_arbitrary_nim(std::vector<long long> a) {
    if (std::ranges::fold_left(a, 0LL, std::bit_xor<>{}) != 0) return -1;
    std::ranges::sort(a);
    long long max_odd = 0;
    for (size_t i = 0; i < a.size();) {
        size_t j = i;
        while (j < a.size() && a[j] == a[i]) ++j;
        if ((j - i) % 2 == 1) max_odd = std::max(max_odd, a[i]);
        i = j;
    }
    return max_odd == 0 ? 0 : (max_odd - 1);
}

// ABC201D 从左上到右下轮流向右或向下移动，按落点加减分。返回先手胜 1、平 0、负 −1。
inline int abc201d_momotetsu(const std::vector<std::string> &grid) {
    int H = static_cast<int>(grid.size()), W = static_cast<int>(grid[0].size());
    std::vector<std::vector<int>> dp(H, std::vector<int>(W, 0));
    // 只结算走入格子的分值，起点不计分。
    auto cell = [&](int r, int c) { return grid[r][c] == '+' ? 1 : -1; };
    for (int r = H - 1; r >= 0; --r) {
        for (int c = W - 1; c >= 0; --c) if (r != H - 1 || c != W - 1) {
            bool taka = ((r + c) % 2 == 0);
            int best = taka ? -1000000000 : 1000000000;
            if (r + 1 < H) {
                int v = dp[r + 1][c] + (taka ? cell(r + 1, c) : -cell(r + 1, c));
                best = taka ? std::max(best, v) : std::min(best, v);
            }
            if (c + 1 < W) {
                int v = dp[r][c + 1] + (taka ? cell(r, c + 1) : -cell(r, c + 1));
                best = taka ? std::max(best, v) : std::min(best, v);
            }
            dp[r][c] = best;
        }
    }
    return (dp[0][0] > 0) ? 1 : (dp[0][0] < 0 ? -1 : 0);
}

// ABC278G 从 N 个位置中删去长度在 [L,R] 内的连续段，求必胜开局，返回 {先手胜,起点,长度}。
// 起点从 0 开始，先手必败时返回 {false,−1,−1}。这里只给出首步，后续仍需应对对手。
inline std::tuple<bool, int, int> abc278g_solve(int N, int L, int R) {
    assert(1 <= L && L <= R && R <= N);
    if (L < R) {
        int b = ((N - L) % 2 == 0) ? L : (L + 1);
        int a = (N - b) / 2;
        return {true, a, b};
    }
    std::vector<int> sg(N + 1, 0);
    for (int n = L; n <= N; ++n) {
        std::vector<int> seen(n + 2, 0); for (int i = 0; i <= n - L; ++i) seen[sg[i] ^ sg[n - L - i]] = 1;
        while (seen[sg[n]]) ++sg[n];
    }
    if (sg[N] == 0) return {false, -1, -1};
    for (int i = 0; i <= N - L; ++i) if ((sg[i] ^ sg[N - L - i]) == 0) return {true, i, L};
    return {false, -1, -1};
}

// 洛谷 P1430，每次取走当前区间的非空前缀或后缀。
// 在非空序列上用区间 DP 求双方都最优时先手能取得的总分，时间与空间均为 O(n²)。
inline long long luogu_p1430_seq_dp(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    std::vector<long long> pref(n + 1, 0); for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];
    std::vector<std::vector<long long>> dp(n, std::vector<long long>(n, 0));
    std::vector<std::vector<long long>> mn_l(n, std::vector<long long>(n, 0));
    std::vector<std::vector<long long>> mn_r(n, std::vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) dp[i][i] = mn_l[i][i] = mn_r[i][i] = a[i];
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            long long tot = pref[r + 1] - pref[l];
            // 对手可得的最小分数来自保留一段真前缀、真后缀或直接取完整段。
            long long mn_op = std::min({0LL, mn_l[l + 1][r], mn_r[l][r - 1]});
            dp[l][r] = tot - mn_op;
            mn_l[l][r] = std::min(dp[l][r], mn_l[l + 1][r]);
            mn_r[l][r] = std::min(dp[l][r], mn_r[l][r - 1]);
        }
    }
    return dp[0][n - 1];
}

// 洛谷 P2575，每行 20 格，棋子向右跳到最近的空格。
// 对各行从右向左统计连续棋子段，异或右侧空格数为奇数的段长来判断先手胜负。列号在 [0,width)。
inline bool luogu_p2575_first_wins(const std::vector<std::vector<int>> &rows_0_indexed_tokens, int width = 20) {
    int xr = 0;
    for (const auto &toks : rows_0_indexed_tokens) {
        std::vector<int> has(width, 0); for (int c : toks) has[c] = 1;
        int step_idx = 0, run = 0;
        for (int c = width - 1; c >= 0; --c) if (has[c] == 0) {
            if (run > 0 && (step_idx % 2 == 1)) xr ^= run;
            run = 0;
            ++step_idx;
        } else {
            ++run;
        }
        if (run > 0 && (step_idx % 2 == 1)) xr ^= run;
    }
    return xr != 0;
}

// 洛谷 P2734 双方轮流从非空序列的任一端取一个数，返回最优对抗下的 {先手总分,后手总分}。
inline std::pair<long long, long long> luogu_p2734_two_ends(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    long long tot = std::ranges::fold_left(a, 0LL, std::plus<>{});
    std::vector<std::vector<long long>> dp(n, std::vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) dp[i][i] = a[i];
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            dp[l][r] = std::max(a[l] - dp[l + 1][r], a[r] - dp[l][r - 1]);
        }
    }
    long long diff = dp[0][n - 1];
    long long p1 = (tot + diff) / 2;
    return {p1, tot - p1};
}

// 洛谷 P3480 每次减少一堆石子并保持序列非降。从末尾隔项异或相邻差值，判断先手能否获胜。
inline bool luogu_p3480_kam_pebbles(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    long long xr = 0;
    for (int dist = 1; dist <= n; dist += 2) {
        int i = n - dist;
        long long gap = (i == 0) ? a[0] : (a[i] - a[i - 1]);
        xr ^= gap;
    }
    return xr != 0;
}

// 偶数深度由先手选择代价最小的子节点。
// 洛谷 P4096 以 0 为根交替决策，求保证先手获胜最少需要的获胜叶子数，以及所有最优方案中出现过的叶子编号。
// 编号从 0 开始。返回的是叶子并集，大小可能超过最小代价。
inline std::pair<int, std::vector<int>> luogu_p4096_tree_game_dp(
    int n, const std::vector<std::pair<int, int>> &edges) {
    assert(n >= 1);
    std::vector<std::vector<int>> adj(n);
    for (auto [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    std::vector<int> parent(n, -1), depth(n, 0), order;
    std::queue<int> q;
    parent[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (parent[v] == -1) {
            parent[v] = u;
            depth[v] = depth[u] + 1;
            q.push(v);
        }
    }
    std::vector<std::vector<int>> ch(n); for (int u = 1; u < n; ++u) ch[parent[u]].push_back(u);

    std::vector<int> dp(n, 0);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        if (ch[u].empty()) {
            dp[u] = 1;
        } else if (depth[u] % 2 == 0) {
            int mn = n + 1;
            for (int v : ch[u]) mn = std::min(mn, dp[v]);
            dp[u] = mn;
        } else {
            int s = 0;
            for (int v : ch[u]) s += dp[v];
            dp[u] = s;
        }
    }
    std::vector<int> crit(n, 0), leaves; crit[0] = 1;
    for (int u : order) if (crit[u]) {
        if (ch[u].empty()) {
            leaves.push_back(u);
        } else if (depth[u] % 2 == 0) {
            for (int v : ch[u]) if (dp[v] == dp[u]) crit[v] = 1;
        } else {
            for (int v : ch[u]) crit[v] = 1;
        }
    }
    std::ranges::sort(leaves);
    return {dp[0], leaves};
}

// HDU 1729 容量为 s 的盒中已有 c 颗石子，每次加 1 至 c² 颗且不能超容量，求该盒的 SG 值。
inline long long hdu1729_sg(long long s, long long c) {
    assert(s >= 1 && 0 <= c && c <= s);
    if (c == 0 || c == s) return 0;
    while (true) {
        long long t = static_cast<long long>(std::sqrt(static_cast<long double>(s)));
        while (t * t + t >= s) --t;
        if (c > t) return s - c;
        s = t;
        if (c == s) return 0;
    }
}

// HDU 1730 每行给出双方两枚不同位置的棋子，以两棋子之间的空格数为堆大小，判断先手能否获胜。
inline bool hdu1730_northcott(const std::vector<std::pair<long long, long long>> &rows) {
    return std::ranges::fold_left(
        // 只算中间的空格，因此坐标差的绝对值要减一。
        rows | std::views::transform([](auto p) { return std::abs(p.first - p.second) - 1; }),
        0LL,
        std::bit_xor<>{}) != 0;
}

// HDU 2509 反常 Nim。取走最后一颗石子者输，a 存各堆石子数。
inline bool hdu2509_misere_nim(const std::vector<long long> &a) {
    long long xr = std::ranges::fold_left(a, 0LL, std::bit_xor<>{});
    bool gt1 = std::ranges::any_of(a, [](long long v) { return v > 1; });
    // 没有大堆时，单石堆数为偶数才赢，等价于 xr == 0。
    // 只有一个大堆时必胜，单石堆只能改变最低位，xr 必非零，故可与多个大堆共用判据。
    return gt1 ? (xr != 0) : (xr == 0);
}

// POJ 1704 棋子只能向左移且不能越过其他棋子，判断先手能否获胜。位置从 1 开始且互不相同。
inline bool poj1704_georgia_bob(std::vector<long long> pos) {
    std::ranges::sort(pos);
    if (pos.size() % 2 == 1) pos.insert(pos.begin(), 0);
    long long xr = 0;
    for (size_t i = 0; i < pos.size(); i += 2) xr ^= (pos[i + 1] - pos[i] - 1);
    return xr != 0;
}

// ARC105D 先分配石袋再进行尼姆博弈，判断后手能否获胜。袋数为奇数或所有袋子能按大小相等配对时返回真。
inline bool arc105d_second_wins(std::vector<long long> a) {
    int n = static_cast<int>(a.size());
    if (n & 1) return true;
    std::ranges::sort(a);
    // 排序后检查每对相邻袋子能否用于镜像应答。
    return std::ranges::all_of(std::views::iota(0, n / 2), [&](int k) { return a[2 * k] == a[2 * k + 1]; });
}

// CF1363C 每步删除一片叶子，删到目标点 x 者胜。由树的点数 n 和 x 的度数判断先手能否获胜。
inline bool cf1363c_first_wins(int n, int deg_x) { return deg_x <= 1 || n % 2 == 0; }

// CF812E 统计交换两个不同节点的苹果数后使先手必败的无序点对数。ch 是根为 0 的孩子表，所有叶子深度同奇偶。
inline long long cf812e_swaps(int n, const std::vector<int> &a, const std::vector<std::vector<int>> &ch) {
    std::vector<int> par(n, 0);
    // 从叶子向上交替标记距离奇偶，只有距离叶子为偶数的节点参与尼姆和。
    auto dfs = [&](this auto &&self, int u) -> void {
        for (int v : ch[u]) { self(v); par[u] = par[v] ^ 1; }
    };
    dfs(0);
    long long xr = 0, cb = 0, cr = 0, ans = 0;
    std::map<int, long long> cnt_r;
    for (int u = 0; u < n; ++u) {
        if (par[u] == 0) { xr ^= a[u]; ++cb; }
        else { ++cnt_r[a[u]]; ++cr; }
    }
    if (xr == 0) ans += cb * (cb - 1) / 2 + cr * (cr - 1) / 2;
    for (int u = 0; u < n; ++u) if (par[u] == 0) ans += cnt_r[a[u] ^ xr];
    return ans;
}

}
