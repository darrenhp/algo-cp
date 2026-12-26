#pragma once
#include "../string/kmp.hpp"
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

// 求 h×w 矩形切蛋糕博弈的整数值，左方横切、右方竖切，h、w 均为正整数。
inline long long cutcake_value(long long h, long long w) {
    assert(h >= 1 && w >= 1);
    // 求不超过 x 的最大 2 的幂的指数，用短边确定切分尺度。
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

    // 预处理 0 到 max_n 个连续空座在各种相邻座位限制下的局面编号，默认双方放 LL、RR，开启后放 LR、RL。
    void precompute(int max_n, bool lr_couples = false) {
        assert(max_n >= 0);
        LnL.assign(max_n + 1, arena.ZERO);
        LnR.assign(max_n + 1, arena.ZERO);
        RnL.assign(max_n + 1, arena.ZERO);
        RnR.assign(max_n + 1, arena.ZERO);
        free_n.assign(max_n + 1, arena.ZERO);
        Ln.assign(max_n + 1, arena.ZERO);
        Rn.assign(max_n + 1, arena.ZERO);

        // 查询两端邻座为 a、b 的空座段，减号表示无邻座，单侧受限的情形借助对称性复用结果。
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

        // 检查新座位对能否贴着边界放置，有空位隔开时不受邻座限制。
        auto compat = [&](int gap, char bound, char placed_end) -> bool {
            if (gap > 0 || bound == '-') return true;
            return lr_couples ? (bound == placed_end) : (bound != placed_end);
        };

        // 枚举在 n 个空座中放下一对的位置，把两侧剩余空座段的博弈相加后构造标准形。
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

// 用带符号的二进制小数位稀疏表示树上博弈值，每位的真实指数为集合中的键加 offset。
struct DyadicSparseVal {
    long long int_part = 0;
    long long offset = 0;
    std::set<long long> pos_bits;
    std::set<long long> neg_bits;

    // 加上或减去 2 的 true_exp 次幂，指数须为负，positive 为真表示加。
    void add_power(bool positive, long long true_exp) {
        assert(true_exp < 0);
        // 遇到异号同位就抵消，同号同位则向高位进位，直到插入新位或进到整数部分。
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

    // 用最高非零位判断小数部分的符号，负、零、正分别返回 −1、0、1。
    int frac_sign() const {
        if (pos_bits.empty() && neg_bits.empty()) return 0;
        if (neg_bits.empty()) return +1;
        if (pos_bits.empty()) return -1;
        long long mp = *pos_bits.rbegin();
        long long mn = *neg_bits.rbegin();
        return (mp > mn) ? +1 : -1;
    }

    // 求整个局面值的符号，正值左方胜，负值右方胜，零值后手胜。
    int sign() const {
        int fs = frac_sign();
        if (int_part > 0) return +1;
        if (int_part < -1) return -1;
        if (int_part == -1) return -1;
        return fs;
    }

    // 对负局面值 x 求 ⌈−x⌉，确定在子树下接蓝边时小数位需要右移多少位。
    long long ceil_neg() const {
        assert(sign() < 0);
        int fs = frac_sign();
        return (fs >= 0) ? (-int_part) : (-int_part + 1);
    }

    // 原地取相反数，同时交换正负小数位，用于互换红蓝双方。
    void negate_inplace() {
        int_part = -int_part;
        pos_bits.swap(neg_bits);
    }

    // 将另一棵子树的值累加到当前值，按小集合并入大集合的顺序处理，调用后不再依赖 other 的内容。
    void add_consume(DyadicSparseVal &&other) {
        if (pos_bits.size() + neg_bits.size() < other.pos_bits.size() + other.neg_bits.size()) {
            std::swap(*this, other);
        }
        int_part += other.int_part;
        for (long long raw : other.pos_bits) add_power(true, raw + other.offset);
        for (long long raw : other.neg_bits) add_power(false, raw + other.offset);
    }

    // 在子树与地面之间接一条蓝边并更新局面值，非负值加一，负值按其大小缩放。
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
            // 小数部分非负时，x = -k + F (0 <= F < 1) => f_L(x) = 2^-k + F * 2^-k
            int_part = 0;
            add_power(true, -k);
        } else {
            // 小数部分为负时，x = -(k-1) + F (-1 < F < 0) => f_L(x) = 2^-(k-1) + F * 2^-k
            if (k == 1) {
                int_part = 1;
            } else {
                int_part = 0;
                add_power(true, -(k - 1));
            }
        }
    }

    // 在子树与地面之间接一条红边，交换红蓝后复用蓝边变换，再将符号还原。
    void apply_red_edge() {
        negate_inplace();
        apply_blue_edge();
        negate_inplace();
    }

    // 转成便于显示的近似值，只累加指数不低于 −60 的小数位。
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

    // 为 n 个顶点的红蓝删边树建立空邻接表，顶点编号为 [0,n)，n≥1。
    explicit BlueRedTreeHackenbush(int n_) : n(n_), adj(n_) { assert(n > 0); }

    // 添加无向树边，L 或 B 表示只有左方可删的蓝边，R 表示只有右方可删的红边。
    void add_edge(int u, int v, char color) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        assert(color == 'L' || color == 'B' || color == 'R');
        char norm = (color == 'L' || color == 'B') ? 'L' : 'R';
        adj[u].push_back({v, norm});
        adj[v].push_back({u, norm});
    }

    // 先广搜，再逆序累加，避免长链导致递归栈溢出。
    // 求以 ground 为唯一地面顶点的红蓝树的精确博弈值，返回稀疏二进有理数。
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

        // 求两数绝对值的最大公约数，供超实数各项的有理系数约分。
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

        // 将 bn/bd 加到 an/ad 并约分，分母须非零，中间乘积与和须能用有符号 128 位整数表示。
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

        // 累加两个局面值的 ω 整数系数、常数项和无穷小项，返回当前对象的引用。
        Value &operator+=(const Value &o) {
            omega_num += o.omega_num;
            add_frac(c_num, c_den, o.c_num, o.c_den);
            add_frac(eps_num, eps_den, o.eps_num, o.eps_den);
            return *this;
        }

        // 依次比较 ω 项、常数项和无穷小项的符号，1 表示左方胜，−1 表示右方胜，0 表示后手胜。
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

        // 去掉高精度整数最高位的多余零块，用空数组表示零。
        static void trim(UInt &a) {
            while (!a.empty() && a.back() == 0) a.pop_back();
        }
        // 把 128 位整数的绝对值转为以 10⁹ 为基数、低位在前的高精度整数。
        static UInt from_u128(__int128 v) {
            if (v < 0) v = -v;
            UInt r;
            while (v > 0) {
                r.push_back(static_cast<uint32_t>(v % BASE));
                v /= BASE;
            }
            return r;
        }
        // 比较两个高精度非负整数，按小于、等于、大于分别返回 −1、0、1。
        static int cmp_abs(const UInt &a, const UInt &b) {
            if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
            for (size_t i = a.size(); i-- > 0;) if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
            return 0;
        }
        // 逐块进位求两个非负整数之和，用于同号分数通分后的分子累加。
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
        // 逐块借位求 a−b，要求 a≥b，用于异号分数通分后的分子相减。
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
        // 用竖式乘法计算两个非负整数的积，避免多次通分后超出固定整数位宽。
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

        // 将分母非零的分数 bn/bd 累加到高精度分数中，保留精确符号，不主动约分。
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
    // 求有限红蓝串或 u(v)w 形式的超限串的值，括号内为非空的无限循环节，w 为有限后缀。
    // 各项须在 128 位运算范围内，混色无限前缀要求循环节长度≤50、移位量加周期≤110、后缀长度≤100。
    static Value evaluate_string(const std::string &s, char l_ch = 'L', char r_ch = 'R') {
        Value res;
        // 把指定的左、右两种边字符分别转换成 +1、−1，供二进制权重累加。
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

        // 把循环节的贡献写成等比级数之和，周期为 L 时公比为 2 的 −L 次幂。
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

    // 判定多条有限或超限红蓝串之和的胜负，高精度累加常数和无穷小项，左胜、右胜、后手胜分别返回 1、−1、0。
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

// 求可听见对手开枪的单发决斗中双方的临界开枪时间和第一方收益，假设两命中率在 [0,1] 连续递增且和经过 1。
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

// 在无声单发决斗的时间区间 [0,1] 含两端等距取 n_grid 个时刻，求离散博弈值及双方的开枪时间分布。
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

// 枚举双方将整数兵力分配到各战场的方案，求按胜负权重差计分的博弈值及各方案的最优概率，平局计零。
inline BlottoSolution colonel_blotto_solve(int s1, int s2, const std::vector<double> &field_weights) {
    int B = static_cast<int>(field_weights.size());
    assert(B >= 1 && s1 >= 0 && s2 >= 0);
    // 生成将 S 名士兵分到 B 个战场的全部非负整数分配方案。
    auto gen_allocs = [&](int S) {
        std::vector<std::vector<int>> out;
        std::vector<int> cur(B, 0);
        // 逐个决定从 0 开始编号的战场兵力，最后一个战场接收全部剩余兵力。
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

// 对同形非空收益矩阵 A、B 求使双方加权收益之和最大的相关均衡，返回联合策略分布 z 及双方期望收益。
inline CorrelatedEquilibrium solve_correlated_equilibrium(
    const std::vector<std::vector<double>> &A,
    const std::vector<std::vector<double>> &B,
    double w1 = 1.0,
    double w2 = 1.0) {
    int m = static_cast<int>(A.size()), n = static_cast<int>(A[0].size());
    assert(m > 0 && n > 0 && static_cast<int>(B.size()) == m);
    int V = m * n; // 每对行动对应一个非负变量 z_{i*n + j}。

    LinearProgram lp(V);
    lp.add_constraint(std::vector<double>(V, 1.0), LinearProgram::Sense::EQ, 1.0);
    // 约束双方在收到某个行动建议后都无法通过单方面改选另一行动提高期望收益。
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

// 沿可行收益点的上凸边界搜索加权纳什议价解，第一方权重为 alpha，未找到候选点时返回分歧点 threat。
// 可在给定点间随机化。先构造上凸边界，再逐边求可接受区间内的最优点，总时间 O(n log n)。
inline std::pair<double, double> nash_bargaining_solution(
    const std::vector<std::pair<double, double>> &pts,
    std::pair<double, double> threat,
    double alpha = 0.5) {
    assert(!pts.empty() && alpha >= 0.0 && alpha <= 1.0);
    std::vector<std::pair<double, double>> f = pts;
    // 同一横坐标按纵坐标递增处理，后面的高点会淘汰前面的低点。
    std::ranges::sort(f);
    std::vector<std::pair<double, double>> pareto;
    // 用向量 oa 与 ob 的叉积判断转向，剔除位于上凸边界下方或共线的中间点。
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

    using Point = std::pair<double, double>;
    Point best = threat;
    double best_score = -INFINITY;
    bool found = false;
    // 比较双方收益增量的加权几何平均。权重为 0 的一方仍要满足最低收益。
    auto consider = [&](Point p) {
        double x = p.first - threat.first, y = p.second - threat.second;
        if (x < 0 || y < 0) return;
        double score = 0;
        if (alpha > 0) score += x > 0 ? alpha * std::log(x) : -INFINITY;
        if (alpha < 1) score += y > 0 ? (1 - alpha) * std::log(y) : -INFINITY;
        if (!found || score > best_score) {
            found = true;
            best = p;
            best_score = score;
        }
    };
    for (auto p : pareto) consider(p);
    for (size_t i = 1; i < pareto.size(); ++i) {
        auto [x0, y0] = pareto[i - 1];
        auto [x1, y1] = pareto[i];
        // 沿边从左向右移动时，双方增量分别正比于 t-l 和 r-t。
        double l = (threat.first - x0) / (x1 - x0);
        double r = (y0 - threat.second) / (y0 - y1);
        double lo = std::max(0.0, l), hi = std::min(1.0, r);
        if (lo > hi) continue;
        double t = std::clamp(std::lerp(l, r, alpha), lo, hi);
        // t 位于可行区间，舍入到端点外时把相应收益校正到最低值。
        consider({std::max(threat.first, std::lerp(x0, x1, t)),
                  std::max(threat.second, std::lerp(y0, y1, t))});
    }
    return best;
}

// 求第一方先报价的无限轮交替议价中双方对单位收益的均衡份额，折现因子均在 [0,1) 内。
inline std::pair<double, double> rubinstein_bargaining(double delta1, double delta2) {
    assert(delta1 >= 0.0 && delta1 < 1.0 && delta2 >= 0.0 && delta2 < 1.0);
    double s1 = (1.0 - delta2) / (1.0 - delta1 * delta2);
    return {s1, 1.0 - s1};
}

// 纳什均衡要求对任意 q 都满足 pᵀAp ≥ qᵀAp。
// 在对称博弈中检验混合策略 p 的演化稳定性。对全部最优响应方向做负定性检验，边界策略可能被保守地拒绝。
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
        // 提取收益矩阵的对称部分，用于检验最优响应之间的扰动是否使二次型严格为负。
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

// 按玩家顺序计算非负整数权重投票的 Shapley–Shubik 指数和归一化 Banzhaf 指数，达到 quota 票即通过。
inline VotingPowerIndices weighted_voting_power_indices(int quota, const std::vector<int> &weights) {
    int n = static_cast<int>(weights.size());
    assert(n > 0 && quota >= 1);
    int tot_w = std::ranges::fold_left(weights, 0, std::plus<>{});
    int max_w = std::min(quota - 1, tot_w);

    std::vector<double> fact(n + 1, 1.0); for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;

    std::vector<double> ss(n, 0.0), bz_raw(n, 0.0);
    for (int skip = 0; skip < n; ++skip) {
        int wi = weights[skip];
        // 按人数和总票数统计不含 skip 的联盟，只需保留尚未达到通过门槛的联盟。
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

// 用顶级交易循环分配住房。参与者 i 初始拥有房 i，每行按喜好列出 [0,n) 的完整排列，返回各人分到的房号。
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

// 求对提议方最优的稳定匹配，双方人数相同且偏好均为 [0,n) 的完整排列，结果按提议方编号给出接收方编号。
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

    // 建立 n 个局面的 Richman 竞价博弈，编号为 [0,n)，初始没有终局和走法。
    explicit RichmanBiddingGame(int n_) : n(n_), term(n_, Term::NONE), L_adj(n_), R_adj(n_) {}

    // 将局面 u 标为终局，left_wins 为真表示左方胜，否则右方胜。
    void set_terminal(int u, bool left_wins) {
        term[u] = left_wins ? Term::LEFT_WIN : Term::RIGHT_WIN;
    }

    // 添加双方赢得竞价后都能选的有向走法 u→v。
    void add_edge_both(int u, int v) {
        L_adj[u].push_back(v);
        R_adj[u].push_back(v);
    }

    // 添加仅一方能选的有向走法 u→v，is_left 为真时归左方，否则归右方。
    void add_partizan_edge(int u, int v, bool is_left) {
        if (is_left) L_adj[u].push_back(v);
        else R_adj[u].push_back(v);
    }

    // 迭代估计各局面左方取胜所需的资金占比临界值，变化小于 tol 或达到 max_iter 次时返回当前估计。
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

// 公平抛币时求非空模式 B 先于 A 出现的概率。两串须不同，包含时判较短者胜。时间与空间均为 O(|A|+|B|)。
inline double penney_win_prob(const std::string &A, const std::string &B) {
    assert(!A.empty() && !B.empty() && A != B);
    KMP a(A), b(B);
    // 求文本后缀与模式前缀重合的最大长度。中途已经完整匹配则返回 -1。
    auto overlap = [](const std::string &text, const KMP &pattern) {
        int j = 0;
        for (char c : text) {
            j = pattern.step(j, c);
            if (j == int(pattern.pattern.size())) return -1;
        }
        return j;
    };
    int ab = overlap(A, b), ba = overlap(B, a);
    if (ab < 0) return 1;
    if (ba < 0) return 0;
    int scale = int(std::max(A.size(), B.size()));
    // 计算 (C(X,X)-C(X,Y))/2^scale。把整串的 2^n 改写为 2 + 2^1 + … + 2^(n-1)，
    // 先在重合长度上抵消整数系数，再逐位缩放，避免长模式溢出或两个接近的浮点数相减。
    auto difference = [&](const KMP &x, const KMP &y, int cross) {
        int n = int(x.pattern.size());
        std::vector<int> coef(n, 1);
        for (int i = x.pi.back(); i; i = x.pi[i - 1]) ++coef[i];
        for (int i = cross; i; i = y.pi[i - 1]) --coef[i];
        double sum = 2;
        for (int i = 1; i < n; ++i) sum = sum * 0.5 + coef[i];
        return std::ldexp(sum, n - 1 - scale);
    };
    double u = difference(a, b, ab), v = difference(b, a, ba);
    return u / (u + v);
}

// 为长度至少为 3 的 H/T 模式求公平抛币下的最优同长度反制串，时间和空间均为 O(n)。
// 参考并致谢 Daniel Felix，Optimal Penney Ante Strategy via Correlation Polynomial Identities，推论 3.2。
inline std::string penney_optimal_counter(const std::string &A) {
    assert(A.size() >= 3 && A.find_first_not_of("HT") == std::string::npos);
    int n = int(A.size());
    std::string other = A;
    other.back() = A.back() == 'H' ? 'T' : 'H';
    // 最优串的后 n-1 位是 A 的前 n-1 位。由两种末位对应的最短周期决定首位。
    int p = n - prefix_function(A).back(), q = n - prefix_function(other).back();
    int k = (p == q + 1 && q <= n - 2) ? q : std::min(p, q) - 1;
    char first = A[k] == 'H' ? 'T' : 'H';
    return first + A.substr(0, n - 1);
}

// 求康威士兵棋局相对于目标 (0,target_row) 的势能，纵向距离只计算低于目标行的部分。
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
