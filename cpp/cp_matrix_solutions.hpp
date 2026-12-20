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

namespace cp {

// -----------------------------------------------------------------------------
// Problem Matrix Companion Library (All 25 Construction / Ad-Hoc / DP Classics)
// -----------------------------------------------------------------------------

/// CF794E Choosing Carrot: returns optimal final value for k = 0..n-1 pre-removals.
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
                // Previous even m-2 covered [l-1 .. r+1]? No, shrink from outward inward
                // Wait: compute both inward and outward cleanly in O(1) using m descending k!
                (void)even_cur;
            }
        }
        (void)odd_cur;
    }
    // Sweep k = 0..n-2 grouped by parity of m = n - k starting from m = n (k = 0) down or m small up:
    // Notice as k increases by 2 (m drops by 2), interval [l .. l+k] strictly EXPANDS by 1 on BOTH sides!
    // m even: m = n - k -> half = m/2 - 1, l = half, r = half + k = n - m/2 - 1.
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
    // m odd >= 3: value on [p .. p+m-1] is max(min(a[p+(m-3)/2], a[p+(m-1)/2]), min(a[p+(m-1)/2], a[p+(m+1)/2]))
    // Over 0 <= p <= k, index j of best_odd[j] runs from (m-3)/2 to (m-1)/2 + k!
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

/// CF1451F Nullify The Matrix: First wins iff some anti-diagonal (r + c = d) has nonzero XOR.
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

/// CF1147C Thanos Nim (n even): First loses iff global minimum count > n / 2.
inline bool cf1147c_thanos_nim(const std::vector<long long> &a) {
    int n = static_cast<int>(a.size());
    assert(n >= 2 && n % 2 == 0);
    long long mn = std::ranges::min(a);
    int cnt = static_cast<int>(std::ranges::count(a, mn));
    return cnt <= n / 2;
}

/// CF1537D Deleting Divisors: Alice wins iff n is even and (n is not 2^{odd}).
inline bool cf1537d_deleting_divisors(long long n) {
    assert(n >= 1);
    if (n % 2 == 1) return false;
    if ((n & (n - 1)) != 0) return true;
    int k = 0;
    while ((n >> k) > 1) ++k;
    return (k % 2 == 0);
}

/// CF2006A Iris and Game on the Tree (0-indexed, root 0): returns optimal Iris score.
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

/// CF1383B GameGame: returns +1 (Alice wins), 0 (Draw), -1 (Bob wins).
inline int cf1383b_gamegame(const std::vector<uint32_t> &a) {
    uint32_t xr = std::ranges::fold_left(a, 0U, std::bit_xor<>{});
    if (xr == 0) return 0;
    int hb = 31 - __builtin_clz(xr);
    int cnt1 = static_cast<int>(std::ranges::count_if(a, [hb](uint32_t v) { return ((v >> hb) & 1U) != 0; }));
    int cnt0 = static_cast<int>(a.size()) - cnt1;
    if (cnt1 % 4 == 1) return +1;
    return (cnt0 % 2 == 1) ? +1 : -1;
}

/// AGC010D Decrementing: returns true iff First player wins.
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
        long long g = std::ranges::fold_left(a, 0LL, [](long long x, long long y) { return std::gcd(x, y); });
        for (long long &v : a) v /= g;
        // Opponent plays on new normalized array -> negate result!
        return !agc010d_decrementing(std::move(a));
    }
}

/// AGC029D Grid game (0-indexed H x W grid, start (0,0), obstacles {r, c}):
/// Returns number of moves Takahashi makes (1-based stopping row).
inline int agc029d_grid_game(int H, int W, std::vector<std::pair<int, int>> obstacles) {
    std::ranges::sort(obstacles);
    int cur_y = 0; // max col reachable after previous row (row r=0 -> can shift right at step>=1)
    int idx = 0, m = static_cast<int>(obstacles.size());
    for (int r = 1; r < H; ++r) {
        bool shift_blocked = false;
        while (idx < m && obstacles[idx].first < r) ++idx;
        int k = idx;
        while (k < m && obstacles[k].first == r) {
            int c = obstacles[k].second;
            if (c <= cur_y) return r; // Takahashi stopped at row r-1 -> total r states (1-indexed r)
            if (c == cur_y + 1) shift_blocked = true;
            ++k;
        }
        if (!shift_blocked && cur_y + 1 < W) ++cur_y;
        idx = k;
    }
    return H;
}

/// AGC043C Giant Graph: returns maximum independent set weight mod 998244353.
inline uint64_t agc043c_giant_graph(int n,
                                    const std::vector<std::pair<int, int>> &e1,
                                    const std::vector<std::pair<int, int>> &e2,
                                    const std::vector<std::pair<int, int>> &e3) {
    static constexpr uint64_t MOD = 998244353ULL;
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
            // 1-based exponent x+y+z: vertex u gives BASE^(u+1)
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

/// ARC087E Prefix-free Game: Alice wins iff XOR over missing Trie subtrees of lowbit(L - depth) != 0.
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

/// ARC168B Arbitrary Nim: returns -1 if Alice wins for arbitrarily large k,
/// 0 if Bob always wins, or maximum finite k letting Alice win.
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

/// ABC201D Game in Momotetsu World: returns +1 (Takahashi), 0 (Draw), -1 (Aoki).
inline int abc201d_momotetsu(const std::vector<std::string> &grid) {
    int H = static_cast<int>(grid.size()), W = static_cast<int>(grid[0].size());
    std::vector<std::vector<int>> dp(H, std::vector<int>(W, 0));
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

/// ABC278G Generalized Subtraction Game: returns {first_wins, 0-indexed start a, len b}.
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

/// Luogu P1430: players may take any non-empty prefix OR suffix of current interval;
/// returns First player's maximum guaranteed score.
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
            long long mn_op = std::min({0LL, mn_l[l + 1][r], mn_r[l][r - 1]});
            dp[l][r] = tot - mn_op;
            mn_l[l][r] = std::min(dp[l][r], mn_l[l + 1][r]);
            mn_r[l][r] = std::min(dp[l][r], mn_r[l][r - 1]);
        }
    }
    return dp[0][n - 1];
}

/// Luogu P2575: Each 20-cell row shifts occupied tokens right over blocks to next empty cell;
/// equivalent to Staircase Nim over consecutive occupied blocks separated by empty slots from right.
inline bool luogu_p2575_first_wins(const std::vector<std::vector<int>> &rows_0_indexed_tokens, int width = 20) {
    int xr = 0;
    for (const auto &toks : rows_0_indexed_tokens) {
        std::vector<int> has(width, 0); for (int c : toks) has[c] = 1;
        // Traverse from right (width-1 down to 0): gaps of '0' increment staircase parity!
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

/// Luogu P2734 (USACO3.3 A Game): two-ends single element take; returns {p1_score, p2_score}.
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

/// Luogu P3480 (POI2009 KAM-Pebbles): sorted non-decreasing piles 0 <= a_0 <= ... <= a_{n-1}.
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

/// Luogu P4096 ([HEOI2013] Eden's New Gambling Game) Adversarial Min-Cost Tree DP:
/// Even-depth internal nodes are OR/Alice (choose best child -> min flip cost to win);
/// Odd-depth internal nodes are AND/Bob (choose worst child -> sum flip cost of all children).
/// Returns {min_leaves_to_buy, all_critical_0based_leaf_indices}.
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

/// HDU 1729 Stone Game: box capacity s, current stones c (move adds 1..c^2 stones); exact SG(s, c).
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

/// HDU 1730 Northcott Game: row pairs (white_pos, black_pos) -> XOR of |w - b| - 1.
inline bool hdu1730_northcott(const std::vector<std::pair<long long, long long>> &rows) {
    return std::ranges::fold_left(
        rows | std::views::transform([](auto p) { return std::abs(p.first - p.second) - 1; }),
        0LL,
        std::bit_xor<>{}) != 0;
}

/// HDU 2509 Be the Winner: Standard Anti-Nim SJ theorem.
inline bool hdu2509_misere_nim(const std::vector<long long> &a) {
    long long xr = std::ranges::fold_left(a, 0LL, std::bit_xor<>{});
    bool gt1 = std::ranges::any_of(a, [](long long v) { return v > 1; });
    return gt1 ? (xr != 0) : (xr == 0);
}

/// POJ 1704 Georgia and Bob: tokens move left without overtaking; staircase gaps XOR.
inline bool poj1704_georgia_bob(std::vector<long long> pos) {
    std::ranges::sort(pos);
    if (pos.size() % 2 == 1) pos.insert(pos.begin(), 0);
    long long xr = 0;
    for (size_t i = 0; i < pos.size(); i += 2) xr ^= (pos[i + 1] - pos[i] - 1);
    return xr != 0;
}

/// ARC105D Let's Play Nim: returns true iff Second player wins.
inline bool arc105d_second_wins(std::vector<long long> a) {
    int n = static_cast<int>(a.size());
    if (n & 1) return true;
    std::ranges::sort(a);
    return std::ranges::all_of(std::views::iota(0, n / 2), [&](int k) { return a[2 * k] == a[2 * k + 1]; });
}

/// CF1363C Game On Leaves: first player wins iff deg(x) <= 1 or n is even.
inline bool cf1363c_first_wins(int n, int deg_x) { return deg_x <= 1 || n % 2 == 0; }

/// CF812E Sagheer and Apple Tree: count single-swap pairs making leaf-even-distance XOR zero.
inline long long cf812e_swaps(int n, const std::vector<int> &a, const std::vector<std::vector<int>> &ch) {
    std::vector<int> par(n, 0);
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

} // namespace cp
