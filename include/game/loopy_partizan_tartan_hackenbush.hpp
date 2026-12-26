#pragma once
#include "nimber.hpp"
#include "partizan_thermograph.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <utility>
#include <vector>

// 有环博弈、非对称博弈与删边博弈。
namespace cp {

enum class HackenbushColor { BLUE, RED, GREEN };

// 至多 60 条边。左方可删蓝边或绿边，右方可删红边或绿边。
struct MixedHackenbush {
    struct Edge {
        int u, v;
        HackenbushColor color;
    };

    int n_verts = 0;
    std::vector<uint8_t> is_ground;
    std::vector<Edge> edges;

    // 建立空的混色删边博弈，之后用 init 指定顶点和地面。
    MixedHackenbush() = default;
    // 建立 n 个顶点的删边博弈，ground_verts 列出与地面相连的顶点，编号从 0 开始。
    explicit MixedHackenbush(int n, std::vector<int> ground_verts = {}) {
        init(n, ground_verts);
    }

    // 清空原有边和地面标记，按新顶点数和地面顶点列表重置局面。
    void init(int n, const std::vector<int> &ground_verts) {
        n_verts = n;
        is_ground.assign(n, 0);
        for (int g : ground_verts) {
            assert(0 <= g && g < n);
            is_ground[g] = 1;
        }
        edges.clear();
    }

    // 将顶点 u 设为地面，保留已有的地面顶点。
    void set_ground(int u) {
        assert(0 <= u && u < n_verts);
        is_ground[u] = 1;
    }

    // 在顶点 u、v 间添加指定颜色的无向边，允许平行边，总边数不超过 60。
    void add_edge(int u, int v, HackenbushColor c) {
        assert(0 <= u && u < n_verts && 0 <= v && v < n_verts);
        assert(edges.size() < 60);
        edges.push_back({u, v, c});
    }

    // 按字符添加边，L 或 B 代表蓝色，R 代表红色，G 代表绿色，忽略大小写。
    void add_edge(int u, int v, char ch) {
        if (ch == 'L' || ch == 'l' || ch == 'B' || ch == 'b') {
            add_edge(u, v, HackenbushColor::BLUE);
        } else if (ch == 'R' || ch == 'r') {
            add_edge(u, v, HackenbushColor::RED);
        } else {
            assert(ch == 'G' || ch == 'g');
            add_edge(u, v, HackenbushColor::GREEN);
        }
    }

    // 枚举双方可删的边，返回初始局面在 arena 中的标准形编号。
    int to_game(PartizanArena &arena) const {
        int m = static_cast<int>(edges.size());
        assert(m <= 60);
        uint64_t full = (1ULL << m) - 1ULL;
        std::map<uint64_t, int> memo;

        // 从所有地面顶点出发搜索，去掉删边后不再与地面相连的边。
        auto prune_grounded = [&](uint64_t mask) -> uint64_t {
            if (mask == 0) return 0;
            std::vector<uint8_t> vis(n_verts, 0);
            std::vector<int> q;
            for (int u = 0; u < n_verts; ++u) if (is_ground[u]) {
                vis[u] = 1;
                q.push_back(u);
            }
            std::vector<std::vector<std::pair<int, int>>> adj(n_verts);
            for (int i = 0; i < m; ++i) if ((mask >> i) & 1ULL) {
                adj[edges[i].u].push_back({edges[i].v, i});
                adj[edges[i].v].push_back({edges[i].u, i});
            }
            for (size_t head = 0; head < q.size(); ++head) {
                int u = q[head];
                for (auto [v, idx] : adj[u]) {
                    (void)idx;
                    if (!vis[v]) {
                        vis[v] = 1;
                        q.push_back(v);
                    }
                }
            }
            uint64_t res = 0;
            for (int i = 0; i < m; ++i) if (((mask >> i) & 1ULL) && vis[edges[i].u] && vis[edges[i].v]) res |= (1ULL << i);
            return res;
        };

        // 仅通过地面相连的分量可独立求和，其余局面按剩余边集记忆化求解。
        auto solve = [&](auto &&self, uint64_t mask) -> int {
            mask = prune_grounded(mask);
            if (mask == 0) return arena.ZERO;

            std::vector<std::vector<int>> inc(n_verts);
            std::vector<int> active;
            for (int i = 0; i < m; ++i) if ((mask >> i) & 1ULL) {
                active.push_back(i);
                if (!is_ground[edges[i].u]) inc[edges[i].u].push_back(i);
                if (!is_ground[edges[i].v]) inc[edges[i].v].push_back(i);
            }
            std::vector<uint8_t> edge_seen(m, 0);
            std::vector<uint64_t> comps;
            for (int start_e : active) if (!edge_seen[start_e]) {
                uint64_t cmask = 0;
                std::vector<int> eq{start_e};
                edge_seen[start_e] = 1;
                for (size_t h = 0; h < eq.size(); ++h) {
                    int e = eq[h];
                    cmask |= (1ULL << e);
                    int verts[2] = {edges[e].u, edges[e].v};
                    for (int x : verts) if (!is_ground[x]) {
                        for (int ne : inc[x]) if (!edge_seen[ne]) {
                            edge_seen[ne] = 1;
                            eq.push_back(ne);
                        }
                    }
                }
                comps.push_back(cmask);
            }
            if (comps.size() > 1) {
                int sum = arena.ZERO;
                for (uint64_t c : comps) sum = arena.add(sum, self(self, c));
                return sum;
            }

            if (auto it = memo.find(mask); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int e : active) {
                int child = self(self, mask & ~(1ULL << e));
                if (edges[e].color != HackenbushColor::RED) L.push_back(child);
                if (edges[e].color != HackenbushColor::BLUE) R.push_back(child);
            }
            return memo[mask] = arena.make_canonical(std::move(L), std::move(R));
        };

        return solve(solve, full);
    }
};

// 求红蓝单链从地面到顶端依次为 s 时的博弈值，分数及中间分母须能用 long long 表示。
inline Rational berlekamp_lr_string(const std::string &s) {
    if (s.empty()) return Rational(0);
    // 将蓝边 L 或 B 记为正贡献，红边 R 记为负贡献，忽略大小写。
    auto sign_of = [](char c) -> int {
        if (c == 'L' || c == 'l' || c == 'B' || c == 'b') return 1;
        assert(c == 'R' || c == 'r');
        return -1;
    };
    int s0 = sign_of(s[0]);
    size_t k = 0;
    while (k < s.size() && sign_of(s[k]) == s0) ++k;
    if (k == s.size()) return Rational(static_cast<long long>(s0) * static_cast<long long>(k));

    Rational ans(static_cast<long long>(s0) * static_cast<long long>(k - 1));
    ans = ans + Rational(s0, 2);
    long long den = 4;
    for (size_t i = k + 1; i < s.size(); ++i) {
        ans = ans + Rational(sign_of(s[i]), den);
        den *= 2;
    }
    return ans;
}

// 整数 n 对应 n 倍的 s。
// 对局面 g 做过热变换，左走额外加 X，右走额外减 X，返回变换后的局面编号。
inline int overheat(PartizanArena &arena, int g, int X, int s) {
    std::map<int, int> memo;
    // 将整数局面用倍增加速求和，其余局面递归变换后继并缓存标准形。
    auto rec = [&](this auto &&self, int node) -> int {
        node = arena.canonicalize(node);
        if (auto it = memo.find(node); it != memo.end()) return it->second;
        if (auto [is_int, n] = arena.as_integer(node); is_int) {
            int step = (n >= 0) ? s : arena.neg(s);
            long long times = (n >= 0) ? n : -n;
            int acc = arena.ZERO;
            int base = step;
            while (times > 0) {
                if (times & 1LL) acc = arena.add(acc, base);
                times >>= 1;
                if (times > 0) base = arena.add(base, base);
            }
            return memo[node] = acc;
        }
        std::vector<int> L, R; L.reserve(arena.nodes[node].L.size()); R.reserve(arena.nodes[node].R.size());
        for (int gl : arena.nodes[node].L) L.push_back(arena.add(X, self(gl)));
        for (int gr : arena.nodes[node].R) R.push_back(arena.add(arena.neg(X), self(gr)));
        return memo[node] = arena.make_canonical(std::move(L), std::move(R));
    };
    return rec(g);
}

namespace detail_lpth {

// 按 Col 或 Snort 规则求受限染色局面的标准形编号，顶点编号为 [0,n)，n≤30。
inline int solve_col_or_snort(int n,
                              const std::vector<std::pair<int, int>> &edges,
                              PartizanArena &arena,
                              bool is_snort,
                              uint32_t init_can_L,
                              uint32_t init_can_R) {
    assert(0 <= n && n <= 30);
    std::vector<uint32_t> adj(n, 0);
    for (auto [u, v] : edges) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (u != v) {
            adj[u] |= (1u << v);
            adj[v] |= (1u << u);
        }
    }

    std::map<std::pair<uint32_t, uint32_t>, int> memo;
    // 按双方仍可落子的顶点集记忆化搜索，互不相邻的连通分量分别求值再相加。
    auto rec = [&](this auto &&self, uint32_t can_L, uint32_t can_R) -> int {
        uint32_t active = can_L | can_R;
        if (active == 0) return arena.ZERO;

        uint32_t rem = active;
        std::vector<uint32_t> comps;
        while (rem) {
            int start = __builtin_ctz(rem);
            uint32_t comp = 0;
            uint32_t frontier = (1u << start);
            rem &= ~frontier;
            while (frontier) {
                int u = __builtin_ctz(frontier);
                frontier &= ~(1u << u);
                comp |= (1u << u);
                uint32_t nxt = adj[u] & rem;
                frontier |= nxt;
                rem &= ~nxt;
            }
            comps.push_back(comp);
        }
        if (comps.size() > 1) {
            int sum = arena.ZERO;
            for (uint32_t c : comps) sum = arena.add(sum, self(can_L & c, can_R & c));
            return sum;
        }

        auto key = std::make_pair(can_L, can_R);
        if (auto it = memo.find(key); it != memo.end()) return it->second;

        std::vector<int> L, R;
        for (uint32_t m = can_L; m; m &= m - 1) {
            int u = __builtin_ctz(m);
            uint32_t nL = can_L & ~(1u << u);
            uint32_t nR = can_R & ~(1u << u);
            if (is_snort) nR &= ~adj[u];
            else nL &= ~adj[u];
            L.push_back(self(nL, nR));
        }
        for (uint32_t m = can_R; m; m &= m - 1) {
            int u = __builtin_ctz(m);
            uint32_t nL = can_L & ~(1u << u);
            uint32_t nR = can_R & ~(1u << u);
            if (is_snort) nL &= ~adj[u];
            else nR &= ~adj[u];
            R.push_back(self(nL, nR));
        }
        return memo[key] = arena.make_canonical(std::move(L), std::move(R));
    };

    return rec(init_can_L, init_can_R);
}

}

// 求 Col 全图未染色时的局面编号，同色棋子不得相邻，顶点编号为 [0,n)，n≤30。
inline int build_col_game(int n,
                          const std::vector<std::pair<int, int>> &edges,
                          PartizanArena &arena) {
    uint32_t mask = (n == 32) ? ~0u : ((1u << n) - 1u);
    return detail_lpth::solve_col_or_snort(n, edges, arena, false, mask, mask);
}

// 求 Snort 开局的局面编号，异色棋子不得相邻，顶点编号为 [0,n)，n≤30。
inline int build_snort_game(int n,
                            const std::vector<std::pair<int, int>> &edges,
                            PartizanArena &arena) {
    uint32_t mask = (n == 32) ? ~0u : ((1u << n) - 1u);
    return detail_lpth::solve_col_or_snort(n, edges, arena, true, mask, mask);
}

// 求双方有落点限制的染色局面编号，掩码第 i 位为 1 表示该方能走顶点 i，is_snort 为假时用 Col 规则。
inline int build_colored_restriction_game(int n,
                                          const std::vector<std::pair<int, int>> &edges,
                                          PartizanArena &arena,
                                          bool is_snort,
                                          uint32_t can_L,
                                          uint32_t can_R) {
    return detail_lpth::solve_col_or_snort(n, edges, arena, is_snort, can_L, can_R);
}

// 用尼姆乘法连乘各维坐标，求 Tartan Nim 单个棋子的 SG 值。
inline Nimber64 tartan_nim_value(const std::vector<uint64_t> &coords) {
    Nimber64 prod(1);
    for (uint64_t x : coords) prod *= Nimber64(x);
    return prod;
}

// 求翻转矩形四角游戏的 SG 值，行列从 0 开始，仅统计值为奇数的格子。
inline Nimber64 turning_corners_sg(const std::vector<std::vector<int>> &grid) {
    Nimber64 total(0);
    for (size_t r = 0; r < grid.size(); ++r) {
        for (size_t c = 0; c < grid[r].size(); ++c) if (grid[r][c] & 1) total += Nimber64(r) * Nimber64(c);
    }
    return total;
}

struct TartanMove {
    int r0 = -1, c0 = -1, r1 = -1, c1 = -1;
    bool found = false;
};

// 寻找翻转四角后 SG 值为 0 的矩形，返回从 0 开始的左上、右下角坐标，找不到时 found 为假。
inline TartanMove turning_corners_winning_move(const std::vector<std::vector<int>> &grid) {
    Nimber64 target = turning_corners_sg(grid);
    if (target.val() == 0) return {};
    int R = static_cast<int>(grid.size());
    for (int r1 = 1; r1 < R; ++r1) {
        int C = static_cast<int>(grid[r1].size());
        for (int c1 = 1; c1 < C; ++c1) if ((grid[r1][c1] & 1) != 0) {
            for (int r0 = 0; r0 < r1; ++r0) {
                Nimber64 dr(static_cast<uint64_t>(r1 ^ r0));
                // 四角贡献等于两行异或值与两列异或值的尼姆积，固定两行即可反求左列。
                Nimber64 dc = target * dr.inv();
                uint64_t c0 = static_cast<uint64_t>(c1) ^ dc.val();
                if (c0 < static_cast<uint64_t>(c1)) return {r0, static_cast<int>(c0), r1, c1, true};
            }
        }
    }
    return {};
}

struct LoopyPartizanSolver {
    enum class Outcome { WIN_L, DRAW, WIN_R };

    struct DrawGraphResult {
        std::vector<Outcome> left_to_move;
        std::vector<Outcome> right_to_move;
    };

    // 对 [0,n) 中每个局面分别判定左右方先走时的胜负。无路可走者负，无限对局判和。
    static DrawGraphResult solve_draw_loopy(int n,
                                            const std::vector<std::vector<int>> &L_adj,
                                            const std::vector<std::vector<int>> &R_adj) {
        assert(static_cast<int>(L_adj.size()) == n && static_cast<int>(R_adj.size()) == n);
        std::vector<std::vector<int>> radj_L(n), radj_R(n);
        for (int u = 0; u < n; ++u) {
            for (int v : L_adj[u]) radj_L[v].push_back(u);
            for (int v : R_adj[u]) radj_R[v].push_back(u);
        }

        // 从对手无路可走的终局逆推，己方只需一步可胜，对手则必须每一步都落入己方胜区。
        auto run_retro = [&](bool for_left) {
            std::vector<uint8_t> win(2 * n, 0);
            std::vector<int> rem(n, 0);
            std::queue<int> q;
            int win_turn = for_left ? 0 : 1;
            int lose_turn = win_turn ^ 1;
            const auto &lose_adj = for_left ? R_adj : L_adj;
            const auto &r_win = for_left ? radj_L : radj_R;
            const auto &r_lose = for_left ? radj_R : radj_L;

            for (int u = 0; u < n; ++u) {
                rem[u] = static_cast<int>(lose_adj[u].size());
                if (rem[u] == 0) {
                    int s = (u << 1) | lose_turn;
                    win[s] = 1;
                    q.push(s);
                }
            }
            while (!q.empty()) {
                int s = q.front();
                q.pop();
                int v = s >> 1, t = s & 1;
                if (t == lose_turn) {
                    for (int p : r_win[v]) {
                        int ps = (p << 1) | win_turn;
                        if (!win[ps]) { win[ps] = 1; q.push(ps); }
                    }
                } else {
                    for (int p : r_lose[v]) {
                        int ps = (p << 1) | lose_turn;
                        if (!win[ps] && --rem[p] == 0) { win[ps] = 1; q.push(ps); }
                    }
                }
            }
            return win;
        };

        auto winL = run_retro(true);
        auto winR = run_retro(false);
        DrawGraphResult res;
        res.left_to_move.assign(n, Outcome::DRAW);
        res.right_to_move.assign(n, Outcome::DRAW);
        for (int u = 0; u < n; ++u) {
            assert(!(winL[(u << 1) | 0] && winR[(u << 1) | 0]));
            assert(!(winL[(u << 1) | 1] && winR[(u << 1) | 1]));
            if (winL[(u << 1) | 0]) res.left_to_move[u] = Outcome::WIN_L;
            else if (winR[(u << 1) | 0]) res.left_to_move[u] = Outcome::WIN_R;
            if (winL[(u << 1) | 1]) res.right_to_move[u] = Outcome::WIN_L;
            else if (winR[(u << 1) | 1]) res.right_to_move[u] = Outcome::WIN_R;
        }
        return res;
    }

    struct SurvivalResult {
        std::vector<uint8_t> left_wins_when_L;
        std::vector<uint8_t> left_wins_when_R;
    };

    // 若无限对局判左方胜，则取最大不动点。
    // 计算两种先手下左方能否获胜，l_wins_infinite 指定无限对局是否判左方胜。
    static SurvivalResult solve_sidling(int n,
                                        const std::vector<std::vector<int>> &L_adj,
                                        const std::vector<std::vector<int>> &R_adj,
                                        bool l_wins_infinite) {
        uint8_t init_val = l_wins_infinite ? 1 : 0;
        std::vector<uint8_t> wL(n, init_val), wR(n, init_val);
        bool changed = true;
        while (changed) {
            changed = false;
            for (int u = 0; u < n; ++u) {
                uint8_t next_wL = 0;
                for (int v : L_adj[u]) if (wR[v]) { next_wL = 1; break; }
                if (next_wL != wL[u]) { wL[u] = next_wL; changed = true; }

                uint8_t next_wR = 1;
                for (int v : R_adj[u]) if (!wL[v]) { next_wR = 0; break; }
                if (next_wR != wR[u]) { wR[u] = next_wR; changed = true; }
            }
        }
        return {std::move(wL), std::move(wR)};
    }

    // 求两个有环博弈的不交和在双方先走时的胜负，局面 (u,v) 的结果下标为 u*n2+v，无限对局判和。
    static DrawGraphResult solve_sum_draw_loopy(
        int n1, const std::vector<std::vector<int>> &L1, const std::vector<std::vector<int>> &R1,
        int n2, const std::vector<std::vector<int>> &L2, const std::vector<std::vector<int>> &R2) {
        int N = n1 * n2;
        std::vector<std::vector<int>> L(N), R(N);
        for (int u = 0; u < n1; ++u) {
            for (int v = 0; v < n2; ++v) {
                int id = u * n2 + v;
                for (int nu : L1[u]) L[id].push_back(nu * n2 + v);
                for (int nv : L2[v]) L[id].push_back(u * n2 + nv);
                for (int nu : R1[u]) R[id].push_back(nu * n2 + v);
                for (int nv : R2[v]) R[id].push_back(u * n2 + nv);
            }
        }
        return solve_draw_loopy(N, L, R);
    }
};

struct SylverCoinageSolver {
    struct Result {
        bool first_wins = false;
        int best_move = -1;
        int unrepresentable_ge2 = 0;
    };

    // 求 Sylver Coinage 当前行棋方的胜负、推荐报数和仍不可表示的 不小于 2 的整数个数。
    // 已报正整数非空且最大公约数为 1，缺口至多 62 个。只能报 1 时返回 1，其余无胜招的局面返回 −1。
    static Result solve_from_moves(const std::vector<int> &moves) {
        assert(!moves.empty());
        int g = 0;
        for (int x : moves) {
            assert(x >= 1);
            if (x == 1) return {false, -1, 0};
            g = std::gcd(g, x);
        }
        assert(g == 1 && "gcd(moves) must be 1 for finite Frobenius gap region");

        std::vector<int> sorted = moves;
        detail_pt::sort_unique(sorted);
        int m0 = sorted[0];

        // 在模最小面额的剩余类图上求最短路，得到每个剩余类中最小的可表示数。
        const int INF = 1e9;
        std::vector<int> min_rep(m0, INF); min_rep[0] = 0;
        using P = std::pair<int, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
        pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, r] = pq.top();
            pq.pop();
            if (d != min_rep[r]) continue;
            for (int a : sorted) {
                int nd = d + a;
                int nr = nd % m0;
                if (nd < min_rep[nr]) {
                    min_rep[nr] = nd;
                    pq.push({nd, nr});
                }
            }
        }
        int frobenius = 0;
        for (int r = 0; r < m0; ++r) frobenius = std::max(frobenius, min_rep[r] - m0);

        std::vector<int> holes; for (int x = 2; x <= frobenius; ++x) if (min_rep[x % m0] > x) holes.push_back(x);
        int H = static_cast<int>(holes.size());
        assert(H <= 62);
        if (H == 0) return {false, 1, 0};

        std::vector<int> idx_of(frobenius + 1, -1); for (int i = 0; i < H; ++i) idx_of[holes[i]] = i;

        std::vector<uint8_t> reachable_base(frobenius + 1, 0);
        for (int x = 0; x <= frobenius; ++x) if (min_rep[x % m0] <= x) reachable_base[x] = 1;

        std::vector<uint64_t> close_mask(H, 0);
        for (int i = 0; i < H; ++i) {
            int val = holes[i];
            std::vector<uint8_t> reach = reachable_base;
            for (int x = val; x <= frobenius; ++x) if (reach[x - val]) reach[x] = 1;
            uint64_t cm = 0;
            for (int j = 0; j < H; ++j) if (reach[holes[j]]) cm |= (1ULL << j);
            close_mask[i] = cm;
        }

        std::map<uint64_t, std::pair<bool, int>> memo;
        // 按剩余缺口集合搜索，报出一个数后同时去掉所有新能表示的数，优先返回能迫使对方输的报数。
        auto dfs = [&](auto &&self, uint64_t mask) -> std::pair<bool, int> {
            if (mask == 0) return {false, 1};
            if (auto it = memo.find(mask); it != memo.end()) return it->second;

            std::vector<int> present;
            for (int i = 0; i < H; ++i) if (!((mask >> i) & 1ULL)) present.push_back(holes[i]);

            for (int i = 0; i < H; ++i) if ((mask >> i) & 1ULL) {
                int v = holes[i];
                uint64_t next_mask = mask & ~close_mask[i];
                if (mask != ((1ULL << H) - 1ULL)) {
                    std::vector<uint8_t> reach(frobenius + 1, 0); reach[0] = 1;
                    for (int a : sorted) {
                        for (int x = a; x <= frobenius; ++x) if (reach[x - a]) reach[x] = 1;
                    }
                    std::vector<int> cur_sem = sorted;
                    for (int p = 0; p < H; ++p) if (!((mask >> p) & 1ULL)) cur_sem.push_back(holes[p]);
                    cur_sem.push_back(v);
                    for (int a : cur_sem) {
                        for (int x = a; x <= frobenius; ++x) if (reach[x - a]) reach[x] = 1;
                    }
                    next_mask = mask;
                    for (int j = 0; j < H; ++j) if (reach[holes[j]]) next_mask &= ~(1ULL << j);
                }
                if (!self(self, next_mask).first) return memo[mask] = {true, v};
            }
            return memo[mask] = {false, -1};
        };

        uint64_t full_mask = (1ULL << H) - 1ULL;
        auto [win, best] = dfs(dfs, full_mask);
        return {win, best, H};
    }
};

// 求 Welter 移币游戏的 SG 值，硬币位置从 0 开始且互异，每次配对低位相同位数最多的两枚硬币。
inline uint64_t welter_function(std::vector<uint64_t> pos) {
    int k = static_cast<int>(pos.size());
    if (k == 0) return 0;
    if (k == 1) return pos[0];
    std::vector<uint8_t> used(k, 0);
    uint64_t ans = 0;
    int rem = k;
    while (rem >= 2) {
        int best_i = -1, best_j = -1;
        int best_tz = -1;
        for (int i = 0; i < k; ++i) if (!used[i]) {
            for (int j = i + 1; j < k; ++j) if (!used[j]) {
                uint64_t diff = pos[i] ^ pos[j];
                assert(diff != 0 && "Welter coin positions must be distinct");
                int tz = __builtin_ctzll(diff);
                if (tz > best_tz) {
                    best_tz = tz;
                    best_i = i;
                    best_j = j;
                }
            }
        }
        used[best_i] = used[best_j] = 1;
        ans ^= ((pos[best_i] ^ pos[best_j]) - 1ULL);
        rem -= 2;
    }
    for (int i = 0; i < k; ++i) if (!used[i]) ans ^= pos[i];
    return ans;
}

// 判断 k 枚硬币是否在 [0,2k) 中每对镜像位置恰占一个，用于反常规则的胜负判定。
inline bool is_welter_abacus(const std::vector<uint64_t> &pos) {
    int k = static_cast<int>(pos.size());
    if (k == 0) return true;
    std::vector<uint8_t> seen(k, 0);
    uint64_t lim = 2ULL * static_cast<uint64_t>(k);
    for (uint64_t a : pos) {
        if (a >= lim) return false;
        uint64_t p = std::min(a, lim - 1 - a);
        if (seen[p]) return false;
        seen[p] = 1;
    }
    return true;
}

// 只计算 Welter 值的低若干位，mask 为连续低位全 1 的掩码。截断后重合的硬币按对抵消并修正贡献。
inline uint64_t welter_mod_mask(std::vector<uint64_t> vals, uint64_t mask) {
    for (auto &v : vals) v &= mask;
    std::ranges::sort(vals);
    std::vector<uint64_t> uniq; uniq.reserve(vals.size());
    uint64_t ans = 0;
    for (size_t i = 0; i < vals.size();) {
        size_t j = i;
        while (j < vals.size() && vals[j] == vals[i]) ++j;
        size_t cnt = j - i;
        if ((cnt / 2) & 1U) ans ^= mask;
        if (cnt & 1U) uniq.push_back(vals[i]);
        i = j;
    }
    return (ans ^ welter_function(uniq)) & mask;
}

// 寻找将 Welter 值变成 target 的合法左移，返回 {是否找到,{原位置,新位置}}，位置与目标值应小于 2⁶²。
inline std::pair<bool, std::pair<uint64_t, uint64_t>>
welter_find_move_to(const std::vector<uint64_t> &pos, uint64_t target) {
    int k = static_cast<int>(pos.size());
    std::vector<uint64_t> sorted = pos;
    std::ranges::sort(sorted);
    std::set<uint64_t> occ(sorted.begin(), sorted.end());

    uint64_t global_max = target;
    for (uint64_t x : sorted) global_max = std::max(global_max, x);
    int max_bits = 1;
    while (max_bits < 62 && (1ULL << max_bits) <= global_max) ++max_bits;

    for (int i = 0; i < k; ++i) {
        uint64_t orig = sorted[i];
        if (orig == 0) continue;
        std::vector<uint64_t> base; base.reserve(k);
        for (int t = 0; t < k; ++t) if (t != i) base.push_back(sorted[t]);
        base.push_back(0ULL);

        std::vector<uint64_t> cands{0ULL};
        for (int b = 0; b < max_bits && !cands.empty(); ++b) {
            uint64_t bit = 1ULL << b;
            uint64_t mask = (bit << 1) - 1ULL;
            uint64_t tgt_m = target & mask;
            std::vector<uint64_t> next_cands;
            for (uint64_t pref : cands) {
                for (int d = 0; d < 2; ++d) {
                    uint64_t v = pref | (d ? bit : 0ULL);
                    if (v >= orig) continue;
                    base.back() = v;
                    if (welter_mod_mask(base, mask) == tgt_m) next_cands.push_back(v);
                }
            }
            detail_pt::sort_unique(next_cands);
            cands.swap(next_cands);
        }
        for (uint64_t v : cands) if (v < orig && !occ.count(v)) {
            auto check = base;
            check.back() = v;
            if (welter_function(check) == target) return {true, {orig, v}};
        }
    }
    return {false, {0ULL, 0ULL}};
}

// 求 Welter 游戏当前方是否能胜及一步移币方案。反常规则下无路可走也算胜，此时返回 {true,{0,0}}。
inline std::pair<bool, std::pair<uint64_t, uint64_t>>
welter_winning_move(const std::vector<uint64_t> &pos, bool misere = false) {
    int k = static_cast<int>(pos.size());
    std::vector<uint64_t> sorted = pos;
    std::ranges::sort(sorted);
    std::set<uint64_t> occ(sorted.begin(), sorted.end());

    bool has_move = false;
    for (int i = 0; i < k; ++i) if (sorted[i] != static_cast<uint64_t>(i)) { has_move = true; break; }
    if (!has_move) {
        return {misere, {0ULL, 0ULL}};
    }

    if (!misere) return welter_find_move_to(sorted, 0ULL);

    if (is_welter_abacus(sorted)) {
        uint64_t w = welter_function(sorted);
        if (w == 1ULL) return {false, {0ULL, 0ULL}};
        uint64_t lim = 2ULL * static_cast<uint64_t>(k);
        for (int i = 0; i < k; ++i) {
            uint64_t partner = lim - 1ULL - sorted[i];
            if (partner < sorted[i] && !occ.count(partner)) {
                auto next = sorted;
                next[i] = partner;
                if (is_welter_abacus(next) && welter_function(next) == 1ULL) {
                    return {true, {sorted[i], partner}};
                }
            }
        }
    }

    auto [norm_ok, norm_mv] = welter_find_move_to(sorted, 0ULL);
    if (norm_ok) {
        auto next = sorted;
        for (auto &x : next) if (x == norm_mv.first) { x = norm_mv.second; break; }
        if (!is_welter_abacus(next)) return {true, norm_mv};
    }
    auto [ab1_ok, ab1_mv] = welter_find_move_to(sorted, 1ULL);
    if (ab1_ok) {
        auto next = sorted;
        for (auto &x : next) if (x == ab1_mv.first) { x = ab1_mv.second; break; }
        if (is_welter_abacus(next)) return {true, ab1_mv};
    }
    uint64_t lim = 2ULL * static_cast<uint64_t>(k);
    for (int i = 0; i < k; ++i) {
        for (uint64_t v = 0; v < std::min(sorted[i], lim); ++v) if (!(occ.count(v))) {
            auto next = sorted;
            next[i] = v;
            if (is_welter_abacus(next) && welter_function(next) == 1ULL) return {true, {sorted[i], v}};
        }
    }
    return {false, {0ULL, 0ULL}};
}

enum class EpsteinOutcome { PROVEN_N, PROVEN_P, DRAW_CLOSED, DRAW_OPEN };

// 在 [0,bound] 中分析每步加减不超过当前数的最大完全平方数的游戏，返回 [0,max_n] 的结果。
// 最多迭代 40 轮，未判定时按能否经未决局面越界标为 DRAW_OPEN 或 DRAW_CLOSED。
inline std::vector<EpsteinOutcome> epstein_put_take_square(int max_n, int bound = 200000) {
    assert(0 <= max_n && max_n <= bound);
    std::vector<int8_t> st(bound + 1, 0); st[0] = -1;

    // 求非负整数 x 的平方根下取整，用整数比较修正浮点舍入误差。
    auto isqrt = [](int x) -> int {
        int s = static_cast<int>(std::sqrt(static_cast<double>(x)));
        while (1LL * (s + 1) * (s + 1) <= x) ++s;
        while (1LL * s * s > x) --s;
        return s;
    };

    std::vector<int> sq_of(bound + 1, 0);
    for (int n = 1; n <= bound; ++n) {
        int s = isqrt(n);
        sq_of[n] = s * s;
    }

    for (int pass = 0; pass < 40; ++pass) {
        bool changed = false;
        for (int n = 1; n <= bound; ++n) {
            int m1 = n - sq_of[n];
            int m2 = n + sq_of[n];
            if (st[m1] == -1 || (m2 <= bound && st[m2] == -1)) {
                if (st[n] != 1) { st[n] = 1; changed = true; }
            } else if (m2 <= bound && st[m1] == 1 && st[m2] == 1) {
                if (st[n] != -1) { st[n] = -1; changed = true; }
            }
        }
        if (!changed) break;
    }

    std::vector<uint8_t> reaches_overflow(bound + 1, 0);
    std::vector<std::vector<int>> rev_u(bound + 1);
    std::vector<int> q;
    for (int n = 1; n <= bound; ++n) if (st[n] == 0) {
        int m1 = n - sq_of[n];
        int m2 = n + sq_of[n];
        if (m2 > bound) {
            reaches_overflow[n] = 1;
            q.push_back(n);
        } else {
            if (st[m1] == 0) rev_u[m1].push_back(n);
            if (st[m2] == 0) rev_u[m2].push_back(n);
        }
    }
    for (size_t h = 0; h < q.size(); ++h) {
        int u = q[h];
        for (int p : rev_u[u]) if (!reaches_overflow[p]) {
            reaches_overflow[p] = 1;
            q.push_back(p);
        }
    }

    std::vector<EpsteinOutcome> out(max_n + 1);
    for (int n = 0; n <= max_n; ++n) {
        if (st[n] == 1) out[n] = EpsteinOutcome::PROVEN_N;
        else if (st[n] == -1) out[n] = EpsteinOutcome::PROVEN_P;
        else if (!reaches_overflow[n]) out[n] = EpsteinOutcome::DRAW_CLOSED;
        else out[n] = EpsteinOutcome::DRAW_OPEN;
    }
    return out;
}

// 判断从 n_crosses≥1 个十字起步的 Brussels Sprouts 是否先手胜，misere 为真时最后走者负。
inline bool brussels_sprouts_first_wins(long long n_crosses, bool misere = false) {
    assert(n_crosses >= 1);
    bool odd_moves = ((n_crosses & 1LL) != 0);
    return misere ? !odd_moves : odd_moves;
}

struct HareAndHoundsSolver {
    static constexpr int N_NODES = 11;
    // 棋盘顶点编号与坐标的对应关系如下。
    // 0:(0,1)
    // 1:(1,0)  2:(1,1)  3:(1,2)
    // 4:(2,0)  5:(2,1)  6:(2,2)
    // 7:(3,0)  8:(3,1)  9:(3,2)
    // 10:(4,1)
    static constexpr std::array<int, N_NODES> NODE_X = {0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4};
    static constexpr std::array<int, N_NODES> NODE_Y = {1, 0, 1, 2, 0, 1, 2, 0, 1, 2, 1};

    struct State {
        std::array<int, 3> hounds{};
        int hare = 10;
        bool hounds_turn = true;
    };

    std::vector<std::vector<int>> adj;
    std::array<std::array<std::array<int, N_NODES>, N_NODES>, N_NODES> triple_id{};
    std::vector<std::array<int, 3>> id_to_triple;
    std::vector<uint8_t> hounds_win;
    std::vector<int> dist_to_trap;

    // 构造猎犬追兔棋盘，并预先计算所有合法局面的胜负和围堵步数。
    HareAndHoundsSolver() {
        build_board();
        solve_retrograde();
    }

    // 将三只猎犬、兔子的位置和轮次编码为下标，交换猎犬顺序不改变编号。
    int encode(std::array<int, 3> h, int hare, bool hounds_turn) const {
        std::ranges::sort(h);
        int tid = triple_id[h[0]][h[1]][h[2]];
        assert(tid >= 0);
        return ((tid * N_NODES) + hare) * 2 + (hounds_turn ? 1 : 0);
    }

    // 建立棋盘上的相邻关系，并为三只猎犬占据的无序顶点组合编号。
    void build_board() {
        adj.assign(N_NODES, {});
        int grid[5][3];
        for (auto &row : grid) std::ranges::fill(row, -1);
        for (int u = 0; u < N_NODES; ++u) grid[NODE_X[u]][NODE_Y[u]] = u;

        // 记录一条双向棋盘连线，猎犬不能后退的限制在生成走法时处理。
        auto add_edge = [&](int u, int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };
        for (int u = 0; u < N_NODES; ++u) {
            int x = NODE_X[u], y = NODE_Y[u];
            if (x + 1 <= 4 && grid[x + 1][y] != -1) add_edge(u, grid[x + 1][y]);
            if (y + 1 <= 2 && grid[x][y + 1] != -1) add_edge(u, grid[x][y + 1]);
            if ((x + y) & 1) {
                for (int dy : {-1, 1}) if (x + 1 <= 4 && 0 <= y + dy && y + dy <= 2 && grid[x + 1][y + dy] != -1) {
                    add_edge(u, grid[x + 1][y + dy]);
                }
            }
        }
        for (auto &a : adj) detail_pt::sort_unique(a);

        for (auto &m1 : triple_id)
            for (auto &m2 : m1) m2.fill(-1);
        id_to_triple.clear();
        for (int a = 0; a < N_NODES; ++a)
            for (int b = a + 1; b < N_NODES; ++b)
                for (int c = b + 1; c < N_NODES; ++c) {
                    triple_id[a][b][c] = static_cast<int>(id_to_triple.size());
                    id_to_triple.push_back({a, b, c});
                }
    }

    // 从兔子无处可走的终局逆推，求猎犬能强制围堵的局面及双方最优时的剩余步数。
    void solve_retrograde() {
        int S = static_cast<int>(id_to_triple.size()) * N_NODES * 2;
        hounds_win.assign(S, 0);
        dist_to_trap.assign(S, -1);

        std::vector<std::vector<int>> children(S), parents(S);
        std::vector<int> outdeg(S, 0);
        std::vector<uint8_t> valid(S, 0);

        for (int tid = 0; tid < static_cast<int>(id_to_triple.size()); ++tid) {
            auto h = id_to_triple[tid];
            for (int hare = 0; hare < N_NODES; ++hare) if (hare != h[0] && hare != h[1] && hare != h[2]) {
                for (int t = 0; t <= 1; ++t) {
                    int s = ((tid * N_NODES) + hare) * 2 + t;
                    valid[s] = 1;
                    if (t == 1) {
                        for (int idx = 0; idx < 3; ++idx) {
                            int u = h[idx];
                            for (int v : adj[u]) if (NODE_X[v] >= NODE_X[u]) {
                                if (v == hare || v == h[0] || v == h[1] || v == h[2]) continue;
                                auto nh = h;
                                nh[idx] = v;
                                int ns = encode(nh, hare, false);
                                children[s].push_back(ns);
                                parents[ns].push_back(s);
                            }
                        }
                    } else {
                        for (int v : adj[hare]) if (v != h[0] && v != h[1] && v != h[2]) {
                            int ns = encode(h, v, true);
                            children[s].push_back(ns);
                            parents[ns].push_back(s);
                        }
                    }
                    outdeg[s] = static_cast<int>(children[s].size());
                }
            }
        }

        std::queue<int> q;
        for (int s = 0; s < S; ++s) if (valid[s]) {
            bool hare_turn = ((s & 1) == 0);
            if (hare_turn && outdeg[s] == 0) {
                hounds_win[s] = 1;
                dist_to_trap[s] = 0;
                q.push(s);
            }
        }

        while (!q.empty()) {
            int s = q.front();
            q.pop();
            for (int p : parents[s]) if (valid[p] && !hounds_win[p]) {
                bool p_hounds_turn = ((p & 1) == 1);
                if (p_hounds_turn) {
                    hounds_win[p] = 1;
                    dist_to_trap[p] = dist_to_trap[s] + 1;
                    q.push(p);
                } else {
                    if (--outdeg[p] == 0) {
                        hounds_win[p] = 1;
                        dist_to_trap[p] = dist_to_trap[s] + 1;
                        q.push(p);
                    }
                }
            }
        }
    }

    // 返回猎犬在 0、1、3 号点，兔子在 10 号点且猎犬先走的开局。
    static State initial_state() { return {{0, 1, 3}, 10, true}; }

    // 判断从给定局面出发，猎犬能否保证在有限步内困住兔子。
    bool can_hounds_force_win(const State &st) const {
        int s = encode(st.hounds, st.hare, st.hounds_turn);
        return hounds_win[s] != 0;
    }

    // 返回猎犬最快围堵、兔子尽量拖延时的总步数，双方各走一次算两步，无法保证围堵时返回 −1。
    int moves_to_trap(const State &st) const {
        int s = encode(st.hounds, st.hare, st.hounds_turn);
        return dist_to_trap[s];
    }

    // 选择一步后的局面，猎犬争取最快围堵，兔子优先逃脱或尽量拖延，无合法走法则返回原局面。
    State best_move(const State &st) const {
        auto h = st.hounds;
        std::ranges::sort(h);
        State best = st;
        bool has_any = false;
        if (st.hounds_turn) {
            int best_score = 1e9;
            for (int idx = 0; idx < 3; ++idx) {
                int u = h[idx];
                for (int v : adj[u]) if (NODE_X[v] >= NODE_X[u]) {
                    if (v == st.hare || std::ranges::contains(h, v)) continue;
                    auto nh = h;
                    nh[idx] = v;
                    std::ranges::sort(nh);
                    int ns = encode(nh, st.hare, false);
                    int score = hounds_win[ns] ? dist_to_trap[ns] : 1000000;
                    if (!has_any || score < best_score) {
                        has_any = true;
                        best_score = score;
                        best = {nh, st.hare, false};
                    }
                }
            }
        } else {
            int best_score = -1;
            for (int v : adj[st.hare]) if (v != h[0] && v != h[1] && v != h[2]) {
                int ns = encode(h, v, true);
                int score = hounds_win[ns] ? dist_to_trap[ns] : 1000000;
                if (!has_any || score > best_score) {
                    has_any = true;
                    best_score = score;
                    best = {h, v, true};
                }
            }
        }
        return best;
    }
};

}
