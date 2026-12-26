#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <map>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <utility>
#include <vector>

// 反常规则、有环博弈与八进制游戏。
namespace cp {

struct OctalGameSolver {
    // 将单个规则字符 0–9、a–f 或 A–F 解成位掩码，其他字符按禁止操作处理。
    static int parse_digit(char ch) {
        if (ch >= '0' && ch <= '9') return ch - '0';
        if (ch >= 'a' && ch <= 'f') return 10 + (ch - 'a');
        if (ch >= 'A' && ch <= 'F') return 10 + (ch - 'A');
        return 0;
    }

    // 计算堆大小 0 到 max_n 的 SG 表。小数点后第 k 位的各比特指定取走 k 颗后能否留下 0、1、2、3 堆。
    // 省略小数点时首字符对应 k=1。这里只枚举至少取走一颗的操作。
    static std::vector<int> compute_sg(const std::string &code, int max_n) {
        auto dot = code.find('.');
        std::vector<int> rules(1, 0);
        if (dot == std::string::npos) {
            for (char c : code) rules.push_back(parse_digit(c));
        } else {
            if (dot > 0) rules[0] = parse_digit(code[dot - 1]);
            for (size_t i = dot + 1; i < code.size(); ++i) rules.push_back(parse_digit(code[i]));
        }

        std::vector<int> sg(max_n + 1, 0);
        std::vector<int> seen(max_n * 2 + 32, -1);
        for (int n = 1; n <= max_n; ++n) {
            int max_k = std::min(n, static_cast<int>(rules.size()) - 1);
            for (int k = 1; k <= max_k; ++k) {
                int mask = rules[k];
                int rem = n - k;
                if ((mask & 1) && rem == 0) {
                    if (0 < static_cast<int>(seen.size())) seen[0] = n;
                }
                if ((mask & 2) && rem >= 1) {
                    if (sg[rem] < static_cast<int>(seen.size())) seen[sg[rem]] = n;
                }
                if ((mask & 4) && rem >= 2) {
                    for (int a = 1; a * 2 <= rem; ++a) {
                        int x = sg[a] ^ sg[rem - a];
                        if (x < static_cast<int>(seen.size())) seen[x] = n;
                    }
                }
                if ((mask & 8) && rem >= 3) {
                    for (int a = 1; a + 2 <= rem; ++a) {
                        for (int b = a; a + b + b <= rem; ++b) {
                            int x = sg[a] ^ sg[b] ^ sg[rem - a - b];
                            if (x < static_cast<int>(seen.size())) seen[x] = n;
                        }
                    }
                }
            }
            int mex = 0;
            while (mex < static_cast<int>(seen.size()) && seen[mex] == n) ++mex;
            sg[n] = mex;
        }
        return sg;
    }

    struct PeriodResult {
        int preperiod = 0; // 进入周期前的项数
        int period = 0;
        int saltus = 0;
    };

    // 在给定序列尾部寻找等差周期，返回 {0 基起点, 周期长度, 每周期增量}，未匹配时周期长度为 0。
    static PeriodResult detect_arithmetic_period(const std::vector<int> &seq) {
        int n = static_cast<int>(seq.size());
        int check_len = std::max(12, n / 3);
        for (int p = 1; p + check_len < n; ++p) {
            int d = seq[n - 1] - seq[n - 1 - p];
            if (d < 0) continue;
            bool ok = true;
            for (int i = n - 1; i >= n - check_len; --i) if (i - p < 0 || seq[i] - seq[i - p] != d) {
                ok = false;
                break;
            }
            if (ok) {
                int mu = n - check_len;
                while (mu - p >= 0 && seq[mu] - seq[mu - p] == d) --mu;
                int start = (mu - p < 0) ? 0 : (mu - p + 1);
                while (start + p < n && seq[start + p] - seq[start] != d) ++start;
                return {start, p, d};
            }
        }
        return {n, 0, 0};
    }

    // 查询第 n 项，n 从 0 开始。超出样本时按 pr 外推，调用方须确认周期确实成立。
    static long long query_with_period(const std::vector<int> &seq, const PeriodResult &pr, long long n) {
        if (n < static_cast<long long>(seq.size())) return seq[n];
        assert(pr.period > 0);
        long long offset = n - pr.preperiod;
        long long q = offset / pr.period;
        long long r = offset % pr.period;
        return static_cast<long long>(seq[pr.preperiod + r]) + q * pr.saltus;
    }
};

struct SmithLoopySG {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> sg;
    std::vector<std::set<int>> finite_options;

    // 建立允许有环的无偏游戏图，局面编号为 [0,n)。
    explicit SmithLoopySG(int n_ = 0) : n(n_), adj(n_) {}
    // 添加一次合法移动 u → v。
    void add_edge(int u, int v) { adj[u].push_back(v); }

    // 求每个局面的广义 SG 值。−1 表示无穷型，此时 finite_options 保存一步能到达的有限 SG 值。
    void solve() {
        sg.assign(n, -1);
        std::vector<std::vector<int>> radj(n);
        for (int u = 0; u < n; ++u)
            for (int v : adj[u]) radj[v].push_back(u);

        std::vector<int> finalized_mask_cnt(n, 0);
        for (int m = 0;; ++m) {
            std::vector<bool> has_all(n, false);
            // 要取得有限值 m，必须能一步走到 0 至 m−1 的每个值。
            for (int u = 0; u < n; ++u) if (sg[u] == -1) {
                std::vector<bool> seen(m, false);
                int cnt = 0;
                for (int v : adj[u]) if (sg[v] >= 0 && sg[v] < m && !seen[sg[v]]) {
                    seen[sg[v]] = true;
                    ++cnt;
                }
                if (cnt == m) has_all[u] = true;
            }

            std::vector<bool> in_final(n, false);
            std::vector<bool> escaped_to_m(n, false);
            std::vector<int> remaining_unassigned(n, 0);
            for (int u = 0; u < n; ++u) if (sg[u] == -1) {
                for (int v : adj[u]) if (sg[v] == -1) ++remaining_unassigned[u];
            }

            std::queue<int> q;
            for (int u = 0; u < n; ++u) if (sg[u] == -1 && has_all[u] && remaining_unassigned[u] == 0) {
                in_final[u] = true;
                q.push(u);
            }

            std::vector<int> added_this_round;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                sg[u] = m;
                added_this_round.push_back(u);
                for (int p : radj[u]) if (sg[p] == -1 && !in_final[p] && !escaped_to_m[p]) {
                    escaped_to_m[p] = true;
                    for (int pp : radj[p]) if (sg[pp] == -1 && !in_final[pp] && !escaped_to_m[pp]) {
                        if (--remaining_unassigned[pp] == 0 && has_all[pp]) {
                            in_final[pp] = true;
                            q.push(pp);
                        }
                    }
                }
            }
            if (added_this_round.empty()) break;
        }

        finite_options.assign(n, {});
        for (int u = 0; u < n; ++u) if (sg[u] == -1) {
            for (int v : adj[u]) if (sg[v] >= 0) finite_options[u].insert(sg[v]);
        }
    }

    // 查询局面 u 的结果，先调用 solve。1 为先手胜，−1 为后手胜，0 为和局。
    int outcome_single(int u) const {
        if (sg[u] > 0) return 1;
        if (sg[u] == 0) return -1;
        return finite_options[u].count(0) ? 1 : 0;
    }

    // 判断多个独立局面之和的胜负，返回约定同 outcome_single。至少两个无穷型分量时为和局。
    int outcome_sum(const std::vector<int> &components) const {
        int xor_sum = 0;
        int inf_idx = -1, inf_cnt = 0;
        for (int u : components) {
            if (sg[u] >= 0) xor_sum ^= sg[u];
            else { ++inf_cnt; inf_idx = u; }
        }
        if (inf_cnt == 0) return (xor_sum != 0) ? 1 : -1;
        if (inf_cnt >= 2) return 0;
        return finite_options[inf_idx].count(xor_sum) ? 1 : 0;
    }
};

struct MisereQuotientSolver {
    int max_heap;
    std::vector<std::vector<std::vector<int>>> transitions;

    // 预存大小在 [1,max_heap] 内的堆的替换方案。rule(h) 枚举每种走法留下的堆列表，转移须能终止。
    template <class RuleFunc>
    MisereQuotientSolver(int max_heap_, RuleFunc rule) : max_heap(max_heap_), transitions(max_heap_ + 1) {
        for (int h = 1; h <= max_heap; ++h) transitions[h] = rule(h);
    }

    std::map<std::vector<int>, bool> memo;

    // 去掉空堆并排序，让只差排列顺序的局面共用一个缓存项。
    static void normalize_heaps(std::vector<int> &v) {
        std::erase(v, 0);
        std::ranges::sort(v);
    }

    // 判断反常玩法下先手能否取胜，取完最后一堆者输。要求非空局面至少有一种走法。
    bool first_wins_misere(std::vector<int> heaps) {
        normalize_heaps(heaps);
        if (heaps.empty()) return true;
        if (auto it = memo.find(heaps); it != memo.end()) return it->second;

        for (int i = 0; i < static_cast<int>(heaps.size()); ++i) if (i <= 0 || heaps[i] != heaps[i - 1]) {
            int h = heaps[i];
            for (const auto &repl : transitions[h]) {
                std::vector<int> nxt; nxt.reserve(heaps.size() - 1 + repl.size());
                for (int j = 0; j < static_cast<int>(heaps.size()); ++j) {
                    if (j != i) nxt.push_back(heaps[j]);
                }
                for (int r : repl) if (r > 0) nxt.push_back(r);
                if (!first_wins_misere(std::move(nxt))) return memo[heaps] = true;
            }
        }
        return memo[heaps] = false;
    }

    // 用总大小不超过 test_cap 的附加局面区分大小 0 到 limit 的单堆，返回候选等价类编号。
    std::vector<int> quotient_classes(int limit, int test_cap = 6) {
        std::vector<std::vector<int>> contexts{{}};
        // 按不降顺序枚举测试用的堆组合，避免重复排列。
        auto gen = [&](this auto &&self, std::vector<int> cur, int min_h, int rem) -> void {
            if (!cur.empty()) contexts.push_back(cur);
            if (rem == 0) return;
            for (int h = min_h; h <= std::min(limit, rem); ++h) {
                cur.push_back(h);
                self(cur, h, rem - h);
                cur.pop_back();
            }
        };
        gen({}, 1, test_cap);

        std::map<std::vector<bool>, int> sig_id;
        std::vector<int> cls(limit + 1, 0);
        for (int h = 0; h <= limit; ++h) {
            std::vector<bool> sig; sig.reserve(contexts.size());
            for (const auto &ctx : contexts) {
                std::vector<int> combined = ctx;
                if (h > 0) combined.push_back(h);
                sig.push_back(first_wins_misere(std::move(combined)));
            }
            if (!sig_id.count(sig)) sig_id[sig] = static_cast<int>(sig_id.size());
            cls[h] = sig_id[sig];
        }
        return cls;
    }

    struct QuotientMonoid {
        bool closed = false;
        std::vector<int> phi;
        std::vector<std::vector<int>> mult;
        std::vector<bool> is_p;

        // 用已构造的商幺半群判断堆之和的先手胜负，仅在 closed 为真且每堆都有映射时调用。
        bool first_wins_sum(const std::vector<int> &heaps) const {
            int q = 0;
            for (int h : heaps) {
                assert(0 <= h && h < static_cast<int>(phi.size()));
                q = mult[q][phi[h]];
            }
            return !is_p[q];
        }
    };

    // 尝试从大小不超过 limit 的堆构造反常商乘法表。超过类数或轮数限制时 closed 为假。
    // 成功仅表示通过了当前代表元上的一致性检查，不保证对任意更大局面都正确。
    QuotientMonoid build_quotient_monoid(int limit, int max_monoid = 64, int max_rounds = 10) {
        assert(limit >= 0 && limit <= max_heap);
        std::vector<std::vector<int>> ctx{{}};
        // 记录局面 pos 与每个测试局面合并后的胜负，用这组结果区分候选等价类。
        auto signature = [&](const std::vector<int> &pos) {
            std::vector<bool> sig;
            sig.reserve(ctx.size());
            for (const auto &c : ctx) {
                std::vector<int> comb = pos;
                comb.insert(comb.end(), c.begin(), c.end());
                sig.push_back(first_wins_misere(std::move(comb)));
            }
            return sig;
        };

        for (int round = 0; round < max_rounds; ++round) {
            std::vector<std::vector<int>> reps{{}};
            std::map<std::vector<bool>, int> sig_to_id;
            sig_to_id[signature({})] = 0;

            std::vector<int> phi(limit + 1, 0);
            std::queue<int> bfs;
            bfs.push(0);

            // 查找已有等价类或加入新代表元，类数超过上限时返回 −1。
            auto get_or_add = [&](std::vector<int> cand) -> int {
                normalize_heaps(cand);
                auto s = signature(cand);
                if (auto it = sig_to_id.find(s); it != sig_to_id.end()) return it->second;
                if (static_cast<int>(reps.size()) >= max_monoid) return -1;
                int id = static_cast<int>(reps.size());
                sig_to_id[s] = id;
                reps.push_back(std::move(cand));
                bfs.push(id);
                return id;
            };

            bool overflow = false;
            for (int h = 1; h <= limit; ++h) {
                int id = get_or_add({h});
                if (id == -1) { overflow = true; break; }
                phi[h] = id;
            }
            while (!overflow && !bfs.empty()) {
                int u = bfs.front();
                bfs.pop();
                for (int h = 1; h <= limit; ++h) {
                    std::vector<int> comb = reps[u];
                    comb.push_back(h);
                    if (get_or_add(std::move(comb)) == -1) { overflow = true; break; }
                }
            }
            if (overflow) break;

            int Q = static_cast<int>(reps.size());
            std::vector<std::vector<int>> mult(Q, std::vector<int>(Q, 0));
            std::vector<int> conflict_ctx;
            bool has_conflict = false;
            // 记录一个能区分冲突局面的新测试组合，供下一轮重新分类。
            auto add_ctx_if_missing = [&](std::vector<int> cand) {
                normalize_heaps(cand);
                if (std::ranges::contains(ctx, cand)) return false;
                conflict_ctx = std::move(cand);
                has_conflict = true;
                return true;
            };
            // 合并两组堆，去零并排序以消除排列差异。
            auto norm_comb = [](std::vector<int> x, const std::vector<int> &y) {
                x.insert(x.end(), y.begin(), y.end());
                normalize_heaps(x);
                return x;
            };

            for (int a = 0; a < Q && !has_conflict; ++a) {
                for (int b = a; b < Q && !has_conflict; ++b) {
                    auto comb = norm_comb(reps[a], reps[b]);
                    auto s = signature(comb);
                    auto it = sig_to_id.find(s);
                    if (it == sig_to_id.end()) {
                        if (!add_ctx_if_missing(reps[b])) {
                            conflict_ctx = reps[a];
                            has_conflict = true;
                        }
                        break;
                    }
                    int ab = it->second;
                    mult[a][b] = mult[b][a] = ab;
                }
            }
            for (int h = 1; h <= limit && !has_conflict; ++h) {
                const auto &rep_h = reps[phi[h]];
                for (int c = 0; c < Q; ++c) {
                    auto l2 = norm_comb({h}, reps[c]);
                    auto r2 = norm_comb(rep_h, reps[c]);
                    if (first_wins_misere(std::move(l2)) != first_wins_misere(std::move(r2))) {
                        add_ctx_if_missing(reps[c]);
                        break;
                    }
                }
            }
            for (int a = 0; a < Q && !has_conflict; ++a) {
                for (int h = 1; h <= limit && !has_conflict; ++h) {
                    auto lhs = norm_comb(reps[a], {h});
                    const auto &rhs = reps[mult[a][phi[h]]];
                    for (int c = 0; c < Q; ++c) {
                        if (first_wins_misere(norm_comb(lhs, reps[c])) !=
                            first_wins_misere(norm_comb(rhs, reps[c]))) {
                            if (!add_ctx_if_missing(norm_comb({h}, reps[c]))) add_ctx_if_missing(reps[c]);
                            break;
                        }
                    }
                }
            }
            for (int a = 0; a < Q && !has_conflict; ++a) {
                for (int b = a; b < Q && !has_conflict; ++b) {
                    auto lhs = norm_comb(reps[a], reps[b]);
                    const auto &rhs = reps[mult[a][b]];
                    for (int c = 0; c < Q; ++c) {
                        if (first_wins_misere(norm_comb(lhs, reps[c])) !=
                            first_wins_misere(norm_comb(rhs, reps[c]))) {
                            if (!add_ctx_if_missing(norm_comb(reps[b], reps[c]))) add_ctx_if_missing(reps[c]);
                            break;
                        }
                    }
                }
            }
            if (has_conflict) {
                ctx.push_back(std::move(conflict_ctx));
                continue;
            }
            std::vector<bool> is_p(Q, false);
            for (int q = 0; q < Q; ++q) is_p[q] = !first_wins_misere(reps[q]);
            return {true, std::move(phi), std::move(mult), std::move(is_p)};
        }
        return {false, {}, {}, {}};
    }
};

struct NimstringSolver {
    int n_coins, m_edges;
    std::vector<std::pair<int, int>> edges;

    // 建立含 n_coins_ 枚硬币的剪绳游戏，硬币编号从 0 开始。
    explicit NimstringSolver(int n_coins_) : n_coins(n_coins_), m_edges(0) {}

    // 添加连接硬币 u 和 v 的绳子，v=−1 表示另一端固定在外界。
    void add_string(int u, int v = -1) {
        edges.push_back({u, v});
        ++m_edges;
    }

    // 给定至多 22 根绳子，返回 {最优先手得分减后手得分, 按整回合计算的 Nimstring SG 值}。
    std::pair<int, int> solve_exact_dp() const {
        assert(m_edges <= 22);
        std::vector<int> edge_mask_of_coin(n_coins, 0);
        std::vector<int> deg(n_coins, 0);
        for (int e = 0; e < m_edges; ++e) {
            auto [u, v] = edges[e];
            if (u >= 0) { edge_mask_of_coin[u] |= (1 << e); ++deg[u]; }
            if (v >= 0) { edge_mask_of_coin[v] |= (1 << e); ++deg[v]; }
        }

        int full = (1 << m_edges) - 1;
        std::vector<int> best_diff(1 << m_edges, -1e9);
        std::vector<bool> vis(1 << m_edges, false);

        // 求已剪断 taken_mask 中各绳子后的最优分差，取得硬币时继续行动，否则交换视角。
        auto dfs_diff = [&](auto &&self, int taken_mask) -> int {
            if (taken_mask == full) return 0;
            if (vis[taken_mask]) return best_diff[taken_mask];
            vis[taken_mask] = true;
            int rem = (~taken_mask) & full;
            int best = -1e9;
            for (int e = 0; e < m_edges; ++e) if ((rem >> e) & 1) {
                int nxt = taken_mask | (1 << e);
                int captured = 0;
                auto [u, v] = edges[e];
                if (u >= 0 && (edge_mask_of_coin[u] & nxt) == edge_mask_of_coin[u]) ++captured;
                if (v >= 0 && v != u && (edge_mask_of_coin[v] & nxt) == edge_mask_of_coin[v]) ++captured;
                int val = (captured > 0) ? (captured + self(self, nxt)) : (-self(self, nxt));
                best = std::max(best, val);
            }
            return best_diff[taken_mask] = best;
        };

        std::vector<int> sg(1 << m_edges, -1);
        // 求剪绳局面的 SG 值，把一整回合的连续剪绳当作一次转移。
        auto dfs_nimstring = [&](auto &&self, int taken_mask) -> int {
            if (taken_mask == full) return 0;
            if (sg[taken_mask] != -1) return sg[taken_mask];
            int rem = (~taken_mask) & full;
            std::vector<int> child_vals;
            for (int e = 0; e < m_edges; ++e) if ((rem >> e) & 1) {
                int nxt = taken_mask | (1 << e);
                int captured = 0;
                auto [u, v] = edges[e];
                if (u >= 0 && (edge_mask_of_coin[u] & nxt) == edge_mask_of_coin[u]) ++captured;
                if (v >= 0 && v != u && (edge_mask_of_coin[v] & nxt) == edge_mask_of_coin[v]) ++captured;
                if (captured > 0) {
                    int sub_g = self(self, nxt);
                    if (sub_g == 0) {
                        child_vals.push_back(0);
                    }
                    child_vals.push_back(sub_g);
                } else {
                    child_vals.push_back(self(self, nxt));
                }
            }
            std::set<int> turn_ends;
            // 枚举本回合结束时所有可能的掩码，取到硬币且还有绳子时必须继续。
            auto expand = [&](auto &&exp, int mask, bool moved) -> void {
                if (mask == full) { if (moved) turn_ends.insert(mask); return; }
                int r2 = (~mask) & full;
                for (int e = 0; e < m_edges; ++e) if ((r2 >> e) & 1) {
                    int nxt = mask | (1 << e);
                    int cap = 0;
                    auto [u, v] = edges[e];
                    if (u >= 0 && (edge_mask_of_coin[u] & nxt) == edge_mask_of_coin[u]) ++cap;
                    if (v >= 0 && v != u && (edge_mask_of_coin[v] & nxt) == edge_mask_of_coin[v]) ++cap;
                    if (cap > 0) {
                        if (nxt == full) turn_ends.insert(nxt);
                        else exp(exp, nxt, true);
                    } else {
                        turn_ends.insert(nxt);
                    }
                }
            };
            expand(expand, taken_mask, false);
            // 将每个回合末局面换算成下一行动方的 SG 值。
            auto s = turn_ends | std::views::transform([&](int nxt) { return self(self, nxt); })
                               | std::ranges::to<std::vector>();
            std::ranges::sort(s);
            s.erase(std::ranges::unique(s).begin(), s.end());
            int mex = 0;
            for (int x : s) if (x == mex) ++mex; else if (x > mex) break;
            return sg[taken_mask] = mex;
        };

        return {dfs_diff(dfs_diff, 0), dfs_nimstring(dfs_nimstring, 0)};
    }
};

}
