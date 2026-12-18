#pragma once
#include "general_sum_coalitional.hpp"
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
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace cpgame {

// -----------------------------------------------------------------------------
// 1. Cutcake O(1) Formula & Seating Couples (Du 2018 + Winning Ways Ch. 2)
// -----------------------------------------------------------------------------

/// O(1) Conway exact integer value for h x w Cutcake:
/// Left (Alice) slices horizontally into h1 + h2 = h; Right (Bob) slices vertically
/// into w1 + w2 = w; 1x1 has value 0. Handles coordinates up to 10^18.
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

/// Exact Partizan values for 2-cell Strip Col / Seating Couples (Du 2018 p.16-17 + gameTheory4.pdf p.33-34):
/// Given segments of `n` empty seats bounded on both sides by `'L'`, `'R'`, or free edge `'-'`:
///  - `lr_couples == false` (Du 2018 p.17 2-cell Col `LL`/`RR`, matching `R5R = {R3L+L0R, R2L+L1R | R1R+R2R} = 1/2`):
///    Left places `LL`, Right places `RR`, forbidding identical symbols adjacent (`b != me`).
///  - `lr_couples == true` (Winning Ways / gameTheory4.pdf p.33-34 Seating Couples):
///    Left places `LR`, Right places `RL`; same symbols may sit adjacent while opposite external symbols
///    (`L` next to `R`) are forbidden (`b == '-' || b == me`).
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
            // Under reflect + swap(L<->R), '-'..R == L..'-' and '-'..L == R..'-'.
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

// -----------------------------------------------------------------------------
// 2. O(N log^2 N) Blue-Red Hackenbush Tree Solver (Conway / Berlekamp / Du 2018)
// -----------------------------------------------------------------------------

/// Exact dyadic-rational structure `x = integer_part + sum_{pos} 2^(b+off) - sum_{neg} 2^(b+off)`
/// supporting O(1) lazy bit-shift and O(|small| log N) amortized binary carry merging
/// without 64-bit denominator overflow, allowing Blue-Red Hackenbush trees up to 10^5 nodes.
struct DyadicSparseVal {
    long long int_part = 0;
    long long offset = 0; // true exponent = stored_exp + offset (always < 0)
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

    /// Returns -1 if x < 0, 0 if x == 0, +1 if x > 0.
    int sign() const {
        int fs = frac_sign();
        if (int_part > 0) return +1;
        if (int_part < -1) return -1;
        if (int_part == -1) return -1; // -1 + F < 0 always since F < 1
        return fs;                     // int_part == 0
    }

    /// Returns ceiling(-x) when x < 0.
    long long ceil_neg() const {
        assert(sign() < 0);
        int fs = frac_sign();
        return (fs >= 0) ? (-int_part) : (-int_part + 1);
    }

    void negate_inplace() {
        int_part = -int_part;
        pos_bits.swap(neg_bits);
    }

    /// Small-to-large merge `this += other` (consumes `other`).
    void add_consume(DyadicSparseVal &&other) {
        if (pos_bits.size() + neg_bits.size() < other.pos_bits.size() + other.neg_bits.size()) {
            std::swap(*this, other);
        }
        int_part += other.int_part;
        for (long long raw : other.pos_bits) add_power(true, raw + other.offset);
        for (long long raw : other.neg_bits) add_power(false, raw + other.offset);
    }

    /// Prepends a Blue edge (`L`) below current subtree: x -> f_L(x).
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

    /// Prepends a Red edge (`R`) below current subtree: x -> -f_L(-x).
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

/// Solves an N-vertex grounded Blue-Red Hackenbush tree (`root = ground`) in
/// O(N log^2 N) total time using Colon Principle + Small-to-Large Lazy Shifts.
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

    /// Returns exact sparse surreal value (Left wins if >0, Right wins if <0, 2nd wins if ==0)
    /// using iterative BFS + reverse-order accumulation (O(1) stack depth for N = 10^5 paths).
    DyadicSparseVal evaluate(int ground = 0) const {
        std::vector<int> parent(n, -1);
        std::vector<char> pcol(n, 0);
        std::vector<int> order;
        order.reserve(n);
        std::queue<int> q;
        parent[ground] = ground;
        q.push(ground);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (auto [v, col] : adj[u]) {
                if (parent[v] == -1) {
                    parent[v] = u;
                    pcol[v] = col;
                    q.push(v);
                }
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

// -----------------------------------------------------------------------------
// 3. Ordinal Bracketed 01-String Hackenbush (Du 2018 p.28-29, omega / const / 1/omega)
// -----------------------------------------------------------------------------

/// Evaluates finite sums of parenthesized repeating binary Hackenbush strings
/// (e.g. `u(v)w`, where characters `l_ch` favor Left and `r_ch` favor Right):
/// Computes exact `(omega_coeff, const_rational, inv_omega_sign)` sum!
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

        /// Returns +1 (Left wins), -1 (Right wins), or 0 (Second player wins).
        int outcome() const {
            if (omega_num != 0) return (omega_num > 0) ? 1 : -1;
            if (c_num != 0) return (c_num > 0) ? 1 : -1;
            if (eps_num != 0) return (eps_num > 0) ? 1 : -1;
            return 0;
        }
    };

    /// Unsigned big integer (base 10^9) so multi-string rational sums never overflow even at L=50.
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
            for (size_t i = a.size(); i-- > 0;) {
                if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
            }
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
        static UInt sub_abs(const UInt &a, const UInt &b) { // requires a >= b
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

    /// Evaluates single bracketed string `s` (e.g. `"11(10)01"`, default l_ch='L'/'1', r_ch='R'/'0'
    /// configurable). By Du 2018: an all-same infinite prefix produces +/-omega + tail(w);
    /// otherwise `v` yields a geometric binary series and `w` contributes an O(1/omega) tail.
    static Value evaluate_string(const std::string &s, char l_ch = 'L', char r_ch = 'R') {
        Value res;
        auto sgn = [&](char ch) -> int {
            if (ch == l_ch) return +1;
            assert(ch == r_ch);
            return -1;
        };

        auto lp = s.find('(');
        if (lp == std::string::npos) {
            // Finite string: exact Berlekamp dyadic value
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

        // Check whether infinite `u v^omega` is purely one color -> +/- omega!
        std::string uv = u + v;
        int first_s = sgn(uv[0]);
        bool all_same = true;
        for (char ch : uv) {
            if (sgn(ch) != first_s) { all_same = false; break; }
        }
        if (all_same) {
            res.omega_num = first_s;
            // Suffix w behaves as Berlekamp(w) added to +/-omega (finite const shift!)
            Value tail = evaluate_string(w, l_ch, r_ch);
            res.c_num = tail.c_num;
            res.c_den = tail.c_den;
            return res;
        }

        // Otherwise switch occurs inside `u + v` at index `sw_idx`:
        int s0 = sgn(uv[0]);
        size_t sw_idx = 0;
        while (sw_idx < uv.size() && sgn(uv[sw_idx]) == s0) ++sw_idx;
        assert(sw_idx < uv.size());

        // Compute finite prefix up to index max(|u| - 1, sw_idx):
        // All characters at j > sw_idx belong to the binary fractional expansion:
        // weight of character at index `j` (`j >= sw_idx + 1`) is 2^{-(j - sw_idx + 1)}.
        //Wait: start by writing prefix + exact start index `rep_start = u.size()` of `v^omega`!
        size_t base_len = std::max(u.size(), sw_idx + 1);
        std::string finite_head = u;
        while (finite_head.size() < base_len) finite_head += v;
        // Take exact integer/fractional part from `finite_head`:
        Value head_val = evaluate_string(finite_head, l_ch, r_ch);
        res.c_num = head_val.c_num;
        res.c_den = head_val.c_den;

        // Remaining rotated repeating cycle `v_rot` starts at index `finite_head.size()`:
        // rotation offset inside `v` is `(finite_head.size() - u.size()) % v.size()`.
        size_t L = v.size();
        size_t rot = (finite_head.size() - u.size()) % L;
        std::string v_rot = v.substr(rot) + v.substr(0, rot);

        // First char of `v_rot` sits at 0-based index `finite_head.size()` (> sw_idx),
        // so its fractional weight exponent is `-(finite_head.size() - sw_idx + 1)`.
        int shift0 = static_cast<int>(finite_head.size() - sw_idx + 1);
        __int128 sum_v = 0;
        for (size_t i = 0; i < L; ++i) {
            sum_v = sum_v * 2 + sgn(v_rot[i]);
        }
        // Geometric series: sum_t (sum_v * 2^{-(shift0 + L - 1 + t*L)})
        // = sum_v / ((2^L - 1) * 2^{shift0 - 1})
        assert(shift0 >= 2 && L <= 50 && shift0 + static_cast<int>(L) <= 110);
        __int128 geom_den = ((__int128(1) << L) - 1) << (shift0 - 1);
        Value::add_frac(res.c_num, res.c_den, sum_v, geom_den);

        // Trailing w past `v^omega` contributes infinitesimal 1/omega signed fractional tail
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

// -----------------------------------------------------------------------------
// 4. Ferguson Games of Timing, Colonel Blotto, Correlated Eq, Bargaining, Voting
// -----------------------------------------------------------------------------

struct DuelSolution {
    double optimal_time = 0.5;
    double value = 0.0;
};

/// Ferguson Part II.5 Noisy Duel on [0, 1] with monotone increasing accuracy
/// functions `p1(t), p2(t)` satisfying `p(0)=0, p(1)=1`:
/// Optimal threshold satisfies `p1(t*) + p2(t*) = 1`, with value `2*p1(t*) - 1`.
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

/// Discretizes a Silent Duel on [0, 1] into `n_grid` firing instants `{i/(n-1)}`:
/// payoffs (+1, -1, 0), if miss opponent learns nothing and holds/fires later.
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
                // P1 shoots first silently: hits w.p. a (+1), misses w.p. (1-a) and then P2 hits at tj -> -(1-a)*b + (1-a)*(1-b)*0?
                // Silent vs 1 bullet: if P1 hits (+1); else P2 fires at tj -> hits w.p. b (-1); if both miss (0)
                A[i][j] = a - (1.0 - a) * b;
            } else if (i > j) {
                A[i][j] = -b + (1.0 - b) * a;
            } else {
                // Simultaneous shots: a*(1-b) - (1-a)*b = a - b
                A[i][j] = a - b;
            }
        }
    }
    return solve_matrix_game_full(A);
}

/// Exact Discrete Colonel Blotto zero-sum solver via `solve_matrix_game_full`:
/// Enumerates all integer allocations summing to `s1` and `s2` across `B` weighted fields.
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
        auto dfs = [&](auto &self, int idx, int rem) -> void {
            if (idx == B - 1) {
                cur[idx] = rem;
                out.push_back(cur);
                return;
            }
            for (int x = 0; x <= rem; ++x) {
                cur[idx] = x;
                self(self, idx + 1, rem - x);
            }
        };
        dfs(dfs, 0, S);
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

/// Correlated Equilibrium Solver (Aumann 1974 / Two-Phase Simplex LP):
/// Finds a joint probability distribution `z[i][j] >= 0` (sum = 1) satisfying
/// all incentive-compatibility constraints for P1 & P2 while maximizing `sum (w1*A + w2*B) z`.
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

    // Constraints in standard LP:
    //  Sum z = 1 (equality)
    //  For each i != i': sum_j (A[i][j] - A[i'][j]) z_{ij} >= 0  ->  ... - s = 0
    //  For each j != j': sum_i (B[i][j] - B[i][j']) z_{ij} >= 0  ->  ... - s = 0
    std::vector<std::vector<double>> rows;
    std::vector<double> rhs;

    rows.emplace_back(V, 1.0);
    rhs.push_back(1.0);

    for (int i = 0; i < m; ++i) {
        for (int ip = 0; ip < m; ++ip) {
            if (i == ip) continue;
            std::vector<double> r(V, 0.0);
            for (int j = 0; j < n; ++j) r[i * n + j] = A[i][j] - A[ip][j];
            rows.push_back(std::move(r));
            rhs.push_back(0.0);
        }
    }
    for (int j = 0; j < n; ++j) {
        for (int jp = 0; jp < n; ++jp) {
            if (j == jp) continue;
            std::vector<double> r(V, 0.0);
            for (int i = 0; i < m; ++i) r[i * n + j] = B[i][j] - B[i][jp];
            rows.push_back(std::move(r));
            rhs.push_back(0.0);
        }
    }

    int C_total = static_cast<int>(rows.size()); // row 0 is equality, rows 1.. are >= 0
    int num_slk = C_total - 1;
    int col_art = V + num_slk;
    int total_cols = col_art + 1; // +1 artificial for row 0 sum(z)=1 (RHS=0 slacks already basic!)
    int rhs_col = total_cols;

    // Objective row at R = C_total: maximize sum c_k z_k
    std::vector<std::vector<double>> tab(C_total + 1, std::vector<double>(total_cols + 1, 0.0));
    std::vector<int> basis(C_total, -1);

    for (int j = 0; j < V; ++j) tab[0][j] = rows[0][j];
    tab[0][col_art] = 1.0;
    tab[0][rhs_col] = 1.0;
    basis[0] = col_art;

    for (int r = 1; r < C_total; ++r) {
        // Flip sign to -rows[r] + slack = 0 so slack >= 0 starts basic!
        for (int j = 0; j < V; ++j) tab[r][j] = -rows[r][j];
        tab[r][V + (r - 1)] = 1.0;
        tab[r][rhs_col] = 0.0;
        basis[r] = V + (r - 1);
    }

    auto pivot = [&](int pr, int pc) {
        double inv = 1.0 / tab[pr][pc];
        for (int j = 0; j <= rhs_col; ++j) tab[pr][j] *= inv;
        for (int r = 0; r <= C_total; ++r) {
            if (r == pr || std::abs(tab[r][pc]) < 1e-13) continue;
            double f = tab[r][pc];
            for (int j = 0; j <= rhs_col; ++j) tab[r][j] -= f * tab[pr][j];
        }
        basis[pr] = pc;
    };

    auto run_simplex = [&](int nvars) {
        for (int it = 0; it < 6000; ++it) {
            int pc = -1;
            double best = -1e-10;
            for (int j = 0; j < nvars; ++j) {
                if (tab[C_total][j] < best) {
                    best = tab[C_total][j];
                    pc = j;
                }
            }
            if (pc == -1) break;
            int pr = -1;
            double min_ratio = 1e100;
            for (int r = 0; r < C_total; ++r) {
                if (tab[r][pc] > 1e-11) {
                    double ratio = std::max(0.0, tab[r][rhs_col]) / tab[r][pc];
                    if (ratio < min_ratio - 1e-11 ||
                        (std::abs(ratio - min_ratio) <= 1e-11 && pr != -1 && basis[r] < basis[pr])) {
                        min_ratio = ratio;
                        pr = r;
                    }
                }
            }
            if (pr == -1) break;
            pivot(pr, pc);
        }
    };

    // Phase I: minimize artificial variable col_art
    tab[C_total][col_art] = 1.0;
    for (int j = 0; j <= rhs_col; ++j) tab[C_total][j] -= tab[0][j];
    run_simplex(total_cols);

    // Phase II: maximize social welfare (minimize -welfare)
    std::fill(tab[C_total].begin(), tab[C_total].end(), 0.0);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            tab[C_total][i * n + j] = -(w1 * A[i][j] + w2 * B[i][j]);
        }
    }
    for (int r = 0; r < C_total; ++r) {
        double cb = tab[C_total][basis[r]];
        if (std::abs(cb) > 1e-13) {
            for (int j = 0; j <= rhs_col; ++j) tab[C_total][j] -= cb * tab[r][j];
        }
    }
    run_simplex(col_art);

    CorrelatedEquilibrium ce;
    ce.z.assign(m, std::vector<double>(n, 0.0));
    std::vector<double> sol_v(V, 0.0);
    for (int r = 0; r < C_total; ++r) {
        if (basis[r] >= 0 && basis[r] < V) sol_v[basis[r]] = std::max(0.0, tab[r][rhs_col]);
    }
    double tot = std::accumulate(sol_v.begin(), sol_v.end(), 0.0);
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

/// Asymmetric Nash Bargaining Solution over convex hull of points `pts` with disagreement
/// threat point `(d1, d2)`: maximizes `(u1 - d1)^alpha * (u2 - d2)^(1 - alpha)`.
inline std::pair<double, double> nash_bargaining_solution(
    const std::vector<std::pair<double, double>> &pts,
    std::pair<double, double> threat,
    double alpha = 0.5) {
    assert(!pts.empty() && alpha >= 0.0 && alpha <= 1.0);
    // Upper-right Pareto frontier convex hull
    std::vector<std::pair<double, double>> f = pts;
    std::sort(f.begin(), f.end(), [](auto &a, auto &b) {
        return a.first != b.first ? a.first < b.first : a.second > b.second;
    });
    // Keep convex upper frontier sorted by x ascending, y descending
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

/// Rubinstein Alternating-Offers Bargaining (infinite horizon with discounts `d1, d2 in (0, 1)`):
/// Unique subgame-perfect equilibrium share of a size-1 pie for proposer (Player 1) is `(1 - d2) / (1 - d1*d2)`.
inline std::pair<double, double> rubinstein_bargaining(double delta1, double delta2) {
    assert(delta1 >= 0.0 && delta1 < 1.0 && delta2 >= 0.0 && delta2 < 1.0);
    double s1 = (1.0 - delta2) / (1.0 - delta1 * delta2);
    return {s1, 1.0 - s1};
}

/// Checks whether pure/mixed strategy `p` is an Evolutionary Stable Strategy (ESS)
/// in symmetric population game `u(i, j) = A[i][j]`:
/// (1) Nash: p^T A p >= q^T A p for all q;
/// (2) Stability: for all best responses q != p, p^T A q > q^T A q.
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
    // Check negative-definiteness of A on tangent subspace of pure best responses
    // For pure strategy / small support: ensure no pure q_i != p violates p^T A e_i > e_i^T A e_i
    // and check pairwise convex deviations among BRs
    for (int i : br_indices) {
        if (std::abs(p[i] - 1.0) <= tol && static_cast<int>(br_indices.size()) == 1) return true;
        std::vector<double> q(n, 0.0);
        q[i] = 1.0;
        bool same = true;
        for (int k = 0; k < n; ++k) if (std::abs(q[k] - p[k]) > 1e-6) same = false;
        if (same) continue;
        double pAq = 0.0;
        for (int k = 0; k < n; ++k) pAq += p[k] * A[k][i];
        if (pAq <= A[i][i] + tol) return false;
    }
    // Negative-definiteness of symmetric part S = 0.5 * (A + A^T) on tangent subspace
    // {v : sum_{i in br} v_i = 0} via Cholesky factorization of -M when |br| >= 2.
    if (br_indices.size() >= 2) {
        int r = br_indices[0];
        int k = static_cast<int>(br_indices.size()) - 1;
        std::vector<std::vector<double>> L(k, std::vector<double>(k, 0.0));
        auto sym = [&](int i, int j) { return 0.5 * (A[i][j] + A[j][i]); };
        for (int a = 0; a < k; ++a) {
            int ia = br_indices[a + 1];
            for (int b = 0; b <= a; ++b) {
                int ib = br_indices[b + 1];
                // neg_m = -(S[ia][ib] - S[ia][r] - S[r][ib] + S[r][r])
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

/// Polynomial-time O(n^2 * sum_w) exact Shapley-Shubik & Banzhaf Power Indices
/// for a Weighted Voting Game `[quota; w_0, w_1, ..., w_{n-1}]`.
struct VotingPowerIndices {
    std::vector<double> shapley_shubik;
    std::vector<double> banzhaf; // normalized Banzhaf summing to 1.0
};

inline VotingPowerIndices weighted_voting_power_indices(int quota, const std::vector<int> &weights) {
    int n = static_cast<int>(weights.size());
    assert(n > 0 && quota >= 1);
    int tot_w = std::accumulate(weights.begin(), weights.end(), 0);
    int max_w = std::min(quota - 1, tot_w);

    std::vector<double> fact(n + 1, 1.0);
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;

    std::vector<double> ss(n, 0.0), bz_raw(n, 0.0);
    for (int skip = 0; skip < n; ++skip) {
        int wi = weights[skip];
        // dp[c][w] = count of subsets of N \ {skip} with size c and weight sum w (w < quota)
        std::vector<std::vector<double>> dp(n, std::vector<double>(max_w + 1, 0.0));
        dp[0][0] = 1.0;
        for (int idx = 0; idx < n; ++idx) {
            if (idx == skip) continue;
            int wv = weights[idx];
            if (wv > max_w) continue;
            for (int c = n - 1; c >= 1; --c) {
                for (int w = max_w; w >= wv; --w) {
                    dp[c][w] += dp[c - 1][w - wv];
                }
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
    double bz_sum = std::accumulate(bz_raw.begin(), bz_raw.end(), 0.0);
    std::vector<double> bz(n, 0.0);
    if (bz_sum > 0.0) for (int i = 0; i < n; ++i) bz[i] = bz_raw[i] / bz_sum;
    return {std::move(ss), std::move(bz)};
}

/// Top Trading Cycles (Shapley & Scarf 1974): finds the unique Core allocation
/// for house-exchange markets where agent `i` initially owns house `i` and ranks
/// `0..n-1` by strict preference order `prefs[i]`. Returns `assign[i] = house`.
inline std::vector<int> top_trading_cycles(const std::vector<std::vector<int>> &prefs) {
    int n = static_cast<int>(prefs.size());
    std::vector<int> ptr(n, 0), owner_alive(n, 1), house_alive(n, 1), assign(n, -1);
    int rem = n;
    while (rem > 0) {
        std::vector<int> next_agent(n, -1);
        for (int i = 0; i < n; ++i) {
            if (!owner_alive[i]) continue;
            while (!house_alive[prefs[i][ptr[i]]]) ++ptr[i];
            next_agent[i] = prefs[i][ptr[i]];
        }
        std::vector<int> state(n, 0); // 0=unvis, 1=stack, 2=done
        for (int start = 0; start < n; ++start) {
            if (!owner_alive[start] || state[start] != 0) continue;
            int u = start;
            std::vector<int> path;
            while (state[u] == 0) {
                state[u] = 1;
                path.push_back(u);
                u = next_agent[u];
            }
            if (state[u] == 1) {
                auto it = std::find(path.begin(), path.end(), u);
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

/// Gale-Shapley Deferred Acceptance Stable Matching (proposer-optimal).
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

// -----------------------------------------------------------------------------
// 5. Richman Bidding Games, Penney's Game & Conway's Soldiers
// -----------------------------------------------------------------------------

/// Richman Combinatorial Bidding Game on an arbitrary directed graph:
/// Left wants to reach `TARGET_L` (Richman value 0); Right wants to reach `TARGET_R`
/// (value 1). Players hold budgets totaling 1 and bid each turn for the right to move
/// (or on a partizan graph `L_adj, R_adj`): R(u) = (min_{v in L(u)} R(v) + max_{w in R(u)} R(w)) / 2.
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
            for (int u = 0; u < n; ++u) {
                if (term[u] != Term::NONE) continue;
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

/// Conway-Li Leading-Number Algorithm for Penney's Ante coin-tossing game:
/// Computes exact probability that sequence `B` appears strictly before sequence `A`
/// (fair coin tosses, equal or unequal lengths, assuming neither is a substring of the other).
inline double penney_win_prob(const std::string &A, const std::string &B) {
    assert(!A.empty() && !B.empty() && A != B);
    if (B.find(A) != std::string::npos) return 0.0;
    if (A.find(B) != std::string::npos) return 1.0;
    auto corr = [](const std::string &X, const std::string &Y) -> double {
        double sum = 0.0;
        int lx = static_cast<int>(X.size()), ly = static_cast<int>(Y.size());
        int lim = std::min(lx, ly);
        for (int m = 1; m <= lim; ++m) {
            if (X.compare(lx - m, m, Y, 0, m) == 0) {
                sum += std::ldexp(1.0, m);
            }
        }
        return sum;
    };
    double cAA = corr(A, A), cBB = corr(B, B);
    double cAB = corr(A, B), cBA = corr(B, A);
    return (cAA - cAB) / (cAA + cBB - cAB - cBA);
}

/// Optimal O(L) non-transitive Penney's Ante counter-string against opponent `A` (`|A| >= 3`):
/// returns `(A[1] flipped) + A[0 .. L-2]`, guaranteeing P(counter > A) >= 2/3 (3/4 or 7/8 for L=3).
inline std::string penney_optimal_counter(const std::string &A) {
    assert(A.size() >= 3);
    char flip = (A[1] == 'H') ? 'T' : 'H';
    return std::string(1, flip) + A.substr(0, A.size() - 1);
}

/// Conway's Soldiers potential certificate: for pegs jumping orthogonally over adjacent
/// pegs onto cells at Manhattan distance `d = |x| + max(0, y - target_row)` from target
/// `(0, target_row)`, returns exact golden-ratio potential sum_{pegs} phi^{-d} (`phi = (1+sqrt(5))/2`),
/// where total <= 1 proves `target_row >= 5` can NEVER be reached in finite steps!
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

} // namespace cpgame
