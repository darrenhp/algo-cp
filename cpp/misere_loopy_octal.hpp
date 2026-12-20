#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace cp {

// 1. General Octal / Hexadecimal Take-and-Break Game Solver + Arithmetic Periodicity Detector.
// Standard Winning Ways notation "d0.d1 d2 ...": digit d_k at index k (>= 1) is a bitmask where
// bit j (1 << j) permits removing k counters and splitting the remainder into j non-empty heaps.
// For example: Dawson's Chess = "0.137", Kayles = "0.77", Guiles = "0.6".
struct OctalGameSolver {
    static int parse_digit(char ch) {
        if (ch >= '0' && ch <= '9') return ch - '0';
        if (ch >= 'a' && ch <= 'f') return 10 + (ch - 'a');
        if (ch >= 'A' && ch <= 'F') return 10 + (ch - 'A');
        return 0;
    }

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
        int preperiod = 0; // mu
        int period = 0;    // lambda (0 if not detected within seq)
        int saltus = 0;    // arithmetic step d: seq[n + lambda] = seq[n] + d for n >= mu
    };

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
                // First index where identity breaks + 1, so for all idx >= start:
                int start = (mu - p < 0) ? 0 : (mu - p + 1);
                // Re-verify forward from start
                while (start + p < n && seq[start + p] - seq[start] != d) ++start;
                return {start, p, d};
            }
        }
        return {n, 0, 0};
    }

    static long long query_with_period(const std::vector<int> &seq, const PeriodResult &pr, long long n) {
        if (n < static_cast<long long>(seq.size())) return seq[n];
        assert(pr.period > 0);
        long long offset = n - pr.preperiod;
        long long q = offset / pr.period;
        long long r = offset % pr.period;
        return static_cast<long long>(seq[pr.preperiod + r]) + q * pr.saltus;
    }
};

// 2. C.A.B. Smith's Generalized Sprague-Grundy Theory for Loopy Impartial Games
// (Winning Ways Vol. 2 Ch. 12 & Ferguson Part I.3.4).
// Finite vertices receive sg[u] >= 0; loopy vertices receive sg[u] = -1 (\infty)
// along with finite_options[u] = set of finite SG values reachable in 1 step.
struct SmithLoopySG {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> sg; // -1 denotes infinity
    std::vector<std::set<int>> finite_options;

    explicit SmithLoopySG(int n_ = 0) : n(n_), adj(n_) {}
    void add_edge(int u, int v) { adj[u].push_back(v); }

    void solve() {
        sg.assign(n, -1);
        std::vector<std::vector<int>> radj(n);
        for (int u = 0; u < n; ++u)
            for (int v : adj[u]) radj[v].push_back(u);

        std::vector<int> finalized_mask_cnt(n, 0);
        for (int m = 0;; ++m) {
            // Candidates: unassigned nodes whose finalized children cover all 0..m-1
            std::vector<bool> has_all(n, false);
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
                // Any unassigned node p with edge p -> u now escapes to a value-m node,
                // so p itself cannot be value m, and reduces unassigned dependencies of its predecessors!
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

    // Outcome for single component or sum of loopy/finite impartial components:
    // +1: First player wins, -1: Second player wins, 0: Infinite Draw.
    int outcome_single(int u) const {
        if (sg[u] > 0) return 1;
        if (sg[u] == 0) return -1;
        return finite_options[u].count(0) ? 1 : 0;
    }

    int outcome_sum(const std::vector<int> &components) const {
        int xor_sum = 0;
        int inf_idx = -1, inf_cnt = 0;
        for (int u : components) {
            if (sg[u] >= 0) xor_sum ^= sg[u];
            else { ++inf_cnt; inf_idx = u; }
        }
        if (inf_cnt == 0) return (xor_sum != 0) ? 1 : -1;
        if (inf_cnt >= 2) return 0; // Two or more loopy components -> Draw in Smith theory
        return finite_options[inf_idx].count(xor_sum) ? 1 : 0;
    }
};

// 3. Plambeck-Siegel General Misere Quotient for finite heap Take-and-Break rules.
// Correctly computes Misere play outcomes even when SJ theorem does not apply (splitting moves).
struct MisereQuotientSolver {
    int max_heap;
    std::vector<std::vector<std::vector<int>>> transitions; // transitions[h] = list of successor heap multisets

    template <class RuleFunc>
    MisereQuotientSolver(int max_heap_, RuleFunc rule) : max_heap(max_heap_), transitions(max_heap_ + 1) {
        for (int h = 1; h <= max_heap; ++h) transitions[h] = rule(h);
    }

    // Exact Misere win check for small compound positions via normalized multiset memoization.
    // Normal play outcome flipped at empty: empty multiset = First WINS (+1 / P under Misere -> loser is who can't move, so mover wins!).
    // Wait: Under Misere play, player unable to move WINS! So empty position => next player wins (N-position, true).
    std::map<std::vector<int>, bool> memo;

    bool first_wins_misere(std::vector<int> heaps) {
        std::sort(heaps.begin(), heaps.end());
        heaps.erase(std::remove(heaps.begin(), heaps.end(), 0), heaps.end());
        if (heaps.empty()) return true; // Unable to move => Misere win!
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

    // Builds the Plambeck-Siegel indistinguishable monoid signature for heaps 1..limit
    // against all test positions up to size sum <= test_cap.
    std::vector<int> quotient_classes(int limit, int test_cap = 6) {
        std::vector<std::vector<int>> contexts{{}};
        auto gen = [&](auto &self, std::vector<int> cur, int min_h, int rem) -> void {
            if (!cur.empty()) contexts.push_back(cur);
            if (rem == 0) return;
            for (int h = min_h; h <= std::min(limit, rem); ++h) {
                cur.push_back(h);
                self(self, cur, h, rem - h);
                cur.pop_back();
            }
        };
        gen(gen, {}, 1, test_cap);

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

    /// Finite commutative Misere Quotient Monoid `(Q, +, P_set)` built by incremental
    /// Plambeck-Siegel congruence closure & bipartite context refinement.
    struct QuotientMonoid {
        bool closed = false;
        std::vector<int> phi;                    // heap h in [0..limit] -> monoid element id
        std::vector<std::vector<int>> mult;      // Cayley table mult[a][b]
        std::vector<bool> is_p;                  // true iff element is a P-position (first loses)

        bool first_wins_sum(const std::vector<int> &heaps) const {
            int q = 0;
            for (int h : heaps) {
                assert(0 <= h && h < static_cast<int>(phi.size()));
                q = mult[q][phi[h]];
            }
            return !is_p[q];
        }
    };

    QuotientMonoid build_quotient_monoid(int limit, int max_monoid = 64, int max_rounds = 10) {
        assert(limit >= 0 && limit <= max_heap);
        std::vector<std::vector<int>> ctx{{}};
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

            auto get_or_add = [&](std::vector<int> cand) -> int {
                std::sort(cand.begin(), cand.end());
                cand.erase(std::remove(cand.begin(), cand.end(), 0), cand.end());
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
            auto add_ctx_if_missing = [&](std::vector<int> cand) {
                std::sort(cand.begin(), cand.end());
                cand.erase(std::remove(cand.begin(), cand.end(), 0), cand.end());
                for (const auto &existing : ctx) if (existing == cand) return false;
                conflict_ctx = std::move(cand);
                has_conflict = true;
                return true;
            };
            auto norm_comb = [](std::vector<int> x, const std::vector<int> &y) {
                x.insert(x.end(), y.begin(), y.end());
                std::sort(x.begin(), x.end());
                x.erase(std::remove(x.begin(), x.end(), 0), x.end());
                return x;
            };

            // 1. Build multiplication table & verify closure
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
            // 2. Verify generator equivalence: {h} ~ reps[phi[h]] over all c in Q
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
            // 3. Verify monoid associativity / congruence: reps[a]+{h} ~ reps[mult[a][phi[h]]] over all c in Q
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
            // 4. Verify full pair congruence: reps[a]+reps[b] ~ reps[mult[a][b]] over all c in Q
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

// 4. Dots-and-Boxes & Nimstring Graph Solver (Winning Ways Vol. 3 Ch. 16).
// Graph edges = strings (0..m-1); vertices (0..n-1) = coins/boxes.
// Edges with endpoint -1 connect to ground (only contribute degree 1 to the other endpoint).
struct NimstringSolver {
    int n_coins, m_edges;
    std::vector<std::pair<int, int>> edges;

    explicit NimstringSolver(int n_coins_) : n_coins(n_coins_), m_edges(0) {}

    void add_string(int u, int v = -1) {
        edges.push_back({u, v});
        ++m_edges;
    }

    // Long-Chain Control Rule (Berlekamp's theorem, WW Ch. 16):
    // For board with R*C boxes divided into regions containing C_long long chains (>= 3 boxes):
    // Total turns = Dots + Double-Crosses. Assuming no player makes early loony errors,
    // first player wins control of the final long chain when parity conditions match.
    // Specifically, computes optimal Dots-and-Boxes score difference (First - Second) and
    // Nimstring Normal-Play SG value via bitmask DP (supports m_edges <= 22).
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

        // Dots-and-Boxes: capture of >=1 coin grants immediate bonus turn to same player!
        auto dfs_diff = [&](auto &self, int taken_mask) -> int {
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

        // Nimstring: same move-continuation rule, last move wins (cannot move -> lose)
        std::vector<int> sg(1 << m_edges, -1);
        auto dfs_nimstring = [&](auto &self, int taken_mask) -> int {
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
                // In Nimstring, capturing grants same player another move (handled by looking for child winning states).
                // For pure Nimstring SG when viewed as impartial normal-play game:
                if (captured > 0) {
                    // Equivalent: can reach any terminal continuation state achievable in this chain turn!
                    int sub_g = self(self, nxt);
                    if (sub_g == 0) {
                        // Since current player keeps moving and forced into terminal win if all remaining taken?
                        // Wait: in Nimstring, capturing a coin keeps turn, so mover wins iff SOME continuation wins!
                        child_vals.push_back(0);
                    }
                    // More accurately: Nimstring allows passing through captured states directly; any state reachable when turn ends
                    child_vals.push_back(sub_g);
                } else {
                    child_vals.push_back(self(self, nxt));
                }
            }
            // Wait: if captured > 0 gives turn again, SG recursion above should branch over turn-ending transitions!
            // Recompute turn-ending transitions cleanly:
            std::set<int> turn_ends;
            auto expand = [&](auto &exp, int mask, bool moved) -> void {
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
            std::vector<int> s; for (int nxt : turn_ends) s.push_back(self(self, nxt));
            std::sort(s.begin(), s.end());
            s.erase(std::unique(s.begin(), s.end()), s.end());
            int mex = 0;
            for (int x : s) if (x == mex) ++mex; else if (x > mex) break;
            return sg[taken_mask] = mex;
        };

        return {dfs_diff(dfs_diff, 0), dfs_nimstring(dfs_nimstring, 0)};
    }
};

} // namespace cp
