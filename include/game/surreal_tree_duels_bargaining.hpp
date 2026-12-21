#pragma once
#include "general_sum_coalitional.hpp"
#include "lp_simplex.hpp"
#include "partizan_thermograph.hpp"
#include "zero_sum_complete.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <functional>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

// 超实数、树上博弈、决斗和议价。
namespace cp {

inline long long cutcake_value(long long h, long long w) {
    assert(h >= 1 && w >= 1);
    auto bit_floor_pow = [](long long x) -> int {
        int p = 0;
        while ((1ULL << (p + 1)) <= static_cast<unsigned long long>(x)) ++p;
        return p;
    };
    int k = bit_floor_pow(std::min(h, w));
    if (h <= w) return -((w >> k) - 1);
    return (h >> k) - 1;
}

struct SeatingCouplesSolver {
    PartizanArena arena;
    std::vector<int> LnL, LnR, RnL, RnR, free_n, Ln, Rn;

    void precompute(int max_n, bool lr_couples = false) {
        assert(max_n >= 0);
        LnL.assign(max_n + 1, arena.ZERO);
        LnR.assign(max_n + 1, arena.ZERO);
        RnL.assign(max_n + 1, arena.ZERO);
        RnR.assign(max_n + 1, arena.ZERO);
        free_n.assign(max_n + 1, arena.ZERO);
        Ln.assign(max_n + 1, arena.ZERO);
        Rn.assign(max_n + 1, arena.ZERO);

        auto seg = [&](char a, int len, char b) -> int {
            if (a != '-' && b != '-') {
                if (a == 'L' && b == 'L') return LnL[len];
                if (a == 'R' && b == 'R') return RnR[len];
                if (a == 'L' && b == 'R') return LnR[len];
                return RnL[len];
            }
            if (a == '-' && b == '-') return free_n[len];
            if (!lr_couples) {
                char known = (a != '-') ? a : b;
                return (known == 'L') ? Ln[len] : Rn[len];
            }
            if (b == '-') return (a == 'L') ? Ln[len] : Rn[len];
            return (b == 'R') ? Ln[len] : Rn[len];
        };

        auto compat = [&](int gap, char bound, char placed_end) -> bool {
            if (gap > 0 || bound == '-') return true;
            return lr_couples ? (bound == placed_end) : (bound != placed_end);
        };

        auto build = [&](int n, char b1, char b2) -> int {
            char l_end1 = 'L', l_end2 = lr_couples ? 'R' : 'L';
            char r_end1 = 'R', r_end2 = lr_couples ? 'L' : 'R';
            std::vector<int> l_opts, r_opts;
            for (int i = 0; i <= n - 2; ++i) {
                int j = n - 2 - i;
                if (compat(i, b1, l_end1) && compat(j, b2, l_end2)) {
                    l_opts.push_back(arena.add(seg(b1, i, l_end1), seg(l_end2, j, b2)));
                }
                if (compat(i, b1, r_end1) && compat(j, b2, r_end2)) {
                    r_opts.push_back(arena.add(seg(b1, i, r_end1), seg(r_end2, j, b2)));
                }
            }
            return arena.make_canonical(std::move(l_opts), std::move(r_opts));
        };

        for (int n = 2; n <= max_n; ++n) {
            LnL[n] = build(n, 'L', 'L');
            LnR[n] = build(n, 'L', 'R');
            RnL[n] = lr_couples ? build(n, 'R', 'L') : LnR[n];
            RnR[n] = build(n, 'R', 'R');
            Ln[n] = build(n, 'L', '-');
            Rn[n] = build(n, 'R', '-');
            free_n[n] = build(n, '-', '-');
        }
    }
};

struct DyadicSparseVal {
    long long int_part = 0;
    long long offset = 0;
    std::set<long long> pos_bits;
    std::set<long long> neg_bits;

    void add_power(bool positive, long long true_exp) {
        assert(true_exp < 0);
        auto insert_carry = [&](std::set<long long> &same,
                                std::set<long long> &opp,
                                int int_delta,
                                long long cur_true) {
            while (cur_true < 0) {
                long long raw = cur_true - offset;
                if (auto it_opp = opp.find(raw); it_opp != opp.end()) {
                    opp.erase(it_opp);
                    return;
                }
                if (auto it_s = same.find(raw); it_s != same.end()) {
                    same.erase(it_s);
                    ++cur_true;
                } else {
                    same.insert(raw);
                    return;
                }
            }
            int_part += int_delta;
        };
        if (positive) insert_carry(pos_bits, neg_bits, +1, true_exp);
        else insert_carry(neg_bits, pos_bits, -1, true_exp);
    }

    int frac_sign() const {
        if (pos_bits.empty() && neg_bits.empty()) return 0;
        if (neg_bits.empty()) return +1;
        if (pos_bits.empty()) return -1;
        long long mp = *pos_bits.rbegin();
        long long mn = *neg_bits.rbegin();
        return (mp > mn) ? +1 : -1;
    }

    int sign() const {
        int fs = frac_sign();
        if (int_part > 0) return +1;
        if (int_part < -1) return -1;
        if (int_part == -1) return -1;
        return fs;
    }

    long long ceil_neg() const {
        assert(sign() < 0);
        int fs = frac_sign();
        return (fs >= 0) ? (-int_part) : (-int_part + 1);
    }

    void negate_inplace() {
        int_part = -int_part;
        pos_bits.swap(neg_bits);
    }

    void add_consume(DyadicSparseVal &&other) {
        if (pos_bits.size() + neg_bits.size() < other.pos_bits.size() + other.neg_bits.size()) {
            std::swap(*this, other);
        }
        int_part += other.int_part;
        for (long long raw : other.pos_bits) add_power(true, raw + other.offset);
        for (long long raw : other.neg_bits) add_power(false, raw + other.offset);
    }

    void apply_blue_edge() {
        if (sign() >= 0) {
            int_part += 1;
            return;
        }
        long long k = ceil_neg();
        assert(k >= 1);
        int fs = frac_sign();
        offset -= k;
        if (fs >= 0) {
            // x = -k + F (0 <= F < 1) => f_L(x) = 2^-k + F * 2^-k
            int_part = 0;
            add_power(true, -k);
        } else {
            // x = -(k-1) + F (-1 < F < 0) => f_L(x) = 2^-(k-1) + F * 2^-k
            if (k == 1) {
                int_part = 1;
            } else {
                int_part = 0;
                add_power(true, -(k - 1));
            }
        }
    }

    void apply_red_edge() {
        negate_inplace();
        apply_blue_edge();
        negate_inplace();
    }

    double to_approx_double() const {
        double v = static_cast<double>(int_part);
        int cnt = 0;
        for (auto it = pos_bits.rbegin(); it != pos_bits.rend() && cnt < 60; ++it, ++cnt) {
            long long te = *it + offset;
            if (te >= -60) v += std::ldexp(1.0, static_cast<int>(te));
        }
        cnt = 0;
        for (auto it = neg_bits.rbegin(); it != neg_bits.rend() && cnt < 60; ++it, ++cnt) {
            long long te = *it + offset;
            if (te >= -60) v -= std::ldexp(1.0, static_cast<int>(te));
        }
        return v;
    }
};

struct BlueRedTreeHackenbush {
    int n = 0;
    std::vector<std::vector<std::pair<int, char>>> adj;

    explicit BlueRedTreeHackenbush(int n_) : n(n_), adj(n_) { assert(n > 0); }

    void add_edge(int u, int v, char color) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        assert(color == 'L' || color == 'B' || color == 'R');
        char norm = (color == 'L' || color == 'B') ? 'L' : 'R';
        adj[u].push_back({v, norm});
        adj[v].push_back({u, norm});
    }

    // 先广搜，再逆序累加，避免长链导致递归栈溢出。
    DyadicSparseVal evaluate(int ground = 0) const {
        std::vector<int> parent(n, -1);
        std::vector<char> pcol(n, 0);
        std::vector<int> order; order.reserve(n);
        std::queue<int> q;
        parent[ground] = ground;
        q.push(ground);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (auto [v, col] : adj[u]) if (parent[v] == -1) {
                parent[v] = u;
                pcol[v] = col;
                q.push(v);
            }
        }
        std::vector<DyadicSparseVal> dp(n);
        for (int i = static_cast<int>(order.size()) - 1; i >= 1; --i) {
            int u = order[i];
            if (pcol[u] == 'L') dp[u].apply_blue_edge();
            else dp[u].apply_red_edge();
            dp[parent[u]].add_consume(std::move(dp[u]));
        }
        return std::move(dp[ground]);
    }
};

struct OrdinalBracketHackenbush {
    struct Value {
        long long omega_num = 0;
        long long omega_den = 1;
        __int128 c_num = 0;
        __int128 c_den = 1;
        __int128 eps_num = 0;
        __int128 eps_den = 1;

        static __int128 gcd128(__int128 a, __int128 b) {
            if (a < 0) a = -a;
            if (b < 0) b = -b;
            while (b != 0) {
                __int128 t = a % b;
                a = b;
                b = t;
            }
            return a;
        }

        static void add_frac(__int128 &an, __int128 &ad, __int128 bn, __int128 bd) {
            if (bn == 0) return;
            __int128 g1 = gcd128(ad, bd);
            __int128 ad_r = ad / g1, bd_r = bd / g1;
            __int128 num = an * bd_r + bn * ad_r;
            __int128 den = ad_r * bd_r * g1;
            if (den < 0) { num = -num; den = -den; }
            if (num == 0) { an = 0; ad = 1; return; }
            __int128 g = gcd128(num, den);
            an = num / g;
            ad = den / g;
        }

        Value &operator+=(const Value &o) {
            omega_num += o.omega_num;
            add_frac(c_num, c_den, o.c_num, o.c_den);
            add_frac(eps_num, eps_den, o.eps_num, o.eps_den);
            return *this;
        }

        int outcome() const {
            if (omega_num != 0) return (omega_num > 0) ? 1 : -1;
            if (c_num != 0) return (c_num > 0) ? 1 : -1;
            if (eps_num != 0) return (eps_num > 0) ? 1 : -1;
            return 0;
        }
    };

    struct BigFrac {
        static constexpr uint32_t BASE = 1000000000U;
        using UInt = std::vector<uint32_t>;

        static void trim(UInt &a) {
            while (!a.empty() && a.back() == 0) a.pop_back();
        }
        static UInt from_u128(__int128 v) {
            if (v < 0) v = -v;
            UInt r;
            while (v > 0) {
                r.push_back(static_cast<uint32_t>(v % BASE));
                v /= BASE;
            }
            return r;
        }
        static int cmp_abs(const UInt &a, const UInt &b) {
            if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
            for (size_t i = a.size(); i-- > 0;) if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
            return 0;
        }
        static UInt add_abs(const UInt &a, const UInt &b) {
            UInt r(std::max(a.size(), b.size()), 0);
            uint64_t c = 0;
            for (size_t i = 0; i < r.size(); ++i) {
                uint64_t s = c + (i < a.size() ? a[i] : 0ULL) + (i < b.size() ? b[i] : 0ULL);
                r[i] = static_cast<uint32_t>(s % BASE);
                c = s / BASE;
            }
            if (c) r.push_back(static_cast<uint32_t>(c));
            return r;
        }
        static UInt sub_abs(const UInt &a, const UInt &b) {
            UInt r(a.size(), 0);
            int64_t brw = 0;
            for (size_t i = 0; i < a.size(); ++i) {
                int64_t d = static_cast<int64_t>(a[i]) - (i < b.size() ? static_cast<int64_t>(b[i]) : 0LL) - brw;
                if (d < 0) { d += BASE; brw = 1; } else brw = 0;
                r[i] = static_cast<uint32_t>(d);
            }
            trim(r);
            return r;
        }
        static UInt mul_abs(const UInt &a, const UInt &b) {
            if (a.empty() || b.empty()) return {};
            UInt r(a.size() + b.size(), 0);
            for (size_t i = 0; i < a.size(); ++i) {
                uint64_t c = 0;
                for (size_t j = 0; j < b.size(); ++j) {
                    uint64_t cur = r[i + j] + static_cast<uint64_t>(a[i]) * b[j] + c;
                    r[i + j] = static_cast<uint32_t>(cur % BASE);
                    c = cur / BASE;
                }
                if (c) r[i + b.size()] += static_cast<uint32_t>(c);
            }
            trim(r);
            return r;
        }
        int sign = 0;
        UInt num, den{1};

        void add(__int128 bn, __int128 bd) {
            if (bn == 0) return;
            int bs = (bn < 0) ? -1 : 1;
            if (bd < 0) { bs = -bs; bd = -bd; }
            UInt bnu = from_u128(bn), bdu = from_u128(bd);
            if (sign == 0) {
                sign = bs; num = std::move(bnu); den = std::move(bdu);
                return;
            }
            UInt t1 = mul_abs(num, bdu);
            UInt t2 = mul_abs(bnu, den);
            den = mul_abs(den, bdu);
            if (sign == bs) {
                num = add_abs(t1, t2);
            } else {
                int c = cmp_abs(t1, t2);
                if (c == 0) { sign = 0; num.clear(); den = {1}; }
                else if (c > 0) { num = sub_abs(t1, t2); }
                else { sign = bs; num = sub_abs(t2, t1); }
            }
        }
    };

    // 同色的无限前缀对应正或负的 ω，再加上有限后缀。
    static Value evaluate_string(const std::string &s, char l_ch = 'L', char r_ch = 'R') {
        Value res;
        auto sgn = [&](char ch) -> int {
            if (ch == l_ch) return +1;
            assert(ch == r_ch);
            return -1;
        };

        auto lp = s.find('(');
        if (lp == std::string::npos) {
            if (s.empty()) return res;
            int s0 = sgn(s[0]);
            size_t k = 0;
            while (k < s.size() && sgn(s[k]) == s0) ++k;
            if (k == s.size()) {
                res.c_num = static_cast<__int128>(s0) * static_cast<__int128>(k);
                return res;
            }
            res.c_num = static_cast<__int128>(s0) * static_cast<__int128>(k - 1) * 2 + s0;
            res.c_den = 2;
            __int128 den = 4;
            for (size_t i = k + 1; i < s.size(); ++i) {
                Value::add_frac(res.c_num, res.c_den, sgn(s[i]), den);
                den *= 2;
            }
            return res;
        }

        auto rp = s.find(')', lp + 1);
        assert(rp != std::string::npos && rp > lp + 1);
        std::string u = s.substr(0, lp);
        std::string v = s.substr(lp + 1, rp - lp - 1);
        std::string w = s.substr(rp + 1);

        std::string uv = u + v;
        int first_s = sgn(uv[0]);
        bool all_same = true;
        for (char ch : uv) if (sgn(ch) != first_s) { all_same = false; break; }
        if (all_same) {
            res.omega_num = first_s;
            Value tail = evaluate_string(w, l_ch, r_ch);
            res.c_num = tail.c_num;
            res.c_den = tail.c_den;
            return res;
        }

        int s0 = sgn(uv[0]);
        size_t sw_idx = 0;
        while (sw_idx < uv.size() && sgn(uv[sw_idx]) == s0) ++sw_idx;
        assert(sw_idx < uv.size());

        size_t base_len = std::max(u.size(), sw_idx + 1);
        std::string finite_head = u;
        while (finite_head.size() < base_len) finite_head += v;
        Value head_val = evaluate_string(finite_head, l_ch, r_ch);
        res.c_num = head_val.c_num;
        res.c_den = head_val.c_den;

        size_t L = v.size();
        size_t rot = (finite_head.size() - u.size()) % L;
        std::string v_rot = v.substr(rot) + v.substr(0, rot);

        int shift0 = static_cast<int>(finite_head.size() - sw_idx + 1);
        __int128 sum_v = 0;
        for (size_t i = 0; i < L; ++i) sum_v = sum_v * 2 + sgn(v_rot[i]);
        assert(shift0 >= 2 && L <= 50 && shift0 + static_cast<int>(L) <= 110);
        __int128 geom_den = ((__int128(1) << L) - 1) << (shift0 - 1);
        Value::add_frac(res.c_num, res.c_den, sum_v, geom_den);

        if (!w.empty()) {
            assert(w.size() <= 100);
            __int128 w_num = 0;
            __int128 w_den = __int128(1) << static_cast<int>(w.size());
            for (char ch : w) w_num = w_num * 2 + sgn(ch);
            __int128 g = Value::gcd128(w_num, w_den);
            res.eps_num = w_num / g;
            res.eps_den = w_den / g;
        }
        return res;
    }

    static int solve_sum(const std::vector<std::string> &strings, char l_ch = 'L', char r_ch = 'R') {
        long long omega_sum = 0;
        BigFrac c_sum, eps_sum;
        for (const auto &s : strings) {
            Value v = evaluate_string(s, l_ch, r_ch);
            omega_sum += v.omega_num;
            c_sum.add(v.c_num, v.c_den);
            eps_sum.add(v.eps_num, v.eps_den);
        }
        if (omega_sum != 0) return (omega_sum > 0) ? 1 : -1;
        if (c_sum.sign != 0) return c_sum.sign;
        return eps_sum.sign;
    }
};

struct DuelSolution {
    double optimal_time = 0.5;
    double value = 0.0;
};

template <class Func1, class Func2>
inline DuelSolution ferguson_noisy_duel(Func1 p1, Func2 p2) {
    double lo = 0.0, hi = 1.0;
    for (int it = 0; it < 80; ++it) {
        double mid = 0.5 * (lo + hi);
        if (p1(mid) + p2(mid) < 1.0) lo = mid;
        else hi = mid;
    }
    double t = 0.5 * (lo + hi);
    return {t, 2.0 * p1(t) - 1.0};
}

inline MatrixGameSolution ferguson_silent_duel_discretized(
    int n_grid, std::function<double(double)> p1, std::function<double(double)> p2) {
    assert(n_grid >= 2);
    std::vector<std::vector<double>> A(n_grid, std::vector<double>(n_grid, 0.0));
    for (int i = 0; i < n_grid; ++i) {
        double ti = static_cast<double>(i) / (n_grid - 1);
        double a = p1(ti);
        for (int j = 0; j < n_grid; ++j) {
            double tj = static_cast<double>(j) / (n_grid - 1);
            double b = p2(tj);
            if (i < j) {
                A[i][j] = a - (1.0 - a) * b;
            } else if (i > j) {
                A[i][j] = -b + (1.0 - b) * a;
            } else {
                A[i][j] = a - b;
            }
        }
    }
    return solve_matrix_game_full(A);
}

struct BlottoSolution {
    double value = 0.0;
    std::vector<std::vector<int>> p1_allocs, p2_allocs;
    std::vector<double> p, q;
};

inline BlottoSolution colonel_blotto_solve(int s1, int s2, const std::vector<double> &field_weights) {
    int B = static_cast<int>(field_weights.size());
    assert(B >= 1 && s1 >= 0 && s2 >= 0);
    auto gen_allocs = [&](int S) {
        std::vector<std::vector<int>> out;
        std::vector<int> cur(B, 0);
        auto dfs = [&](this auto &&self, int idx, int rem) -> void {
            if (idx == B - 1) {
                cur[idx] = rem;
                out.push_back(cur);
                return;
            }
            for (int x = 0; x <= rem; ++x) {
                cur[idx] = x;
                self(idx + 1, rem - x);
            }
        };
        dfs(0, S);
        return out;
    };
    auto a1 = gen_allocs(s1), a2 = gen_allocs(s2);
    int m = static_cast<int>(a1.size()), n = static_cast<int>(a2.size());
    std::vector<std::vector<double>> M(m, std::vector<double>(n, 0.0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            double sc = 0.0;
            for (int k = 0; k < B; ++k) {
                if (a1[i][k] > a2[j][k]) sc += field_weights[k];
                else if (a1[i][k] < a2[j][k]) sc -= field_weights[k];
            }
            M[i][j] = sc;
        }
    }
    auto sol = solve_matrix_game_full(M);
    return {sol.value, std::move(a1), std::move(a2), std::move(sol.p), std::move(sol.q)};
}

struct CorrelatedEquilibrium {
    std::vector<std::vector<double>> z;
    double payoff_p1 = 0.0;
    double payoff_p2 = 0.0;
};

inline CorrelatedEquilibrium solve_correlated_equilibrium(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B,
    double w1 = 1.0,
    double w2 = 1.0) {
    int m = static_cast<int>(A.size()), n = static_cast<int>(A[0].size());
    assert(m > 0 && n > 0 && static_cast<int>(B.size()) == m);
    int V = m * n; // z_{i*n + j} >= 0

    LinearProgram lp(V);
    lp.add_constraint(std::vector<double>(V, 1.0), LinearProgram::Sense::EQ, 1.0);
    for (int i = 0; i < m; ++i) {
        for (int ip = 0; ip < m; ++ip) if (i != ip) {
            std::vector<double> r(V, 0.0);
            for (int j = 0; j < n; ++j) r[i * n + j] = A[i][j] - A[ip][j];
            lp.add_constraint(std::move(r), LinearProgram::Sense::GE, 0.0);
        }
    }
    for (int j = 0; j < n; ++j) {
        for (int jp = 0; jp < n; ++jp) if (j != jp) {
            std::vector<double> r(V, 0.0);
            for (int i = 0; i < m; ++i) r[i * n + j] = B[i][j] - B[i][jp];
            lp.add_constraint(std::move(r), LinearProgram::Sense::GE, 0.0);
        }
    }

    std::vector<double> obj(V, 0.0);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) obj[i * n + j] = w1 * A[i][j] + w2 * B[i][j];

    auto res = lp.solve(obj, /* 求最大值 */true);
    CorrelatedEquilibrium ce;
    ce.z.assign(m, std::vector<double>(n, 0.0));
    std::vector<double> sol_v = std::move(res.x);
    double tot = std::ranges::fold_left(sol_v, 0.0, std::plus<>{});
    if (tot > 1e-12) for (double &v : sol_v) v /= tot;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            ce.z[i][j] = sol_v[i * n + j];
            ce.payoff_p1 += ce.z[i][j] * A[i][j];
            ce.payoff_p2 += ce.z[i][j] * B[i][j];
        }
    }
    return ce;
}

inline std::pair<double, double> nash_bargaining_solution(
    const std::vector<std::pair<double, double>> &pts,
    std::pair<double, double> threat,
    double alpha = 0.5) {
    assert(!pts.empty() && alpha >= 0.0 && alpha <= 1.0);
    std::vector<std::pair<double, double>> f = pts;
    std::ranges::sort(f, [](auto &a, auto &b) {
        return a.first != b.first ? a.first < b.first : a.second > b.second;
    });
    std::vector<std::pair<double, double>> pareto;
    auto cross = [](auto o, auto a, auto b) {
        return (a.first - o.first) * (b.second - o.second) -
               (a.second - o.second) * (b.first - o.first);
    };
    for (auto &p : f) {
        while (!pareto.empty() && pareto.back().second <= p.second) pareto.pop_back();
        while (pareto.size() >= 2 && cross(pareto[pareto.size() - 2], pareto.back(), p) >= 0.0) {
            pareto.pop_back();
        }
        pareto.push_back(p);
    }

    auto score = [&](std::pair<double, double> p) {
        double dx = p.first - threat.first, dy = p.second - threat.second;
        if (dx < -1e-12 || dy < -1e-12) return -1e100;
        dx = std::max(0.0, dx);
        dy = std::max(0.0, dy);
        return alpha * std::log(dx + 1e-30) + (1.0 - alpha) * std::log(dy + 1e-30);
    };

    std::pair<double, double> best = threat;
    double best_sc = -1e100;
    for (auto &p : pareto) {
        double sc = score(p);
        if (sc > best_sc) { best_sc = sc; best = p; }
    }
    for (size_t i = 0; i + 1 < pareto.size(); ++i) {
        auto A = pareto[i], B = pareto[i + 1];
        double lo = 0.0, hi = 1.0;
        for (int it = 0; it < 70; ++it) {
            double t1 = (2.0 * lo + hi) / 3.0;
            double t2 = (lo + 2.0 * hi) / 3.0;
            std::pair<double, double> p1{A.first + t1 * (B.first - A.first),
                                         A.second + t1 * (B.second - A.second)};
            std::pair<double, double> p2{A.first + t2 * (B.first - A.first),
                                         A.second + t2 * (B.second - A.second)};
            if (score(p1) < score(p2)) lo = t1;
            else hi = t2;
        }
        double tm = 0.5 * (lo + hi);
        std::pair<double, double> pm{A.first + tm * (B.first - A.first),
                                     A.second + tm * (B.second - A.second)};
        double sc = score(pm);
        if (sc > best_sc) { best_sc = sc; best = pm; }
    }
    return best;
}

inline std::pair<double, double> rubinstein_bargaining(double delta1, double delta2) {
    assert(delta1 >= 0.0 && delta1 < 1.0 && delta2 >= 0.0 && delta2 < 1.0);
    double s1 = (1.0 - delta2) / (1.0 - delta1 * delta2);
    return {s1, 1.0 - s1};
}

// 纳什均衡要求对任意 q 都满足 pᵀAp ≥ qᵀAp。
inline bool is_evolutionary_stable(const std::vector<std::vector<double>> &A,
                                   const std::vector<double> &p,
                                   double tol = 1e-8) {
    int n = static_cast<int>(A.size());
    assert(n > 0 && static_cast<int>(p.size()) == n);
    std::vector<double> Ap(n, 0.0);
    double pAp = 0.0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) Ap[i] += A[i][j] * p[j];
        pAp += p[i] * Ap[i];
    }
    std::vector<int> br_indices;
    for (int i = 0; i < n; ++i) {
        if (Ap[i] > pAp + tol) return false;
        if (Ap[i] >= pAp - tol) br_indices.push_back(i);
    }
    for (int i : br_indices) {
        if (std::abs(p[i] - 1.0) <= tol && static_cast<int>(br_indices.size()) == 1) return true;
        std::vector<double> q(n, 0.0); q[i] = 1.0;
        bool same = true;
        for (int k = 0; k < n; ++k) if (std::abs(q[k] - p[k]) > 1e-6) same = false;
        if (same) continue;
        double pAq = 0.0;
        for (int k = 0; k < n; ++k) pAq += p[k] * A[k][i];
        if (pAq <= A[i][i] + tol) return false;
    }
    if (br_indices.size() >= 2) {
        int r = br_indices[0];
        int k = static_cast<int>(br_indices.size()) - 1;
        std::vector<std::vector<double>> L(k, std::vector<double>(k, 0.0));
        auto sym = [&](int i, int j) { return 0.5 * (A[i][j] + A[j][i]); };
        for (int a = 0; a < k; ++a) {
            int ia = br_indices[a + 1];
            for (int b = 0; b <= a; ++b) {
                int ib = br_indices[b + 1];
                double val = -(sym(ia, ib) - sym(ia, r) - sym(r, ib) + sym(r, r));
                for (int c = 0; c < b; ++c) val -= L[a][c] * L[b][c];
                if (a == b) {
                    if (val <= tol) return false;
                    L[a][a] = std::sqrt(val);
                } else {
                    L[a][b] = val / L[b][b];
                }
            }
        }
    }
    return true;
}

struct VotingPowerIndices {
    std::vector<double> shapley_shubik;
    std::vector<double> banzhaf;
};

inline VotingPowerIndices weighted_voting_power_indices(int quota, const std::vector<int> &weights) {
    int n = static_cast<int>(weights.size());
    assert(n > 0 && quota >= 1);
    int tot_w = std::ranges::fold_left(weights, 0, std::plus<>{});
    int max_w = std::min(quota - 1, tot_w);

    std::vector<double> fact(n + 1, 1.0); for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;

    std::vector<double> ss(n, 0.0), bz_raw(n, 0.0);
    for (int skip = 0; skip < n; ++skip) {
        int wi = weights[skip];
        std::vector<std::vector<double>> dp(n, std::vector<double>(max_w + 1, 0.0));
        dp[0][0] = 1.0;
        for (int idx = 0; idx < n; ++idx) if (idx != skip) {
            int wv = weights[idx];
            if (wv > max_w) continue;
            for (int c = n - 1; c >= 1; --c) {
                for (int w = max_w; w >= wv; --w) dp[c][w] += dp[c - 1][w - wv];
            }
        }
        for (int c = 0; c <= n - 1; ++c) {
            double coef = fact[c] * fact[n - 1 - c] / fact[n];
            int lo_w = std::max(0, quota - wi);
            for (int w = lo_w; w <= max_w; ++w) {
                ss[skip] += dp[c][w] * coef;
                bz_raw[skip] += dp[c][w];
            }
        }
    }
    double bz_sum = std::ranges::fold_left(bz_raw, 0.0, std::plus<>{});
    std::vector<double> bz(n, 0.0);
    if (bz_sum > 0.0) for (int i = 0; i < n; ++i) bz[i] = bz_raw[i] / bz_sum;
    return {std::move(ss), std::move(bz)};
}

inline std::vector<int> top_trading_cycles(const std::vector<std::vector<int>> &prefs) {
    int n = static_cast<int>(prefs.size());
    std::vector<int> ptr(n, 0), owner_alive(n, 1), house_alive(n, 1), assign(n, -1);
    int rem = n;
    while (rem > 0) {
        std::vector<int> next_agent(n, -1);
        for (int i = 0; i < n; ++i) if (owner_alive[i]) {
            while (!house_alive[prefs[i][ptr[i]]]) ++ptr[i];
            next_agent[i] = prefs[i][ptr[i]];
        }
        std::vector<int> state(n, 0);
        for (int start = 0; start < n; ++start) if (owner_alive[start] && state[start] == 0) {
            int u = start;
            std::vector<int> path;
            while (state[u] == 0) {
                state[u] = 1;
                path.push_back(u);
                u = next_agent[u];
            }
            if (state[u] == 1) {
                auto it = std::ranges::find(path, u);
                for (auto cur = it; cur != path.end(); ++cur) {
                    int agent = *cur;
                    assign[agent] = next_agent[agent];
                    owner_alive[agent] = 0;
                    house_alive[assign[agent]] = 0;
                    --rem;
                }
            }
            for (int x : path) state[x] = 2;
        }
    }
    return assign;
}

inline std::vector<int> gale_shapley_stable_matching(
    const std::vector<std::vector<int>> &proposer_prefs,
    const std::vector<std::vector<int>> &receiver_prefs) {
    int n = static_cast<int>(proposer_prefs.size());
    std::vector<std::vector<int>> rank(n, std::vector<int>(n, n));
    for (int r = 0; r < n; ++r) {
        for (int idx = 0; idx < n; ++idx) rank[r][receiver_prefs[r][idx]] = idx;
    }
    std::vector<int> prop_ptr(n, 0), match_r(n, -1), match_p(n, -1);
    std::queue<int> free_p;
    for (int p = 0; p < n; ++p) free_p.push(p);
    while (!free_p.empty()) {
        int p = free_p.front();
        free_p.pop();
        int r = proposer_prefs[p][prop_ptr[p]++];
        if (match_r[r] == -1) {
            match_r[r] = p;
            match_p[p] = r;
        } else if (rank[r][p] < rank[r][match_r[r]]) {
            int old_p = match_r[r];
            match_p[old_p] = -1;
            free_p.push(old_p);
            match_r[r] = p;
            match_p[p] = r;
        } else {
            free_p.push(p);
        }
    }
    return match_p;
}

struct RichmanBiddingGame {
    enum class Term { NONE, LEFT_WIN, RIGHT_WIN };
    int n = 0;
    std::vector<Term> term;
    std::vector<std::vector<int>> L_adj, R_adj;

    explicit RichmanBiddingGame(int n_) : n(n_), term(n_, Term::NONE), L_adj(n_), R_adj(n_) {}

    void set_terminal(int u, bool left_wins) {
        term[u] = left_wins ? Term::LEFT_WIN : Term::RIGHT_WIN;
    }

    void add_edge_both(int u, int v) {
        L_adj[u].push_back(v);
        R_adj[u].push_back(v);
    }

    void add_partizan_edge(int u, int v, bool is_left) {
        if (is_left) L_adj[u].push_back(v);
        else R_adj[u].push_back(v);
    }

    std::vector<double> solve(int max_iter = 2000, double tol = 1e-11) const {
        std::vector<double> r(n, 0.5);
        for (int u = 0; u < n; ++u) {
            if (term[u] == Term::LEFT_WIN) r[u] = 0.0;
            else if (term[u] == Term::RIGHT_WIN) r[u] = 1.0;
        }
        for (int it = 0; it < max_iter; ++it) {
            double max_diff = 0.0;
            std::vector<double> nr = r;
            for (int u = 0; u < n; ++u) if (term[u] == Term::NONE) {
                double mn = L_adj[u].empty() ? 1.0 : 1e9;
                for (int v : L_adj[u]) mn = std::min(mn, r[v]);
                double mx = R_adj[u].empty() ? 0.0 : -1e9;
                for (int v : R_adj[u]) mx = std::max(mx, r[v]);
                double val = 0.5 * (mn + mx);
                max_diff = std::max(max_diff, std::abs(val - r[u]));
                nr[u] = val;
            }
            r.swap(nr);
            if (max_diff < tol) break;
        }
        return r;
    }
};

inline double penney_win_prob(const std::string &A, const std::string &B) {
    assert(!A.empty() && !B.empty() && A != B);
    if (B.find(A) != std::string::npos) return 0.0;
    if (A.find(B) != std::string::npos) return 1.0;
    auto corr = [](const std::string &X, const std::string &Y) -> double {
        double sum = 0.0;
        int lx = static_cast<int>(X.size()), ly = static_cast<int>(Y.size());
        int lim = std::min(lx, ly);
        for (int m = 1; m <= lim; ++m) if (X.compare(lx - m, m, Y, 0, m) == 0) sum += std::ldexp(1.0, m);
        return sum;
    };
    double cAA = corr(A, A), cBB = corr(B, B);
    double cAB = corr(A, B), cBA = corr(B, A);
    return (cAA - cAB) / (cAA + cBB - cAB - cBA);
}

inline std::string penney_optimal_counter(const std::string &A) {
    assert(A.size() >= 3);
    char flip = (A[1] == 'H') ? 'T' : 'H';
    return std::string(1, flip) + A.substr(0, A.size() - 1);
}

inline double conway_soldiers_potential(const std::vector<std::pair<int, int>> &pegs, int target_row = 5) {
    const double phi_inv = (std::sqrt(5.0) - 1.0) * 0.5;
    double tot = 0.0;
    for (auto [x, y] : pegs) {
        int dy = std::max(0, target_row - y);
        int dx = std::abs(x);
        tot += std::pow(phi_inv, dx + dy);
    }
    return tot;
}

}
