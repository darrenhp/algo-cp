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

namespace cp {

// 1. Every-SG Solver (Simultaneous push across all active subgames):
// Winning subgames try to maximize steps (odd outcome); losing subgames minimize steps (even outcome).
// Reference: Jia Zhihao's IOI Camp paper / HDU 3595.
struct EverySG {
    // Returns {first_wins_subgame, optimal_step_count} for each DAG node given adjacency.
    static std::pair<std::vector<bool>, std::vector<int>> analyze_dag(
        int n, const std::vector<std::vector<int>> &adj) {
        std::vector<int> vis(n, 0), win(n, 0), step(n, 0);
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
        auto bw = win | std::views::transform([](int v) { return v != 0; })
                      | std::ranges::to<std::vector>();
        return {bw, step};
    }

    static bool compound_first_wins(const std::vector<int> &steps_of_active_games) {
        return !steps_of_active_games.empty() && (std::ranges::max(steps_of_active_games) % 2) == 1;
    }
};

// 2. Dual Win/Lose Control DAG/Trie Solver + Multi-Round K-Game Outcome (CF455B paradigm).
struct WinLoseDAGGame {
    struct State {
        bool can_force_win = false;
        bool can_force_lose = false;
    };

    static std::vector<State> analyze_dag(int n, const std::vector<std::vector<int>> &adj) {
        std::vector<bool> vis(n, false);
        std::vector<State> st(n);
        auto dfs = [&](this auto &&self, int u) -> void {
            if (vis[u]) return;
            vis[u] = true;
            if (adj[u].empty()) {
                st[u] = {false, true}; // Cannot move: loses normal game, hence immediately satisfies "force lose"!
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

    // Winner after K games where the loser of game r starts game r + 1.
    static bool first_wins_k_rounds(State root, long long k) {
        if (k <= 0) return false;
        if (!root.can_force_win) return false;       // Second always wins every single round
        if (root.can_force_lose) return true;        // First intentionally loses rounds 1..K-1, then wins last!
        return (k % 2) == 1;                         // Alternating winners every round
    }
};

// 3. 01-Trie with Lazy Global XOR Tag, Merge, and O(log V) Global MEX
// Reference: Luogu P6665 [THUSC 2016] Alice & Bob / SPOJ COT3.
template <int MAX_BITS = 20>
struct XorTrieSG {
    struct Node {
        int ch[2] = {-1, -1};
        int cnt = 0;     // Number of distinct leaves in this subtree (up to 1 << depth)
        int lazy = 0;    // Pending global XOR mask for this subtree
    };
    std::vector<Node> pool;

    int new_node() {
        pool.push_back(Node{});
        return static_cast<int>(pool.size()) - 1;
    }

    void push_down(int u, int bit) {
        int l = pool[u].lazy;
        if (!l) return;
        if ((l >> bit) & 1) std::swap(pool[u].ch[0], pool[u].ch[1]);
        for (int c : pool[u].ch) if (c != -1) pool[c].lazy ^= l;
        pool[u].lazy = 0;
    }

    void pull(int u) {
        int c0 = (pool[u].ch[0] != -1) ? pool[pool[u].ch[0]].cnt : 0;
        int c1 = (pool[u].ch[1] != -1) ? pool[pool[u].ch[1]].cnt : 0;
        pool[u].cnt = c0 + c1;
    }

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

    void apply_xor(int u, int x) {
        if (u != -1) pool[u].lazy ^= x;
    }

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

    int global_mex(int u, int bit = MAX_BITS - 1) {
        if (u == -1 || bit < 0) return 0;
        push_down(u, bit);
        int left_full = 1 << bit;
        int c0 = (pool[u].ch[0] != -1) ? pool[pool[u].ch[0]].cnt : 0;
        if (c0 < left_full) return global_mex(pool[u].ch[0], bit - 1);
        return left_full + global_mex(pool[u].ch[1], bit - 1);
    }
};

// 4. Two-Ended / Deque Stone Picking with Stack Peak Elimination (HNOI2010 P3210).
// Array a[0..n-1] with zeros acting as boundaries (splitting into left stack, center deques, right stack).
// Computes optimal score difference (First - Second).
inline long long solve_deque_peaks_diff(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    std::vector<long long> free_vals;
    long long end_penalty = 0; // Loss suffered by whoever is forced to move when only closed-stack pairs remain

    auto flush_segment = [&](const std::vector<long long> &seg, bool left_open, bool right_open) {
        if (!left_open && !right_open) return; // Completely blocked from both sides => unplayable!
        // Fuse local convex peaks x <= y >= z -> x + z - y
        std::vector<long long> st;
        for (long long v : seg) {
            st.push_back(v);
            while (st.size() >= 3) {
                size_t k = st.size();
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
        // Closed on left (!left_open), open on right (right_open):
        // Deepest closed elements st[l] >= st[l+1] will only be opened at the end with penalty (st[l] - st[l+1])
        while (!left_open && l + 1 <= r && st[l] >= st[l + 1]) {
            end_penalty += st[l] - st[l + 1];
            l += 2;
        }
        // Closed on right (!right_open), open on left (left_open):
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

// 5. Threshold-Inversion Interval Game DP (AGC048D - Pocky Game).
// Players remove >=1 stones from leftmost (First) vs rightmost (Second) non-empty pile.
inline bool pocky_game_first_wins(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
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

// 6. Euclid's Game (P1290): Subtract k * min(a, b) from max(a, b) until 0 wins.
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

// 7. Backward XOR Linear-Basis Game (AGC045A - Xor Battle).
// role[i] = 0: Player 0 wants final XOR == 0; role[i] = 1: Player 1 wants XOR != 0.
inline bool xor_basis_zero_wins(const std::vector<unsigned long long> &a, const std::vector<int> &role) {
    int n = static_cast<int>(a.size());
    std::vector<unsigned long long> basis(63, 0);
    auto in_span = [&](unsigned long long x) {
        for (int b = 62; b >= 0; --b) if ((x >> b) & 1ULL) {
            if (!basis[b]) return false;
            x ^= basis[b];
        }
        return true;
    };
    auto insert = [&](unsigned long long x) {
        for (int b = 62; b >= 0; --b) if ((x >> b) & 1ULL) {
            if (!basis[b]) { basis[b] = x; return; }
            x ^= basis[b];
        }
    };
    for (int i = n - 1; i >= 0; --i) {
        if (role[i] == 1 && !in_span(a[i])) return false; // Player 1 escapes reachable zero space!
        if (role[i] == 0) insert(a[i]);
    }
    return true;
}

// 8. Young Diagram Grid Walk Solver (AGC002E - Candy Piles Misere).
// Each move: delete largest pile OR decrement all non-empty piles; last candy loses.
inline bool candy_piles_first_wins(std::vector<long long> a) {
    std::sort(a.rbegin(), a.rend());
    int n = static_cast<int>(a.size());
    int i = 0;
    while (i + 1 < n && a[i + 1] > i + 1) ++i;
    // Diagonal step ends at (i, a[i]) or frontier corner: check parity to upper and right boundaries!
    long long up = a[i] - (i + 1);
    int j = i;
    while (j + 1 < n && a[j + 1] >= i + 1) ++j;
    long long right = j - i;
    return !((up % 2 == 0) && (right % 2 == 0));
}

// 9. Tree Radius & Diameter Bounding Game (CF1404B - Tree Tag).
inline bool tree_tag_alice_wins(const std::vector<std::vector<int>> &adj,
                                int a, int b, int da, int db) {
    int n = static_cast<int>(adj.size());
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

// 10. Tree Coloring Matching Symmetry (AGC014D - Black and White Tree).
// First (White) wins iff tree does NOT have a perfect matching.
inline bool tree_has_perfect_matching(const std::vector<std::vector<int>> &adj) {
    int n = static_cast<int>(adj.size());
    if (n % 2 == 1) return false;
    bool ok = true;
    auto dfs = [&](this auto &&self, int u, int p) -> int {
        int unmatched_children = 0;
        for (int v : adj[u]) if (v != p) unmatched_children += self(v, u);
        if (unmatched_children > 1) ok = false;
        return unmatched_children == 0 ? 1 : 0; // Need parent match if 0 children matched with u
    };
    if (dfs(0, -1) != 0) ok = false;
    return ok;
}

// 11. Tree Blocking Pursuit (CEOI 2017 Mousetrap / P4654) solver:
// Minimum moves for Cat to trap Mouse starting at `mouse` and wanting to reach `trap`.
inline int mousetrap_min_ops(const std::vector<std::vector<int>> &adj, int trap, int mouse) {
    int n = static_cast<int>(adj.size());
    if (trap == mouse) return 0;
    std::vector<int> parent(n, -1), deg(n, 0), f(n, 0), up(n, 0);
    std::vector<bool> on_spine(n, false);
    for (int i = 0; i < n; ++i) deg[i] = static_cast<int>(adj[i].size());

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

// 12. Monotone Staircase Contour Bitmask Minimax DP (P4363 - One Pair Chess / 一双木棋).
// Board h x w (h + w <= 22); contour represented by (h+w)-bit mask with h zeros (Down) and w ones (Right).
inline int contour_minimax_dp(const std::vector<std::vector<int>> &A,
                              const std::vector<std::vector<int>> &B) {
    int h = static_cast<int>(A.size());
    int w = static_cast<int>(A[0].size());
    int len = h + w;
    assert(len <= 22);
    int init = ((1 << w) - 1) << h; // w ones followed by h zeros => empty cells = 0
    int term = (1 << w) - 1;         // all cells filled

    std::vector<int> memo(1 << len, 0);
    std::vector<bool> vis(1 << len, false);
    auto dfs = [&](this auto &&self, int mask, int placed) -> int {
        if (mask == term) return 0;
        if (vis[mask]) return memo[mask];
        vis[mask] = true;
        bool is_first = (placed % 2 == 0);
        int best = is_first ? -1000000000 : 1000000000;
        // Walk staircase from bottom-left (r = h, c = 0): 1 = step right (inc c), 0 = step up (dec r)
        int r = h, c = 0;
        for (int i = 0; i + 1 < len; ++i) {
            int cur = (mask >> i) & 1;
            int nxt = (mask >> (i + 1)) & 1;
            // Corner "0 followed by 1" means going up then right at (r - 1, c) => valid empty corner cell (r - 1, c)!
            if (cur == 0 && nxt == 1) {
                int cell_r = r - 1, cell_c = c;
                int nmask = mask ^ (1 << i) ^ (1 << (i + 1)); // Swap 01 -> 10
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

// 13. Bitwise Digit DP Counting for k-Nim / Staircase-Nim Configurations (P2490 / P5363 paradigm).
// Counts number of arrays (x_1, ..., x_m) of non-negative integers with sum_{i=1}^m x_i <= total_cap
// such that EVERY binary bit position b has popcount(x_i bit b) divisible by (k + 1) (Moore's Nim_k P-position!).
// Computes modulo MOD using combinatorics or DP up to small total_cap and m.
template <long long MOD = 1000000007LL>
inline long long count_moore_nim_p_states(int total_cap, int m, int k) {
    int max_b = 0;
    while ((1 << max_b) <= total_cap) ++max_b;
    std::vector<std::vector<long long>> comb(m + 1, std::vector<long long>(m + 1, 0));
    for (int i = 0; i <= m; ++i) {
        comb[i][0] = 1;
        for (int j = 1; j <= i; ++j) comb[i][j] = (comb[i - 1][j - 1] + comb[i - 1][j]) % MOD;
    }

    // dp[s] = ways to form exact sum s using bits 0..b-1 satisfying mod (k+1) == 0 at every bit.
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

// 14. K-Player Multi-Agent Tree/DAG Tuple-Utility Game (Non-Zero-Sum Backward Induction).
struct MultiPlayerDAGGame {
    int n_players, n_nodes;
    std::vector<int> turn_player; // [0..n_players-1]
    std::vector<std::vector<int>> adj;
    std::vector<std::vector<double>> terminal_payoff;

    MultiPlayerDAGGame(int k, int n)
        : n_players(k), n_nodes(n), turn_player(n, 0), adj(n),
          terminal_payoff(n, std::vector<double>(k, 0.0)) {}

    std::vector<double> solve(int root) const {
        std::vector<bool> vis(n_nodes, false);
        std::vector<std::vector<double>> val(n_nodes);
        auto dfs = [&](this auto &&self, int u) -> std::vector<double> {
            if (vis[u]) return val[u];
            vis[u] = true;
            if (adj[u].empty()) return val[u] = terminal_payoff[u];
            int pl = turn_player[u];
            std::vector<double> best = self(adj[u][0]);
            for (size_t i = 1; i < adj[u].size(); ++i) {
                auto cand = self(adj[u][i]);
                if (cand[pl] > best[pl] + 1e-12) best = cand;
            }
            return val[u] = best;
        };
        return dfs(root);
    }
};

// 15. CF1110G Tree-Tac-Toe: attach 3-leaf claw to initial 'W' vertices and classify White win vs Draw.
inline bool cf1110g_white_wins(int n, const std::vector<std::pair<int, int>> &edges, const std::string &color) {
    int tot = n;
    int w_cnt = static_cast<int>(std::ranges::count(color, 'W'));
    std::vector<std::vector<int>> g(n + 3 * w_cnt);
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

// 16. Luogu P2599 [ZJOI2009] Take Stones: O(N^2) unique losing boundary threshold DP.
inline bool p2599_first_wins(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return n == 1 && a[0] > 0;
    std::vector<std::vector<long long>> L(n, std::vector<long long>(n)), R = L;
    for (int i = 0; i < n; ++i) L[i][i] = R[i][i] = a[i];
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

} // namespace cp
