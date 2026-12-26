#pragma once
#include "dyadic_rational.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <map>
#include <numeric>
#include <ranges>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// 非对称博弈的温度与冷热分析。
namespace cp {

namespace detail_pt {
// 将候选走法或温度分界点原地排序去重，避免重复处理同一项。
template <class Vec>
inline void sort_unique(Vec &v) {
    std::ranges::sort(v);
    v.erase(std::ranges::unique(v).begin(), v.end());
}
}

// 精确记录热图中的有理数。约分后的分子、分母及所需的绝对值须能用 long long 表示。
struct Rational {
    long long num;
    long long den;

    // 用分子 n 和非零分母 d 构造最简分数，省略参数时表示 0。
    constexpr Rational(long long n = 0, long long d = 1) noexcept : num(n), den(d) {
        normalize();
    }

    // 将符号移到分子并约分，使分母为正，零统一写成 0/1。
    constexpr void normalize() noexcept {
        if (den < 0) {
            num = -num;
            den = -den;
        }
        if (num == 0) {
            den = 1;
            return;
        }
        long long g = std::gcd(num < 0 ? -num : num, den);
        num /= g;
        den /= g;
    }

    // GCC 14 严格标准模式下 std::gcd 不接受 __int128。
    // 用辗转相除法求两个非负 128 位整数的最大公约数，供分数运算约分。
    static constexpr __int128 gcd128(__int128 a, __int128 b) {
        while (b) {
            __int128 r = a % b;
            a = b;
            b = r;
        }
        return a;
    }
    // 求相反数，保留正分母。
    constexpr Rational operator-() const noexcept { return Rational(-num, den); }
    // 通分求和，在 128 位中约分后存回 64 位。
    constexpr Rational operator+(const Rational &o) const noexcept {
        __int128 n = static_cast<__int128>(num) * o.den + static_cast<__int128>(o.num) * den;
        __int128 d = static_cast<__int128>(den) * o.den;
        __int128 g = gcd128(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }
    // 求当前值减去 o 的精确差值。
    constexpr Rational operator-(const Rational &o) const noexcept { return *this + (-o); }
    // 计算两个分数的积，用 128 位中间量降低乘法溢出风险。
    constexpr Rational operator*(const Rational &o) const noexcept {
        __int128 n = static_cast<__int128>(num) * o.num;
        __int128 d = static_cast<__int128>(den) * o.den;
        __int128 g = gcd128(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }
    // 求当前值除以非零分数 o 的商，并统一分母符号。
    constexpr Rational operator/(const Rational &o) const noexcept {
        assert(o.num != 0);
        __int128 n = static_cast<__int128>(num) * o.den;
        __int128 d = static_cast<__int128>(den) * o.num;
        if (d < 0) { n = -n; d = -d; }
        __int128 g = gcd128(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }

    // 比较两个最简分数是否相等，无需转换为浮点数。
    constexpr bool operator==(const Rational &o) const noexcept { return num == o.num && den == o.den; }
    // 判断两个最简分数是否表示不同的值。
    constexpr bool operator!=(const Rational &o) const noexcept { return !(*this == o); }
    // 用 128 位交叉乘积比较大小，按数值从小到大排序。
    constexpr bool operator<(const Rational &o) const noexcept {
        return static_cast<__int128>(num) * o.den < static_cast<__int128>(o.num) * den;
    }
    // 判断当前值是否不大于上界 o，包含相等情形。
    constexpr bool operator<=(const Rational &o) const noexcept { return !(o < *this); }
    // 判断当前值是否严格大于 o。
    constexpr bool operator>(const Rational &o) const noexcept { return o < *this; }
    // 判断当前值是否达到下界 o。
    constexpr bool operator>=(const Rational &o) const noexcept { return !(*this < o); }

    // 将最简分数转成近似浮点值，供显示或数值估计使用。
    double to_double() const noexcept { return static_cast<double>(num) / static_cast<double>(den); }
    // 将有理数输出为整数或“分子/分母”，便于调试热图端点。
    std::string to_string() const {
        if (den == 1) return std::to_string(num);
        return std::to_string(num) + "/" + std::to_string(den);
    }
};

struct PLBoundary {
    struct Piece {
        Rational t, val, slope;
    };
    std::vector<Piece> seg;

    // 构造 t≥0 上恒为 c 的水平边界，表示不受冷却影响的数值。
    static PLBoundary constant(Rational c) {
        return {{{Rational(0), c, Rational(0)}}};
    }

    // 计算温度 t 处的边界值，t 不得早于第一段起点。折点处使用从该点开始的新段。
    Rational eval(Rational t) const {
        assert(!seg.empty() && t >= seg[0].t);
        int idx = 0;
        for (int i = 1; i < static_cast<int>(seg.size()); ++i) {
            if (seg[i].t <= t) idx = i;
            else break;
        }
        return seg[idx].val + seg[idx].slope * (t - seg[idx].t);
    }

    // 返回原边界加上 dslope·t 后的新折线，用于计算每步付费或获补贴后的收益。
    PLBoundary add_linear(Rational dslope) const {
        PLBoundary res;
        res.seg.reserve(seg.size());
        for (const auto &p : seg) res.seg.push_back({p.t, p.val + dslope * p.t, p.slope + dslope});
        return res;
    }

    // 合并两条同起点折线的折点和交点，生成逐点最大或最小边界，take_max 为真时取最大。
    static PLBoundary pointwise_minmax(const PLBoundary &A, const PLBoundary &B, bool take_max) {
        std::vector<Rational> ts; for (const auto &p : A.seg) ts.push_back(p.t);
        for (const auto &p : B.seg) ts.push_back(p.t);
        detail_pt::sort_unique(ts);

        // 在折点处取右侧斜率，以决定相等的边界在下一段如何排序。
        auto slope_at = [](const PLBoundary &F, Rational t) {
            int idx = 0;
            for (int i = 1; i < static_cast<int>(F.seg.size()); ++i) {
                if (F.seg[i].t <= t) idx = i;
                else break;
            }
            return F.seg[idx].slope;
        };

        std::vector<Rational> events = ts;
        for (int k = 0; k < static_cast<int>(ts.size()); ++k) {
            Rational t0 = ts[k];
            Rational va = A.eval(t0), sa = slope_at(A, t0);
            Rational vb = B.eval(t0), sb = slope_at(B, t0);
            if (sa != sb) {
                // 两条直线在 t0 之后相交时，交点到 t0 的偏移为 (vb−va)/(sa−sb)。
                Rational dt = (vb - va) / (sa - sb);
                if (dt > Rational(0)) {
                    Rational tx = t0 + dt;
                    if (k + 1 == static_cast<int>(ts.size()) || tx < ts[k + 1]) events.push_back(tx);
                }
            }
        }
        detail_pt::sort_unique(events);

        PLBoundary out;
        for (int k = 0; k < static_cast<int>(events.size()); ++k) {
            Rational t0 = events[k];
            Rational va = A.eval(t0), sa = slope_at(A, t0);
            Rational vb = B.eval(t0), sb = slope_at(B, t0);
            bool pick_a = (va != vb) ? (take_max ? (va > vb) : (va < vb))
                                     : (take_max ? (sa > sb) : (sa < sb));
            Rational val = pick_a ? va : vb;
            Rational slp = pick_a ? sa : sb;
            if (!out.seg.empty()) {
                const auto &prev = out.seg.back();
                if (prev.slope == slp && prev.val + prev.slope * (t0 - prev.t) == val) continue;
            }
            out.seg.push_back({t0, val, slp});
        }
        return out;
    }

    // 求两条边界的上包络，表示左方在两个选项间取较大值。
    static PLBoundary max_envelope(const PLBoundary &A, const PLBoundary &B) {
        return pointwise_minmax(A, B, true);
    }
    // 求两条边界的下包络，表示右方在两个选项间取较小值。
    static PLBoundary min_envelope(const PLBoundary &A, const PLBoundary &B) {
        return pointwise_minmax(A, B, false);
    }
};

struct Thermograph {
    PLBoundary left_wall;
    PLBoundary right_wall;
    Rational mean;
    Rational temperature;
};

class PartizanArena {
public:
    struct Node {
        std::vector<int> L, R;
        // 按左右后继编号列表的字典序给节点排序，供去重表查找同一结构，与博弈值偏序无关。
        bool operator<(const Node &o) const {
            return (L != o.L) ? (L < o.L) : (R < o.R);
        }
    };

    enum class Outcome { P, N, L, R };

    std::vector<Node> nodes;
    std::map<Node, int> intern;
    std::map<std::pair<int, int>, bool> leq_cache;
    std::map<std::pair<int, int>, int> add_cache;
    std::map<int, int> neg_cache;
    std::map<int, int> canon_cache;
    std::vector<int> nim_ids;

    int ZERO = -1, STAR = -1, UP = -1, DOWN = -1;

    // 建立非对称短博弈的节点池，并预建零、星、上箭头和下箭头四个基本局面。
    PartizanArena() {
        ZERO = raw_make({}, {});
        canon_cache[ZERO] = ZERO;
        nim_ids.push_back(ZERO);
        STAR = raw_make({ZERO}, {ZERO});
        nim_ids.push_back(STAR);
        UP = make_canonical({ZERO}, {STAR});
        DOWN = make_canonical({STAR}, {ZERO});
    }

    // 按左右两方的后继编号创建或复用局面，只对各列表排序去重，返回池内 0 基节点编号。
    int raw_make(std::vector<int> L, std::vector<int> R) {
        detail_pt::sort_unique(L);
        detail_pt::sort_unique(R);
        Node key{std::move(L), std::move(R)};
        if (auto it = intern.find(key); it != intern.end()) return it->second;
        int id = static_cast<int>(nodes.size());
        intern[key] = id;
        nodes.push_back(std::move(key));
        return id;
    }

    // 将整数 n 构造成一方可连续走 |n| 步的局面，正数对应左方，负数对应右方。
    int integer(long long n) {
        if (n == 0) return ZERO;
        int cur = ZERO;
        if (n > 0) {
            for (long long i = 0; i < n; ++i) {
                cur = raw_make({cur}, {});
                canon_cache[cur] = cur;
            }
            return cur;
        }
        for (long long i = 0; i < -n; ++i) {
            cur = raw_make({}, {cur});
            canon_cache[cur] = cur;
        }
        return cur;
    }

    // 把二进有理数精确转换为最简分数，要求约分后的分母指数小于 62。
    static Rational to_rational(const DyadicRational<long long> &d) {
        if (d.frac == 0) return Rational(d.integ, 1);
        int tz = std::countr_zero(d.frac);
        int p = DyadicRational<long long>::FracLen - tz;
        assert(p < 62);
        unsigned long long f = d.frac >> tz;
        long long num = d.integ * (1LL << p) + static_cast<long long>(f);
        return Rational(num, 1LL << p);
    }

    // 将二进有理数转为本节点池中等值的标准形局面，返回节点编号。
    int from_dyadic(const DyadicRational<long long> &d) {
        return from_rational_dyadic(to_rational(d));
    }

    // 构造数值为 num/2ᵏ 的局面，k≥0。非整数通过相邻的两侧二进有理数递归构造。
    int dyadic(long long num, int k = 0) {
        while (k > 0 && (num % 2 == 0)) {
            num /= 2;
            --k;
        }
        if (k <= 0) return integer(num);
        int l = dyadic((num - 1) / 2, k - 1);
        int r = dyadic((num + 1) / 2, k - 1);
        return make_canonical({l}, {r});
    }

    // 把最简分母为 2 的幂的分数转成等值局面，返回节点编号。
    int from_rational_dyadic(Rational r) {
        long long d = r.den;
        int k = 0;
        while ((d & 1LL) == 0) {
            d >>= 1;
            ++k;
        }
        assert(d == 1);
        return dyadic(r.num, k);
    }

    // 构造并缓存大小为 m 的尼姆堆对应的局面 *m，m≥0，双方均可走到任意更小的堆。
    int nimber(int m) {
        while (static_cast<int>(nim_ids.size()) <= m) {
            std::vector<int> opts(nim_ids.begin(), nim_ids.end());
            nim_ids.push_back(make_canonical(opts, opts));
        }
        return nim_ids[m];
    }

    // 判断短博弈偏序下 g≤h 是否成立。若 g 能左走到不小于 h 的局面或 h 能右走到不大于 g 的局面则不成立。
    bool leq(int g, int h) {
        if (g == h) return true;
        auto key = std::make_pair(g, h);
        if (auto it = leq_cache.find(key); it != leq_cache.end()) return it->second;
        for (int gl : nodes[g].L) if (leq(h, gl)) return leq_cache[key] = false;
        for (int hr : nodes[h].R) if (leq(hr, g)) return leq_cache[key] = false;
        return leq_cache[key] = true;
    }

    // 判断 g≥h，即左方在差局 g−h 中后走能否获胜。
    bool geq(int g, int h) { return leq(h, g); }
    // 判断两局是否等值，允许节点编号和走法结构不同。
    bool equiv(int g, int h) { return leq(g, h) && leq(h, g); }
    // 判断 g 是否严格小于 h，不可比时也返回假。
    bool lt(int g, int h) { return leq(g, h) && !leq(h, g); }
    // 判断 g 是否严格大于 h，不可比时也返回假。
    bool gt(int g, int h) { return leq(h, g) && !leq(g, h); }
    // 判断 g 与 h 是否不可比，等价于差局 g−h 由先走者获胜。
    bool fuzzy(int g, int h) { return !leq(g, h) && !leq(h, g); }

    // 判定正常规则下的胜负类型。P 为后手胜，N 为先手胜，L、R 分别表示左方、右方无论先后手都胜。
    Outcome outcome(int g) {
        bool ge0 = geq(g, ZERO);
        bool le0 = leq(g, ZERO);
        if (ge0 && le0) return Outcome::P;
        if (ge0) return Outcome::L;
        if (le0) return Outcome::R;
        return Outcome::N;
    }

    // 交换整棵博弈树中左右双方的走法，返回负局面 −g 的编号。
    int neg(int g) {
        if (g == ZERO) return ZERO;
        if (auto it = neg_cache.find(g); it != neg_cache.end()) return it->second;
        std::vector<int> L, R; for (int gr : nodes[g].R) L.push_back(neg(gr));
        for (int gl : nodes[g].L) R.push_back(neg(gl));
        return neg_cache[g] = raw_make(std::move(L), std::move(R));
    }

    // 枚举每步只走一个分量的和局 g+h，复用已算结果，当前节点暂不化简。
    int add_raw(int g, int h) {
        if (g == ZERO) return h;
        if (h == ZERO) return g;
        if (g > h) std::swap(g, h);
        auto key = std::make_pair(g, h);
        if (auto it = add_cache.find(key); it != add_cache.end()) return it->second;
        std::vector<int> L, R; for (int gl : nodes[g].L) L.push_back(add(gl, h));
        for (int hl : nodes[h].L) L.push_back(add(g, hl));
        for (int gr : nodes[g].R) R.push_back(add(gr, h));
        for (int hr : nodes[h].R) R.push_back(add(g, hr));
        return add_cache[key] = raw_make(std::move(L), std::move(R));
    }

    // 求两局的不交和，返回化为标准形后的节点编号。
    int add(int g, int h) { return canonicalize(add_raw(g, h)); }
    // 通过相加 g 与 −h 构造差局，便于比较两局的优劣。
    int sub(int g, int h) { return add(g, neg(h)); }

    // 删去受支配的后继。左方保留极大选项，右方保留极小选项，等值时保留较小编号。
    std::vector<int> prune_dominated(const std::vector<int> &opts, bool keep_max) {
        std::vector<int> res;
        for (int a : opts) {
            bool dominated = false;
            for (int b : opts) if (a != b) {
                bool cmp = keep_max ? leq(a, b) : leq(b, a);
                if (cmp) {
                    if (!equiv(a, b) || b < a) {
                        dominated = true;
                        break;
                    }
                }
            }
            if (!dominated) res.push_back(a);
        }
        detail_pt::sort_unique(res);
        return res;
    }

    // 将左右后继归约为标准形，反复删除受支配选项并绕过可逆走法，返回所得局面编号。
    int make_canonical(std::vector<int> L, std::vector<int> R) {
        for (int &x : L) x = canonicalize(x);
        for (int &x : R) x = canonicalize(x);
        while (true) {
            L = prune_dominated(L, true);
            R = prune_dominated(R, false);
            int cur = raw_make(L, R);
            bool changed = false;

            // 若左走后右方能应到不大于当前局面的状态，则改用该应答局面的全部左选项。
            std::vector<int> next_L;
            for (int gl : L) {
                int rev = -1;
                for (int glr : nodes[gl].R) if (leq(glr, cur)) {
                    rev = glr;
                    break;
                }
                if (rev != -1) {
                    changed = true;
                    for (int x : nodes[rev].L) next_L.push_back(canonicalize(x));
                } else {
                    next_L.push_back(gl);
                }
            }

            // 对称地，右走后左方若能应到不小于当前局面的状态，则展开应答局面的右选项。
            std::vector<int> next_R;
            for (int gr : R) {
                int rev = -1;
                for (int grl : nodes[gr].L) if (leq(cur, grl)) {
                    rev = grl;
                    break;
                }
                if (rev != -1) {
                    changed = true;
                    for (int x : nodes[rev].R) next_R.push_back(canonicalize(x));
                } else {
                    next_R.push_back(gr);
                }
            }
            if (!changed) {
                canon_cache[cur] = cur;
                return cur;
            }
            L = std::move(next_L);
            R = std::move(next_R);
        }
    }

    // 查找局面 g 对应的标准形编号，首次计算后缓存。
    int canonicalize(int g) {
        if (auto it = canon_cache.find(g); it != canon_cache.end()) return it->second;
        int c = make_canonical(nodes[g].L, nodes[g].R);
        return canon_cache[g] = c;
    }

    // 判断 g 是否等价于数，若是则返回其二进有理数值。返回标志为假时忽略第二项。
    std::pair<bool, Rational> as_number(int g) {
        g = canonicalize(g);
        if (g == ZERO) return {true, Rational(0)};
        const auto &nd = nodes[g];
        if (nd.L.size() > 1 || nd.R.size() > 1) return {false, Rational(0)};
        Rational lval, rval;
        if (!nd.L.empty()) {
            auto [ok, v] = as_number(nd.L[0]);
            if (!ok) return {false, Rational(0)};
            lval = v;
        }
        if (!nd.R.empty()) {
            auto [ok, v] = as_number(nd.R[0]);
            if (!ok) return {false, Rational(0)};
            rval = v;
        }
        if (nd.R.empty()) {
            long long k = (lval.num >= 0) ? (lval.num / lval.den + 1) : 0;
            return {true, Rational(k)};
        }
        if (nd.L.empty()) {
            long long k = (rval.num <= 0) ? ((rval.num - rval.den + 1) / rval.den - 1) : 0;
            return {true, Rational(k)};
        }
        if (lval >= rval) return {false, Rational(0)};
        // 若开区间内有整数，选取最接近零的一个。
        if (lval < Rational(0) && Rational(0) < rval) return {true, Rational(0)};
        // 对正分母做向下取整，结果加一即严格大于左端点的最小整数。
        auto floor_div = [](long long a, long long b) {
            return a >= 0 ? a / b : -((-a + b - 1) / b);
        };
        // 对正分母做向上取整，结果减一即严格小于右端点的最大整数。
        auto ceil_div = [](long long a, long long b) {
            return a >= 0 ? (a + b - 1) / b : -((-a) / b);
        };
        for (int p = 0; p < 60; ++p) {
            long long pw = 1LL << p;
            Rational sl = lval * Rational(pw), sr = rval * Rational(pw);
            long long lo = floor_div(sl.num, sl.den) + 1;
            long long hi = ceil_div(sr.num, sr.den) - 1;
            if (lo <= hi) {
                long long best_q = (lo <= 0 && 0 <= hi) ? 0 : (lo > 0 ? lo : hi);
                return {true, Rational(best_q, pw)};
            }
        }
        return {true, (lval + rval) / Rational(2)};
    }

    // 判断局面是否等价于整数，只在返回标志为真时读取第二项的整数值。
    std::pair<bool, long long> as_integer(int g) {
        auto [is_num, r] = as_number(g);
        return {is_num && r.den == 1, r.num};
    }

    // 计算局面的左右热图边界、平均值和温度。非数局面取两壁首次相遇的温度，数值局面统一记为 −1。
    Thermograph thermograph(int g) {
        g = canonicalize(g);
        if (auto [is_num, val] = as_number(g); is_num) {
            PLBoundary wall = PLBoundary::constant(val);
            return {wall, wall, val, Rational(-1)};
        }
        const auto &nd = nodes[g];
        assert(!nd.L.empty() && !nd.R.empty());

        // 左方每步付 t，取各左选项右壁减 t 后的最大值。右方同理取各右选项左壁加 t 后的最小值。
        PLBoundary L_raw, R_raw;
        for (int i = 0; i < static_cast<int>(nd.L.size()); ++i) {
            Thermograph sub = thermograph(nd.L[i]);
            PLBoundary cand = sub.right_wall.add_linear(Rational(-1));
            L_raw = (i == 0) ? cand : PLBoundary::max_envelope(L_raw, cand);
        }
        for (int i = 0; i < static_cast<int>(nd.R.size()); ++i) {
            Thermograph sub = thermograph(nd.R[i]);
            PLBoundary cand = sub.left_wall.add_linear(Rational(1));
            R_raw = (i == 0) ? cand : PLBoundary::min_envelope(R_raw, cand);
        }

        std::vector<Rational> ts; for (const auto &p : L_raw.seg) ts.push_back(p.t);
        for (const auto &p : R_raw.seg) ts.push_back(p.t);
        detail_pt::sort_unique(ts);

        // 读出温度 t 右侧的斜率，以便在相邻折点之间解出两壁相遇的位置。
        auto slope_at = [](const PLBoundary &F, Rational t) {
            int idx = 0;
            for (int i = 1; i < static_cast<int>(F.seg.size()); ++i) {
                if (F.seg[i].t <= t) idx = i;
                else break;
            }
            return F.seg[idx].slope;
        };

        Rational t_freeze(0), mean_val(0);
        bool found = false;
        if (L_raw.eval(Rational(0)) <= R_raw.eval(Rational(0))) {
            t_freeze = Rational(0);
            mean_val = (L_raw.eval(Rational(0)) + R_raw.eval(Rational(0))) / Rational(2);
            found = true;
        } else {
            for (int k = 0; k < static_cast<int>(ts.size()); ++k) {
                Rational t0 = ts[k];
                Rational l0 = L_raw.eval(t0), sl = slope_at(L_raw, t0);
                Rational r0 = R_raw.eval(t0), sr = slope_at(R_raw, t0);
                if (l0 <= r0) {
                    t_freeze = t0;
                    mean_val = l0;
                    found = true;
                    break;
                }
                if (sl < sr) {
                    Rational dt = (l0 - r0) / (sr - sl);
                    Rational tx = t0 + dt;
                    if (k + 1 == static_cast<int>(ts.size()) || tx <= ts[k + 1]) {
                        t_freeze = tx;
                        mean_val = l0 + sl * dt;
                        found = true;
                        break;
                    }
                }
            }
        }
        assert(found);

        // 保留冻结前的折线，从冻结温度起固定为平均值。
        auto cap_at_freeze = [&](const PLBoundary &F) {
            PLBoundary out;
            for (const auto &p : F.seg) if (p.t < t_freeze) out.seg.push_back(p);
            out.seg.push_back({t_freeze, mean_val, Rational(0)});
            return out;
        };

        return {cap_at_freeze(L_raw), cap_at_freeze(R_raw), mean_val, t_freeze};
    }

    // 对局面 g 冷却 t，双方走一步都付出 t。仅当 t 严格超过温度时直接取平均值，t 应为非负二进有理数。
    int cool(int g, Rational t) {
        g = canonicalize(g);
        if (as_number(g).first) return g;
        auto tg = thermograph(g);
        if (t > tg.temperature) return from_rational_dyadic(tg.mean);
        int t_game = from_rational_dyadic(t);
        std::vector<int> L, R; for (int gl : nodes[g].L) L.push_back(sub(cool(gl, t), t_game));
        for (int gr : nodes[g].R) R.push_back(add(cool(gr, t), t_game));
        return make_canonical(std::move(L), std::move(R));
    }

    // 给双方每步补贴非负二进有理数 t 以加热局面 g，纯数值局面保持不变。
    int heat(int g, Rational t) {
        g = canonicalize(g);
        if (as_number(g).first) return g;
        int t_game = from_rational_dyadic(t);
        std::vector<int> L, R; for (int gl : nodes[g].L) L.push_back(add(heat(gl, t), t_game));
        for (int gr : nodes[g].R) R.push_back(sub(heat(gr, t), t_game));
        return make_canonical(std::move(L), std::move(R));
    }

    // 用各分量的热图为指定一方建议一步，返回 {0 基分量下标,标准形中的后继编号}。
    // 若全为数值分量或没有候选走法，返回 {−1,−1}。此策略不保证最优。
    std::pair<int, int> thermostrat_move(const std::vector<int> &comps, bool for_left) {
        int m = static_cast<int>(comps.size());
        std::vector<Thermograph> ths; ths.reserve(m);
        std::vector<Rational> cand_ts{Rational(0)};
        Rational max_t(-1);
        for (int g : comps) {
            auto tg = thermograph(g);
            ths.push_back(tg);
            if (tg.temperature > max_t) max_t = tg.temperature;
            for (const auto &p : tg.left_wall.seg) cand_ts.push_back(p.t);
            for (const auto &p : tg.right_wall.seg) cand_ts.push_back(p.t);
        }
        if (max_t < Rational(0)) return {-1, -1};

        detail_pt::sort_unique(cand_ts);

        Rational best_bound = for_left ? Rational(-1000000000) : Rational(1000000000);
        Rational ambient_t(0);
        for (Rational t : cand_ts) {
            Rational sum_other(0), max_w(0);
            for (const auto &tg : ths) {
                Rational lv = tg.left_wall.eval(t), rv = tg.right_wall.eval(t);
                sum_other = sum_other + (for_left ? rv : lv);
                if (lv - rv > max_w) max_w = lv - rv;
            }
            Rational score = for_left ? (sum_other + max_w) : (sum_other - max_w);
            if (for_left ? (score > best_bound) : (score < best_bound)) {
                best_bound = score;
                ambient_t = t;
            }
        }

        int best_comp = -1;
        Rational best_w(-1);
        for (int i = 0; i < m; ++i) if (!(ths[i].temperature < Rational(0))) {
            Rational w = ths[i].left_wall.eval(ambient_t) - ths[i].right_wall.eval(ambient_t);
            if (w > best_w) {
                best_w = w;
                best_comp = i;
            }
        }
        if (best_comp == -1) return {-1, -1};

        int cg = canonicalize(comps[best_comp]);
        const auto &opts = for_left ? nodes[cg].L : nodes[cg].R;
        if (opts.empty()) return {-1, -1};
        int chosen = opts[0];
        Rational best_opt = for_left ? thermograph(chosen).right_wall.eval(ambient_t)
                                     : thermograph(chosen).left_wall.eval(ambient_t);
        for (int nxt : opts) {
            Rational v = for_left ? thermograph(nxt).right_wall.eval(ambient_t)
                                  : thermograph(nxt).left_wall.eval(ambient_t);
            if (for_left ? (v > best_opt) : (v < best_opt)) {
                best_opt = v;
                chosen = nxt;
            }
        }
        return {best_comp, chosen};
    }

    // 递归计算全小博弈的原子权，返回代表该权值的局面编号。整数修正仅搜索初值上下各 64 的范围。
    int atomic_weight(int g) {
        g = canonicalize(g);
        if (g == ZERO) return ZERO;

        std::set<int> vis;
        // 收集局面自身及所有可达后继，用于挑选未出现过的尼姆堆作比较。
        auto collect = [&](auto &&self, int u) -> void {
            if (!vis.insert(u).second) return;
            for (int v : nodes[u].L) self(self, v);
            for (int v : nodes[u].R) self(self, v);
        };
        collect(collect, g);

        int remote_m = 1;
        while (vis.count(nimber(remote_m))) ++remote_m;
        int far_star = nimber(remote_m);

        int two = integer(2);
        std::vector<int> a_minus_2, d_plus_2;
        for (int gl : nodes[g].L) a_minus_2.push_back(sub(atomic_weight(gl), two));
        for (int gr : nodes[g].R) d_plus_2.push_back(add(atomic_weight(gr), two));
        int g0 = make_canonical(a_minus_2, d_plus_2);

        auto [is_int, int_v] = as_integer(g0);
        if (!is_int) return g0;

        if (gt(g, far_star)) {
            long long hi = int_v + 64, lo = int_v - 64;
            for (long long n = hi; n >= lo; --n) {
                int ng = integer(n);
                bool ge_all = true;
                for (int d : d_plus_2) if (!geq(ng, d)) { ge_all = false; break; }
                if (!ge_all) return ng;
            }
        } else if (lt(g, far_star)) {
            long long lo = int_v - 64, hi = int_v + 64;
            for (long long n = lo; n <= hi; ++n) {
                int ng = integer(n);
                bool le_all = true;
                for (int a : a_minus_2) if (!leq(ng, a)) { le_all = false; break; }
                if (!le_all) return ng;
            }
        }
        return g0;
    }

    // 求 h×w 空棋盘上左方竖放、右方横放多米诺骨牌的局面编号。至多 64 格，搜索量随格数指数增长。
    int domineering(int h, int w) {
        std::map<uint64_t, int> memo;
        // 按行优先将已占格记入 mask，枚举不重叠的竖放和横放并缓存标准形。
        auto solve = [&](auto &&self, uint64_t mask) -> int {
            if (auto it = memo.find(mask); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int r = 0; r < h; ++r) {
                for (int c = 0; c < w; ++c) {
                    int b0 = r * w + c;
                    if ((mask >> b0) & 1ULL) continue;
                    if (r + 1 < h) {
                        int b1 = (r + 1) * w + c;
                        if (!((mask >> b1) & 1ULL)) {
                            L.push_back(self(self, mask | (1ULL << b0) | (1ULL << b1)));
                        }
                    }
                    if (c + 1 < w) {
                        int b1 = r * w + (c + 1);
                        if (!((mask >> b1) & 1ULL)) {
                            R.push_back(self(self, mask | (1ULL << b0) | (1ULL << b1)));
                        }
                    }
                }
            }
            return memo[mask] = make_canonical(std::move(L), std::move(R));
        };
        return solve(solve, 0ULL);
    }

    // 求一维蟾蜍与青蛙游戏的局面编号。左方 T 向右，右方 F 向左，点号表示空位。
    int toads_and_frogs(const std::string &init) {
        std::map<std::string, int> memo;
        int n = static_cast<int>(init.size());
        // 枚举前进一步或跳过一个对方棋子的走法，用棋盘字符串记忆化各局面。
        auto solve = [&](auto &&self, const std::string &s) -> int {
            if (auto it = memo.find(s); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int i = 0; i < n; ++i) if (s[i] == 'T') {
                if (i + 1 < n && s[i + 1] == '.') {
                    std::string t = s; std::swap(t[i], t[i + 1]);
                    L.push_back(self(self, t));
                } else if (i + 2 < n && s[i + 1] == 'F' && s[i + 2] == '.') {
                    std::string t = s; std::swap(t[i], t[i + 2]);
                    L.push_back(self(self, t));
                }
            } else if (s[i] == 'F') {
                if (i - 1 >= 0 && s[i - 1] == '.') {
                    std::string t = s; std::swap(t[i], t[i - 1]);
                    R.push_back(self(self, t));
                } else if (i - 2 >= 0 && s[i - 1] == 'T' && s[i - 2] == '.') {
                    std::string t = s; std::swap(t[i], t[i - 2]);
                    R.push_back(self(self, t));
                }
            }
            return memo[s] = make_canonical(std::move(L), std::move(R));
        };
        return solve(solve, init);
    }
};

}
