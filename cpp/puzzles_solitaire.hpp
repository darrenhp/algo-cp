#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <map>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>

namespace cpgame {

// 1. Shannon Switching Game Solver (Lehman 1964 / Edmonds Matroid Partition).
// On undirected multigraph G = (V, E) with terminals (s, t):
// - Cut deletes an unfixed edge; Connection fixes/protects an undeleted edge.
// - Second-player Connection win <=> exists S containing {s, t} with 2 edge-disjoint spanning trees on G[S].
// - First-player Connection win <=> adding virtual edge (s, t) produces a 2-tree subgraph containing {s, t}.
struct ShannonSwitchingGame {
    int n;
    std::vector<std::pair<int, int>> edges;

    explicit ShannonSwitchingGame(int n_) : n(n_) {}
    void add_edge(int u, int v) { edges.push_back({u, v}); }

    // Checks whether edge-set E contains a vertex clump containing {s, t}
    // spanned by two edge-disjoint spanning trees, tested by Edmonds 2-forest matroid partition
    // failing to absorb a virtual probe edge (s, t).
    static bool can_pack_two_trees_with_probe(
        int n, const std::vector<std::pair<int, int>> &E, int s, int t) {
        if (s == t) return true;
        int m = static_cast<int>(E.size());
        std::vector<int> owner(m, 0); // 0 = unused, 1 = Forest 1, 2 = Forest 2

        auto try_augment = [&](int probe_u, int probe_v, bool commit) -> bool {
            // BFS in swap graph: state 0..m-1 = edges, augmented from edges incident to probe or cycle in F1/F2
            // Build forest adjacency lists for f = 1, 2 and locate fundamental path between (a, b) in F_f.
            auto find_tree_path = [&](int f, int a, int b, std::vector<int> &path_edges) -> bool {
                path_edges.clear();
                std::vector<std::vector<std::pair<int, int>>> adj(n);
                for (int e = 0; e < m; ++e) {
                    if (owner[e] != f) continue;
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
                    for (auto [v, e] : adj[u]) {
                        if (pv[v] == -1) {
                            pv[v] = u;
                            pe[v] = e;
                            q.push(v);
                        }
                    }
                }
                return false;
            };

            // Check direct insertion into F1 or F2
            std::vector<int> path1, path2;
            bool in1 = find_tree_path(1, probe_u, probe_v, path1);
            bool in2 = find_tree_path(2, probe_u, probe_v, path2);
            if (!in1) {
                (void)commit; // caller sets owner for real edges
                return true;
            }
            if (!in2) {
                return true;
            }

            // BFS over edges already in F1 union F2 trying to swap into complementary forest.
            // parent[e] stores previous edge in swap chain (-2 for root cycle from probe).
            std::vector<int> parent(m, -1);
            std::vector<int> root_forest(m, 0);
            std::queue<int> q;
            for (int e : path1) {
                if (parent[e] == -1) { parent[e] = -2; root_forest[e] = 1; q.push(e); }
            }
            for (int e : path2) {
                if (parent[e] == -1) { parent[e] = -2; root_forest[e] = 2; q.push(e); }
            }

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
                for (int ne : cyc) {
                    if (parent[ne] == -1) {
                        parent[ne] = e;
                        root_forest[ne] = root_forest[e];
                        q.push(ne);
                    }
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
            // Try direct insert first
            auto try_direct = [&](int f) {
                std::vector<int> p(n);
                std::iota(p.begin(), p.end(), 0);
                auto find = [&](auto &self, int x) -> int { return p[x] == x ? x : p[x] = self(self, p[x]); };
                for (int i = 0; i < e; ++i) {
                    if (owner[i] == f) {
                        int a = find(find, E[i].first), b = find(find, E[i].second);
                        if (a != b) p[a] = b;
                    }
                }
                return find(find, E[e].first) != find(find, E[e].second);
            };
            if (try_direct(1)) { owner[e] = 1; continue; }
            if (try_direct(2)) { owner[e] = 2; continue; }
            if (try_augment(E[e].first, E[e].second, true)) {
                // Determine which forest freed up by checking try_direct
                owner[e] = try_direct(1) ? 1 : 2;
            }
        }
        // Now probe virtual edge (s, t): if augmentation FAILS, {s, t} already lies in a 2-tree clump!
        return !try_augment(s, t, false);
    }

    enum class Winner { SECOND_SHORT, FIRST_LONG_OR_CUT };

    bool short_wins_second(int s, int t) const {
        return can_pack_two_trees_with_probe(n, edges, s, t);
    }
    bool short_wins_first(int s, int t) const {
        auto aug = edges;
        aug.push_back({s, t});
        return can_pack_two_trees_with_probe(n, aug, s, t);
    }
};

// 2. Peg Solitaire Solver & Pagoda Function Invariant Check (Winning Ways Vol. 4 Ch. 23).
// General arbitrary board given as valid cell coordinates `cells` (<= 33 cells).
struct PegSolitaireSolver {
    struct Jump { int a, b, c; }; // peg at a jumps over b into empty c
    int n_cells = 0;
    std::vector<Jump> jumps;

    explicit PegSolitaireSolver(const std::vector<std::pair<int, int>> &cells) {
        n_cells = static_cast<int>(cells.size());
        assert(n_cells <= 35);
        std::map<std::pair<int, int>, int> id;
        for (int i = 0; i < n_cells; ++i) id[cells[i]] = i;
        static constexpr int dr[4] = {-1, 1, 0, 0};
        static constexpr int dc[4] = {0, 0, -1, 1};
        for (int i = 0; i < n_cells; ++i) {
            auto [r, c] = cells[i];
            for (int d = 0; d < 4; ++d) {
                auto it1 = id.find({r + dr[d], c + dc[d]});
                auto it2 = id.find({r + 2 * dr[d], c + 2 * dc[d]});
                if (it1 != id.end() && it2 != id.end()) {
                    jumps.push_back({i, it1->second, it2->second});
                }
            }
        }
    }

    // Checks if a Pagoda weight vector p satisfies the monotonicity condition p[a] + p[b] >= p[c] for all jumps,
    // and whether init_mask -> target_mask is ruled out (sum_init < sum_target => Impossible!).
    bool pagoda_allows(const std::vector<double> &p, uint64_t init_mask, uint64_t target_mask) const {
        for (const auto &jp : jumps) {
            if (p[jp.a] + p[jp.b] + 1e-12 < p[jp.c]) return false;
        }
        double s_init = 0.0, s_tgt = 0.0;
        for (int i = 0; i < n_cells; ++i) {
            if ((init_mask >> i) & 1ULL) s_init += p[i];
            if ((target_mask >> i) & 1ULL) s_tgt += p[i];
        }
        return s_init + 1e-12 >= s_tgt;
    }

    // Exact Bidirectional BFS solver returning minimum jump sequence from start_mask to goal_mask (empty if impossible).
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
        while (!qf.empty() && !qb.empty() && !found) {
            if (qf.size() <= qb.size()) {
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
                        // Reverse jump: a & b were 1, c was 0 => now a=0, b=0, c=1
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
        }
        if (!found) return {};

        std::vector<Jump> path;
        uint64_t cur = meet;
        while (par_f[cur].second != -1) {
            auto [p, idx] = par_f[cur];
            path.push_back(jumps[idx]);
            cur = p;
        }
        std::reverse(path.begin(), path.end());
        cur = meet;
        while (par_b[cur].second != -1) {
            auto [nxt, idx] = par_b[cur];
            path.push_back(jumps[idx]);
            cur = nxt;
        }
        return path;
    }
};

// 3. Exact Cover / Polyomino & Soma Cube Packing Solver (Knuth Algorithm X / DLX)
// Winning Ways Vol. 4 Ch. 24.
struct ExactCoverDLX {
    int n_cols;
    std::vector<int> L, R, U, D, C, S, row_id;
    std::vector<int> sol;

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

    void add_row(int r_id, const std::vector<int> &cols) {
        int first = -1;
        for (int c : cols) {
            ++c; // 1-indexed columns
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

// 4. Conway's Game of Life Toroidal / Bounded Grid Stepper + Period / Still-Life Detector
// Winning Ways Vol. 4 Ch. 25.
struct GameOfLifeGrid {
    int h, w;
    bool toroidal;
    std::vector<uint8_t> grid;

    GameOfLifeGrid(int h_, int w_, bool toroidal_ = false)
        : h(h_), w(w_), toroidal(toroidal_), grid(h_ * w_, 0) {}

    void set(int r, int c, uint8_t v = 1) { grid[r * w + c] = v; }
    uint8_t get(int r, int c) const {
        if (toroidal) {
            r = (r % h + h) % h;
            c = (c % w + w) % w;
            return grid[r * w + c];
        }
        if (r < 0 || r >= h || c < 0 || c >= w) return 0;
        return grid[r * w + c];
    }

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

    // Detects cycle {preperiod, period} using state map (supports oscillators, still lifes, spaceships on torus).
    std::pair<int, int> detect_cycle(int max_steps = 500) {
        std::map<std::vector<uint8_t>, int> seen;
        seen[grid] = 0;
        for (int t = 1; t <= max_steps; ++t) {
            step();
            if (auto it = seen.find(grid); it != seen.end()) {
                return {it->second, t - it->second};
            }
            seen[grid] = t;
        }
        return {-1, 0};
    }
};

// 5. Chomp on Poset / Rectangular Grid (Winning Ways Vol. 3 Ch. 18).
struct ChompRectSolver {
    int rows, cols;
    std::map<std::vector<int>, bool> memo;

    ChompRectSolver(int r, int c) : rows(r), cols(c) {}

    bool first_wins(const std::vector<int> &heights) {
        bool any = false;
        for (int x : heights) if (x > 0) any = true;
        if (!any) return true; // Opponent forced to eat (0, 0) / empty board => current mover wins
        if (auto it = memo.find(heights); it != memo.end()) return it->second;

        for (int i = 0; i < rows; ++i) {
            for (int len = 0; len < heights[i]; ++len) {
                if (i == 0 && len == 0) continue; // Poisoned corner (0, 0) loses immediately
                std::vector<int> nxt = heights;
                for (int j = i; j < rows; ++j) nxt[j] = std::min(nxt[j], len);
                if (!first_wins(nxt)) return memo[heights] = true;
            }
        }
        return memo[heights] = false;
    }

    // Finds all winning first moves (row, col) from full rectangle rows x cols.
    std::vector<std::pair<int, int>> winning_first_moves() {
        std::vector<int> full(rows, cols);
        std::vector<std::pair<int, int>> ans;
        for (int i = 0; i < rows; ++i) {
            for (int len = 0; len < cols; ++len) {
                if (i == 0 && len == 0) continue;
                std::vector<int> nxt = full;
                for (int j = i; j < rows; ++j) nxt[j] = len;
                if (!first_wins(nxt)) ans.push_back({i, len});
            }
        }
        return ans;
    }
};

} // namespace cpgame
