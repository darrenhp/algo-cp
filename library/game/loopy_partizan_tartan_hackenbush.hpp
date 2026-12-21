

#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

namespace cp {

// Nimber (GF(2^64)) in AtCoder Library / hitonanode style
// Addition: bitwise XOR
// Multiplication: Nim product over F_{2^64}
struct Nimber64 {
    using ull = unsigned long long;
    ull v;

    constexpr Nimber64(ull val = 0) noexcept : v(val) {}
    constexpr ull val() const noexcept { return v; }
    explicit constexpr operator bool() const noexcept { return v != 0; }

    constexpr Nimber64 operator+(const Nimber64 &rhs) const noexcept { return Nimber64(v ^ rhs.v); }
    constexpr Nimber64 operator-(const Nimber64 &rhs) const noexcept { return Nimber64(v ^ rhs.v); }
    constexpr Nimber64 operator-() const noexcept { return *this; }
    constexpr Nimber64 &operator+=(const Nimber64 &rhs) noexcept { return v ^= rhs.v, *this; }
    constexpr Nimber64 &operator-=(const Nimber64 &rhs) noexcept { return v ^= rhs.v, *this; }

    friend constexpr bool operator==(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v == b.v; }
    friend constexpr bool operator!=(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v != b.v; }
    friend constexpr bool operator<(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v < b.v; }

    friend std::istream &operator>>(std::istream &is, Nimber64 &x) { return is >> x.v; }
    friend std::ostream &operator<<(std::ostream &os, const Nimber64 &x) { return os << x.v; }

    Nimber64 operator*(const Nimber64 &rhs) const noexcept {
        ull ret = 0;
        const auto &tbl = tables();
        for (int d = 0; d < 8; ++d) {
            const unsigned a = (v >> (d * 8)) & 255;
            if (!a) continue;
            for (int e = 0; e < 8; ++e) {
                const unsigned b = (rhs.v >> (e * 8)) & 255;
                if (!b) continue;
                ret ^= tbl.precalc[d][e][tbl.small_table[a][b]];
            }
        }
        return Nimber64(ret);
    }

    Nimber64 &operator*=(const Nimber64 &rhs) noexcept { return *this = *this * rhs; }

    Nimber64 pow(ull e) const noexcept {
        Nimber64 res(1), base(*this);
        while (e > 0) {
            if (e & 1) res *= base;
            base *= base;
            e >>= 1;
        }
        return res;
    }

    // In GF(2^64), multiplicative group order is 2^64 - 1, so x^{-1} = x^{2^64 - 2}
    Nimber64 inv() const noexcept { return pow(~0ULL - 1); }

    Nimber64 operator/(const Nimber64 &rhs) const noexcept { return *this * rhs.inv(); }
    Nimber64 &operator/=(const Nimber64 &rhs) noexcept { return *this = *this / rhs; }

    // In characteristic 2, Frobenius automorphism x -> x^2 has inverse x^{2^63}
    Nimber64 sqrt() const noexcept { return pow(1ULL << 63); }

    // Solve x^2 + x = a over GF(2^64). Exists iff trace(a) == 0 (top bit of a is 0).
    // Returns both solutions {x, x ^ 1}, or empty vector if no solution.
    static std::vector<Nimber64> solve_quadratic_monic(Nimber64 a) {
        if ((a.v >> 63) & 1) return {};
        const auto &q = quad_table();
        ull x = q[0][a.v & 65535] ^ q[1][(a.v >> 16) & 65535] ^
                q[2][(a.v >> 32) & 65535] ^ q[3][(a.v >> 48) & 65535];
        return {Nimber64(x), Nimber64(x ^ 1)};
    }

  private:
    struct Tables {
        std::array<std::array<unsigned, 256>, 256> small_table{};
        std::array<std::array<std::array<ull, 256>, 8>, 8> precalc{};
    };

    static ull rec_mul(ull x, ull y) noexcept {
        if (x == 0 || y == 0) return 0;
        if (x < y) std::swap(x, y);
        if (y == 1) return x;
        for (int shift = 32;; shift >>= 1) {
            ull mask = (1ULL << shift) - 1;
            if (y >> shift) {
                ull v00 = rec_mul(x & mask, y & mask);
                ull v01 = rec_mul(x & mask, y >> shift);
                ull v10 = rec_mul(x >> shift, y & mask);
                ull v11 = rec_mul(x >> shift, y >> shift);
                return v00 ^ ((v01 ^ v10 ^ v11) << shift) ^ rec_mul(v11, 1ULL << (shift - 1));
            } else if (x >> shift) return (rec_mul(x >> shift, y) << shift) ^ rec_mul(x & mask, y);
        }
    }

    static const Tables &tables() {
        static const Tables tbl = []() {
            Tables t;
            for (int i = 0; i < 256; ++i) {
                for (int j = 0; j < 256; ++j) t.small_table[i][j] = static_cast<unsigned>(rec_mul(i, j));
            }
            for (int d = 0; d < 8; ++d) {
                for (int e = 0; e < 8; ++e) {
                    ull p = rec_mul(1ULL << (8 * d), 1ULL << (8 * e));
                    for (int i = 0; i < 256; ++i) t.precalc[d][e][i] = rec_mul(p, i);
                }
            }
            return t;
        }();
        return tbl;
    }

    // Precompute linear bijection f: {a : topbit(a)==0} -> {2k} with f(x)^2 + f(x) = a
    static const std::array<std::array<ull, 65536>, 4> &quad_table() {
        static const std::array<std::array<ull, 65536>, 4> q = []() {
            std::array<std::array<ull, 65536>, 4> res{};
            std::array<ull, 63> basis_x{}, basis_way{};
            for (int i = 0; i < 63; ++i) {
                Nimber64 z(1ULL << (i + 1));
                ull val = (z * z + z).v;
                ull way = 1ULL << (i + 1);
                for (int b = 62; b >= 0; --b) if ((val >> b) & 1) {
                    if (basis_x[b]) {
                        val ^= basis_x[b];
                        way ^= basis_way[b];
                    } else {
                        basis_x[b] = val;
                        basis_way[b] = way;
                        break;
                    }
                }
            }
            // Eliminate upper bits so basis_x[b] has only bit b
            for (int b = 0; b < 63; ++b) {
                for (int c = b + 1; c < 63; ++c) if ((basis_x[c] >> b) & 1) {
                    basis_x[c] ^= basis_x[b];
                    basis_way[c] ^= basis_way[b];
                }
            }
            for (int k = 0; k < 63; ++k) {
                int t = k / 16, bit = k % 16;
                ull w = basis_way[k];
                for (int s = 0; s < (1 << bit); ++s) res[t][s | (1 << bit)] = res[t][s] ^ w;
            }
            return res;
        }();
        return q;
    }
};

} // namespace cp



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

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace cp {

// -----------------------------------------------------------------------------
// 1. Blue-Red-Green Hackenbush Solver & Berlekamp LR-String Rule
//    (Winning Ways Vol. 1 Ch. 6 & Vol. 2 / Vol. 3)
// -----------------------------------------------------------------------------

enum class HackenbushColor { BLUE, RED, GREEN };

/// Exact Conway-value evaluator for finite Blue-Red-Green Hackenbush graphs
/// (up to 60 edges). Left may chop BLUE or GREEN; Right may chop RED or GREEN;
/// edges not connected to any ground vertex after a chop fall away immediately.
struct MixedHackenbush {
    struct Edge {
        int u, v;
        HackenbushColor color;
    };

    int n_verts = 0;
    std::vector<uint8_t> is_ground;
    std::vector<Edge> edges;

    MixedHackenbush() = default;
    explicit MixedHackenbush(int n, std::vector<int> ground_verts = {}) {
        init(n, ground_verts);
    }

    void init(int n, const std::vector<int> &ground_verts) {
        n_verts = n;
        is_ground.assign(n, 0);
        for (int g : ground_verts) {
            assert(0 <= g && g < n);
            is_ground[g] = 1;
        }
        edges.clear();
    }

    void set_ground(int u) {
        assert(0 <= u && u < n_verts);
        is_ground[u] = 1;
    }

    void add_edge(int u, int v, HackenbushColor c) {
        assert(0 <= u && u < n_verts && 0 <= v && v < n_verts);
        assert(edges.size() < 60);
        edges.push_back({u, v, c});
    }

    void add_edge(int u, int v, char ch) {
        if (ch == 'L' || ch == 'l' || ch == 'B' || ch == 'b') {
            add_edge(u, v, HackenbushColor::BLUE);
        } else if (ch == 'R' || ch == 'r') {
            add_edge(u, v, HackenbushColor::RED);
        } else {
            assert(ch == 'G' || ch == 'g');
            add_edge(u, v, HackenbushColor::GREEN);
        }
    }

    /// Evaluates exact canonical game ID in `arena`.
    int to_game(PartizanArena &arena) const {
        int m = static_cast<int>(edges.size());
        assert(m <= 60);
        uint64_t full = (1ULL << m) - 1ULL;
        std::map<uint64_t, int> memo;

        // Keep only edges reachable from at least one ground vertex via mask
        auto prune_grounded = [&](uint64_t mask) -> uint64_t {
            if (mask == 0) return 0;
            std::vector<uint8_t> vis(n_verts, 0);
            std::vector<int> q;
            for (int u = 0; u < n_verts; ++u) if (is_ground[u]) {
                vis[u] = 1;
                q.push_back(u);
            }
            std::vector<std::vector<std::pair<int, int>>> adj(n_verts);
            for (int i = 0; i < m; ++i) if ((mask >> i) & 1ULL) {
                adj[edges[i].u].push_back({edges[i].v, i});
                adj[edges[i].v].push_back({edges[i].u, i});
            }
            for (size_t head = 0; head < q.size(); ++head) {
                int u = q[head];
                for (auto [v, idx] : adj[u]) {
                    (void)idx;
                    if (!vis[v]) {
                        vis[v] = 1;
                        q.push_back(v);
                    }
                }
            }
            uint64_t res = 0;
            for (int i = 0; i < m; ++i) if (((mask >> i) & 1ULL) && vis[edges[i].u] && vis[edges[i].v]) res |= (1ULL << i);
            return res;
        };

        auto solve = [&](this auto &&self, uint64_t mask) -> int {
            mask = prune_grounded(mask);
            if (mask == 0) return arena.ZERO;

            // Decompose into independent components connected only via non-ground vertices
            std::vector<std::vector<int>> inc(n_verts);
            std::vector<int> active;
            for (int i = 0; i < m; ++i) if ((mask >> i) & 1ULL) {
                active.push_back(i);
                if (!is_ground[edges[i].u]) inc[edges[i].u].push_back(i);
                if (!is_ground[edges[i].v]) inc[edges[i].v].push_back(i);
            }
            std::vector<uint8_t> edge_seen(m, 0);
            std::vector<uint64_t> comps;
            for (int start_e : active) if (!edge_seen[start_e]) {
                uint64_t cmask = 0;
                std::vector<int> eq{start_e};
                edge_seen[start_e] = 1;
                for (size_t h = 0; h < eq.size(); ++h) {
                    int e = eq[h];
                    cmask |= (1ULL << e);
                    int verts[2] = {edges[e].u, edges[e].v};
                    for (int x : verts) if (!is_ground[x]) {
                        for (int ne : inc[x]) if (!edge_seen[ne]) {
                            edge_seen[ne] = 1;
                            eq.push_back(ne);
                        }
                    }
                }
                comps.push_back(cmask);
            }
            if (comps.size() > 1) {
                int sum = arena.ZERO;
                for (uint64_t c : comps) sum = arena.add(sum, self(c));
                return sum;
            }

            if (auto it = memo.find(mask); it != memo.end()) return it->second;
            std::vector<int> L, R;
            for (int e : active) {
                int child = self(mask & ~(1ULL << e));
                if (edges[e].color != HackenbushColor::RED) L.push_back(child);
                if (edges[e].color != HackenbushColor::BLUE) R.push_back(child);
            }
            return memo[mask] = arena.make_canonical(std::move(L), std::move(R));
        };

        return solve(full);
    }
};

/// O(|s|) Berlekamp Rule for a Blue-Red Hackenbush stalk anchored at index 0:
/// chars in {'L','B'} for Blue (+1), {'R'} for Red (-1). Exact dyadic value.
inline Rational berlekamp_lr_string(const std::string &s) {
    if (s.empty()) return Rational(0);
    auto sign_of = [](char c) -> int {
        if (c == 'L' || c == 'l' || c == 'B' || c == 'b') return 1;
        assert(c == 'R' || c == 'r');
        return -1;
    };
    int s0 = sign_of(s[0]);
    size_t k = 0;
    while (k < s.size() && sign_of(s[k]) == s0) ++k;
    if (k == s.size()) return Rational(static_cast<long long>(s0) * static_cast<long long>(k));

    Rational ans(static_cast<long long>(s0) * static_cast<long long>(k - 1));
    ans = ans + Rational(s0, 2);
    long long den = 4;
    for (size_t i = k + 1; i < s.size(); ++i) {
        ans = ans + Rational(sign_of(s[i]), den);
        den *= 2;
    }
    return ans;
}

// -----------------------------------------------------------------------------
// 2. Conway Overheating (Winning Ways Vol. 1 Ch. 6)
// -----------------------------------------------------------------------------

/// Computes Conway's overheating operator `\int_s^X G`:
/// - For integer `n`, returns `n * s` (preserving sum linearity);
/// - For non-integer `G`, returns `{ X + overheat(G^L) | -X + overheat(G^R) }`.
inline int overheat(PartizanArena &arena, int g, int X, int s) {
    std::map<int, int> memo;
    auto rec = [&](this auto &&self, int node) -> int {
        node = arena.canonicalize(node);
        if (auto it = memo.find(node); it != memo.end()) return it->second;
        if (auto [is_int, n] = arena.as_integer(node); is_int) {
            int step = (n >= 0) ? s : arena.neg(s);
            long long times = (n >= 0) ? n : -n;
            int acc = arena.ZERO;
            int base = step;
            while (times > 0) {
                if (times & 1LL) acc = arena.add(acc, base);
                times >>= 1;
                if (times > 0) base = arena.add(base, base);
            }
            return memo[node] = acc;
        }
        std::vector<int> L, R; L.reserve(arena.nodes[node].L.size()); R.reserve(arena.nodes[node].R.size());
        for (int gl : arena.nodes[node].L) L.push_back(arena.add(X, self(gl)));
        for (int gr : arena.nodes[node].R) R.push_back(arena.add(arena.neg(X), self(gr)));
        return memo[node] = arena.make_canonical(std::move(L), std::move(R));
    };
    return rec(g);
}

// -----------------------------------------------------------------------------
// 3. Partizan Coloring & Placement Games: Col & Snort (n <= 30)
// -----------------------------------------------------------------------------

namespace detail_lpth {

inline int solve_col_or_snort(int n,
                              const std::vector<std::pair<int, int>> &edges,
                              PartizanArena &arena,
                              bool is_snort,
                              uint32_t init_can_L,
                              uint32_t init_can_R) {
    assert(0 <= n && n <= 30);
    std::vector<uint32_t> adj(n, 0);
    for (auto [u, v] : edges) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (u != v) {
            adj[u] |= (1u << v);
            adj[v] |= (1u << u);
        }
    }

    std::map<std::pair<uint32_t, uint32_t>, int> memo;
    auto rec = [&](this auto &&self, uint32_t can_L, uint32_t can_R) -> int {
        uint32_t active = can_L | can_R;
        if (active == 0) return arena.ZERO;

        // Connected component splitting on active uncolored vertices
        uint32_t rem = active;
        std::vector<uint32_t> comps;
        while (rem) {
            int start = __builtin_ctz(rem);
            uint32_t comp = 0;
            uint32_t frontier = (1u << start);
            rem &= ~frontier;
            while (frontier) {
                int u = __builtin_ctz(frontier);
                frontier &= ~(1u << u);
                comp |= (1u << u);
                uint32_t nxt = adj[u] & rem;
                frontier |= nxt;
                rem &= ~nxt;
            }
            comps.push_back(comp);
        }
        if (comps.size() > 1) {
            int sum = arena.ZERO;
            for (uint32_t c : comps) sum = arena.add(sum, self(can_L & c, can_R & c));
            return sum;
        }

        auto key = std::make_pair(can_L, can_R);
        if (auto it = memo.find(key); it != memo.end()) return it->second;

        std::vector<int> L, R;
        for (uint32_t m = can_L; m; m &= m - 1) {
            int u = __builtin_ctz(m);
            uint32_t nL = can_L & ~(1u << u);
            uint32_t nR = can_R & ~(1u << u);
            if (is_snort) nR &= ~adj[u];
            else nL &= ~adj[u];
            L.push_back(self(nL, nR));
        }
        for (uint32_t m = can_R; m; m &= m - 1) {
            int u = __builtin_ctz(m);
            uint32_t nL = can_L & ~(1u << u);
            uint32_t nR = can_R & ~(1u << u);
            if (is_snort) nL &= ~adj[u];
            else nR &= ~adj[u];
            R.push_back(self(nL, nR));
        }
        return memo[key] = arena.make_canonical(std::move(L), std::move(R));
    };

    return rec(init_can_L, init_can_R);
}

} // namespace detail_lpth

/// Conway's Col map-coloring game: neighboring vertices cannot share a color.
inline int build_col_game(int n,
                          const std::vector<std::pair<int, int>> &edges,
                          PartizanArena &arena) {
    uint32_t mask = (n == 32) ? ~0u : ((1u << n) - 1u);
    return detail_lpth::solve_col_or_snort(n, edges, arena, false, mask, mask);
}

/// Norton's Snort territory game: neighboring vertices cannot have opposite colors.
inline int build_snort_game(int n,
                            const std::vector<std::pair<int, int>> &edges,
                            PartizanArena &arena) {
    uint32_t mask = (n == 32) ? ~0u : ((1u << n) - 1u);
    return detail_lpth::solve_col_or_snort(n, edges, arena, true, mask, mask);
}

/// Solves a partially restricted Col or Snort state given legal uncolored vertex masks.
inline int build_colored_restriction_game(int n,
                                          const std::vector<std::pair<int, int>> &edges,
                                          PartizanArena &arena,
                                          bool is_snort,
                                          uint32_t can_L,
                                          uint32_t can_R) {
    return detail_lpth::solve_col_or_snort(n, edges, arena, is_snort, can_L, can_R);
}

// -----------------------------------------------------------------------------
// 4. Tartan Theorem / Turning Corners (Winning Ways Vol. 2 Ch. 14)
// -----------------------------------------------------------------------------

/// Grundy value of a single coin at 0-indexed coordinates `coords` in an
/// n-dimensional Tartan coin-turning game: Nim-product over all coordinates.
inline Nimber64 tartan_nim_value(const std::vector<uint64_t> &coords) {
    Nimber64 prod(1);
    for (uint64_t x : coords) prod *= Nimber64(x);
    return prod;
}

/// Computes the Nimber64 Grundy value of a 2D Turning Corners board (`0/1` cells).
inline Nimber64 turning_corners_sg(const std::vector<std::vector<int>> &grid) {
    Nimber64 total(0);
    for (size_t r = 0; r < grid.size(); ++r) {
        for (size_t c = 0; c < grid[r].size(); ++c) if (grid[r][c] & 1) total += Nimber64(r) * Nimber64(c);
    }
    return total;
}

struct TartanMove {
    int r0 = -1, c0 = -1, r1 = -1, c1 = -1;
    bool found = false;
};

/// Finds a winning 4-corner flip `(r0 < r1, c0 < c1)` turning a heads coin at
/// `(r1, c1)` to tails and flipping `(r0, c0), (r0, c1), (r1, c0)` so total SG = 0.
inline TartanMove turning_corners_winning_move(const std::vector<std::vector<int>> &grid) {
    Nimber64 target = turning_corners_sg(grid);
    if (target.val() == 0) return {};
    int R = static_cast<int>(grid.size());
    for (int r1 = 1; r1 < R; ++r1) {
        int C = static_cast<int>(grid[r1].size());
        for (int c1 = 1; c1 < C; ++c1) if ((grid[r1][c1] & 1) != 0) {
            for (int r0 = 0; r0 < r1; ++r0) {
                Nimber64 dr(static_cast<uint64_t>(r1 ^ r0));
                Nimber64 dc = target * dr.inv();
                uint64_t c0 = static_cast<uint64_t>(c1) ^ dc.val();
                if (c0 < static_cast<uint64_t>(c1)) return {r0, static_cast<int>(c0), r1, c1, true};
            }
        }
    }
    return {};
}

// -----------------------------------------------------------------------------
// 5. Loopy Partizan Games & Sidling Fixed-Point Solver (Winning Ways Ch. 11)
// -----------------------------------------------------------------------------

struct LoopyPartizanSolver {
    enum class Outcome { WIN_L, DRAW, WIN_R };

    struct DrawGraphResult {
        std::vector<Outcome> left_to_move;
        std::vector<Outcome> right_to_move;
    };

    /// Computes exact minimax finite-step winning states under draw-on-repetition rules in O(V + E).
    static DrawGraphResult solve_draw_loopy(int n,
                                            const std::vector<std::vector<int>> &L_adj,
                                            const std::vector<std::vector<int>> &R_adj) {
        assert(static_cast<int>(L_adj.size()) == n && static_cast<int>(R_adj.size()) == n);
        std::vector<std::vector<int>> radj_L(n), radj_R(n);
        for (int u = 0; u < n; ++u) {
            for (int v : L_adj[u]) radj_L[v].push_back(u);
            for (int v : R_adj[u]) radj_R[v].push_back(u);
        }

        auto run_retro = [&](bool for_left) {
            // state = (u << 1) | turn, turn 0 = L, turn 1 = R.
            // When for_left=true, winner moves at turn 0, loser moves at turn 1.
            std::vector<uint8_t> win(2 * n, 0);
            std::vector<int> rem(n, 0);
            std::queue<int> q;
            int win_turn = for_left ? 0 : 1;
            int lose_turn = win_turn ^ 1;
            const auto &lose_adj = for_left ? R_adj : L_adj;
            const auto &r_win = for_left ? radj_L : radj_R;
            const auto &r_lose = for_left ? radj_R : radj_L;

            for (int u = 0; u < n; ++u) {
                rem[u] = static_cast<int>(lose_adj[u].size());
                if (rem[u] == 0) {
                    int s = (u << 1) | lose_turn;
                    win[s] = 1;
                    q.push(s);
                }
            }
            while (!q.empty()) {
                int s = q.front();
                q.pop();
                int v = s >> 1, t = s & 1;
                if (t == lose_turn) {
                    for (int p : r_win[v]) {
                        int ps = (p << 1) | win_turn;
                        if (!win[ps]) { win[ps] = 1; q.push(ps); }
                    }
                } else {
                    for (int p : r_lose[v]) {
                        int ps = (p << 1) | lose_turn;
                        if (!win[ps] && --rem[p] == 0) { win[ps] = 1; q.push(ps); }
                    }
                }
            }
            return win;
        };

        auto winL = run_retro(true);
        auto winR = run_retro(false);
        DrawGraphResult res;
        res.left_to_move.assign(n, Outcome::DRAW);
        res.right_to_move.assign(n, Outcome::DRAW);
        for (int u = 0; u < n; ++u) {
            assert(!(winL[(u << 1) | 0] && winR[(u << 1) | 0]));
            assert(!(winL[(u << 1) | 1] && winR[(u << 1) | 1]));
            if (winL[(u << 1) | 0]) res.left_to_move[u] = Outcome::WIN_L;
            else if (winR[(u << 1) | 0]) res.left_to_move[u] = Outcome::WIN_R;
            if (winL[(u << 1) | 1]) res.right_to_move[u] = Outcome::WIN_L;
            else if (winR[(u << 1) | 1]) res.right_to_move[u] = Outcome::WIN_R;
        }
        return res;
    }

    struct SurvivalResult {
        std::vector<uint8_t> left_wins_when_L;
        std::vector<uint8_t> left_wins_when_R;
    };

    /// Conway-Bach Sidling Fixed-Point solver for FIXED loopy games:
    /// - `l_wins_infinite = true`  -> on-side  G^+ (greatest fixed point: infinite play favors L);
    /// - `l_wins_infinite = false` -> off-side G^- (least fixed point: infinite play favors R).
    static SurvivalResult solve_sidling(int n,
                                        const std::vector<std::vector<int>> &L_adj,
                                        const std::vector<std::vector<int>> &R_adj,
                                        bool l_wins_infinite) {
        uint8_t init_val = l_wins_infinite ? 1 : 0;
        std::vector<uint8_t> wL(n, init_val), wR(n, init_val);
        bool changed = true;
        while (changed) {
            changed = false;
            for (int u = 0; u < n; ++u) {
                uint8_t next_wL = 0;
                for (int v : L_adj[u]) if (wR[v]) { next_wL = 1; break; }
                if (next_wL != wL[u]) { wL[u] = next_wL; changed = true; }

                uint8_t next_wR = 1;
                for (int v : R_adj[u]) if (!wL[v]) { next_wR = 0; break; }
                if (next_wR != wR[u]) { wR[u] = next_wR; changed = true; }
            }
        }
        return {std::move(wL), std::move(wR)};
    }

    /// Evaluates the disjoint sum G1 + G2 in draw-loopy play for all pairs `(u1, u2)`.
    static DrawGraphResult solve_sum_draw_loopy(
        int n1, const std::vector<std::vector<int>> &L1, const std::vector<std::vector<int>> &R1,
        int n2, const std::vector<std::vector<int>> &L2, const std::vector<std::vector<int>> &R2) {
        int N = n1 * n2;
        std::vector<std::vector<int>> L(N), R(N);
        for (int u = 0; u < n1; ++u) {
            for (int v = 0; v < n2; ++v) {
                int id = u * n2 + v;
                for (int nu : L1[u]) L[id].push_back(nu * n2 + v);
                for (int nv : L2[v]) L[id].push_back(u * n2 + nv);
                for (int nu : R1[u]) R[id].push_back(nu * n2 + v);
                for (int nv : R2[v]) R[id].push_back(u * n2 + nv);
            }
        }
        return solve_draw_loopy(N, L, R);
    }
};

// -----------------------------------------------------------------------------
// 6. Sylver Coinage Finite Post-Coprime Solver (Winning Ways Vol. 3 Ch. 18)
// -----------------------------------------------------------------------------

/// Exact DP solver for Sylver Coinage states once `gcd(played_moves) == 1`.
/// Naming a positive integer `x` closes the numerical semigroup; whoever is
/// left with only `{1}` (and forced to name `1`) loses.
struct SylverCoinageSolver {
    struct Result {
        bool first_wins = false;
        int best_move = -1;
        int unrepresentable_ge2 = 0;
    };

    static Result solve_from_moves(const std::vector<int> &moves) {
        assert(!moves.empty());
        int g = 0;
        for (int x : moves) {
            assert(x >= 1);
            if (x == 1) return {false, -1, 0}; // 1 already taken -> game over
            g = std::gcd(g, x);
        }
        assert(g == 1 && "gcd(moves) must be 1 for finite Frobenius gap region");

        std::vector<int> sorted = moves;
        detail_pt::sort_unique(sorted);
        int m0 = sorted[0];

        // Shortest-path (Dijkstra / residue congruence) mod m0 to find exact max unrepresentable
        const int INF = 1e9;
        std::vector<int> min_rep(m0, INF); min_rep[0] = 0;
        using P = std::pair<int, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
        pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, r] = pq.top();
            pq.pop();
            if (d != min_rep[r]) continue;
            for (int a : sorted) {
                int nd = d + a;
                int nr = nd % m0;
                if (nd < min_rep[nr]) {
                    min_rep[nr] = nd;
                    pq.push({nd, nr});
                }
            }
        }
        int frobenius = 0;
        for (int r = 0; r < m0; ++r) frobenius = std::max(frobenius, min_rep[r] - m0);

        std::vector<int> holes; for (int x = 2; x <= frobenius; ++x) if (min_rep[x % m0] > x) holes.push_back(x);
        int H = static_cast<int>(holes.size());
        assert(H <= 62);
        if (H == 0) return {false, 1, 0}; // Forced to name 1 and lose!

        std::vector<int> idx_of(frobenius + 1, -1); for (int i = 0; i < H; ++i) idx_of[holes[i]] = i;

        std::vector<uint8_t> reachable_base(frobenius + 1, 0);
        for (int x = 0; x <= frobenius; ++x) if (min_rep[x % m0] <= x) reachable_base[x] = 1;

        // Precompute semigroup closure transition masks:
        // choosing hole[i] closes all hole[j] >= hole[i] where (hole[j] - hole[i]) is representable
        // (either already in S, or involving multiple copies k*hole[i] + s).
        std::vector<uint64_t> close_mask(H, 0);
        for (int i = 0; i < H; ++i) {
            int val = holes[i];
            std::vector<uint8_t> reach = reachable_base;
            for (int x = val; x <= frobenius; ++x) if (reach[x - val]) reach[x] = 1;
            uint64_t cm = 0;
            for (int j = 0; j < H; ++j) if (reach[holes[j]]) cm |= (1ULL << j);
            close_mask[i] = cm;
        }

        // Also update pairwise interactions dynamically for arbitrary remaining hole sets
        std::map<uint64_t, std::pair<bool, int>> memo;
        auto dfs = [&](this auto &&self, uint64_t mask) -> std::pair<bool, int> {
            if (mask == 0) return {false, 1};
            if (auto it = memo.find(mask); it != memo.end()) return it->second;

            // Collect currently representable integers <= frobenius from present closure
            // Since closing mask removes everything formed from S union {new_moves},
            // we iteratively close S + all already-chosen holes.
            std::vector<int> present;
            for (int i = 0; i < H; ++i) if (!((mask >> i) & 1ULL)) present.push_back(holes[i]);

            for (int i = 0; i < H; ++i) if ((mask >> i) & 1ULL) {
                int v = holes[i];
                // Recompute reachable under base U (closed old holes + v) is equivalent to
                // adding `v` to current semigroup! Wait: an old hole that was CLOSED might
                // NOT have been added as an arbitrary generator unless it became representable.
                // Actually, any legal move sequence uniquely determines exact semigroup generators,
                // wait: closed holes ARE already representable in S! So S only gains `+ v`!
                // Wait: what if `x = v + (something closed earlier)`? Anything closed earlier IS ALREADY in S!
                // Wait: check by propagating S_current = integers in [0..frobenius] NOT remaining in `mask` (excluding 1)!
                uint64_t next_mask = mask & ~close_mask[i];
                // Wait: what if `holes[j] = k1 * holes[i] + closed_hole`? Since closed_hole was ALREADY in S,
                // let's compute exact DP step using known representables `(S_curr) + val`:
                if (mask != ((1ULL << H) - 1ULL)) {
                    std::vector<uint8_t> reach(frobenius + 1, 0); reach[0] = 1;
                    for (int a : sorted) {
                        for (int x = a; x <= frobenius; ++x) if (reach[x - a]) reach[x] = 1;
                    }
                    // Also any `x >= 2` NOT in `mask` is in current semigroup!
                    std::vector<int> cur_sem = sorted;
                    for (int p = 0; p < H; ++p) if (!((mask >> p) & 1ULL)) cur_sem.push_back(holes[p]);
                    cur_sem.push_back(v);
                    for (int a : cur_sem) {
                        for (int x = a; x <= frobenius; ++x) if (reach[x - a]) reach[x] = 1;
                    }
                    next_mask = mask;
                    for (int j = 0; j < H; ++j) if (reach[holes[j]]) next_mask &= ~(1ULL << j);
                }
                if (!self(next_mask).first) return memo[mask] = {true, v};
            }
            return memo[mask] = {false, -1};
        };

        uint64_t full_mask = (1ULL << H) - 1ULL;
        auto [win, best] = dfs(full_mask);
        return {win, best, H};
    }
};

// -----------------------------------------------------------------------------
// 7. Welter's Game & Misere Welter Abacus Strategy (Winning Ways Vol. 3 Ch. 15)
// -----------------------------------------------------------------------------

/// Computes Conway's exact Welter function `[a_0 | a_1 | ... | a_{k-1}]`
/// via recursive congruence-pair mating (`O(k^2)`).
inline uint64_t welter_function(std::vector<uint64_t> pos) {
    int k = static_cast<int>(pos.size());
    if (k == 0) return 0;
    if (k == 1) return pos[0];
    std::vector<uint8_t> used(k, 0);
    uint64_t ans = 0;
    int rem = k;
    while (rem >= 2) {
        int best_i = -1, best_j = -1;
        int best_tz = -1;
        for (int i = 0; i < k; ++i) if (!used[i]) {
            for (int j = i + 1; j < k; ++j) if (!used[j]) {
                uint64_t diff = pos[i] ^ pos[j];
                assert(diff != 0 && "Welter coin positions must be distinct");
                int tz = __builtin_ctzll(diff);
                if (tz > best_tz) {
                    best_tz = tz;
                    best_i = i;
                    best_j = j;
                }
            }
        }
        used[best_i] = used[best_j] = 1;
        ans ^= ((pos[best_i] ^ pos[best_j]) - 1ULL);
        rem -= 2;
    }
    for (int i = 0; i < k; ++i) if (!used[i]) ans ^= pos[i];
    return ans;
}

/// Checks whether a k-coin position is a fickle Conway Abacus Position:
/// all coins lie in `[0, 2k - 1]` and each pair `{x, 2k - 1 - x}` (`0 <= x < k`)
/// contains exactly one coin.
inline bool is_welter_abacus(const std::vector<uint64_t> &pos) {
    int k = static_cast<int>(pos.size());
    if (k == 0) return true;
    std::vector<uint8_t> seen(k, 0);
    uint64_t lim = 2ULL * static_cast<uint64_t>(k);
    for (uint64_t a : pos) {
        if (a >= lim) return false;
        uint64_t p = std::min(a, lim - 1ULL - a);
        if (seen[p]) return false;
        seen[p] = 1;
    }
    return true;
}

/// Evaluates the Welter function of `vals` reduced modulo `mask + 1` (power of 2)
/// by collapsing duplicate congruence classes first (`(c / 2) % 2` pairs -> `mask`).
inline uint64_t welter_mod_mask(std::vector<uint64_t> vals, uint64_t mask) {
    for (auto &v : vals) v &= mask;
    std::ranges::sort(vals);
    std::vector<uint64_t> uniq; uniq.reserve(vals.size());
    uint64_t ans = 0;
    for (size_t i = 0; i < vals.size();) {
        size_t j = i;
        while (j < vals.size() && vals[j] == vals[i]) ++j;
        size_t cnt = j - i;
        if ((cnt / 2) & 1U) ans ^= mask;
        if (cnt & 1U) uniq.push_back(vals[i]);
        i = j;
    }
    return (ans ^ welter_function(uniq)) & mask;
}

/// Computes a single-coin lowering move `{from_val, to_val}` achieving
/// `welter_function(next) == target` via LSB congruence pruning (supports 62-bit heaps).
inline std::pair<bool, std::pair<uint64_t, uint64_t>>
welter_find_move_to(const std::vector<uint64_t> &pos, uint64_t target) {
    int k = static_cast<int>(pos.size());
    std::vector<uint64_t> sorted = pos;
    std::ranges::sort(sorted);
    std::set<uint64_t> occ(sorted.begin(), sorted.end());

    uint64_t global_max = target;
    for (uint64_t x : sorted) global_max = std::max(global_max, x);
    int max_bits = 1;
    while (max_bits < 62 && (1ULL << max_bits) <= global_max) ++max_bits;

    for (int i = 0; i < k; ++i) {
        uint64_t orig = sorted[i];
        if (orig == 0) continue;
        std::vector<uint64_t> base; base.reserve(k);
        for (int t = 0; t < k; ++t) if (t != i) base.push_back(sorted[t]);
        base.push_back(0ULL);

        std::vector<uint64_t> cands{0ULL};
        for (int b = 0; b < max_bits && !cands.empty(); ++b) {
            uint64_t bit = 1ULL << b;
            uint64_t mask = (bit << 1) - 1ULL;
            uint64_t tgt_m = target & mask;
            std::vector<uint64_t> next_cands;
            for (uint64_t pref : cands) {
                for (int d = 0; d < 2; ++d) {
                    uint64_t v = pref | (d ? bit : 0ULL);
                    if (v >= orig) continue;
                    base.back() = v;
                    if (welter_mod_mask(base, mask) == tgt_m) next_cands.push_back(v);
                }
            }
            detail_pt::sort_unique(next_cands);
            cands.swap(next_cands);
        }
        for (uint64_t v : cands) if (v < orig && !occ.count(v)) {
            auto check = base;
            check.back() = v;
            if (welter_function(check) == target) return {true, {orig, v}};
        }
    }
    return {false, {0ULL, 0ULL}};
}

/// Complete Normal + Misere Welter solver using Conway's Abacus Theorem:
/// - In normal play (`misere = false`), wins iff `welter_function(pos) != 0`.
/// - In misere play (`misere = true`), Abacus positions behave identically to
///   `*0` and `*1` (`Abacus(1)` is P-position, `Abacus(0)` is N-position); all
///   non-Abacus positions are firm (`play normal move unless it enters Abacus,
///   in which case move into Abacus(1)`).
inline std::pair<bool, std::pair<uint64_t, uint64_t>>
welter_winning_move(const std::vector<uint64_t> &pos, bool misere = false) {
    int k = static_cast<int>(pos.size());
    std::vector<uint64_t> sorted = pos;
    std::ranges::sort(sorted);
    std::set<uint64_t> occ(sorted.begin(), sorted.end());

    // Terminal check: can ANY coin decrease?
    bool has_move = false;
    for (int i = 0; i < k; ++i) if (sorted[i] != static_cast<uint64_t>(i)) { has_move = true; break; }
    if (!has_move) {
        // No moves available: normal loses, misere wins
        return {misere, {0ULL, 0ULL}};
    }

    if (!misere) return welter_find_move_to(sorted, 0ULL);

    // Check Misere Abacus state
    if (is_welter_abacus(sorted)) {
        uint64_t w = welter_function(sorted);
        if (w == 1ULL) return {false, {0ULL, 0ULL}}; // Misere P-position!
        // w == 0 and non-terminal -> there MUST be a move to Abacus(1)!
        uint64_t lim = 2ULL * static_cast<uint64_t>(k);
        for (int i = 0; i < k; ++i) {
            uint64_t partner = lim - 1ULL - sorted[i];
            if (partner < sorted[i] && !occ.count(partner)) {
                auto next = sorted;
                next[i] = partner;
                if (is_welter_abacus(next) && welter_function(next) == 1ULL) {
                    return {true, {sorted[i], partner}};
                }
            }
        }
    }

    // Non-Abacus (firm) position: first check if normal winning move avoids Abacus!
    auto [norm_ok, norm_mv] = welter_find_move_to(sorted, 0ULL);
    if (norm_ok) {
        auto next = sorted;
        for (auto &x : next) if (x == norm_mv.first) { x = norm_mv.second; break; }
        if (!is_welter_abacus(next)) return {true, norm_mv};
    }
    // Otherwise normal move enters an Abacus position (necessarily Abacus(0)), so
    // by Winning Ways Vol. 3 Ch. 15, move into Abacus(1) instead!
    auto [ab1_ok, ab1_mv] = welter_find_move_to(sorted, 1ULL);
    if (ab1_ok) {
        auto next = sorted;
        for (auto &x : next) if (x == ab1_mv.first) { x = ab1_mv.second; break; }
        if (is_welter_abacus(next)) return {true, ab1_mv};
    }
    // General fallback check among all legal moves into Abacus(1)
    uint64_t lim = 2ULL * static_cast<uint64_t>(k);
    for (int i = 0; i < k; ++i) {
        for (uint64_t v = 0; v < std::min(sorted[i], lim); ++v) if (!(occ.count(v))) {
            auto next = sorted;
            next[i] = v;
            if (is_welter_abacus(next) && welter_function(next) == 1ULL) return {true, {sorted[i], v}};
        }
    }
    return {false, {0ULL, 0ULL}};
}

// -----------------------------------------------------------------------------
// 8. Epstein's Put-or-Take-a-Square & Brussels Sprouts (Winning Ways Ch. 15/17)
// -----------------------------------------------------------------------------

enum class EpsteinOutcome { PROVEN_N, PROVEN_P, DRAW_CLOSED, DRAW_OPEN };

/// Evaluates Epstein's Put-or-Take-a-Square (`n -> n +/- floor(sqrt(n))^2`)
/// up to `bound` using sound three-valued retrograde propagation plus closed
/// draw-component detection, returning outcomes for `0..max_n`.
inline std::vector<EpsteinOutcome> epstein_put_take_square(int max_n, int bound = 200000) {
    assert(0 <= max_n && max_n <= bound);
    // 1 = PROVEN_N, -1 = PROVEN_P, 0 = UNKNOWN
    std::vector<int8_t> st(bound + 1, 0); st[0] = -1;

    auto isqrt = [](int x) -> int {
        int s = static_cast<int>(std::sqrt(static_cast<double>(x)));
        while (1LL * (s + 1) * (s + 1) <= x) ++s;
        while (1LL * s * s > x) --s;
        return s;
    };

    std::vector<int> sq_of(bound + 1, 0);
    for (int n = 1; n <= bound; ++n) {
        int s = isqrt(n);
        sq_of[n] = s * s;
    }

    // Queue-based retrograde + pass stabilization
    for (int pass = 0; pass < 40; ++pass) {
        bool changed = false;
        for (int n = 1; n <= bound; ++n) {
            int m1 = n - sq_of[n];
            int m2 = n + sq_of[n];
            if (st[m1] == -1 || (m2 <= bound && st[m2] == -1)) {
                if (st[n] != 1) { st[n] = 1; changed = true; }
            } else if (m2 <= bound && st[m1] == 1 && st[m2] == 1) {
                if (st[n] != -1) { st[n] = -1; changed = true; }
            }
        }
        if (!changed) break;
    }

    // Identify CLOSED draw vertices among UNKNOWNs whose UNKNOWN subgraph never leaves `bound`
    std::vector<uint8_t> reaches_overflow(bound + 1, 0);
    std::vector<std::vector<int>> rev_u(bound + 1);
    std::vector<int> q;
    for (int n = 1; n <= bound; ++n) if (st[n] == 0) {
        int m1 = n - sq_of[n];
        int m2 = n + sq_of[n];
        if (m2 > bound) {
            reaches_overflow[n] = 1;
            q.push_back(n);
        } else {
            if (st[m1] == 0) rev_u[m1].push_back(n);
            if (st[m2] == 0) rev_u[m2].push_back(n);
        }
    }
    for (size_t h = 0; h < q.size(); ++h) {
        int u = q[h];
        for (int p : rev_u[u]) if (!reaches_overflow[p]) {
            reaches_overflow[p] = 1;
            q.push_back(p);
        }
    }

    std::vector<EpsteinOutcome> out(max_n + 1);
    for (int n = 0; n <= max_n; ++n) {
        if (st[n] == 1) out[n] = EpsteinOutcome::PROVEN_N;
        else if (st[n] == -1) out[n] = EpsteinOutcome::PROVEN_P;
        else if (!reaches_overflow[n]) out[n] = EpsteinOutcome::DRAW_CLOSED;
        else out[n] = EpsteinOutcome::DRAW_OPEN;
    }
    return out;
}

/// Conway-Paterson Euler-Characteristic Theorem for Brussels Sprouts with
/// `n_crosses` initial crosses: every legal game terminates in `5n - 2` moves,
/// so normal play wins iff `n` is odd and misere play wins iff `n` is even.
inline bool brussels_sprouts_first_wins(long long n_crosses, bool misere = false) {
    assert(n_crosses >= 1);
    bool odd_moves = ((n_crosses & 1LL) != 0); // 5n - 2 is odd iff n is odd
    return misere ? !odd_moves : odd_moves;
}

// -----------------------------------------------------------------------------
// 9. Hare and Hounds (Winning Ways Vol. 3 Ch. 22)
// -----------------------------------------------------------------------------

/// Exact retrograde solver on the classic 11-vertex French Military / Hare-and-Hounds
/// board: 3 Hounds (moving right or vertically, `x_next >= x_cur`) try to trap 1 Hare
/// (moving along any incident edge). State space size = 11*10*9/6 * 11 * 2? Even smaller:
/// total valid `(h0 < h1 < h2, hare, hounds_turn)` triples = 165 * 8 * 2 = 2,640 states!
struct HareAndHoundsSolver {
    static constexpr int N_NODES = 11;
    // Standard 11-node coordinates:
    //  0:(0,1)
    //  1:(1,0)  2:(1,1)  3:(1,2)
    //  4:(2,0)  5:(2,1)  6:(2,2)
    //  7:(3,0)  8:(3,1)  9:(3,2)
    // 10:(4,1)
    static constexpr std::array<int, N_NODES> NODE_X = {0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4};
    static constexpr std::array<int, N_NODES> NODE_Y = {1, 0, 1, 2, 0, 1, 2, 0, 1, 2, 1};

    struct State {
        std::array<int, 3> hounds{};
        int hare = 10;
        bool hounds_turn = true;
    };

    std::vector<std::vector<int>> adj;
    // State index = encode(h0, h1, h2, hare, turn)
    // To keep encoding trivial and compact: total combinations C(11, 3) = 165 -> 165 * 11 * 2 = 3630 slots
    std::array<std::array<std::array<int, N_NODES>, N_NODES>, N_NODES> triple_id{};
    std::vector<std::array<int, 3>> id_to_triple;
    std::vector<uint8_t> hounds_win;
    std::vector<int> dist_to_trap;

    HareAndHoundsSolver() {
        build_board();
        solve_retrograde();
    }

    int encode(std::array<int, 3> h, int hare, bool hounds_turn) const {
        std::ranges::sort(h);
        int tid = triple_id[h[0]][h[1]][h[2]];
        assert(tid >= 0);
        return ((tid * N_NODES) + hare) * 2 + (hounds_turn ? 1 : 0);
    }

    void build_board() {
        adj.assign(N_NODES, {});
        int grid[5][3];
        for (auto &row : grid) std::ranges::fill(row, -1);
        for (int u = 0; u < N_NODES; ++u) grid[NODE_X[u]][NODE_Y[u]] = u;

        auto add_edge = [&](int u, int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };
        for (int u = 0; u < N_NODES; ++u) {
            int x = NODE_X[u], y = NODE_Y[u];
            // Horizontal right & vertical up
            if (x + 1 <= 4 && grid[x + 1][y] != -1) add_edge(u, grid[x + 1][y]);
            if (y + 1 <= 2 && grid[x][y + 1] != -1) add_edge(u, grid[x][y + 1]);
            // Odd-parity `(x + y) % 2 == 1` diagonal links
            if ((x + y) & 1) {
                for (int dy : {-1, 1}) if (x + 1 <= 4 && 0 <= y + dy && y + dy <= 2 && grid[x + 1][y + dy] != -1) {
                    add_edge(u, grid[x + 1][y + dy]);
                }
            }
        }
        for (auto &a : adj) detail_pt::sort_unique(a);

        for (auto &m1 : triple_id)
            for (auto &m2 : m1) m2.fill(-1);
        id_to_triple.clear();
        for (int a = 0; a < N_NODES; ++a)
            for (int b = a + 1; b < N_NODES; ++b)
                for (int c = b + 1; c < N_NODES; ++c) {
                    triple_id[a][b][c] = static_cast<int>(id_to_triple.size());
                    id_to_triple.push_back({a, b, c});
                }
    }

    void solve_retrograde() {
        int S = static_cast<int>(id_to_triple.size()) * N_NODES * 2;
        hounds_win.assign(S, 0);
        dist_to_trap.assign(S, -1);

        std::vector<std::vector<int>> children(S), parents(S);
        std::vector<int> outdeg(S, 0);
        std::vector<uint8_t> valid(S, 0);

        for (int tid = 0; tid < static_cast<int>(id_to_triple.size()); ++tid) {
            auto h = id_to_triple[tid];
            for (int hare = 0; hare < N_NODES; ++hare) if (hare != h[0] && hare != h[1] && hare != h[2]) {
                for (int t = 0; t <= 1; ++t) {
                    int s = ((tid * N_NODES) + hare) * 2 + t;
                    valid[s] = 1;
                    if (t == 1) {
                        // Hounds turn: move one hound `hi` to unoccupied `nxt` with NODE_X[nxt] >= NODE_X[hi]
                        for (int idx = 0; idx < 3; ++idx) {
                            int u = h[idx];
                            for (int v : adj[u]) if (NODE_X[v] >= NODE_X[u]) {
                                if (v == hare || v == h[0] || v == h[1] || v == h[2]) continue;
                                auto nh = h;
                                nh[idx] = v;
                                int ns = encode(nh, hare, false);
                                children[s].push_back(ns);
                                parents[ns].push_back(s);
                            }
                        }
                    } else {
                        // Hare turn: move to any adjacent unoccupied node
                        for (int v : adj[hare]) if (v != h[0] && v != h[1] && v != h[2]) {
                            int ns = encode(h, v, true);
                            children[s].push_back(ns);
                            parents[ns].push_back(s);
                        }
                    }
                    outdeg[s] = static_cast<int>(children[s].size());
                }
            }
        }

        std::queue<int> q;
        for (int s = 0; s < S; ++s) if (valid[s]) {
            bool hare_turn = ((s & 1) == 0);
            if (hare_turn && outdeg[s] == 0) {
                hounds_win[s] = 1;
                dist_to_trap[s] = 0;
                q.push(s);
            }
        }

        while (!q.empty()) {
            int s = q.front();
            q.pop();
            for (int p : parents[s]) if (valid[p] && !hounds_win[p]) {
                bool p_hounds_turn = ((p & 1) == 1);
                if (p_hounds_turn) {
                    // Any winning child wins immediately for Hounds
                    hounds_win[p] = 1;
                    dist_to_trap[p] = dist_to_trap[s] + 1;
                    q.push(p);
                } else {
                    // Hare turn: Hare loses only when ALL exits reach Hounds-win
                    if (--outdeg[p] == 0) {
                        hounds_win[p] = 1;
                        dist_to_trap[p] = dist_to_trap[s] + 1;
                        q.push(p);
                    }
                }
            }
        }
    }

    static State initial_state() { return {{0, 1, 3}, 10, true}; }

    bool can_hounds_force_win(const State &st) const {
        int s = encode(st.hounds, st.hare, st.hounds_turn);
        return hounds_win[s] != 0;
    }

    int moves_to_trap(const State &st) const {
        int s = encode(st.hounds, st.hare, st.hounds_turn);
        return dist_to_trap[s];
    }

    /// Returns optimal next state (`{hounds_arr, hare_pos, next_turn}`), preferring
    /// fastest trap for Hounds (if won) or non-losing / slowest loss for Hare.
    State best_move(const State &st) const {
        auto h = st.hounds;
        std::ranges::sort(h);
        State best = st;
        bool has_any = false;
        if (st.hounds_turn) {
            int best_score = 1e9;
            for (int idx = 0; idx < 3; ++idx) {
                int u = h[idx];
                for (int v : adj[u]) if (NODE_X[v] >= NODE_X[u]) {
                    if (v == st.hare || std::ranges::contains(h, v)) continue;
                    auto nh = h;
                    nh[idx] = v;
                    std::ranges::sort(nh);
                    int ns = encode(nh, st.hare, false);
                    int score = hounds_win[ns] ? dist_to_trap[ns] : 1000000;
                    if (!has_any || score < best_score) {
                        has_any = true;
                        best_score = score;
                        best = {nh, st.hare, false};
                    }
                }
            }
        } else {
            int best_score = -1;
            for (int v : adj[st.hare]) if (v != h[0] && v != h[1] && v != h[2]) {
                int ns = encode(h, v, true);
                int score = hounds_win[ns] ? dist_to_trap[ns] : 1000000;
                if (!has_any || score > best_score) {
                    has_any = true;
                    best_score = score;
                    best = {h, v, true};
                }
            }
        }
        return best;
    }
};

} // namespace cp
