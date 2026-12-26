#pragma once
#include "partizan_solver.hpp"
#include "take_break_sg.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <ranges>
#include <type_traits>
#include <utility>
#include <vector>

// 位置博弈与状态压缩。
namespace cp {

struct DPofGamesCounter {
    // 统计长度 N 的串中终态满足 is_accept 的数量，逐位递推并对 mod 取模。字符编号为 [0,sigma)，可达状态须有限。
    template <class State, class StepFn, class AcceptFn>
    static uint64_t count_linear(int N,
                                 int sigma,
                                 const State &init_state,
                                 StepFn step,
                                 AcceptFn is_accept,
                                 uint64_t mod = 998244353ULL) {
        assert(N >= 0 && sigma > 0 && mod >= 1);
        std::map<State, int> id_of;
        std::vector<State> states;
        // 给状态分配连续编号，首次遇到的状态加入待展开列表。
        auto get_id = [&](const State &s) {
            auto [it, ins] = id_of.emplace(s, static_cast<int>(states.size()));
            if (ins) states.push_back(s);
            return it->second;
        };

        int start_id = get_id(init_state);
        std::vector<std::vector<int>> trans;
        for (size_t u = 0; u < states.size(); ++u) {
            trans.emplace_back(sigma, -1);
            State cur = states[u];
            for (int c = 0; c < sigma; ++c) trans[u][c] = get_id(step(cur, c));
        }

        int Q = static_cast<int>(states.size());
        std::vector<uint64_t> dp(Q, 0), ndp(Q, 0); dp[start_id] = 1 % mod;
        for (int len = 0; len < N; ++len) {
            std::ranges::fill(ndp, 0ULL);
            for (int u = 0; u < Q; ++u) if (dp[u] != 0) {
                uint64_t v = dp[u];
                for (int c = 0; c < sigma; ++c) {
                    int nu = trans[u][c];
                    ndp[nu] += v;
                    if (ndp[nu] >= mod) ndp[nu] -= mod;
                }
            }
            dp.swap(ndp);
        }

        uint64_t ans = 0;
        for (int u = 0; u < Q; ++u) if (is_accept(states[u])) ans = (ans + dp[u]) % mod;
        return ans;
    }

    // 用转移矩阵快速幂统计长度 N 的可接受串数，适合可达状态少、N 很大的有限状态游戏。
    template <class State, class StepFn, class AcceptFn>
    static uint64_t count_matrix(uint64_t N,
                                 int sigma,
                                 const State &init_state,
                                 StepFn step,
                                 AcceptFn is_accept,
                                 uint64_t mod = 998244353ULL) {
        assert(sigma > 0 && mod >= 1);
        std::map<State, int> id_of;
        std::vector<State> states;
        // 将相同局面合并到同一行列，返回它在转移矩阵中的编号。
        auto get_id = [&](const State &s) {
            auto [it, ins] = id_of.emplace(s, static_cast<int>(states.size()));
            if (ins) states.push_back(s);
            return it->second;
        };

        int start_id = get_id(init_state);
        std::vector<std::vector<int>> trans;
        for (size_t u = 0; u < states.size(); ++u) {
            trans.emplace_back(sigma, -1);
            State cur = states[u];
            for (int c = 0; c < sigma; ++c) trans[u][c] = get_id(step(cur, c));
        }

        int Q = static_cast<int>(states.size());
        using Mat = std::vector<std::vector<uint64_t>>;
        Mat M(Q, std::vector<uint64_t>(Q, 0));
        for (int u = 0; u < Q; ++u) {
            for (int c = 0; c < sigma; ++c) M[u][trans[u][c]] = (M[u][trans[u][c]] + 1) % mod;
        }

        // 将前后两段的转移方案数按中间状态相乘累加，乘法提升到 128 位。
        auto mul = [&](const Mat &A, const Mat &B) {
            Mat C(Q, std::vector<uint64_t>(Q, 0));
            for (int i = 0; i < Q; ++i) {
                for (int k = 0; k < Q; ++k) if (A[i][k] != 0) {
                    unsigned __int128 aik = A[i][k];
                    for (int j = 0; j < Q; ++j) {
                        C[i][j] = static_cast<uint64_t>(
                            (C[i][j] + aik * B[k][j]) % mod);
                    }
                }
            }
            return C;
        };

        Mat P(Q, std::vector<uint64_t>(Q, 0));
        for (int i = 0; i < Q; ++i) P[i][i] = 1 % mod;
        uint64_t e = N;
        while (e > 0) {
            if (e & 1ULL) P = mul(P, M);
            e >>= 1;
            if (e > 0) M = mul(M, M);
        }

        uint64_t ans = 0;
        for (int u = 0; u < Q; ++u) if (is_accept(states[u])) ans = (ans + P[start_id][u]) % mod;
        return ans;
    }
};

// 左方可前进一格或两格，路径上只能有 A 或空格。
// 右方可前进一格或两格，路径上只能有 B 或空格。
struct ABDotCounts {
    uint64_t left_wins_first = 0;
    uint64_t right_wins_first = 0;
    uint64_t p_positions = 0;
    uint64_t l_strictly_better = 0;
};

// 统计长度 N 的 A、B、空格序列中，左右方各自先手能赢、后手必胜及左方必胜的局面数。
inline ABDotCounts dp_of_games_ab_dot(uint64_t N, uint64_t mod = 998244353ULL) {
    using St = std::array<int, 5>;
    St init{0, 0, 0, 0, 3};

    // 加上一个新格，检查左右方走一格或两格后能否将对方送入败态。
    auto step = [](const St &s, int ch) -> St {
        bool okL1 = (ch != 1);
        bool okR1 = (ch != 0);
        bool okL2 = (s[4] != 3) && (ch != 1) && (s[4] != 1);
        bool okR2 = (s[4] != 3) && (ch != 0) && (s[4] != 0);

        bool wL = (okL1 && !s[1]) || (okL2 && !s[3]);
        bool wR = (okR1 && !s[0]) || (okR2 && !s[2]);
        return {wL ? 1 : 0, wR ? 1 : 0, s[0], s[1], ch};
    };

    // 给定胜负筛选条件，短串用逐步递推，长串改用矩阵快速幂。
    auto eval_pred = [&](auto pred) {
        if (N <= 200) return DPofGamesCounter::count_linear(static_cast<int>(N), 3, init, step, pred, mod);
        return DPofGamesCounter::count_matrix(N, 3, init, step, pred, mod);
    };

    ABDotCounts res;
    // 统计左方先走能赢的序列。
    res.left_wins_first = eval_pred([](const St &s) { return s[0] == 1; });
    // 统计右方先走能赢的序列。
    res.right_wins_first = eval_pred([](const St &s) { return s[1] == 1; });
    // 统计无论哪方先走都会输的序列。
    res.p_positions = eval_pred([](const St &s) { return s[0] == 0 && s[1] == 0; });
    // 统计左方无论先后手都能赢的序列。
    res.l_strictly_better = eval_pred([](const St &s) { return s[0] == 1 && s[1] == 0; });
    return res;
}

struct MakerBreakerSolver {
    int n_verts = 0;
    std::vector<uint64_t> sets;

    // 创建空的占点博弈，使用前可调用 init 设置获胜集合。
    MakerBreakerSolver() = default;
    // 从 n 个顶点和获胜集合建局，进攻方须占满其中任意一组，防守方设法阻止。
    MakerBreakerSolver(int n, const std::vector<std::vector<int>> &winning_sets) {
        init(n, winning_sets);
    }

    // 清空旧局并把每组顶点转换成掩码，顶点编号在 [0,n) 内，n≤60。
    void init(int n, const std::vector<std::vector<int>> &winning_sets) {
        assert(0 <= n && n <= 60);
        n_verts = n;
        sets.clear();
        for (const auto &s : winning_sets) {
            uint64_t mask = 0;
            for (int v : s) {
                assert(0 <= v && v < n);
                mask |= (1ULL << v);
            }
            sets.push_back(mask);
        }
    }

    // 求防守方尚未破坏的所有获胜集合的势能，集合还缺 t 个点时贡献 2 的负 t 次方。
    double erdos_selfridge_potential(uint64_t maker_mask = 0, uint64_t breaker_mask = 0) const {
        double phi = 0.0;
        for (uint64_t s : sets) if (!(s & breaker_mask)) {
            int rem = __builtin_popcountll(s & ~maker_mask);
            phi += std::ldexp(1.0, -rem);
        }
        return phi;
    }

    // 用 Erdős–Selfridge 充分条件检查防守方是否必胜。maker_starts 表示进攻方先手，返回假不代表防守方必败。
    bool breaker_guaranteed_by_erdos_selfridge(bool maker_starts) const {
        double phi = erdos_selfridge_potential(0ULL, 0ULL);
        return maker_starts ? (phi < 0.5 - 1e-12) : (phi < 1.0 - 1e-12);
    }

    // 为防守方选一个能最大幅度降低势能的空点，返回 0 基编号，棋盘已满时返回 −1。
    int choose_breaker_move(uint64_t maker_mask, uint64_t breaker_mask) const {
        uint64_t occ = maker_mask | breaker_mask;
        double best_gain = -1.0;
        int best_v = -1;
        for (int v = 0; v < n_verts; ++v) if (!((occ >> v) & 1ULL)) {
            double gain = 0.0;
            for (uint64_t s : sets) if ((s & breaker_mask) == 0 && ((s >> v) & 1ULL)) {
                int rem = __builtin_popcountll(s & ~maker_mask);
                gain += std::ldexp(1.0, -rem);
            }
            if (gain > best_gain) {
                best_gain = gain;
                best_v = v;
            }
        }
        return best_v;
    }

    // 尝试给每个获胜集合分配一对全局互不重叠的点，供防守方配对回应。超过 16 组时直接返回失败。
    std::pair<bool, std::vector<std::pair<int, int>>> find_disjoint_pairing() const {
        int m = static_cast<int>(sets.size());
        std::vector<std::pair<int, int>> chosen(m, {-1, -1});
        // 在第 idx 个集合中挑两个未使用的点，递归检查余下各组能否也分到点对。
        auto bt = [&](auto &&self, int idx, uint64_t used) -> bool {
            if (idx == m) return true;
            uint64_t avail = sets[idx] & ~used;
            if (__builtin_popcountll(avail) < 2) return false;
            std::vector<int> vs; for (uint64_t t = avail; t; t &= t - 1) vs.push_back(__builtin_ctzll(t));
            for (size_t i = 0; i < vs.size(); ++i) {
                for (size_t j = i + 1; j < vs.size(); ++j) {
                    int u = vs[i], v = vs[j];
                    chosen[idx] = {u, v};
                    if (self(self, idx + 1, used | (1ULL << u) | (1ULL << v))) return true;
                }
            }
            return false;
        };
        if (m <= 16 && bt(bt, 0, 0ULL)) return {true, std::move(chosen)};
        return {false, {}};
    }

    // 在至多 18 个顶点上精确判定进攻方能否获胜。init_m 和 init_b 表示双方已占的点，须互不重叠。
    bool maker_wins_exact(bool maker_starts, uint64_t init_m = 0ULL, uint64_t init_b = 0ULL) const {
        assert(n_verts <= 18);
        std::map<std::pair<uint64_t, uint64_t>, uint8_t> memo;
        uint64_t full = (n_verts == 64) ? ~0ULL : ((1ULL << n_verts) - 1ULL);

        // 按双方的占点掩码记忆化搜索，进攻方只需一条胜路，防守方则会尝试封死每条胜路。
        auto solve = [&](auto &&self, uint64_t m, uint64_t b, bool m_turn) -> bool {
            // 若进攻方已占满一个目标集合，立即判胜。
            if (std::ranges::any_of(sets, [m](uint64_t s) { return (s & m) == s; })) return true;
            // 若防守方已碰到每个目标集合，进攻方再也无法获胜。
            if (std::ranges::none_of(sets, [b](uint64_t s) { return (s & b) == 0; })) return false;
            uint64_t free = full & ~(m | b);
            if (free == 0) return false;

            auto key = std::make_pair(m, b);
            if (auto it = memo.find(key); it != memo.end()) return it->second != 0;

            bool ans;
            if (m_turn) {
                ans = false;
                for (uint64_t t = free; t; t &= t - 1) {
                    int v = __builtin_ctzll(t);
                    if (self(self, m | (1ULL << v), b, false)) { ans = true; break; }
                }
            } else {
                ans = true;
                for (uint64_t t = free; t; t &= t - 1) {
                    int v = __builtin_ctzll(t);
                    if (!self(self, m, b | (1ULL << v), true)) { ans = false; break; }
                }
            }
            memo[key] = ans ? 1 : 0;
            return ans;
        };

        return solve(solve, init_m, init_b, maker_starts);
    }
};

struct SegTreeNim {
    struct Node {
        uint64_t xor_sum = 0;
        uint64_t some_1 = 0;
        uint64_t some_0 = 0;
        uint64_t lazy_xor = 0;
        int len = 0;
    };

    int n = 0;
    int size = 1;
    std::vector<Node> tr;

    // 创建待建树的区间 Nim 游戏，操作前需调用 build。
    SegTreeNim() = default;
    // 建立 n_ 堆初始大小为零的区间 Nim 游戏。
    explicit SegTreeNim(int n_) { build(std::vector<uint64_t>(n_, 0ULL)); }
    // 用数组 a 中的堆大小建立区间 Nim 游戏。
    explicit SegTreeNim(const std::vector<uint64_t> &a) { build(a); }

    // 按原顺序重建线段树，记录区间异或和以及每一位是否出现过 0 或 1。
    void build(const std::vector<uint64_t> &a) {
        n = static_cast<int>(a.size());
        size = 1;
        while (size < std::max(1, n)) size <<= 1;
        tr.assign(2 * size, Node{});
        for (int i = 0; i < size; ++i) {
            uint64_t v = (i < n) ? a[i] : 0ULL;
            tr[size + i] = {v, v, ~v, 0ULL, 1};
        }
        for (int k = size - 1; k >= 1; --k) pull(k);
    }

    // 从左右子区间合并长度、异或和与各位出现情况。
    void pull(int k) {
        const auto &l = tr[2 * k];
        const auto &r = tr[2 * k + 1];
        tr[k].xor_sum = l.xor_sum ^ r.xor_sum;
        tr[k].some_1 = l.some_1 | r.some_1;
        tr[k].some_0 = l.some_0 | r.some_0;
        tr[k].len = l.len + r.len;
    }

    // 给节点 k 内所有堆异或 v，只有奇数长度的区间会改变总异或和。
    void apply_node(int k, uint64_t v) {
        if (v == 0) return;
        if (tr[k].len & 1) tr[k].xor_sum ^= v;
        uint64_t n1 = (tr[k].some_1 & ~v) | (tr[k].some_0 & v);
        uint64_t n0 = (tr[k].some_0 & ~v) | (tr[k].some_1 & v);
        tr[k].some_1 = n1;
        tr[k].some_0 = n0;
        if (k < size) tr[k].lazy_xor ^= v;
    }

    // 将内部节点尚未执行的异或修改传给两个子节点。
    void push(int k) {
        if (tr[k].lazy_xor != 0) {
            apply_node(2 * k, tr[k].lazy_xor);
            apply_node(2 * k + 1, tr[k].lazy_xor);
            tr[k].lazy_xor = 0;
        }
    }

    // 把 0 基下标 p 处的堆大小改为 val，覆盖此前所有修改。
    void point_set(int p, uint64_t val) {
        assert(0 <= p && p < n);
        p += size;
        for (int s = __builtin_ctz(size); s >= 1; --s) push(p >> s);
        tr[p] = {val, val, ~val, 0ULL, 1};
        while (p > 1) {
            p >>= 1;
            pull(p);
        }
    }

    // 读取 0 基下标 p 处经过所有区间修改后的堆大小。
    uint64_t point_get(int p) {
        assert(0 <= p && p < n);
        p += size;
        for (int s = __builtin_ctz(size); s >= 1; --s) push(p >> s);
        return tr[p].xor_sum;
    }

    // 将 0 基半开区间 [l,r) 内每一堆的大小异或 val。
    void range_xor(int l, int r, uint64_t val) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r || val == 0) return;
        // 整段命中时只记录标记，部分相交时递归更新 [nl,nr) 内的子区间。
        auto rec = [&](auto &&self, int k, int nl, int nr) -> void {
            if (r <= nl || nr <= l) return;
            if (l <= nl && nr <= r) {
                apply_node(k, val);
                return;
            }
            push(k);
            int mid = (nl + nr) >> 1;
            self(self, 2 * k, nl, mid);
            self(self, 2 * k + 1, mid, nr);
            pull(k);
        };
        rec(rec, 1, 0, size);
    }

    // 求 0 基半开区间 [l,r) 的尼姆和，空区间返回 0。
    uint64_t range_xor_sum(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return 0ULL;
        uint64_t ans = 0;
        // 将查询范围内完整覆盖的节点贡献异或到答案中。
        auto rec = [&](auto &&self, int k, int nl, int nr) -> void {
            if (r <= nl || nr <= l) return;
            if (l <= nl && nr <= r) {
                ans ^= tr[k].xor_sum;
                return;
            }
            push(k);
            int mid = (nl + nr) >> 1;
            self(self, 2 * k, nl, mid);
            self(self, 2 * k + 1, mid, nr);
        };
        rec(rec, 1, 0, size);
        return ans;
    }

    // 查找能让 [l,r) 异或和归零的一步，返回 {0 基堆下标, 取完后的大小}，无解为 {−1,0}，不执行取石。
    std::pair<int, uint64_t> find_winning_move(int l, int r) {
        uint64_t X = range_xor_sum(l, r);
        if (X == 0) return {-1, 0ULL};
        int msb = 63 - __builtin_clzll(X);
        uint64_t bit = 1ULL << msb;

        // 找出范围内第一个含总异或和最高有效位的堆，保证这一步只会减少石子。
        auto find_idx = [&](auto &&self, int k, int nl, int nr) -> int {
            if (r <= nl || nr <= l || (tr[k].some_1 & bit) == 0) return -1;
            if (nr - nl == 1) return nl;
            push(k);
            int mid = (nl + nr) >> 1;
            int res = self(self, 2 * k, nl, mid);
            if (res != -1) return res;
            return self(self, 2 * k + 1, mid, nr);
        };
        int idx = find_idx(find_idx, 1, 0, size);
        assert(idx >= l && idx < r);
        uint64_t cur = point_get(idx);
        assert((cur ^ X) < cur);
        return {idx, cur ^ X};
    }
};

struct PassNimSolver {
    // 判断双方各有独立跳过次数 p1、p2 时先手能否赢。石子已空时不能跳过。
    static bool individual_pass_wins(const std::vector<uint64_t> &heaps,
                                     uint64_t p1,
                                     uint64_t p2) {
        int nz = 0;
        uint64_t xr = 0;
        for (uint64_t h : heaps) if (h > 0) {
            ++nz;
            xr ^= h;
        }
        if (nz == 0) return false;
        if (nz == 1) return true;
        if (p1 != p2) return p1 > p2;
        return xr != 0;
    }

    // 判断双方共用一次跳过机会时先手能否赢。pass_available 表示机会是否还在，多堆时适合小局面。
    static bool shared_pass_wins(const std::vector<int> &heaps, bool pass_available) {
        // 去掉空堆，按剩余非空堆的数量选用对应规则。
        auto nz = heaps | std::views::filter([](int h) { return h > 0; })
                        | std::ranges::to<std::vector>();
        int xr = std::ranges::fold_left(nz, 0, std::bit_xor<>{});
        if (nz.empty()) return false;
        if (!pass_available) return xr != 0;
        if (xr == 0) return true;
        if (nz.size() == 1) return true;
        if (nz.size() == 2) {
            int a = std::min(nz[0], nz[1]), b = std::max(nz[0], nz[1]);
            return !((a & 1) && b == a + 1);
        }

        std::ranges::sort(nz);
        std::map<std::vector<int>, bool> memo;
        // 在仍可跳过的局面中枚举取石方案，排序合并等价局面。异或和为零时可直接跳过。
        auto rec = [&](auto &&self, std::vector<int> v) -> bool {
            while (!v.empty() && v[0] == 0) v.erase(v.begin());
            if (v.empty()) return false;
            int x = std::ranges::fold_left(v, 0, std::bit_xor<>{});
            if (x == 0) return true;
            if (v.size() == 1) return true;
            if (v.size() == 2) return !((v[0] & 1) && v[1] == v[0] + 1);
            if (auto it = memo.find(v); it != memo.end()) return it->second;

            bool win = false;
            for (size_t i = 0; i < v.size() && !win; ++i) {
                for (int nxt = 0; nxt < v[i]; ++nxt) {
                    auto u = v;
                    u[i] = nxt;
                    std::ranges::sort(u);
                    if (!self(self, std::move(u))) {
                        win = true;
                        break;
                    }
                }
            }
            return memo[v] = win;
        };
        return rec(rec, std::move(nz));
    }
};

template <class Game, class Score = int>
struct AlphaBetaSearcher {
    using State = typename Game::State;
    using Move = typename Game::Move;

    enum class Bound : uint8_t { EXACT = 0, LOWER = 1, UPPER = 2 };

    struct TTEntry {
        uint64_t key = 0;
        Score value{};
        int16_t depth = -1;
        Bound bound = Bound::EXACT;
        bool has_move = false;
        Move best_move{};
        bool valid = false;
    };

    struct SearchResult {
        Score score{};
        Move best_move{};
        bool has_move = false;
        uint64_t nodes = 0;
        int reached_depth = 0;
    };

    const Game &game;
    std::vector<TTEntry> tt;
    uint64_t tt_mask = 0;
    uint64_t nodes_visited = 0;
    bool timed_out = false;
    std::chrono::steady_clock::time_point deadline{};
    bool has_deadline = false;

    static constexpr Score INF_SCORE = std::is_integral_v<Score>
        ? (std::numeric_limits<Score>::max() / 4)
        : static_cast<Score>(1e15);

    // 绑定双人零和游戏并分配 2 的 tt_log2 次方个置换表项，搜索期间 g 须保持有效。
    explicit AlphaBetaSearcher(const Game &g, int tt_log2 = 20) : game(g) {
        assert(tt_log2 >= 8 && tt_log2 <= 24);
        size_t sz = size_t(1) << tt_log2;
        tt.resize(sz);
        tt_mask = sz - 1;
    }

    // 从行动方视角搜索 depth 层，按 alpha、beta 界限剪枝，best_out 可接收候选走法。
    Score negamax(const State &s, int depth, Score alpha, Score beta, Move *best_out = nullptr) {
        ++nodes_visited;
        if (has_deadline && (nodes_visited & 1023ULL) == 0ULL) {
            if (std::chrono::steady_clock::now() >= deadline) {
                timed_out = true;
                return static_cast<Score>(game.evaluate(s));
            }
        }
        if (game.is_terminal(s) || depth == 0) return static_cast<Score>(game.evaluate(s));

        uint64_t key = game.hash(s);
        TTEntry &entry = tt[key & tt_mask];
        Score alpha_orig = alpha;
        std::optional<Move> tt_move;

        // 深度足够的缓存可直接返回精确值，或用已知上下界缩小搜索窗口。
        if (entry.valid && entry.key == key) {
            if (entry.has_move) tt_move = entry.best_move;
            if (entry.depth >= depth) {
                if (entry.bound == Bound::EXACT) {
                    if (best_out && entry.has_move) *best_out = entry.best_move;
                    return entry.value;
                } else if (entry.bound == Bound::LOWER) {
                    alpha = std::max(alpha, entry.value);
                } else {
                    beta = std::min(beta, entry.value);
                }
                if (alpha >= beta) {
                    if (best_out && entry.has_move) *best_out = entry.best_move;
                    return entry.value;
                }
            }
        }

        auto moves = game.legal_moves(s);
        if (moves.empty()) return static_cast<Score>(game.evaluate(s));

        if (tt_move.has_value()) {
            for (size_t i = 1; i < moves.size(); ++i) if (moves[i] == *tt_move) {
                std::swap(moves[0], moves[i]);
                break;
            }
        }

        Score best_val = -INF_SCORE;
        Move best_mv = moves[0];
        for (const Move &mv : moves) {
            State nxt = game.apply(s, mv);
            Score val = -negamax(nxt, depth - 1, -beta, -alpha, nullptr);
            if (timed_out) return best_val;
            if (val > best_val) {
                best_val = val;
                best_mv = mv;
            }
            alpha = std::max(alpha, val);
            if (alpha >= beta) break;
        }

        if (best_out) *best_out = best_mv;

        Bound bnd = Bound::EXACT;
        if (best_val <= alpha_orig) bnd = Bound::UPPER;
        else if (best_val >= beta) bnd = Bound::LOWER;

        if (!entry.valid || entry.key != key || depth >= entry.depth) {
            entry = {key, best_val, static_cast<int16_t>(depth),
                     bnd, true, best_mv, true};
        }
        return best_val;
    }

    // 迭代加深求最佳走法。非正时限表示不限时，超时只保留最后完整完成的一层，has_move 为真时走法有效。
    SearchResult search(const State &root, int max_depth, int time_limit_ms = 0) {
        nodes_visited = 0;
        timed_out = false;
        has_deadline = (time_limit_ms > 0);
        if (has_deadline) {
            deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(time_limit_ms);
        }

        SearchResult best;
        for (int d = 1; d <= max_depth; ++d) {
            Move cur_mv{};
            Score val = negamax(root, d, -INF_SCORE, INF_SCORE, &cur_mv);
            if (timed_out) break;
            best.score = val;
            best.best_move = cur_mv;
            best.has_move = !game.is_terminal(root) && !game.legal_moves(root).empty();
            best.reached_depth = d;
            best.nodes = nodes_visited;
        }
        return best;
    }
};

// 统计 AGC016F 中使起点 0 和 1 的 SG 值不同的选边方案数，对 mod 取模。out[u] 为有向无环图的出邻居掩码，m 为总边数。
inline int solve_agc016f(int n, int m, const std::vector<int> &out, long long mod = 1000000007LL) {
    assert(n >= 2 && static_cast<int>(out.size()) == n);
    std::vector<long long> pw2(m + 1, 1 % mod), dp(1 << n, 0);
    for (int i = 1; i <= m; ++i) pw2[i] = pw2[i - 1] * 2 % mod;
    dp[0] = 1 % mod;
    for (int mask = 1; mask < (1 << n); ++mask) if ((mask & 3) == 0 || (mask & 3) == 3) {
        // 枚举当前 SG 值为零的点集 s。统计两起点等值的方案时，每一层都必须同时选中它们或都不选。
        for (int s = mask; s; s = (s - 1) & mask) {
            if ((mask & 3) == 3 && ((s & 1) != ((s >> 1) & 1))) continue;
            int t = mask ^ s;
            long long ways = dp[t];
            for (int x = s; x; x &= x - 1) {
                int u = std::countr_zero(static_cast<unsigned>(x));
                ways = ways * pw2[std::popcount(static_cast<unsigned>(out[u] & t))] % mod;
            }
            for (int x = t; x && ways; x &= x - 1) {
                int u = std::countr_zero(static_cast<unsigned>(x));
                ways = ways * ((pw2[std::popcount(static_cast<unsigned>(out[u] & s))] + mod - 1) % mod) % mod;
            }
            dp[mask] = (dp[mask] + ways) % mod;
        }
    }
    return static_cast<int>((pw2[m] - dp[(1 << n) - 1] + mod) % mod);
}

}
