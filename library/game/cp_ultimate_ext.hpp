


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
#include <map>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

namespace cp {

// Partisan game values of the form (a + *b), where a is a DyadicRational and *b is a nimber.
// Covers all-small / number-plus-star games (e.g., Hackenbush, Push, Cherries).
struct NumberAndStar {
    using D = DyadicRational<long long>;
    D a;
    int b;

    constexpr NumberAndStar(D a_ = 0, int b_ = 0) noexcept : a(a_), b(b_) {}

    NumberAndStar &operator+=(const NumberAndStar &rhs) noexcept {
        a += rhs.a;
        b ^= rhs.b;
        return *this;
    }
    NumberAndStar &operator-=(const NumberAndStar &rhs) noexcept {
        a -= rhs.a;
        b ^= rhs.b;
        return *this;
    }
    NumberAndStar operator+(const NumberAndStar &rhs) const noexcept { return NumberAndStar(*this) += rhs; }
    NumberAndStar operator-(const NumberAndStar &rhs) const noexcept { return NumberAndStar(*this) -= rhs; }
    NumberAndStar operator-() const noexcept { return NumberAndStar(-a, b); }
    bool operator==(const NumberAndStar &rhs) const noexcept { return a == rhs.a && b == rhs.b; }

    // Outcome class under normal play:
    // returns {left_wins_when_left_starts, right_wins_when_right_starts}
    std::pair<bool, bool> outcome() const noexcept {
        if (a > D(0)) return {true, false};  // Class L (Left wins regardless of turn)
        if (a < D(0)) return {false, true};  // Class R (Right wins regardless of turn)
        if (b == 0) return {false, false};   // Class P (Second player wins)
        return {true, true};                 // Class N (First player wins)
    }

    std::string to_string() const {
        if (b == 0) return a.to_string();
        if (a == D(0)) return "*" + std::to_string(b);
        return a.to_string() + " + *" + std::to_string(b);
    }

    static std::pair<bool, NumberAndStar> from_options(
        const std::vector<NumberAndStar> &left_ops,
        const std::vector<NumberAndStar> &right_ops) {
        D xl = D::neg_inf(), xr = D::inf();
        std::vector<int> lb, rb;
        for (const auto &t : left_ops) {
            if (t.a > xl) {
                xl = t.a;
                lb.clear();
            }
            if (t.a == xl) lb.push_back(t.b);
        }
        for (const auto &t : right_ops) {
            if (t.a < xr) {
                xr = t.a;
                rb.clear();
            }
            if (t.a == xr) rb.push_back(t.b);
        }

        auto mex = [](std::vector<int> &v) {
            std::ranges::sort(v);
            v.erase(std::ranges::unique(v).begin(), v.end());
            int m = 0;
            for (int x : v) {
                if (x == m) ++m;
                else if (x > m) break;
            }
            return m;
        };

        int lm = mex(lb), rm = mex(rb);
        if (xl < xr) return {true, NumberAndStar(D::simplest(xl, xr, lm == 0, rm == 0), 0)};
        if (xl == xr && lm == rm) return {true, NumberAndStar(xl, lm)};
        return {false, NumberAndStar(0, 0)};
    }
};

template <class State, class GetOptions>
std::map<State, NumberAndStar> solve_partizan_game(
    const std::vector<State> &states, GetOptions get_options) {
    std::map<State, NumberAndStar> mp;
    bool ok = true;

    auto dfs = [&](this auto &&self, const State &s) -> NumberAndStar {
        if (!ok) return {};
        if (auto it = mp.find(s); it != mp.end()) return it->second;
        auto [l_states, r_states] = get_options(s);
        auto l_vals = l_states | std::views::transform([&](const State &t) { return self(t); })
                               | std::ranges::to<std::vector>();
        auto r_vals = r_states | std::views::transform([&](const State &t) { return self(t); })
                               | std::ranges::to<std::vector>();
        auto [valid, val] = NumberAndStar::from_options(l_vals, r_vals);
        if (!ok || !valid) {
            ok = false;
            return {};
        }
        return mp[s] = val;
    };

    for (const auto &s : states) dfs(s);
    if (!ok) mp.clear();
    return mp;
}

} // namespace cp


#include <algorithm>
#include <functional>
#include <map>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

namespace cp {

// Compute SG values for general 1-pile Take-and-Break games (e.g. Lasker's Nim / Grundy's Game)
// split_rule(n) returns pairs (a, b) reachable in one split; take_rule(n) returns single heaps.
template <class TakeRule, class SplitRule>
std::vector<int> compute_take_break_sg(int max_n, TakeRule take_rule, SplitRule split_rule) {
    std::vector<int> sg(max_n + 1, 0);
    std::vector<int> seen(max_n * 2 + 16, -1);
    for (int n : std::views::iota(1, max_n + 1)) {
        for (int nxt : take_rule(n)) if (sg[nxt] < static_cast<int>(seen.size())) seen[sg[nxt]] = n;
        for (auto [a, b] : split_rule(n)) {
            int x = sg[a] ^ sg[b];
            if (x < static_cast<int>(seen.size())) seen[x] = n;
        }
        int mex = 0;
        while (mex < static_cast<int>(seen.size()) && seen[mex] == n) ++mex;
        sg[n] = mex;
    }
    return sg;
}

// SJ Theorem for Anti-ICG (Misere Play on independent subgames with SG values g)
inline bool anti_icg_first_wins(const std::vector<int> &g) {
    int xor_sum = std::ranges::fold_left(g, 0, std::bit_xor<>{});
    bool has_gt1 = std::ranges::any_of(g, [](int v) { return v > 1; });
    return has_gt1 ? (xor_sum != 0) : (xor_sum == 0);
}

// CF1194D 1-2-K Game: period 3 when 3 !| k, else period k + 1.
inline bool cf1194d_first_wins(long long n, long long k) {
    if (k % 3 != 0) return n % 3 != 0;
    long long r = n % (k + 1);
    return r == k || r % 3 != 0;
}

// ARC091F Strange Nim: O(sqrt(A)) quotient-jump SG recurrence for taking 1..floor(a/k).
inline long long arc091f_sg(long long a, long long k) {
    while (a >= k) {
        if (a % k == 0) return a / k;
        long long q = a / k, r = a % k, step = q + 1;
        a -= std::max(1LL, r / step) * step;
    }
    return 0;
}

// ABC255G Constrained Nim: O((N+M) log M) bijection-offset SG with forbidden transitions (X, Y_dest).
inline bool abc255g_first_wins(const std::vector<long long> &a,
                               std::vector<std::pair<long long, long long>> forb) {
    std::ranges::sort(forb);
    std::vector<long long> dup_x;
    std::map<long long, long long> special, extra;
    auto query = [&](long long x) {
        if (auto it = special.find(x); it != special.end()) return it->second;
        return x - static_cast<long long>(std::ranges::lower_bound(dup_x, x) - dup_x.begin());
    };
    for (int i = 0; i < static_cast<int>(forb.size());) {
        long long X = forb[i].first, def_v = X - static_cast<long long>(dup_x.size());
        std::map<long long, long long> blk;
        int j = i;
        while (j < static_cast<int>(forb.size()) && forb[j].first == X) {
            if (j == i || forb[j].second != forb[j - 1].second) ++blk[query(forb[j].second)];
            ++j;
        }
        long long gx = def_v;
        for (auto [v, c] : blk) if (v < def_v && c == 1 + extra[v]) { gx = v; break; }
        if (gx < def_v) { ++extra[gx]; dup_x.push_back(X); special[X] = gx; }
        i = j;
    }
    long long xsum = std::ranges::fold_left(a | std::views::transform(query), 0LL, std::bit_xor<>{});
    return xsum != 0;
}

// CF768E Game of Stones: no repeated step size on same pile -> largest k with k(k+1)/2 <= s.
inline int cf768e_sg(long long s) {
    long long k = 0;
    while ((k + 1) * (k + 2) / 2 <= s) ++k;
    return static_cast<int>(k);
}

} // namespace cp

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <ranges>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {

// -----------------------------------------------------------------------------
// 1. DP of Games (Game-State Automaton Compression & Counting mod M)
// -----------------------------------------------------------------------------

/// Discovers the finite DFA of reachable inner game-DP states from `init_state`
/// under symbol alphabet `[0, sigma)` (`State` must support `operator<`), then
/// counts length-`N` sequences ending in an accepting state modulo `mod` either
/// in `O(N * |Q| * sigma)` via DP or `O(|Q|^3 log N)` via matrix exponentiation.
struct DPofGamesCounter {
    template <class State, class StepFn, class AcceptFn>
    static uint64_t count_linear(int N,
                                 int sigma,
                                 const State &init_state,
                                 StepFn step,
                                 AcceptFn is_accept,
                                 uint64_t mod = 998244353ULL) {
        assert(N >= 0 && sigma > 0 && mod >= 1);
        std::map<State, int> id_of;
        std::vector<State> states;
        auto get_id = [&](const State &s) {
            auto [it, ins] = id_of.emplace(s, static_cast<int>(states.size()));
            if (ins) states.push_back(s);
            return it->second;
        };

        int start_id = get_id(init_state);
        std::vector<std::vector<int>> trans;
        for (size_t u = 0; u < states.size(); ++u) {
            trans.emplace_back(sigma, -1);
            State cur = states[u];
            for (int c = 0; c < sigma; ++c) trans[u][c] = get_id(step(cur, c));
        }

        int Q = static_cast<int>(states.size());
        std::vector<uint64_t> dp(Q, 0), ndp(Q, 0); dp[start_id] = 1 % mod;
        for (int len = 0; len < N; ++len) {
            std::ranges::fill(ndp, 0ULL);
            for (int u = 0; u < Q; ++u) if (dp[u] != 0) {
                uint64_t v = dp[u];
                for (int c = 0; c < sigma; ++c) {
                    int nu = trans[u][c];
                    ndp[nu] += v;
                    if (ndp[nu] >= mod) ndp[nu] -= mod;
                }
            }
            dp.swap(ndp);
        }

        uint64_t ans = 0;
        for (int u = 0; u < Q; ++u) if (is_accept(states[u])) ans = (ans + dp[u]) % mod;
        return ans;
    }

    template <class State, class StepFn, class AcceptFn>
    static uint64_t count_matrix(uint64_t N,
                                 int sigma,
                                 const State &init_state,
                                 StepFn step,
                                 AcceptFn is_accept,
                                 uint64_t mod = 998244353ULL) {
        assert(sigma > 0 && mod >= 1);
        std::map<State, int> id_of;
        std::vector<State> states;
        auto get_id = [&](const State &s) {
            auto [it, ins] = id_of.emplace(s, static_cast<int>(states.size()));
            if (ins) states.push_back(s);
            return it->second;
        };

        int start_id = get_id(init_state);
        std::vector<std::vector<int>> trans;
        for (size_t u = 0; u < states.size(); ++u) {
            trans.emplace_back(sigma, -1);
            State cur = states[u];
            for (int c = 0; c < sigma; ++c) trans[u][c] = get_id(step(cur, c));
        }

        int Q = static_cast<int>(states.size());
        using Mat = std::vector<std::vector<uint64_t>>;
        Mat M(Q, std::vector<uint64_t>(Q, 0));
        for (int u = 0; u < Q; ++u) {
            for (int c = 0; c < sigma; ++c) M[u][trans[u][c]] = (M[u][trans[u][c]] + 1) % mod;
        }

        auto mul = [&](const Mat &A, const Mat &B) {
            Mat C(Q, std::vector<uint64_t>(Q, 0));
            for (int i = 0; i < Q; ++i) {
                for (int k = 0; k < Q; ++k) if (A[i][k] != 0) {
                    unsigned __int128 aik = A[i][k];
                    for (int j = 0; j < Q; ++j) {
                        C[i][j] = static_cast<uint64_t>(
                            (C[i][j] + aik * B[k][j]) % mod);
                    }
                }
            }
            return C;
        };

        Mat P(Q, std::vector<uint64_t>(Q, 0));
        for (int i = 0; i < Q; ++i) P[i][i] = 1 % mod;
        uint64_t e = N;
        while (e > 0) {
            if (e & 1ULL) P = mul(P, M);
            e >>= 1;
            if (e > 0) M = mul(M, M);
        }

        uint64_t ans = 0;
        for (int u = 0; u < Q; ++u) if (is_accept(states[u])) ans = (ans + P[start_id][u]) % mod;
        return ans;
    }
};

/// Result for counting length-N winning boards over {'A', 'B', '.'} in the
/// Partizan 1-or-2 slice takeover game:
/// - Left ('A') may advance +1 over {'A','.'} or +2 over 2 cells in {'A','.'};
/// - Right ('B') may advance +1 over {'B','.'} or +2 over 2 cells in {'B','.'};
/// - Reaching/exceeding end beats opponent (no valid move loses).
struct ABDotCounts {
    uint64_t left_wins_first = 0;
    uint64_t right_wins_first = 0;
    uint64_t p_positions = 0; // Neither first player can force a win
    uint64_t l_strictly_better = 0; // Left wins first, Right loses first
};

/// Counts exact length-N winning strings over `{'A', 'B', '.'}` using inner
/// partizan DP state compression `(wL0, wR0, wL1, wR1, next_char)` in `O(log N)`
/// (up to `N = 10^18` via matrix exponentiation) or linear DP.
inline ABDotCounts dp_of_games_ab_dot(uint64_t N, uint64_t mod = 998244353ULL) {
    // Prepended characters from right to left (index N -> 0):
    // State = {wL0, wR0, wL1, wR1, ch0} where ch0 in {0:'A', 1:'B', 2:'.', 3:none}
    // At boundary index i = N: wL_N = false, wR_N = false; wL_{N+1}, wR_{N+1} unused.
    using St = std::array<int, 5>;
    St init{0, 0, 0, 0, 3}; // virtual position N has 0 moves for both players

    auto step = [](const St &s, int ch) -> St {
        bool okL1 = (ch != 1);
        bool okR1 = (ch != 0);
        bool okL2 = (s[4] != 3) && (ch != 1) && (s[4] != 1);
        bool okR2 = (s[4] != 3) && (ch != 0) && (s[4] != 0);

        bool wL = (okL1 && !s[1]) || (okL2 && !s[3]);
        bool wR = (okR1 && !s[0]) || (okR2 && !s[2]);
        return {wL ? 1 : 0, wR ? 1 : 0, s[0], s[1], ch};
    };

    auto eval_pred = [&](auto pred) {
        if (N <= 200) return DPofGamesCounter::count_linear(static_cast<int>(N), 3, init, step, pred, mod);
        return DPofGamesCounter::count_matrix(N, 3, init, step, pred, mod);
    };

    ABDotCounts res;
    res.left_wins_first = eval_pred([](const St &s) { return s[0] == 1; });
    res.right_wins_first = eval_pred([](const St &s) { return s[1] == 1; });
    res.p_positions = eval_pred([](const St &s) { return s[0] == 0 && s[1] == 0; });
    res.l_strictly_better = eval_pred([](const St &s) { return s[0] == 1 && s[1] == 0; });
    return res;
}

// -----------------------------------------------------------------------------
// 2. Positional Games: Maker-Breaker, Erdos-Selfridge Potential & Exact Solver
// -----------------------------------------------------------------------------

/// Positional game (V, F) where Maker tries to completely occupy at least one
/// hyperedge `S in F`, and Breaker tries to claim >= 1 vertex in every `S in F`.
struct MakerBreakerSolver {
    int n_verts = 0;
    std::vector<uint64_t> sets; // hyperedges stored as bitmasks (n_verts <= 60)

    MakerBreakerSolver() = default;
    MakerBreakerSolver(int n, const std::vector<std::vector<int>> &winning_sets) {
        init(n, winning_sets);
    }

    void init(int n, const std::vector<std::vector<int>> &winning_sets) {
        assert(0 <= n && n <= 60);
        n_verts = n;
        sets.clear();
        for (const auto &s : winning_sets) {
            uint64_t mask = 0;
            for (int v : s) {
                assert(0 <= v && v < n);
                mask |= (1ULL << v);
            }
            sets.push_back(mask);
        }
    }

    /// Erdos-Selfridge potential: sum_{S in F, S cap B = empty} 2^{-|S \ M|}.
    double erdos_selfridge_potential(uint64_t maker_mask = 0, uint64_t breaker_mask = 0) const {
        double phi = 0.0;
        for (uint64_t s : sets) if (!(s & breaker_mask)) {
            int rem = __builtin_popcountll(s & ~maker_mask);
            phi += std::ldexp(1.0, -rem);
        }
        return phi;
    }

    /// Sufficient Erdos-Selfridge certificate proving Breaker wins effortlessly:
    /// - `< 0.5` when Maker moves first (`max_deg <= all weights`),
    /// - `< 1.0` when Breaker moves first.
    bool breaker_guaranteed_by_erdos_selfridge(bool maker_starts) const {
        double phi = erdos_selfridge_potential(0ULL, 0ULL);
        return maker_starts ? (phi < 0.5 - 1e-12) : (phi < 1.0 - 1e-12);
    }

    /// Online Breaker potential strategy: claims unclaimed vertex maximizing
    /// sum_{S ni v, S cap B = 0} 2^{-|S \ M|}, keeping Phi non-increasing per round.
    int choose_breaker_move(uint64_t maker_mask, uint64_t breaker_mask) const {
        uint64_t occ = maker_mask | breaker_mask;
        double best_gain = -1.0;
        int best_v = -1;
        for (int v = 0; v < n_verts; ++v) if (!((occ >> v) & 1ULL)) {
            double gain = 0.0;
            for (uint64_t s : sets) if ((s & breaker_mask) == 0 && ((s >> v) & 1ULL)) {
                int rem = __builtin_popcountll(s & ~maker_mask);
                gain += std::ldexp(1.0, -rem);
            }
            if (gain > best_gain) {
                best_gain = gain;
                best_v = v;
            }
        }
        return best_v;
    }

    /// Greedy Pairing Strategy check (Hales-Jewett / Conway pairing):
    /// returns pairs `{u, v}` (disjoint across all chosen pairs) hitting every hyperedge.
    std::pair<bool, std::vector<std::pair<int, int>>> find_disjoint_pairing() const {
        // Assign one disjoint pair per edge (Backtracking for small F; fast for Tic-Tac-Toe / pairing games)
        int m = static_cast<int>(sets.size());
        std::vector<std::pair<int, int>> chosen(m, {-1, -1});
        auto bt = [&](this auto &&self, int idx, uint64_t used) -> bool {
            if (idx == m) return true;
            uint64_t avail = sets[idx] & ~used;
            if (__builtin_popcountll(avail) < 2) return false;
            std::vector<int> vs; for (uint64_t t = avail; t; t &= t - 1) vs.push_back(__builtin_ctzll(t));
            for (size_t i = 0; i < vs.size(); ++i) {
                for (size_t j = i + 1; j < vs.size(); ++j) {
                    int u = vs[i], v = vs[j];
                    chosen[idx] = {u, v};
                    if (self(idx + 1, used | (1ULL << u) | (1ULL << v))) return true;
                }
            }
            return false;
        };
        if (m <= 16 && bt(0, 0ULL)) return {true, std::move(chosen)};
        return {false, {}};
    }

    /// Exact bitmask minimax solver for small boards (`n_verts <= 18`): returns true
    /// iff Maker wins under optimal play when `maker_turn` moves first.
    bool maker_wins_exact(bool maker_starts, uint64_t init_m = 0ULL, uint64_t init_b = 0ULL) const {
        assert(n_verts <= 18);
        std::map<std::pair<uint64_t, uint64_t>, uint8_t> memo;
        uint64_t full = (n_verts == 64) ? ~0ULL : ((1ULL << n_verts) - 1ULL);

        auto solve = [&](this auto &&self, uint64_t m, uint64_t b, bool m_turn) -> bool {
            if (std::ranges::any_of(sets, [m](uint64_t s) { return (s & m) == s; })) return true;
            if (std::ranges::none_of(sets, [b](uint64_t s) { return (s & b) == 0; })) return false;
            uint64_t free = full & ~(m | b);
            if (free == 0) return false;

            auto key = std::make_pair(m, b);
            if (auto it = memo.find(key); it != memo.end()) return it->second != 0;

            bool ans;
            if (m_turn) {
                ans = false;
                for (uint64_t t = free; t; t &= t - 1) {
                    int v = __builtin_ctzll(t);
                    if (self(m | (1ULL << v), b, false)) { ans = true; break; }
                }
            } else {
                ans = true;
                for (uint64_t t = free; t; t &= t - 1) {
                    int v = __builtin_ctzll(t);
                    if (!self(m, b | (1ULL << v), true)) { ans = false; break; }
                }
            }
            memo[key] = ans ? 1 : 0;
            return ans;
        };

        return solve(init_m, init_b, maker_starts);
    }
};

// -----------------------------------------------------------------------------
// 3. Data-Structure Nim (Segment Tree Range-XOR + O(log N) Winning Move Finder)
//    & Dynamic/Pass-Allowed Nim
// -----------------------------------------------------------------------------

/// ACL-style lazy segment tree for Nim heaps under point updates & range XOR:
/// supports `range_xor_apply(l, r, v)`, `range_xor_sum(l, r)`, `point_set`,
/// and O(log N) `find_winning_move(l, r)` using tracked `(some_1, some_0)` masks.
struct SegTreeNim {
    struct Node {
        uint64_t xor_sum = 0;
        uint64_t some_1 = 0;
        uint64_t some_0 = 0;
        uint64_t lazy_xor = 0;
        int len = 0;
    };

    int n = 0;
    int size = 1;
    std::vector<Node> tr;

    SegTreeNim() = default;
    explicit SegTreeNim(int n_) { build(std::vector<uint64_t>(n_, 0ULL)); }
    explicit SegTreeNim(const std::vector<uint64_t> &a) { build(a); }

    void build(const std::vector<uint64_t> &a) {
        n = static_cast<int>(a.size());
        size = 1;
        while (size < std::max(1, n)) size <<= 1;
        tr.assign(2 * size, Node{});
        for (int i = 0; i < size; ++i) {
            uint64_t v = (i < n) ? a[i] : 0ULL;
            tr[size + i] = {v, v, ~v, 0ULL, 1};
        }
        for (int k = size - 1; k >= 1; --k) pull(k);
    }

    void pull(int k) {
        const auto &l = tr[2 * k];
        const auto &r = tr[2 * k + 1];
        tr[k].xor_sum = l.xor_sum ^ r.xor_sum;
        tr[k].some_1 = l.some_1 | r.some_1;
        tr[k].some_0 = l.some_0 | r.some_0;
        tr[k].len = l.len + r.len;
    }

    void apply_node(int k, uint64_t v) {
        if (v == 0) return;
        if (tr[k].len & 1) tr[k].xor_sum ^= v;
        uint64_t n1 = (tr[k].some_1 & ~v) | (tr[k].some_0 & v);
        uint64_t n0 = (tr[k].some_0 & ~v) | (tr[k].some_1 & v);
        tr[k].some_1 = n1;
        tr[k].some_0 = n0;
        if (k < size) tr[k].lazy_xor ^= v;
    }

    void push(int k) {
        if (tr[k].lazy_xor != 0) {
            apply_node(2 * k, tr[k].lazy_xor);
            apply_node(2 * k + 1, tr[k].lazy_xor);
            tr[k].lazy_xor = 0;
        }
    }

    void point_set(int p, uint64_t val) {
        assert(0 <= p && p < n);
        p += size;
        for (int s = __builtin_ctz(size); s >= 1; --s) push(p >> s);
        tr[p] = {val, val, ~val, 0ULL, 1};
        while (p > 1) {
            p >>= 1;
            pull(p);
        }
    }

    uint64_t point_get(int p) {
        assert(0 <= p && p < n);
        p += size;
        for (int s = __builtin_ctz(size); s >= 1; --s) push(p >> s);
        return tr[p].xor_sum;
    }

    void range_xor(int l, int r, uint64_t val) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r || val == 0) return;
        auto rec = [&](this auto &&self, int k, int nl, int nr) -> void {
            if (r <= nl || nr <= l) return;
            if (l <= nl && nr <= r) {
                apply_node(k, val);
                return;
            }
            push(k);
            int mid = (nl + nr) >> 1;
            self(2 * k, nl, mid);
            self(2 * k + 1, mid, nr);
            pull(k);
        };
        rec(1, 0, size);
    }

    uint64_t range_xor_sum(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return 0ULL;
        uint64_t ans = 0;
        auto rec = [&](this auto &&self, int k, int nl, int nr) -> void {
            if (r <= nl || nr <= l) return;
            if (l <= nl && nr <= r) {
                ans ^= tr[k].xor_sum;
                return;
            }
            push(k);
            int mid = (nl + nr) >> 1;
            self(2 * k, nl, mid);
            self(2 * k + 1, mid, nr);
        };
        rec(1, 0, size);
        return ans;
    }

    /// Returns `{heap_index, new_heap_value}` on subsegment `[l, r)` making
    /// range XOR sum equal to 0, or `{-1, 0}` if already a P-position, in O(log N).
    std::pair<int, uint64_t> find_winning_move(int l, int r) {
        uint64_t X = range_xor_sum(l, r);
        if (X == 0) return {-1, 0ULL};
        int msb = 63 - __builtin_clzll(X);
        uint64_t bit = 1ULL << msb;

        auto find_idx = [&](this auto &&self, int k, int nl, int nr) -> int {
            if (r <= nl || nr <= l || (tr[k].some_1 & bit) == 0) return -1;
            if (nr - nl == 1) return nl;
            push(k);
            int mid = (nl + nr) >> 1;
            int res = self(2 * k, nl, mid);
            if (res != -1) return res;
            return self(2 * k + 1, mid, nr);
        };
        int idx = find_idx(1, 0, size);
        assert(idx >= l && idx < r);
        uint64_t cur = point_get(idx);
        assert((cur ^ X) < cur);
        return {idx, cur ^ X};
    }
};

/// Solvers for Pass-Allowed Nim ("Nim with Pass Token"):
struct PassNimSolver {
    /// Closed-form O(|heaps|) solver when Player 1 has `p1` individual pass tokens
    /// and Player 2 has `p2` pass tokens (passing permitted only while non-empty).
    static bool individual_pass_wins(const std::vector<uint64_t> &heaps,
                                     uint64_t p1,
                                     uint64_t p2) {
        int nz = 0;
        uint64_t xr = 0;
        for (uint64_t h : heaps) if (h > 0) {
            ++nz;
            xr ^= h;
        }
        if (nz == 0) return false;
        if (nz == 1) return true; // Take all in one move -> opponent cannot pass on empty
        if (p1 != p2) return p1 > p2;
        return xr != 0;
    }

    /// Closed-form 2-heap / memoized solver for Shared-Pass Nim (`1` single shared
    /// pass token available iff `pass_available = true`, non-empty board only).
    static bool shared_pass_wins(const std::vector<int> &heaps, bool pass_available) {
        auto nz = heaps | std::views::filter([](int h) { return h > 0; })
                        | std::ranges::to<std::vector>();
        int xr = std::ranges::fold_left(nz, 0, std::bit_xor<>{});
        if (nz.empty()) return false;
        if (!pass_available) return xr != 0;
        if (xr == 0) return true; // Non-empty with XOR=0 wins immediately via Pass!
        if (nz.size() == 1) return true;
        if (nz.size() == 2) {
            int a = std::min(nz[0], nz[1]), b = std::max(nz[0], nz[1]);
            // P-positions are precisely {(1,2), (3,4), (5,6), ...}
            return !((a & 1) && b == a + 1);
        }

        std::ranges::sort(nz);
        std::map<std::vector<int>, bool> memo;
        auto rec = [&](this auto &&self, std::vector<int> v) -> bool {
            while (!v.empty() && v[0] == 0) v.erase(v.begin());
            if (v.empty()) return false;
            int x = std::ranges::fold_left(v, 0, std::bit_xor<>{});
            if (x == 0) return true; // Pass immediately wins!
            if (v.size() == 1) return true;
            if (v.size() == 2) return !((v[0] & 1) && v[1] == v[0] + 1);
            if (auto it = memo.find(v); it != memo.end()) return it->second;

            bool win = false;
            for (size_t i = 0; i < v.size() && !win; ++i) {
                for (int nxt = 0; nxt < v[i]; ++nxt) {
                    auto u = v;
                    u[i] = nxt;
                    std::ranges::sort(u);
                    if (!self(std::move(u))) {
                        win = true;
                        break;
                    }
                }
            }
            return memo[v] = win;
        };
        return rec(std::move(nz));
    }
};

// -----------------------------------------------------------------------------
// 4. Generic Negamax Alpha-Beta Search + Zobrist Transposition Table + ID
// -----------------------------------------------------------------------------

/// Bounded / exact minimax search engine using Negamax Alpha-Beta pruning,
/// fixed-size Zobrist Transposition Table (`EXACT / LOWER / UPPER`), PV-move
/// ordering, and Iterative Deepening with optional wall-clock timeout.
///
/// `Game` type must provide:
/// - `using State = ...; using Move = ...;`
/// - `bool is_terminal(const State &) const`
/// - `Score evaluate(const State &) const` (score for current mover)
/// - `std::vector<Move> legal_moves(const State &) const`
/// - `State apply(const State &, const Move &) const`
/// - `uint64_t hash(const State &) const`
template <class Game, class Score = int>
struct AlphaBetaSearcher {
    using State = typename Game::State;
    using Move = typename Game::Move;

    enum class Bound : uint8_t { EXACT = 0, LOWER = 1, UPPER = 2 };

    struct TTEntry {
        uint64_t key = 0;
        Score value{};
        int16_t depth = -1;
        Bound bound = Bound::EXACT;
        bool has_move = false;
        Move best_move{};
        bool valid = false;
    };

    struct SearchResult {
        Score score{};
        Move best_move{};
        bool has_move = false;
        uint64_t nodes = 0;
        int reached_depth = 0;
    };

    const Game &game;
    std::vector<TTEntry> tt;
    uint64_t tt_mask = 0;
    uint64_t nodes_visited = 0;
    bool timed_out = false;
    std::chrono::steady_clock::time_point deadline{};
    bool has_deadline = false;

    static constexpr Score INF_SCORE = std::is_integral_v<Score>
        ? (std::numeric_limits<Score>::max() / 4)
        : static_cast<Score>(1e15);

    explicit AlphaBetaSearcher(const Game &g, int tt_log2 = 20) : game(g) {
        assert(tt_log2 >= 8 && tt_log2 <= 24);
        size_t sz = size_t(1) << tt_log2;
        tt.resize(sz);
        tt_mask = sz - 1;
    }

    Score negamax(const State &s, int depth, Score alpha, Score beta, Move *best_out = nullptr) {
        ++nodes_visited;
        if (has_deadline && (nodes_visited & 1023ULL) == 0ULL) {
            if (std::chrono::steady_clock::now() >= deadline) {
                timed_out = true;
                return static_cast<Score>(game.evaluate(s));
            }
        }
        if (game.is_terminal(s) || depth == 0) return static_cast<Score>(game.evaluate(s));

        uint64_t key = game.hash(s);
        TTEntry &entry = tt[key & tt_mask];
        Score alpha_orig = alpha;
        std::optional<Move> tt_move;

        if (entry.valid && entry.key == key) {
            if (entry.has_move) tt_move = entry.best_move;
            if (entry.depth >= depth) {
                if (entry.bound == Bound::EXACT) {
                    if (best_out && entry.has_move) *best_out = entry.best_move;
                    return entry.value;
                } else if (entry.bound == Bound::LOWER) {
                    alpha = std::max(alpha, entry.value);
                } else {
                    beta = std::min(beta, entry.value);
                }
                if (alpha >= beta) {
                    if (best_out && entry.has_move) *best_out = entry.best_move;
                    return entry.value;
                }
            }
        }

        auto moves = game.legal_moves(s);
        if (moves.empty()) return static_cast<Score>(game.evaluate(s));

        if (tt_move.has_value()) {
            for (size_t i = 1; i < moves.size(); ++i) if (moves[i] == *tt_move) {
                std::swap(moves[0], moves[i]);
                break;
            }
        }

        Score best_val = -INF_SCORE;
        Move best_mv = moves[0];
        for (const Move &mv : moves) {
            State nxt = game.apply(s, mv);
            Score val = -negamax(nxt, depth - 1, -beta, -alpha, nullptr);
            if (timed_out) return best_val;
            if (val > best_val) {
                best_val = val;
                best_mv = mv;
            }
            alpha = std::max(alpha, val);
            if (alpha >= beta) break;
        }

        if (best_out) *best_out = best_mv;

        Bound bnd = Bound::EXACT;
        if (best_val <= alpha_orig) bnd = Bound::UPPER;
        else if (best_val >= beta) bnd = Bound::LOWER;

        if (!entry.valid || entry.key != key || depth >= entry.depth) {
            entry = {key, best_val, static_cast<int16_t>(depth),
                     bnd, true, best_mv, true};
        }
        return best_val;
    }

    SearchResult search(const State &root, int max_depth, int time_limit_ms = 0) {
        nodes_visited = 0;
        timed_out = false;
        has_deadline = (time_limit_ms > 0);
        if (has_deadline) {
            deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(time_limit_ms);
        }

        SearchResult best;
        for (int d = 1; d <= max_depth; ++d) {
            Move cur_mv{};
            Score val = negamax(root, d, -INF_SCORE, INF_SCORE, &cur_mv);
            if (timed_out) break;
            best.score = val;
            best.best_move = cur_mv;
            best.has_move = !game.is_terminal(root) && !game.legal_moves(root).empty();
            best.reached_depth = d;
            best.nodes = nodes_visited;
        }
        return best;
    }
};

// -----------------------------------------------------------------------------
// 5. AGC016F Games on DAG (Complement Subset Bitmask DP counting SG(0) != SG(1))
// -----------------------------------------------------------------------------

/// Counts subgraphs of a DAG (`out[u]` = outgoing edge bitmask) where SG(0) != SG(1).
inline int solve_agc016f(int n, int m, const std::vector<int> &out, long long mod = 1000000007LL) {
    assert(n >= 2 && static_cast<int>(out.size()) == n);
    std::vector<long long> pw2(m + 1, 1 % mod), dp(1 << n, 0);
    for (int i = 1; i <= m; ++i) pw2[i] = pw2[i - 1] * 2 % mod;
    dp[0] = 1 % mod;
    for (int mask = 1; mask < (1 << n); ++mask) if ((mask & 3) == 0 || (mask & 3) == 3) {
        for (int s = mask; s; s = (s - 1) & mask) {
            if ((mask & 3) == 3 && ((s & 1) != ((s >> 1) & 1))) continue;
            int t = mask ^ s;
            long long ways = dp[t];
            for (int x = s; x; x &= x - 1) {
                int u = std::countr_zero(static_cast<unsigned>(x));
                ways = ways * pw2[std::popcount(static_cast<unsigned>(out[u] & t))] % mod;
            }
            for (int x = t; x && ways; x &= x - 1) {
                int u = std::countr_zero(static_cast<unsigned>(x));
                ways = ways * ((pw2[std::popcount(static_cast<unsigned>(out[u] & s))] + mod - 1) % mod) % mod;
            }
            dp[mask] = (dp[mask] + ways) % mod;
        }
    }
    return static_cast<int>((pw2[m] - dp[(1 << n) - 1] + mod) % mod);
}

} // namespace cp
