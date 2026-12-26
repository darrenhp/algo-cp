#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <utility>
#include <vector>

// 单人棋局搜索与可达性判定。
namespace cp {

struct ShannonSwitchingGame {
    int n;
    std::vector<std::pair<int, int>> edges;

    // 建立 n_ 个顶点的香农开关游戏，顶点编号从 0 开始。
    explicit ShannonSwitchingGame(int n_) : n(n_) {}
    // 添加一条可供接通或切断的无向边，平行边视作不同选择。
    void add_edge(int u, int v) { edges.push_back({u, v}); }

    // 用两片边不相交的森林检查端点 s、t 的连通条件，返回试探边无法再增广时的判定结果。
    static bool can_pack_two_trees_with_probe(
        int n, const std::vector<std::pair<int, int>> &E, int s, int t) {
        if (s == t) return true;
        int m = static_cast<int>(E.size());
        std::vector<int> owner(m, 0);

        // 尝试通过森林间换边为试探边腾出位置，commit 为真时实际执行换边。
        auto try_augment = [&](int probe_u, int probe_v, bool commit) -> bool {
            // 判断 a、b 在第 f 片森林中是否连通，并把路径上的边号按从 b 到 a 的顺序写入 path_edges。
            auto find_tree_path = [&](int f, int a, int b, std::vector<int> &path_edges) -> bool {
                path_edges.clear();
                std::vector<std::vector<std::pair<int, int>>> adj(n);
                for (int e = 0; e < m; ++e) if (owner[e] == f) {
                    adj[E[e].first].push_back({E[e].second, e});
                    adj[E[e].second].push_back({E[e].first, e});
                }
                std::vector<int> pe(n, -1), pv(n, -1);
                std::queue<int> q;
                q.push(a);
                pv[a] = a;
                while (!q.empty()) {
                    int u = q.front();
                    q.pop();
                    if (u == b) {
                        int cur = b;
                        while (cur != a) {
                            path_edges.push_back(pe[cur]);
                            cur = pv[cur];
                        }
                        return true;
                    }
                    for (auto [v, e] : adj[u]) if (pv[v] == -1) {
                        pv[v] = u;
                        pe[v] = e;
                        q.push(v);
                    }
                }
                return false;
            };

            std::vector<int> path1, path2;
            bool in1 = find_tree_path(1, probe_u, probe_v, path1);
            bool in2 = find_tree_path(2, probe_u, probe_v, path2);
            if (!in1) {
                (void)commit;
                return true;
            }
            if (!in2) return true;

            std::vector<int> parent(m, -1);
            std::vector<int> root_forest(m, 0);
            std::queue<int> q;
            for (int e : path1) if (parent[e] == -1) { parent[e] = -2; root_forest[e] = 1; q.push(e); }
            for (int e : path2) if (parent[e] == -1) { parent[e] = -2; root_forest[e] = 2; q.push(e); }

            int found_e = -1, target_f = 0;
            while (!q.empty() && found_e == -1) {
                int e = q.front();
                q.pop();
                int other_f = (owner[e] == 1) ? 2 : 1;
                std::vector<int> cyc;
                if (!find_tree_path(other_f, E[e].first, E[e].second, cyc)) {
                    found_e = e;
                    target_f = other_f;
                    break;
                }
                for (int ne : cyc) if (parent[ne] == -1) {
                    parent[ne] = e;
                    root_forest[ne] = root_forest[e];
                    q.push(ne);
                }
            }
            if (found_e == -1) return false;
            if (commit) {
                int cur = found_e;
                int cur_target = target_f;
                while (parent[cur] != -2) {
                    owner[cur] = cur_target;
                    cur = parent[cur];
                    cur_target = (cur_target == 1) ? 2 : 1;
                }
                owner[cur] = cur_target;
            }
            return true;
        };

        for (int e = 0; e < m; ++e) {
            std::vector<int> tmp;
            // 检查第 e 条边放入森林 f 后是否仍然无环。
            auto try_direct = [&](int f) {
                auto p = std::views::iota(0, n) | std::ranges::to<std::vector>();
                // 查询并查集中顶点 x 所在分量的代表，沿途压缩路径。
                auto find = [&](this auto &&self, int x) -> int { return p[x] == x ? x : p[x] = self(p[x]); };
                for (int i = 0; i < e; ++i) if (owner[i] == f) {
                    int a = find(E[i].first), b = find(E[i].second);
                    if (a != b) p[a] = b;
                }
                return find(E[e].first) != find(E[e].second);
            };
            if (try_direct(1)) { owner[e] = 1; continue; }
            if (try_direct(2)) { owner[e] = 2; continue; }
            if (try_augment(E[e].first, E[e].second, true)) {
                owner[e] = try_direct(1) ? 1 : 2;
            }
        }
        return !try_augment(s, t, false);
    }

    enum class Winner { SECOND_SHORT, FIRST_LONG_OR_CUT };

    // 判断接通方后手时，能否保证端点 s 和 t 最终连通。
    bool short_wins_second(int s, int t) const {
        return can_pack_two_trees_with_probe(n, edges, s, t);
    }
    // 判断接通方先手时能否保证 s、t 连通，等价于增加一条临时边后检查后手条件。
    bool short_wins_first(int s, int t) const {
        auto aug = edges;
        aug.push_back({s, t});
        return can_pack_two_trees_with_probe(n, aug, s, t);
    }
};

struct PegSolitaireSolver {
    struct Jump { int a, b, c; };
    int n_cells = 0;
    std::vector<Jump> jumps;

    // 为至多 35 个棋盘格预存横竖跳法。掩码第 i 位对应 cells[i]，坐标应互异。
    explicit PegSolitaireSolver(const std::vector<std::pair<int, int>> &cells) {
        n_cells = static_cast<int>(cells.size());
        assert(n_cells <= 35);
        std::map<std::pair<int, int>, int> id; for (int i = 0; i < n_cells; ++i) id[cells[i]] = i;
        static constexpr int dr[4] = {-1, 1, 0, 0};
        static constexpr int dc[4] = {0, 0, -1, 1};
        for (int i = 0; i < n_cells; ++i) {
            auto [r, c] = cells[i];
            for (int d = 0; d < 4; ++d) {
                auto it1 = id.find({r + dr[d], c + dc[d]});
                auto it2 = id.find({r + 2 * dr[d], c + 2 * dc[d]});
                if (it1 != id.end() && it2 != id.end()) jumps.push_back({i, it1->second, it2->second});
            }
        }
    }

    // 检查权重 p 是否满足宝塔函数条件，且目标权重不超过初始值。返回真仅表示该判据未排除可达性。
    bool pagoda_allows(const std::vector<double> &p, uint64_t init_mask, uint64_t target_mask) const {
        for (const auto &jp : jumps) if (p[jp.a] + p[jp.b] + 1e-12 < p[jp.c]) return false;
        double s_init = 0.0, s_tgt = 0.0;
        for (int i = 0; i < n_cells; ++i) {
            if ((init_mask >> i) & 1ULL) s_init += p[i];
            if ((target_mask >> i) & 1ULL) s_tgt += p[i];
        }
        return s_init + 1e-12 >= s_tgt;
    }

    // 双向搜索从起点到目标的跳法，每步从 a 跳过 b 落在 c。起终点相同或不可达时返回空序列。
    std::vector<Jump> solve(uint64_t start_mask, uint64_t goal_mask) const {
        if (start_mask == goal_mask) return {};
        std::map<uint64_t, std::pair<uint64_t, int>> par_f, par_b;
        std::queue<uint64_t> qf, qb;
        par_f[start_mask] = {0ULL, -1};
        par_b[goal_mask] = {0ULL, -1};
        qf.push(start_mask);
        qb.push(goal_mask);

        uint64_t meet = 0;
        bool found = false;
        while (!qf.empty() && !qb.empty() && !found) if (qf.size() <= qb.size()) {
            size_t sz = qf.size();
            while (sz--) {
                uint64_t m = qf.front();
                qf.pop();
                for (int idx = 0; idx < static_cast<int>(jumps.size()); ++idx) {
                    const auto &jp = jumps[idx];
                    if (((m >> jp.a) & 1ULL) && ((m >> jp.b) & 1ULL) && !((m >> jp.c) & 1ULL)) {
                        uint64_t nm = m ^ (1ULL << jp.a) ^ (1ULL << jp.b) ^ (1ULL << jp.c);
                        if (!par_f.count(nm)) {
                            par_f[nm] = {m, idx};
                            qf.push(nm);
                            if (par_b.count(nm)) { meet = nm; found = true; break; }
                        }
                    }
                }
                if (found) break;
            }
        } else {
            size_t sz = qb.size();
            while (sz--) {
                uint64_t m = qb.front();
                qb.pop();
                for (int idx = 0; idx < static_cast<int>(jumps.size()); ++idx) {
                    const auto &jp = jumps[idx];
                    if (!((m >> jp.a) & 1ULL) && !((m >> jp.b) & 1ULL) && ((m >> jp.c) & 1ULL)) {
                        uint64_t pm = m ^ (1ULL << jp.a) ^ (1ULL << jp.b) ^ (1ULL << jp.c);
                        if (!par_b.count(pm)) {
                            par_b[pm] = {m, idx};
                            qb.push(pm);
                            if (par_f.count(pm)) { meet = pm; found = true; break; }
                        }
                    }
                }
                if (found) break;
            }
        }
        if (!found) return {};

        std::vector<Jump> path;
        uint64_t cur = meet;
        while (par_f[cur].second != -1) {
            auto [p, idx] = par_f[cur];
            path.push_back(jumps[idx]);
            cur = p;
        }
        std::ranges::reverse(path);
        cur = meet;
        while (par_b[cur].second != -1) {
            auto [nxt, idx] = par_b[cur];
            path.push_back(jumps[idx]);
            cur = nxt;
        }
        return path;
    }
};

struct ExactCoverDLX {
    int n_cols;
    std::vector<int> L, R, U, D, C, S, row_id;
    std::vector<int> sol;

    // 建立含 n_cols_ 个约束的精确覆盖问题，内部以 0 为表头，列节点从 1 开始编号。
    explicit ExactCoverDLX(int n_cols_) : n_cols(n_cols_) {
        int sz = n_cols + 1;
        L.resize(sz); R.resize(sz); U.resize(sz); D.resize(sz);
        C.assign(sz, 0); S.assign(sz, 0); row_id.assign(sz, -1);
        for (int i = 0; i <= n_cols; ++i) {
            L[i] = i - 1; R[i] = i + 1; U[i] = i; D[i] = i;
        }
        L[0] = n_cols;
        R[n_cols] = 0;
    }

    // 加入编号为 r_id 的候选行，cols 列出它覆盖的互异列，外部列号从 0 开始。
    void add_row(int r_id, const std::vector<int> &cols) {
        int first = -1;
        for (int c : cols) {
            ++c;
            int nd = static_cast<int>(L.size());
            L.push_back(0); R.push_back(0); U.push_back(U[c]); D.push_back(c);
            C.push_back(c); S.push_back(0); row_id.push_back(r_id);
            D[U[c]] = nd;
            U[c] = nd;
            ++S[c];
            if (first == -1) {
                L[nd] = nd; R[nd] = nd;
                first = nd;
            } else {
                L[nd] = L[first]; R[nd] = first;
                R[L[first]] = nd; L[first] = nd;
            }
        }
    }

    // 暂时移除内部列 c，并从其他列中摘下与它冲突的候选行。
    void cover(int c) {
        L[R[c]] = L[c];
        R[L[c]] = R[c];
        for (int i = D[c]; i != c; i = D[i]) {
            for (int j = R[i]; j != i; j = R[j]) {
                U[D[j]] = U[j];
                D[U[j]] = D[j];
                --S[C[j]];
            }
        }
    }

    // 按移除的相反顺序恢复内部列 c 及关联候选行，供回溯使用。
    void uncover(int c) {
        for (int i = U[c]; i != c; i = U[i]) {
            for (int j = L[i]; j != i; j = L[j]) {
                ++S[C[j]];
                U[D[j]] = j;
                D[U[j]] = j;
            }
        }
        L[R[c]] = c;
        R[L[c]] = c;
    }

    // 搜索每列恰好覆盖一次的方案，成功时 sol 保存选中的行号并保留当前覆盖状态。
    bool search() {
        if (R[0] == 0) return true;
        int c = R[0];
        for (int j = R[0]; j != 0; j = R[j]) if (S[j] < S[c]) c = j;
        cover(c);
        for (int i = D[c]; i != c; i = D[i]) {
            sol.push_back(row_id[i]);
            for (int j = R[i]; j != i; j = R[j]) cover(C[j]);
            if (search()) return true;
            for (int j = L[i]; j != i; j = L[j]) uncover(C[j]);
            sol.pop_back();
        }
        uncover(c);
        return false;
    }
};

struct GameOfLifeGrid {
    int h, w;
    bool toroidal;
    std::vector<uint8_t> grid;

    // 创建初始全空的生命游戏棋盘，toroidal_ 为真时上下、左右边界分别相接。
    GameOfLifeGrid(int h_, int w_, bool toroidal_ = false)
        : h(h_), w(w_), toroidal(toroidal_), grid(h_ * w_, 0) {}

    // 设置 0 基坐标 (r,c) 的存活状态，1 为活，0 为死。写入时坐标必须在棋盘内。
    void set(int r, int c, uint8_t v = 1) { grid[r * w + c] = v; }
    // 读取 0 基坐标 (r,c)，越界时环面取模，普通棋盘按死亡处理。
    uint8_t get(int r, int c) const {
        if (toroidal) {
            r = (r % h + h) % h;
            c = (c % w + w) % w;
            return grid[r * w + c];
        }
        if (r < 0 || r >= h || c < 0 || c >= w) return 0;
        return grid[r * w + c];
    }

    // 按八邻域同步演化一代，三个活邻居可出生，两个活邻居可维持存活。
    void step() {
        std::vector<uint8_t> nxt(h * w, 0);
        for (int r = 0; r < h; ++r) {
            for (int c = 0; c < w; ++c) {
                int cnt = 0;
                for (int dr = -1; dr <= 1; ++dr)
                    for (int dc = -1; dc <= 1; ++dc)
                        if (dr || dc) cnt += get(r + dr, c + dc);
                uint8_t alive = grid[r * w + c];
                nxt[r * w + c] = (cnt == 3 || (alive && cnt == 2)) ? 1 : 0;
            }
        }
        grid.swap(nxt);
    }

    // 原地推进至多 max_steps 代，返回 {首次进入循环的代数, 周期}。当前状态算第 0 代，未发现返回 {−1,0}。
    std::pair<int, int> detect_cycle(int max_steps = 500) {
        std::map<std::vector<uint8_t>, int> seen; seen[grid] = 0;
        for (int t = 1; t <= max_steps; ++t) {
            step();
            if (auto it = seen.find(grid); it != seen.end()) return {it->second, t - it->second};
            seen[grid] = t;
        }
        return {-1, 0};
    }
};

struct ChompRectSolver {
    int rows, cols;
    std::map<std::vector<int>, bool> memo;

    // 建立 r 行 c 列的吃巧克力游戏，左上角 (0,0) 是毒格。
    ChompRectSolver(int r, int c) : rows(r), cols(c) {}

    // 根据每行剩余的格数判断行动方能否获胜。heights 从上到下不增，吃到毒格者输。
    bool first_wins(const std::vector<int> &heights) {
        bool any = false;
        for (int x : heights) if (x > 0) any = true;
        if (!any) return true;
        if (auto it = memo.find(heights); it != memo.end()) return it->second;

        for (int i = 0; i < rows; ++i) {
            for (int len = 0; len < heights[i]; ++len) if (i != 0 || len != 0) {
                std::vector<int> nxt = heights;
                for (int j = i; j < rows; ++j) nxt[j] = std::min(nxt[j], len);
                if (!first_wins(nxt)) return memo[heights] = true;
            }
        }
        return memo[heights] = false;
    }

    // 列出完整矩形上所有必胜首步的 0 基 {行,列}，选定一格会同时吃掉它右下方的矩形。
    std::vector<std::pair<int, int>> winning_first_moves() {
        std::vector<int> full(rows, cols);
        std::vector<std::pair<int, int>> ans;
        for (int i = 0; i < rows; ++i) {
            for (int len = 0; len < cols; ++len) if (i != 0 || len != 0) {
                std::vector<int> nxt = full;
                for (int j = i; j < rows; ++j) nxt[j] = len;
                if (!first_wins(nxt)) ans.push_back({i, len});
            }
        }
        return ans;
    }
};

}
