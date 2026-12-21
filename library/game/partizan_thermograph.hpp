

#include <bit>
#include <cassert>
#include <limits>
#include <string>
#include <type_traits>

namespace cp {

// Dyadic Rational: x = integ + frac / 2^FracLen
// Adapted in hitonanode / AtCoder Library style with O(1) bit-based simplest surreal number {l | r}
template <class Int = long long, class Uint = unsigned long long>
struct DyadicRational {
    static_assert(std::is_signed_v<Int>, "Int must be signed");
    static_assert(std::is_unsigned_v<Uint>, "Uint must be unsigned");

    Int integ;
    Uint frac;

    static constexpr int FracLen = std::numeric_limits<Uint>::digits - 1;
    static constexpr Uint denom = Uint(1) << FracLen;

    constexpr DyadicRational(Int x = 0) noexcept : integ(x), frac(0) {}

    static constexpr DyadicRational from_parts(Int i, Uint f) noexcept {
        DyadicRational res(i);
        res.frac = f;
        return res;
    }

    static constexpr DyadicRational inf() noexcept {
        return DyadicRational(std::numeric_limits<Int>::max() / 4);
    }
    static constexpr DyadicRational neg_inf() noexcept {
        return DyadicRational(std::numeric_limits<Int>::min() / 4);
    }

    double to_double() const noexcept { return static_cast<double>(integ) + static_cast<double>(frac) / denom; }

    std::string to_string() const {
        if (frac == 0) return std::to_string(integ);
        int tz = 0;
        Uint f = frac;
        while ((f & 1) == 0) {
            f >>= 1;
            ++tz;
        }
        int p = FracLen - tz;
        // Exact numerator: integ * 2^p + f
        if (p < 62) {
            long long num = static_cast<long long>(integ) * (1LL << p) + static_cast<long long>(f);
            return std::to_string(num) + "/" + std::to_string(1LL << p);
        }
        return std::to_string(to_double());
    }

    constexpr bool operator==(const DyadicRational &r) const noexcept { return integ == r.integ && frac == r.frac; }
    constexpr bool operator!=(const DyadicRational &r) const noexcept { return !(*this == r); }
    constexpr bool operator<(const DyadicRational &r) const noexcept {
        return integ != r.integ ? integ < r.integ : frac < r.frac;
    }
    constexpr bool operator<=(const DyadicRational &r) const noexcept { return (*this < r) || (*this == r); }
    constexpr bool operator>(const DyadicRational &r) const noexcept { return r < *this; }
    constexpr bool operator>=(const DyadicRational &r) const noexcept { return r <= *this; }

    constexpr DyadicRational operator+(const DyadicRational &r) const noexcept {
        Int i = integ + r.integ;
        Uint f = frac + r.frac;
        if (f >= denom) {
            ++i;
            f -= denom;
        }
        return from_parts(i, f);
    }

    constexpr DyadicRational operator-(const DyadicRational &r) const noexcept {
        Int i = integ - r.integ;
        Uint f = frac - r.frac;
        if (frac < r.frac) {
            --i;
            f += denom;
        }
        return from_parts(i, f);
    }

    constexpr DyadicRational operator-() const noexcept { return DyadicRational(0) - *this; }
    constexpr DyadicRational &operator+=(const DyadicRational &r) noexcept { return *this = *this + r; }
    constexpr DyadicRational &operator-=(const DyadicRational &r) noexcept { return *this = *this - r; }

    DyadicRational right_child() const noexcept {
        if (frac == 0) {
            if (integ >= 0) return DyadicRational(integ + 1);
            return from_parts(integ, Uint(1) << (FracLen - 1));
        }
        int d = std::countr_zero(frac);
        return from_parts(integ, frac ^ (Uint(1) << (d - 1)));
    }

    DyadicRational left_child() const noexcept {
        if (frac == 0) {
            if (integ <= 0) return DyadicRational(integ - 1);
            return from_parts(integ - 1, Uint(1) << (FracLen - 1));
        }
        int d = std::countr_zero(frac);
        return from_parts(integ, frac ^ (Uint(3) << (d - 1)));
    }

    // Conway's Simplicity Rule: simplest surreal number strictly between l and r (l < r)
    static DyadicRational simplest(DyadicRational l, DyadicRational r,
                                   bool include_l = false, bool include_r = false) {
        if (include_l && l != neg_inf()) l = l - from_parts(0, 2);
        if (include_r && r != inf()) r = r + from_parts(0, 2);
        assert(l < r);
        if (r.integ < 0) return -simplest(-r, -l);

        Int lo = l.integ + 1;
        Int hi = (r.frac == 0 ? r.integ - 1 : r.integ);
        if (lo <= 0 && 0 <= hi) return DyadicRational(0);
        if (lo <= hi && 0 <= lo) return DyadicRational(lo);
        if (lo <= hi && hi <= 0) return DyadicRational(hi);

        // Both l and r lie in [l.integ, l.integ + 1]
        Uint fl = l.frac + 1;
        Uint fr = (r.frac == 0 ? denom - 1 : r.frac - 1);
        if (fl == fr) return from_parts(l.integ, fl);
        int k = (std::numeric_limits<Uint>::digits - 1) - std::countl_zero(static_cast<Uint>(fl ^ fr));
        fr &= ~((Uint(1) << k) - 1);
        return from_parts(l.integ, fr);
    }
};

} // namespace cp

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

namespace cp {

namespace detail_pt {
template <class Vec>
inline void sort_unique(Vec &v) {
    std::ranges::sort(v);
    v.erase(std::ranges::unique(v).begin(), v.end());
}
} // namespace detail_pt

// Exact rational arithmetic for thermographs, cooling, heating, and atomic weights.
struct Rational {
    long long num;
    long long den;

    constexpr Rational(long long n = 0, long long d = 1) noexcept : num(n), den(d) {
        normalize();
    }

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

    constexpr Rational operator-() const noexcept { return Rational(-num, den); }
    constexpr Rational operator+(const Rational &o) const noexcept {
        __int128 n = static_cast<__int128>(num) * o.den + static_cast<__int128>(o.num) * den;
        __int128 d = static_cast<__int128>(den) * o.den;
        __int128 g = std::gcd(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }
    constexpr Rational operator-(const Rational &o) const noexcept { return *this + (-o); }
    constexpr Rational operator*(const Rational &o) const noexcept {
        __int128 n = static_cast<__int128>(num) * o.num;
        __int128 d = static_cast<__int128>(den) * o.den;
        __int128 g = std::gcd(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }
    constexpr Rational operator/(const Rational &o) const noexcept {
        assert(o.num != 0);
        __int128 n = static_cast<__int128>(num) * o.den;
        __int128 d = static_cast<__int128>(den) * o.num;
        if (d < 0) { n = -n; d = -d; }
        __int128 g = std::gcd(n < 0 ? -n : n, d);
        return Rational(static_cast<long long>(n / g), static_cast<long long>(d / g));
    }

    constexpr bool operator==(const Rational &o) const noexcept { return num == o.num && den == o.den; }
    constexpr bool operator!=(const Rational &o) const noexcept { return !(*this == o); }
    constexpr bool operator<(const Rational &o) const noexcept {
        return static_cast<__int128>(num) * o.den < static_cast<__int128>(o.num) * den;
    }
    constexpr bool operator<=(const Rational &o) const noexcept { return !(o < *this); }
    constexpr bool operator>(const Rational &o) const noexcept { return o < *this; }
    constexpr bool operator>=(const Rational &o) const noexcept { return !(*this < o); }

    double to_double() const noexcept { return static_cast<double>(num) / static_cast<double>(den); }
    std::string to_string() const {
        if (den == 1) return std::to_string(num);
        return std::to_string(num) + "/" + std::to_string(den);
    }
};

// Piecewise-linear trajectory f(t) on t in [0, +inf):
// f(t) = seg[i].val + seg[i].slope * (t - seg[i].t) for t in [seg[i].t, seg[i+1].t).
struct PLBoundary {
    struct Piece {
        Rational t, val, slope;
    };
    std::vector<Piece> seg;

    static PLBoundary constant(Rational c) {
        return {{{Rational(0), c, Rational(0)}}};
    }

    Rational eval(Rational t) const {
        assert(!seg.empty() && t >= seg[0].t);
        int idx = 0;
        for (int i = 1; i < static_cast<int>(seg.size()); ++i) {
            if (seg[i].t <= t) idx = i;
            else break;
        }
        return seg[idx].val + seg[idx].slope * (t - seg[idx].t);
    }

    PLBoundary add_linear(Rational dslope) const {
        PLBoundary res;
        res.seg.reserve(seg.size());
        for (const auto &p : seg) res.seg.push_back({p.t, p.val + dslope * p.t, p.slope + dslope});
        return res;
    }

    static PLBoundary pointwise_minmax(const PLBoundary &A, const PLBoundary &B, bool take_max) {
        std::vector<Rational> ts; for (const auto &p : A.seg) ts.push_back(p.t);
        for (const auto &p : B.seg) ts.push_back(p.t);
        detail_pt::sort_unique(ts);

        auto slope_at = [](const PLBoundary &F, Rational t) {
            int idx = 0;
            for (int i = 1; i < static_cast<int>(F.seg.size()); ++i) {
                if (F.seg[i].t <= t) idx = i;
                else break;
            }
            return F.seg[idx].slope;
        };

        // Collect all intersection t's on each interval [ts[k], ts[k+1]] (and tail)
        std::vector<Rational> events = ts;
        for (int k = 0; k < static_cast<int>(ts.size()); ++k) {
            Rational t0 = ts[k];
            Rational va = A.eval(t0), sa = slope_at(A, t0);
            Rational vb = B.eval(t0), sb = slope_at(B, t0);
            if (sa != sb) {
                // va + sa*(t - t0) = vb + sb*(t - t0) => (vb - va)/(sa - sb) = dt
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

    static PLBoundary max_envelope(const PLBoundary &A, const PLBoundary &B) {
        return pointwise_minmax(A, B, true);
    }
    static PLBoundary min_envelope(const PLBoundary &A, const PLBoundary &B) {
        return pointwise_minmax(A, B, false);
    }
};

struct Thermograph {
    PLBoundary left_wall;
    PLBoundary right_wall;
    Rational mean;
    Rational temperature; // -1 denotes a pure number (cold at all temperatures)
};

// Arena-backed full Combinatorial Game Theory solver for short Partizan games.
// Supports arbitrary {L | R}, partial order comparison, canonical form reduction
// (dominated options & reversible moves), addition, Thermography, Cooling, Heating,
// Thermostrat optimal component choice, and All-Small Norton Atomic Weights.
class PartizanArena {
public:
    struct Node {
        std::vector<int> L, R;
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

    PartizanArena() {
        ZERO = raw_make({}, {});
        canon_cache[ZERO] = ZERO;
        nim_ids.push_back(ZERO);
        STAR = raw_make({ZERO}, {ZERO});
        nim_ids.push_back(STAR);
        UP = make_canonical({ZERO}, {STAR});
        DOWN = make_canonical({STAR}, {ZERO});
    }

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

    static Rational to_rational(const DyadicRational<long long> &d) {
        if (d.frac == 0) return Rational(d.integ, 1);
        int tz = std::countr_zero(d.frac);
        int p = DyadicRational<long long>::FracLen - tz;
        assert(p < 62);
        unsigned long long f = d.frac >> tz;
        long long num = d.integ * (1LL << p) + static_cast<long long>(f);
        return Rational(num, 1LL << p);
    }

    int from_dyadic(const DyadicRational<long long> &d) {
        return from_rational_dyadic(to_rational(d));
    }

    // Constructs dyadic rational num / 2^k cleanly.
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

    int nimber(int m) {
        while (static_cast<int>(nim_ids.size()) <= m) {
            std::vector<int> opts(nim_ids.begin(), nim_ids.end());
            nim_ids.push_back(make_canonical(opts, opts));
        }
        return nim_ids[m];
    }

    // Conway's partial order G <= H: (no G^L >= H) and (no H^R <= G)
    bool leq(int g, int h) {
        if (g == h) return true;
        auto key = std::make_pair(g, h);
        if (auto it = leq_cache.find(key); it != leq_cache.end()) return it->second;
        for (int gl : nodes[g].L) if (leq(h, gl)) return leq_cache[key] = false;
        for (int hr : nodes[h].R) if (leq(hr, g)) return leq_cache[key] = false;
        return leq_cache[key] = true;
    }

    bool geq(int g, int h) { return leq(h, g); }
    bool equiv(int g, int h) { return leq(g, h) && leq(h, g); }
    bool lt(int g, int h) { return leq(g, h) && !leq(h, g); }
    bool gt(int g, int h) { return leq(h, g) && !leq(g, h); }
    bool fuzzy(int g, int h) { return !leq(g, h) && !leq(h, g); }

    Outcome outcome(int g) {
        bool ge0 = geq(g, ZERO);
        bool le0 = leq(g, ZERO);
        if (ge0 && le0) return Outcome::P;
        if (ge0) return Outcome::L;
        if (le0) return Outcome::R;
        return Outcome::N;
    }

    int neg(int g) {
        if (g == ZERO) return ZERO;
        if (auto it = neg_cache.find(g); it != neg_cache.end()) return it->second;
        std::vector<int> L, R; for (int gr : nodes[g].R) L.push_back(neg(gr));
        for (int gl : nodes[g].L) R.push_back(neg(gl));
        return neg_cache[g] = raw_make(std::move(L), std::move(R));
    }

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

    int add(int g, int h) { return canonicalize(add_raw(g, h)); }
    int sub(int g, int h) { return add(g, neg(h)); }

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

    // Reduces {L | R} to Conway canonical form (eliminating dominated & reversible options).
    int make_canonical(std::vector<int> L, std::vector<int> R) {
        for (int &x : L) x = canonicalize(x);
        for (int &x : R) x = canonicalize(x);
        while (true) {
            L = prune_dominated(L, true);
            R = prune_dominated(R, false);
            int cur = raw_make(L, R);
            bool changed = false;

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

    int canonicalize(int g) {
        if (auto it = canon_cache.find(g); it != canon_cache.end()) return it->second;
        int c = make_canonical(nodes[g].L, nodes[g].R);
        return canon_cache[g] = c;
    }

    // Detects if canonical game g is a pure number and extracts its rational value.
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
        // Conway Simplicity Rule: if an integer lies strictly in (lval, rval), pick closest to 0;
        // otherwise pick unique q / 2^p with smallest p >= 1 strictly inside (lval, rval).
        if (lval < Rational(0) && Rational(0) < rval) return {true, Rational(0)};
        auto floor_div = [](long long a, long long b) {
            return a >= 0 ? a / b : -((-a + b - 1) / b);
        };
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

    std::pair<bool, long long> as_integer(int g) {
        auto [is_num, r] = as_number(g);
        return {is_num && r.den == 1, r.num};
    }

    // Computes exact Thermograph (Left wall, Right wall, Mean value, Temperature).
    Thermograph thermograph(int g) {
        g = canonicalize(g);
        if (auto [is_num, val] = as_number(g); is_num) {
            PLBoundary wall = PLBoundary::constant(val);
            return {wall, wall, val, Rational(-1)};
        }
        const auto &nd = nodes[g];
        assert(!nd.L.empty() && !nd.R.empty());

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

        // Find smallest t >= 0 where L_raw(t) <= R_raw(t)
        std::vector<Rational> ts; for (const auto &p : L_raw.seg) ts.push_back(p.t);
        for (const auto &p : R_raw.seg) ts.push_back(p.t);
        detail_pt::sort_unique(ts);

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

        auto cap_at_freeze = [&](const PLBoundary &F) {
            PLBoundary out;
            for (const auto &p : F.seg) if (p.t < t_freeze) out.seg.push_back(p);
            out.seg.push_back({t_freeze, mean_val, Rational(0)});
            return out;
        };

        return {cap_at_freeze(L_raw), cap_at_freeze(R_raw), mean_val, t_freeze};
    }

    // Conway Cooling: G_t = {G^L_t - t | G^R_t + t} for t <= t(G), or mast(G) for t > t(G).
    // Requires dyadic temperature t.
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

    // Norton Heating (inverse of Cooling): \int^t G = { \int^t G^L + t | \int^t G^R - t } unless number.
    int heat(int g, Rational t) {
        g = canonicalize(g);
        if (as_number(g).first) return g;
        int t_game = from_rational_dyadic(t);
        std::vector<int> L, R; for (int gl : nodes[g].L) L.push_back(add(heat(gl, t), t_game));
        for (int gr : nodes[g].R) R.push_back(sub(heat(gr, t), t_game));
        return make_canonical(std::move(L), std::move(R));
    }

    // Thermostrat move selector on a sum G_0 + G_1 + ... + G_{k-1} for Left (for_left = true) or Right.
    // Returns {component_idx, next_component_game_id} (or {-1, -1} if all components are numbers).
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
        if (max_t < Rational(0)) return {-1, -1}; // All pure numbers: no active move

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

    // Conway's Atomic Weight Calculus (Winning Ways Vol. 1 Ch. 8) for All-Small games.
    int atomic_weight(int g) {
        g = canonicalize(g);
        if (g == ZERO) return ZERO;

        // Collect all subpositions to select a safe remote star *M not present in g.
        std::set<int> vis;
        auto collect = [&](this auto &&self, int u) -> void {
            if (!vis.insert(u).second) return;
            for (int v : nodes[u].L) self(v);
            for (int v : nodes[u].R) self(v);
        };
        collect(g);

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
            // Largest integer strictly not >= all D + 2 (i.e. exists d in D+2 with not (n >= d))
            long long hi = int_v + 64, lo = int_v - 64;
            for (long long n = hi; n >= lo; --n) {
                int ng = integer(n);
                bool ge_all = true;
                for (int d : d_plus_2) if (!geq(ng, d)) { ge_all = false; break; }
                if (!ge_all) return ng;
            }
        } else if (lt(g, far_star)) {
            // Least integer strictly not <= all A - 2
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

    // Convenience canonical builder for small board games (Domineering, Toads-and-Frogs, Snort, Col).
    int domineering(int h, int w) {
        std::map<uint64_t, int> memo;
        auto solve = [&](this auto &&self, uint64_t mask) -> int {
            if (auto it = memo.find(mask); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int r = 0; r < h; ++r) {
                for (int c = 0; c < w; ++c) {
                    int b0 = r * w + c;
                    if ((mask >> b0) & 1ULL) continue;
                    // Left places vertical domino: (r, c) & (r+1, c)
                    if (r + 1 < h) {
                        int b1 = (r + 1) * w + c;
                        if (!((mask >> b1) & 1ULL)) {
                            L.push_back(self(mask | (1ULL << b0) | (1ULL << b1)));
                        }
                    }
                    // Right places horizontal domino: (r, c) & (r, c+1)
                    if (c + 1 < w) {
                        int b1 = r * w + (c + 1);
                        if (!((mask >> b1) & 1ULL)) {
                            R.push_back(self(mask | (1ULL << b0) | (1ULL << b1)));
                        }
                    }
                }
            }
            return memo[mask] = make_canonical(std::move(L), std::move(R));
        };
        return solve(0ULL);
    }

    int toads_and_frogs(const std::string &init) {
        std::map<std::string, int> memo;
        int n = static_cast<int>(init.size());
        auto solve = [&](this auto &&self, const std::string &s) -> int {
            if (auto it = memo.find(s); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int i = 0; i < n; ++i) if (s[i] == 'T') {
                if (i + 1 < n && s[i + 1] == '.') {
                    std::string t = s; std::swap(t[i], t[i + 1]);
                    L.push_back(self(t));
                } else if (i + 2 < n && s[i + 1] == 'F' && s[i + 2] == '.') {
                    std::string t = s; std::swap(t[i], t[i + 2]);
                    L.push_back(self(t));
                }
            } else if (s[i] == 'F') {
                if (i - 1 >= 0 && s[i - 1] == '.') {
                    std::string t = s; std::swap(t[i], t[i - 1]);
                    R.push_back(self(t));
                } else if (i - 2 >= 0 && s[i - 1] == 'T' && s[i - 2] == '.') {
                    std::string t = s; std::swap(t[i], t[i - 2]);
                    R.push_back(self(t));
                }
            }
            return memo[s] = make_canonical(std::move(L), std::move(R));
        };
        return solve(init);
    }
};

} // namespace cp
