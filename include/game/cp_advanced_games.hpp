#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <queue>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

// 组合博弈的常用判定与搜索。
namespace cp {

// 参考并致谢贾志豪的集训队论文，例题 HDU 3595。
struct EverySG {
    // 求每个顶点的单局胜负和 Every-SG 步数。输入为 0 基有向无环图，终点的步数为 0。
    static std::pair<std::vector<bool>, std::vector<int>> analyze_dag(
        int n, const std::vector<std::vector<int>> &adj) {
        std::vector<int> vis(n, 0), win(n, 0), step(n, 0);
        // 必胜方在保证获胜的走法中尽量拖长，必败方尽快结束这一局。
        auto dfs = [&](this auto &&self, int u) -> void {
            if (vis[u]) return;
            vis[u] = 1;
            bool w = false;
            int max_odd = -1, min_even = 1e9;
            for (int v : adj[u]) {
                self(v);
                if (!win[v]) {
                    w = true;
                    max_odd = std::max(max_odd, step[v] + 1);
                } else {
                    min_even = std::min(min_even, step[v] + 1);
                }
            }
            win[u] = w;
            step[u] = adj[u].empty() ? 0 : (w ? max_odd : min_even);
        };
        for (int i : std::views::iota(0, n)) dfs(i);
        // 将逐点胜负标记转成布尔数组，true 表示当前玩家必胜。
        auto bw = win | std::views::transform([](int v) { return v != 0; })
                      | std::ranges::to<std::vector>();
        return {bw, step};
    }

    // 每轮必须在所有未结束的子局各走一步，最长持续步数为奇数时先手必胜。
    static bool compound_first_wins(const std::vector<int> &steps_of_active_games) {
        return !steps_of_active_games.empty() && (std::ranges::max(steps_of_active_games) % 2) == 1;
    }
};

struct WinLoseDAGGame {
    struct State {
        bool can_force_win = false;
        bool can_force_lose = false;
    };

    // 在 0 基有向无环图上分别判断当前玩家能否强制自己获胜、能否强制自己落败。
    static std::vector<State> analyze_dag(int n, const std::vector<std::vector<int>> &adj) {
        std::vector<bool> vis(n, false);
        std::vector<State> st(n);
        // 从无路可走的终点反推两种目标，每种目标只需找到一个让对方无法达成同一目标的后继。
        auto dfs = [&](this auto &&self, int u) -> void {
            if (vis[u]) return;
            vis[u] = true;
            if (adj[u].empty()) {
                st[u] = {false, true};
                return;
            }
            for (int v : adj[u]) {
                self(v);
                if (!st[v].can_force_win) st[u].can_force_win = true;
                if (!st[v].can_force_lose) st[u].can_force_lose = true;
            }
        };
        for (int i : std::views::iota(0, n)) dfs(i);
        return st;
    }

    // 判断 CF455B 中连续进行 k 局后首局先手能否赢得最后一局，每局负者在下一局先走。
    static bool first_wins_k_rounds(State root, long long k) {
        if (k <= 0) return false;
        if (!root.can_force_win) return false;
        if (root.can_force_lose) return true;
        return (k % 2) == 1;
    }
};

// 参考题目 洛谷 P6665 与 SPOJ COT3。
template <int MAX_BITS = 20>
struct XorTrieSG {
    struct Node {
        int ch[2] = {-1, -1};
        int cnt = 0;
        int lazy = 0;
    };
    std::vector<Node> pool;

    // 在公共节点池中创建空的二进制字典树节点，返回从 0 开始的编号。
    int new_node() {
        pool.push_back(Node{});
        return static_cast<int>(pool.size()) - 1;
    }

    // 下传整棵子树的异或标记，当前位被翻转时交换左右孩子。
    void push_down(int u, int bit) {
        int l = pool[u].lazy;
        if (!l) return;
        if ((l >> bit) & 1) std::swap(pool[u].ch[0], pool[u].ch[1]);
        for (int c : pool[u].ch) if (c != -1) pool[c].lazy ^= l;
        pool[u].lazy = 0;
    }

    // 由两个孩子重新统计该前缀下不同 SG 值的个数。
    void pull(int u) {
        int c0 = (pool[u].ch[0] != -1) ? pool[pool[u].ch[0]].cnt : 0;
        int c1 = (pool[u].ch[1] != -1) ? pool[pool[u].ch[1]].cnt : 0;
        pool[u].cnt = c0 + c1;
    }

    // 插入一个非负的 MAX_BITS 位以内的值并返回新根，−1 表示空树，重复值只计一次。
    int insert(int u, int val, int bit = MAX_BITS - 1) {
        if (u == -1) u = new_node();
        if (bit < 0) {
            pool[u].cnt = 1;
            return u;
        }
        push_down(u, bit);
        int b = (val >> bit) & 1;
        int ch_id = insert(pool[u].ch[b], val, bit - 1);
        pool[u].ch[b] = ch_id;
        pull(u);
        return u;
    }

    // 给根 u 下所有值统一异或 x，暂不遍历子树。
    void apply_xor(int u, int x) {
        if (u != -1) pool[u].lazy ^= x;
    }

    // 原地合并两棵树表示的 SG 集合并返回根，合并后不要再独立修改原树。
    int merge(int a, int b, int bit = MAX_BITS - 1) {
        if (a == -1) return b;
        if (b == -1) return a;
        if (bit < 0) {
            pool[a].cnt = 1;
            return a;
        }
        push_down(a, bit);
        push_down(b, bit);
        int c0 = merge(pool[a].ch[0], pool[b].ch[0], bit - 1);
        int c1 = merge(pool[a].ch[1], pool[b].ch[1], bit - 1);
        pool[a].ch[0] = c0;
        pool[a].ch[1] = c1;
        pull(a);
        return a;
    }

    // 返回集合中缺失的最小非负整数，须保证结果能用 MAX_BITS 位表示。
    int global_mex(int u, int bit = MAX_BITS - 1) {
        if (u == -1 || bit < 0) return 0;
        push_down(u, bit);
        int left_full = 1 << bit;
        int c0 = (pool[u].ch[0] != -1) ? pool[pool[u].ch[0]].cnt : 0;
        if (c0 < left_full) return global_mex(pool[u].ch[0], bit - 1);
        return left_full + global_mex(pool[u].ch[1], bit - 1);
    }
};

// 求洛谷 P3210 双方最优取石时的先手得分减后手得分。0 表示空位，只能从空位旁取石。
inline long long solve_deque_peaks_diff(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    std::vector<long long> free_vals;
    long long end_penalty = 0;

    // 把一个连续非零段化成可自由选择的分值和封闭端的固定差额，两端标志表示是否邻接空位。
    auto flush_segment = [&](const std::vector<long long> &seg, bool left_open, bool right_open) {
        if (!left_open && !right_open) return;
        std::vector<long long> st;
        for (long long v : seg) {
            st.push_back(v);
            while (st.size() >= 3) {
                size_t k = st.size();
                // 中间的峰与左右相邻的三项可折成一个等效分值。
                if (st[k - 2] >= st[k - 3] && st[k - 2] >= st[k - 1]) {
                    long long merged = st[k - 3] + st[k - 1] - st[k - 2];
                    st.resize(k - 3);
                    st.push_back(merged);
                } else {
                    break;
                }
            }
        }
        int l = 0, r = static_cast<int>(st.size()) - 1;
        while (!left_open && l + 1 <= r && st[l] >= st[l + 1]) {
            end_penalty += st[l] - st[l + 1];
            l += 2;
        }
        while (!right_open && l + 1 <= r && st[r] >= st[r - 1]) {
            end_penalty += st[r] - st[r - 1];
            r -= 2;
        }
        while (l <= r) free_vals.push_back(st[l++]);
    };

    std::vector<long long> cur;
    bool left_open = false;
    for (int i = 0; i < n; ++i) if (a[i] == 0) {
        if (!cur.empty()) flush_segment(cur, left_open, true);
        cur.clear();
        left_open = true;
    } else {
        cur.push_back(a[i]);
    }
    if (!cur.empty()) flush_segment(cur, left_open, false);

    std::sort(free_vals.rbegin(), free_vals.rend());
    long long ans = 0;
    for (size_t i = 0; i < free_vals.size(); ++i) ans += (i % 2 == 0) ? free_vals[i] : -free_vals[i];
    if (free_vals.size() % 2 == 0) ans -= end_penalty;
    else ans += end_penalty;
    return ans;
}

// 判断 AGC048D 中先手能否获胜。输入为非空正数序列，先手从左端取，后手从右端取。
inline bool pocky_game_first_wins(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    // f、g 分别记录闭区间 [l,r] 两端玩家获胜所需的最小端点数量。
    std::vector<std::vector<long long>> f(n, std::vector<long long>(n, 1));
    std::vector<std::vector<long long>> g(n, std::vector<long long>(n, 1));
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            if (a[r] < g[l][r - 1]) f[l][r] = 1;
            else f[l][r] = f[l + 1][r] + (a[r] - g[l][r - 1] + 1);
            if (a[l] < f[l + 1][r]) g[l][r] = 1;
            else g[l][r] = g[l][r - 1] + (a[l] - f[l + 1][r] + 1);
        }
    }
    return a[0] >= f[0][n - 1];
}

// 判断欧几里得博弈先手能否获胜。每步从较大数中减去较小数的正整数倍，先得到零者胜。
inline bool euclid_game_first_wins(long long a, long long b) {
    bool first = true;
    while (true) {
        if (a < b) std::swap(a, b);
        if (b == 0) return !first;
        if (a % b == 0 || a >= 2 * b) return first;
        a -= b;
        first = !first;
    }
}

// 判断 AGC045A 中 0 方能否保证最终异或和为零。role[i] 指定第 i 项的决策方，a[i] 仅用低 63 位。
inline bool xor_basis_zero_wins(const std::vector<unsigned long long> &a, const std::vector<int> &role) {
    int n = static_cast<int>(a.size());
    std::vector<unsigned long long> basis(63, 0);
    // 判断 x 能否被后续由 0 方控制的若干项异或抵消。
    auto in_span = [&](unsigned long long x) {
        for (int b = 62; b >= 0; --b) if ((x >> b) & 1ULL) {
            if (!basis[b]) return false;
            x ^= basis[b];
        }
        return true;
    };
    // 将一个可供 0 方选择的数加入后缀线性基。
    auto insert = [&](unsigned long long x) {
        for (int b = 62; b >= 0; --b) if ((x >> b) & 1ULL) {
            if (!basis[b]) { basis[b] = x; return; }
            x ^= basis[b];
        }
    };
    for (int i = n - 1; i >= 0; --i) {
        if (role[i] == 1 && !in_span(a[i])) return false;
        if (role[i] == 0) insert(a[i]);
    }
    return true;
}

// 判断糖果堆游戏的先手胜负。每步移走最大的一堆或让所有非空堆各减一，输入至少一堆正数。
inline bool candy_piles_first_wins(std::vector<long long> a) {
    std::sort(a.rbegin(), a.rend());
    int n = static_cast<int>(a.size());
    int i = 0;
    while (i + 1 < n && a[i + 1] > i + 1) ++i;
    long long up = a[i] - (i + 1);
    int j = i;
    while (j + 1 < n && a[j + 1] >= i + 1) ++j;
    long long right = j - i;
    return !((up % 2 == 0) && (right % 2 == 0));
}

// 判断树上追逐中 Alice 能否抓住 Bob。a、b 是 0 基起点，da、db 是各自每步最多走的边数，Alice 先走。
inline bool tree_tag_alice_wins(const std::vector<std::vector<int>> &adj,
                                int a, int b, int da, int db) {
    int n = static_cast<int>(adj.size());
    // 返回离 src 最远的一个顶点和各点到 src 的距离，用于检查首步捕获与树的直径。
    auto bfs_farthest = [&](int src) {
        std::vector<int> dist(n, -1);
        std::queue<int> q;
        dist[src] = 0;
        q.push(src);
        int far = src;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (dist[u] > dist[far]) far = u;
            for (int v : adj[u]) if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
        }
        return std::make_pair(far, dist);
    };
    auto [u1, dist_a] = bfs_farthest(a);
    if (dist_a[b] <= da) return true;
    auto [u2, dist_u1] = bfs_farthest(u1);
    int diam = dist_u1[u2];
    return diam <= 2 * da || db <= 2 * da;
}

// 判断非空无向树能否用互不相邻的边覆盖全部顶点，顶点从 0 开始编号。
inline bool tree_has_perfect_matching(const std::vector<std::vector<int>> &adj) {
    int n = static_cast<int>(adj.size());
    if (n % 2 == 1) return false;
    bool ok = true;
    // 返回 1 表示当前节点还需与父节点配对，两个孩子同时请求配对则不可能覆盖整棵树。
    auto dfs = [&](this auto &&self, int u, int p) -> int {
        int unmatched_children = 0;
        for (int v : adj[u]) if (v != p) unmatched_children += self(v, u);
        if (unmatched_children > 1) ok = false;
        return unmatched_children == 0 ? 1 : 0;
    };
    if (dfs(0, -1) != 0) ok = false;
    return ok;
}

// 求 CEOI2017 Mousetrap 中迫使老鼠进入陷阱所需的最少操作数，trap、mouse 为树上的 0 基顶点。
inline int mousetrap_min_ops(const std::vector<std::vector<int>> &adj, int trap, int mouse) {
    int n = static_cast<int>(adj.size());
    if (trap == mouse) return 0;
    std::vector<int> parent(n, -1), deg(n, 0), f(n, 0), up(n, 0);
    std::vector<bool> on_spine(n, false);
    for (int i = 0; i < n; ++i) deg[i] = static_cast<int>(adj[i].size());

    // 以陷阱为根，统计沿路的分支数量和封堵各子树所需的代价。
    auto dfs = [&](this auto &&self, int u, int p) -> void {
        parent[u] = p;
        if (u != trap) up[u] = up[p] + deg[u] - 2 + (u == mouse ? 1 : 0);
        int mx = 0, smx = 0;
        for (int v : adj[u]) if (v != p) {
            self(v, u);
            if (f[v] > mx) { smx = mx; mx = f[v]; }
            else if (f[v] > smx) smx = f[v];
        }
        f[u] = smx + deg[u] - 1;
    };
    dfs(trap, -1);

    for (int cur = mouse; cur != -1; cur = parent[cur]) on_spine[cur] = true;

    // 沿老鼠到陷阱的路径检查操作预算，无法留到以后处理的旁支必须提前封堵。
    auto check = [&](int limit) -> bool {
        int left = 1;
        for (int cur = mouse; cur != trap; cur = parent[cur], ++left) {
            int dlt = 0;
            for (int v : adj[cur]) if (v != parent[cur] && !on_spine[v]) {
                if (up[cur] + f[v] > limit) {
                    if (left == 0) return false;
                    ++dlt;
                    --left;
                }
            }
            limit -= dlt;
        }
        return limit >= 0;
    };

    int lo = 0, hi = 2 * n + 5;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// 求洛谷 P4363「一双木棋」的最优分差，先手按 A 得分、后手按 B 得分。两矩阵同形非空，行列数之和不超过 22。
inline int contour_minimax_dp(const std::vector<std::vector<int>> &A,
                              const std::vector<std::vector<int>> &B) {
    int h = static_cast<int>(A.size());
    int w = static_cast<int>(A[0].size());
    int len = h + w;
    assert(len <= 22);
    int init = ((1 << w) - 1) << h;
    int term = (1 << w) - 1;

    std::vector<int> memo(1 << len, 0);
    std::vector<bool> vis(1 << len, false);
    // 从轮廓 mask 求剩余棋格的最优分差，已落子数 placed 的奇偶性决定谁走。
    auto dfs = [&](this auto &&self, int mask, int placed) -> int {
        if (mask == term) return 0;
        if (vis[mask]) return memo[mask];
        vis[mask] = true;
        bool is_first = (placed % 2 == 0);
        int best = is_first ? -1000000000 : 1000000000;
        int r = h, c = 0;
        for (int i = 0; i + 1 < len; ++i) {
            int cur = (mask >> i) & 1;
            int nxt = (mask >> (i + 1)) & 1;
            if (cur == 0 && nxt == 1) {
                int cell_r = r - 1, cell_c = c;
                int nmask = mask ^ (1 << i) ^ (1 << (i + 1));
                int sub = self(nmask, placed + 1);
                if (is_first) best = std::max(best, A[cell_r][cell_c] + sub);
                else best = std::min(best, -B[cell_r][cell_c] + sub);
            }
            if (cur == 1) ++c;
            else --r;
        }
        return memo[mask] = best;
    };
    return dfs(init, 0);
}

// 统计 m 个有编号的堆中石子总数不超过 total_cap 的 Moore Nim 必败配置数，允许空堆，结果对 MOD 取模。
template <long long MOD = 1000000007LL>
inline long long count_moore_nim_p_states(int total_cap, int m, int k) {
    int max_b = 0;
    while ((1 << max_b) <= total_cap) ++max_b;
    std::vector<std::vector<long long>> comb(m + 1, std::vector<long long>(m + 1, 0));
    for (int i = 0; i <= m; ++i) {
        comb[i][0] = 1;
        for (int j = 1; j <= i; ++j) comb[i][j] = (comb[i - 1][j - 1] + comb[i - 1][j]) % MOD;
    }

    std::vector<long long> dp(total_cap + 1, 0); dp[0] = 1;
    for (int b = 0; b <= max_b; ++b) {
        int bit_val = 1 << b;
        if (bit_val > total_cap) break;
        std::vector<long long> ndp(total_cap + 1, 0);
        for (int s = 0; s <= total_cap; ++s) if (dp[s]) {
            for (int c = 0; c <= m && s + c * bit_val <= total_cap; c += (k + 1)) {
                ndp[s + c * bit_val] = (ndp[s + c * bit_val] + dp[s] * comb[m][c]) % MOD;
            }
        }
        dp.swap(ndp);
    }
    long long ans = 0;
    for (long long v : dp) ans = (ans + v) % MOD;
    return ans;
}

struct MultiPlayerDAGGame {
    int n_players, n_nodes;
    std::vector<int> turn_player;
    std::vector<std::vector<int>> adj;
    std::vector<std::vector<double>> terminal_payoff;

    // 建立有 k 名玩家、n 个局面的无环游戏，玩家和节点均从 0 开始编号。
    MultiPlayerDAGGame(int k, int n)
        : n_players(k), n_nodes(n), turn_player(n, 0), adj(n),
          terminal_payoff(n, std::vector<double>(k, 0.0)) {}

    // 求从 root 开始各玩家最终的收益。每人只最大化自己的分量，近似并列时保留邻接表中较早的选择。
    std::vector<double> solve(int root) const {
        std::vector<bool> vis(n_nodes, false);
        std::vector<std::vector<double>> val(n_nodes);
        // 记忆化求一个局面的完整收益向量，终点直接使用 terminal_payoff。
        auto dfs = [&](auto &&self, int u) -> std::vector<double> {
            if (vis[u]) return val[u];
            vis[u] = true;
            if (adj[u].empty()) return val[u] = terminal_payoff[u];
            int pl = turn_player[u];
            std::vector<double> best = self(self, adj[u][0]);
            for (size_t i = 1; i < adj[u].size(); ++i) {
                auto cand = self(self, adj[u][i]);
                if (cand[pl] > best[pl] + 1e-12) best = cand;
            }
            return val[u] = best;
        };
        return dfs(dfs, root);
    }
};

// 判断 CF1110G 树上井字棋中白方能否强制获胜，点从 0 开始，color 中 W 表示初始白点。
inline bool cf1110g_white_wins(int n, const std::vector<std::pair<int, int>> &edges, const std::string &color) {
    int tot = n;
    int w_cnt = static_cast<int>(std::ranges::count(color, 'W'));
    std::vector<std::vector<int>> g(n + 3 * w_cnt);
    // 添加无向边，供原树和替代初始白点的局部结构共用。
    auto ae = [&](int u, int v) { g[u].push_back(v); g[v].push_back(u); };
    for (auto [u, v] : edges) ae(u, v);
    for (int u = 0; u < n; ++u) if (color[u] == 'W') {
        int x = tot++, y = tot++, z = tot++;
        ae(u, x); ae(x, y); ae(x, z);
    }
    std::vector<int> deg3;
    for (int u : std::views::iota(0, tot)) {
        if (g[u].size() >= 4) return true;
        if (g[u].size() == 3) {
            // 判断度数为三的分叉点是否至少有两条分支还能向外延伸。
            if (std::ranges::count_if(g[u], [&](int v) { return g[v].size() >= 2; }) >= 2) return true;
            deg3.push_back(u);
        }
    }
    if (deg3.size() != 2) return false;
    std::vector<int> dist(tot, -1);
    std::queue<int> q;
    dist[deg3[0]] = 0;
    q.push(deg3[0]);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u]) if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
    }
    return dist[deg3[1]] % 2 == 0;
}

// 判断洛谷 P2599 中双方每次从任意一端取石时先手能否获胜，a 按从左到右的顺序给出各堆数量。
inline bool p2599_first_wins(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return n == 1 && a[0] > 0;
    std::vector<std::vector<long long>> L(n, std::vector<long long>(n)), R = L;
    for (int i = 0; i < n; ++i) L[i][i] = R[i][i] = a[i];
    // 给已有区间接上一堆 x，由两端的必败阈值推算扩展后另一端的新阈值。
    auto step = [](long long ll, long long rr, long long x) {
        if (x == rr) return 0LL;
        if (x < ll && x < rr) return x;
        if (ll <= x && x < rr) return x + 1;
        if (rr < x && x <= ll) return x - 1;
        return x;
    };
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            L[l][r] = step(L[l][r - 1], R[l][r - 1], a[r]);
            R[l][r] = step(R[l + 1][r], L[l + 1][r], a[l]);
        }
    }
    return a[0] != L[1][n - 1];
}

}
