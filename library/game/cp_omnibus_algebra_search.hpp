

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

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>
#include <ranges>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {

// -----------------------------------------------------------------------------
// 1. Nimber Linear Algebra over GF(2^64): Rank, Determinant & Solver (GDOI2022)
// -----------------------------------------------------------------------------

struct NimberLinAlg {
    int rank = 0;
    Nimber64 det{1};
};

/// Computes rank and determinant of an n x m (det when n == m) matrix over GF(2^64).
/// In characteristic 2 (+1 == -1), row swaps preserve determinant sign, so permanent == det.
/// Solves GDOI2022 multi-tuple Tartan matrix games in O(n^3) Nimber operations.
inline NimberLinAlg nimber_matrix_rank_det(std::vector<std::vector<Nimber64>> A) {
    int n = static_cast<int>(A.size());
    if (n == 0) return {0, Nimber64(1)};
    int m = static_cast<int>(A[0].size());
    int r = 0;
    Nimber64 det(n == m ? 1ULL : 0ULL);
    for (int col = 0; col < m && r < n; ++col) {
        int piv = -1;
        for (int row = r; row < n; ++row) if (A[row][col]) {
            piv = row;
            break;
        }
        if (piv == -1) {
            if (n == m) det = Nimber64(0);
            continue;
        }
        if (piv != r) std::swap(A[piv], A[r]);
        Nimber64 pval = A[r][col];
        if (n == m) det *= pval;
        Nimber64 inv = pval.inv();
        for (int row = r + 1; row < n; ++row) if (A[row][col]) {
            Nimber64 factor = A[row][col] * inv;
            for (int c = col; c < m; ++c) A[row][c] -= factor * A[r][c];
        }
        ++r;
    }
    if (n == m && r < n) det = Nimber64(0);
    return {r, det};
}

/// Solves A * x = b over GF(2^64). Returns std::nullopt if inconsistent.
inline std::optional<std::vector<Nimber64>> nimber_solve_linear(
    std::vector<std::vector<Nimber64>> A, std::vector<Nimber64> b) {
    int n = static_cast<int>(A.size());
    assert(static_cast<int>(b.size()) == n);
    if (n == 0) return std::vector<Nimber64>{};
    int m = static_cast<int>(A[0].size());
    std::vector<int> piv_col;
    int r = 0;
    for (int col = 0; col < m && r < n; ++col) {
        int piv = -1;
        for (int row = r; row < n; ++row) if (A[row][col]) {
            piv = row;
            break;
        }
        if (piv == -1) continue;
        std::swap(A[piv], A[r]);
        std::swap(b[piv], b[r]);
        Nimber64 inv = A[r][col].inv();
        for (int c = col; c < m; ++c) A[r][c] *= inv;
        b[r] *= inv;
        for (int row = 0; row < n; ++row) if (row != r && A[row][col]) {
            Nimber64 f = A[row][col];
            for (int c = col; c < m; ++c) A[row][c] -= f * A[r][c];
            b[row] -= f * b[r];
        }
        piv_col.push_back(col);
        ++r;
    }
    for (int row = r; row < n; ++row) if (b[row]) return std::nullopt;
    std::vector<Nimber64> x(m, Nimber64(0)); for (int i = 0; i < r; ++i) x[piv_col[i]] = b[i];
    return x;
}

// -----------------------------------------------------------------------------
// 2. Complement DAG SG in O(N + M) & Range Mex (NC 15916)
// -----------------------------------------------------------------------------

struct ComplementDAGSG {
    /// Vertices 0..n-1 with directed edges (u -> v) for EVERY 0 <= v < u except
    /// pairs listed in `forbidden_edges` (each (u, v) with u > v).
    /// Computes exact Sprague-Grundy values sg[0..n-1] in O(N + M) time.
    static std::vector<int> compute(int n, const std::vector<std::pair<int, int>> &forbidden_edges) {
        assert(n >= 0);
        std::vector<std::vector<int>> forb(n);
        for (auto [u, v] : forbidden_edges) {
            assert(0 <= v && v < u && u < n);
            forb[u].push_back(v);
        }
        std::vector<int> sg(n, 0);
        std::vector<int> total_cnt(n + 1, 0), bad_cnt(n + 1, 0), touched;
        int global_mex = 0;

        for (int u = 0; u < n; ++u) {
            touched.clear();
            for (int v : forb[u]) {
                int g = sg[v];
                if (bad_cnt[g] == 0) touched.push_back(g);
                ++bad_cnt[g];
            }
            while (total_cnt[global_mex] > 0) ++global_mex;
            int ans = global_mex;
            for (int g : touched) if (g < ans && bad_cnt[g] >= total_cnt[g]) ans = g;
            for (int g : touched) bad_cnt[g] = 0;
            sg[u] = ans;
            ++total_cnt[ans];
        }
        return sg;
    }

    /// Full solver for NC 15916: computes SG values on complement DAG, then evaluates
    /// off-board tokens allowed to enter intervals `[l, r]` (0-indexed inclusive) via
    /// offline right-endpoint sweep + segment tree in O((N + M) + K log N).
    static bool solve_ranges(int n,
                             const std::vector<std::pair<int, int>> &forbidden_edges,
                             const std::vector<std::pair<int, int>> &ranges) {
        std::vector<int> sg = compute(n, forbidden_edges);
        int k = static_cast<int>(ranges.size());
        std::vector<std::vector<std::pair<int, int>>> by_r(n);
        for (int i = 0; i < k; ++i) {
            auto [l, r] = ranges[i];
            assert(0 <= l && l <= r && r < n);
            by_r[r].push_back({l, i});
        }

        int sz = 1;
        while (sz <= n) sz <<= 1;
        std::vector<int> seg(2 * sz, -1);
        auto update = [&](int g, int pos) {
            int idx = sz + g;
            seg[idx] = pos;
            for (idx >>= 1; idx >= 1; idx >>= 1) seg[idx] = std::min(seg[2 * idx], seg[2 * idx + 1]);
        };
        auto query_mex = [&](int l) -> int {
            int idx = 1;
            while (idx < sz) {
                if (seg[2 * idx] < l) idx = 2 * idx;
                else idx = 2 * idx + 1;
            }
            return idx - sz;
        };

        int xor_sum = 0;
        for (int r = 0; r < n; ++r) {
            update(sg[r], r);
            for (auto [l, _idx] : by_r[r]) xor_sum ^= query_mex(l);
        }
        return xor_sum != 0;
    }
};

// -----------------------------------------------------------------------------
// 3. DAG Layer-XOR Invariant & Winning Move Construction (CF1149E)
// -----------------------------------------------------------------------------

struct DAGLayerMove {
    bool first_wins = false;
    int chosen_u = -1;
    std::vector<uint64_t> new_h;
};

/// Solves Election Promises (CF1149E): Given a DAG on n vertices with non-negative node
/// values h[u], a move picks u with h[u] > 0, strictly reduces h[u], and arbitrarily changes
/// h[v] >= 0 for out-neighbors v. Partitioning vertices by color(u) = mex{color(v)} yields
/// independent XOR invariants X_c = XOR_{color[u]==c} h[u]. Returns winning decision & move.
inline DAGLayerMove dag_layer_xor_invariant(int n,
                                            const std::vector<std::vector<int>> &adj,
                                            const std::vector<uint64_t> &h) {
    assert(n >= 0 && static_cast<int>(adj.size()) == n && static_cast<int>(h.size()) == n);
    std::vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; ++u) {
        for (int v : adj[u]) ++indeg[v];
    }
    std::queue<int> q;
    for (int u = 0; u < n; ++u) if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    assert(static_cast<int>(order.size()) == n); // Must be a DAG

    std::vector<int> color(n, 0), mark(n + 1, -1);
    int max_c = 0;
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        for (int v : adj[u]) mark[color[v]] = u;
        int c = 0;
        while (mark[c] == u) ++c;
        color[u] = c;
        max_c = std::max(max_c, c);
    }

    std::vector<uint64_t> layer_xor(max_c + 1, 0); for (int u = 0; u < n; ++u) layer_xor[color[u]] ^= h[u];

    int top_c = -1;
    for (int c = max_c; c >= 0; --c) if (layer_xor[c] != 0) {
        top_c = c;
        break;
    }
    if (top_c == -1) return {false, -1, h};

    std::vector<uint64_t> nxt = h;
    int chosen = -1;
    for (int u = 0; u < n; ++u) if (color[u] == top_c && (h[u] ^ layer_xor[top_c]) < h[u]) {
        chosen = u;
        break;
    }
    assert(chosen != -1);
    nxt[chosen] = h[chosen] ^ layer_xor[top_c];
    std::vector<bool> fixed_layer(top_c, false);
    for (int v : adj[chosen]) {
        int c = color[v];
        if (c < top_c && !fixed_layer[c]) {
            fixed_layer[c] = true;
            nxt[v] ^= layer_xor[c];
        }
    }
    return {true, chosen, std::move(nxt)};
}

// -----------------------------------------------------------------------------
// 4. All-Roots O(N) Tree Green Hackenbush Rerooting (AGC017D)
// -----------------------------------------------------------------------------

/// Computes Sprague-Grundy values sg[r] when edge-deletion Hackenbush (AGC017D)
/// is played on an n-vertex tree rooted at EACH r in 0..n-1 in O(n) total time.
/// Uses iterative BFS traversal (zero stack-overflow risk on 10^5 paths).
inline std::vector<int> tree_hackenbush_all_roots(
    int n, const std::vector<std::pair<int, int>> &edges) {
    assert(n >= 1 && static_cast<int>(edges.size()) == n - 1);
    std::vector<std::vector<int>> adj(n);
    for (auto [u, v] : edges) {
        assert(0 <= u && u < n && 0 <= v && v < n && u != v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    std::vector<int> parent(n, -1), order; order.reserve(n);
    std::queue<int> q;
    parent[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (parent[v] == -1) {
            parent[v] = u;
            q.push(v);
        }
    }
    assert(static_cast<int>(order.size()) == n);

    std::vector<int> down(n, 0);
    for (int i = n - 1; i >= 1; --i) {
        int u = order[i];
        down[parent[u]] ^= (down[u] + 1);
    }

    std::vector<int> up(n, 0), ans(n, 0);
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        ans[u] = down[u] ^ up[u];
        for (int v : adj[u]) if (v != parent[u]) {
            int without_v = ans[u] ^ (down[v] + 1);
            up[v] = without_v + 1;
        }
    }
    return ans;
}

// -----------------------------------------------------------------------------
// 5. HDU 6173 Boring Game & CF1527B2 Palindrome Game (Hard)
// -----------------------------------------------------------------------------

/// 2D prefix XOR of lowbit(x) tensor lowbit(y) via O(M log M) sweep line (HDU 6173).
/// Each rectangle in `rects` is inclusive [x1, x2, y1, y2] with 1 <= x1 <= x2, 1 <= y1 <= y2.
/// Returns true iff First player wins on initial union of heads-up rectangles.
inline bool boring_game_rectangle_xor(const std::vector<std::array<long long, 4>> &rects) {
    if (rects.empty()) return false;
    auto pref_lowbit_xor = [](long long R) -> uint64_t {
        if (R <= 0) return 0ULL;
        uint64_t ans = 0;
        for (int k = 0; k < 62; ++k) {
            long long c1 = R >> k;
            long long c2 = R >> (k + 1);
            if (((c1 - c2) & 1LL) != 0) ans |= (1ULL << k);
        }
        return ans;
    };

    std::vector<long long> ys; ys.reserve(rects.size() * 2);
    struct Event {
        long long x;
        int y1_idx = 0, y2_idx = 0;
        int delta = 0;
    };
    std::vector<std::pair<long long, int>> raw_events; raw_events.reserve(rects.size() * 2);
    for (int i = 0; i < static_cast<int>(rects.size()); ++i) {
        auto [x1, x2, y1, y2] = rects[i];
        assert(1 <= x1 && x1 <= x2 && 1 <= y1 && y1 <= y2);
        ys.push_back(y1);
        ys.push_back(y2 + 1);
        raw_events.push_back({x1, i});
        raw_events.push_back({x2 + 1, i});
    }
    std::ranges::sort(ys);
    ys.erase(std::ranges::unique(ys).begin(), ys.end());
    int ny = static_cast<int>(ys.size()) - 1;
    if (ny <= 0) return false;

    std::vector<Event> events; events.reserve(rects.size() * 2);
    for (const auto &r : rects) {
        int l = static_cast<int>(std::ranges::lower_bound(ys, r[2]) - ys.begin());
        int ri = static_cast<int>(std::ranges::lower_bound(ys, r[3] + 1) - ys.begin());
        events.push_back({r[0], l, ri, +1});
        events.push_back({r[1] + 1, l, ri, -1});
    }
    std::ranges::sort(events, {}, &Event::x);

    std::vector<uint64_t> leaf_xor(ny, 0);
    for (int i = 0; i < ny; ++i) leaf_xor[i] = pref_lowbit_xor(ys[i + 1] - 1) ^ pref_lowbit_xor(ys[i] - 1);

    struct Node {
        int cover = 0;
        uint64_t xsum = 0;
        uint64_t base_xor = 0;
    };
    std::vector<Node> seg(4 * ny);
    auto build = [&](this auto &&self, int idx, int l, int r) -> void {
        if (r - l == 1) {
            seg[idx].base_xor = leaf_xor[l];
            return;
        }
        int mid = (l + r) >> 1;
        self(idx * 2, l, mid);
        self(idx * 2 + 1, mid, r);
        seg[idx].base_xor = seg[idx * 2].base_xor ^ seg[idx * 2 + 1].base_xor;
    };
    build(1, 0, ny);

    auto pull = [&](int idx, int l, int r) {
        if (seg[idx].cover > 0) {
            seg[idx].xsum = seg[idx].base_xor;
        } else if (r - l == 1) {
            seg[idx].xsum = 0;
        } else {
            seg[idx].xsum = seg[idx * 2].xsum ^ seg[idx * 2 + 1].xsum;
        }
    };
    auto update = [&](this auto &&self, int idx, int l, int r, int ql, int qr, int d) -> void {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            seg[idx].cover += d;
            pull(idx, l, r);
            return;
        }
        int mid = (l + r) >> 1;
        self(idx * 2, l, mid, ql, qr, d);
        self(idx * 2 + 1, mid, r, ql, qr, d);
        pull(idx, l, r);
    };

    Nimber64 total(0);
    size_t i = 0;
    while (i < events.size()) {
        long long x = events[i].x;
        while (i < events.size() && events[i].x == x) {
            update(1, 0, ny, events[i].y1_idx, events[i].y2_idx, events[i].delta);
            ++i;
        }
        if (i < events.size() && seg[1].xsum != 0) {
            long long nx = events[i].x;
            uint64_t xw = pref_lowbit_xor(nx - 1) ^ pref_lowbit_xor(x - 1);
            total += Nimber64(xw) * Nimber64(seg[1].xsum);
        }
    }
    return total.val() != 0;
}

/// Exact O(|s|) solver for CF1527B2 Palindrome Game (Hard Version):
/// Returns +1 (Alice wins), 0 (Draw), or -1 (Bob wins).
inline int palindrome_game_winner(const std::string &s) {
    int n = static_cast<int>(s.size());
    int zeros = 0, asym = 0;
    bool pal = true;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '0') ++zeros;
        if (s[i] != s[n - 1 - i]) {
            pal = false;
            if (i < n - 1 - i) ++asym;
        }
    }
    if (zeros == 0) return 0;
    if (pal) {
        if (zeros == 1) return -1;
        return (zeros % 2 == 1) ? +1 : -1;
    }
    if (n % 2 == 1 && s[n / 2] == '0' && zeros == 2 && asym == 1) return 0;
    return +1;
}

// -----------------------------------------------------------------------------
// 6. Ulam-Renyi Liar Binary Search (Spencer Chip Potential)
// -----------------------------------------------------------------------------

struct UlamLiarSearcher {
    using u128 = __int128;

    /// Returns chip weight sum_{j=0}^{lies} binom(rem_queries, j) (capped at 2^rem).
    static u128 chip_weight(int rem_queries, int lies) {
        if (lies < 0) return 0;
        if (rem_queries == 0) return 1;
        if (lies >= rem_queries) return u128(1) << rem_queries;
        u128 sum = 0, c = 1;
        for (int j = 0; j <= lies; ++j) {
            sum += c;
            c = c * (rem_queries - j) / (j + 1);
        }
        return sum;
    }

    /// Spencer binomial Hamming volume lower bound: smallest q with N * binom(q, <= max_lies) <= 2^q.
    static int spencer_volume_bound(uint64_t N, int max_lies) {
        assert(N >= 1 && max_lies >= 0 && max_lies <= 40);
        if (N == 1) return 0;
        for (int q = 1; q <= 120; ++q) {
            u128 lhs = static_cast<u128>(N) * chip_weight(q, max_lies);
            u128 rhs = u128(1) << q;
            if (lhs <= rhs) return q;
        }
        return 120;
    }

    /// Computes exact achievable minimum query count q for finding x in {0..N-1}
    /// with at most `max_lies` adversarial lies under `choose_balanced_split`.
    static int min_queries(uint64_t N, int max_lies) {
        assert(N >= 1 && max_lies >= 0 && max_lies <= 40);
        if (N == 1) return 0;
        if (N == 2) return 2 * max_lies + 1;
        int q = spencer_volume_bound(N, max_lies);
        auto first_split_ok = [&](int cand_q) {
            uint64_t y0 = N / 2;
            uint64_t n0 = N - y0;
            u128 w_keep = chip_weight(cand_q - 1, max_lies);
            u128 w_drop = chip_weight(cand_q - 1, max_lies - 1);
            u128 p1 = static_cast<u128>(y0) * w_keep + static_cast<u128>(n0) * w_drop;
            u128 p2 = static_cast<u128>(n0) * w_keep + static_cast<u128>(y0) * w_drop;
            return std::max(p1, p2) <= (u128(1) << (cand_q - 1));
        };
        while (!first_split_ok(q)) ++q;
        if (N <= 40 && max_lies <= 5) {
            auto sim = [&](this auto &&self, const std::vector<uint64_t> &cnt, int rem) -> bool {
                uint64_t alive = std::ranges::fold_left(cnt, 0ULL, std::plus<>{});
                if (alive <= 1) return true;
                if (rem <= 0) return false;
                auto y = choose_balanced_split(cnt, rem);
                int K = static_cast<int>(cnt.size()) - 1;
                std::vector<uint64_t> cy(K + 1, 0), cn(K + 1, 0);
                for (int b = 0; b <= K; ++b) {
                    cy[b] += y[b];
                    if (b > 0) cy[b - 1] += (cnt[b] - y[b]);
                    cn[b] += (cnt[b] - y[b]);
                    if (b > 0) cn[b - 1] += y[b];
                }
                return self(cy, rem - 1) && self(cn, rem - 1);
            };
            std::vector<uint64_t> init(max_lies + 1, 0); init[max_lies] = N;
            while (!sim(init, q)) ++q;
        }
        return q;
    }

    /// Given current candidate counts cnt[b] (number of survivors with remaining lie
    /// budget b in 0..K) and `rem_queries`, returns partitioned YES counts y[b] such
    /// that both YES-response and NO-response branches stay balanced for remaining queries.
    static std::vector<uint64_t> choose_balanced_split(
        const std::vector<uint64_t> &cnt, int rem_queries) {
        assert(rem_queries >= 1);
        int K = static_cast<int>(cnt.size()) - 1;
        std::vector<uint64_t> y(K + 1, 0);
        uint64_t alive = 0;
        for (uint64_t c : cnt) alive += c;
        if (alive == 2) {
            // Optimal 2-survivor split: isolate one survivor in YES regardless of tie
            for (int b = K; b >= 0; --b) if (cnt[b] > 0) {
                y[b] = 1;
                break;
            }
            return y;
        }
        u128 yes_pot = 0, no_pot = 0;
        for (int b = K; b >= 0; --b) if (cnt[b] != 0) {
            u128 w_keep = chip_weight(rem_queries - 1, b);
            u128 w_drop = chip_weight(rem_queries - 1, b - 1);
            // Put k items in YES (adds k*w_keep + (cnt-k)*w_drop to yes_pot; k*w_drop + (cnt-k)*w_keep to no_pot)
            // Ideal continuous k solves yes_pot(k) == no_pot(k)
            u128 base_y = yes_pot + static_cast<u128>(cnt[b]) * w_drop;
            u128 base_n = no_pot + static_cast<u128>(cnt[b]) * w_keep;
            u128 dw = w_keep - w_drop;
            uint64_t take = cnt[b] / 2;
            if (dw > 0) {
                if (base_n > base_y) {
                    u128 diff = base_n - base_y;
                    u128 k_est = (diff + dw) / (2 * dw);
                    take = (k_est >= cnt[b]) ? cnt[b] : static_cast<uint64_t>(k_est);
                } else {
                    take = 0;
                }
            }
            if (take > cnt[b]) take = cnt[b];
            // Adjust by +-1 if needed to ensure max(yes_pot, no_pot) stays bounded
            auto y_after = [&](uint64_t t) {
                return yes_pot + static_cast<u128>(t) * w_keep + static_cast<u128>(cnt[b] - t) * w_drop;
            };
            auto n_after = [&](uint64_t t) {
                return no_pot + static_cast<u128>(t) * w_drop + static_cast<u128>(cnt[b] - t) * w_keep;
            };
            u128 best_max = std::max(y_after(take), n_after(take));
            for (long long d : {-1LL, 1LL}) {
                if (static_cast<long long>(take) + d >= 0 &&
                    static_cast<uint64_t>(static_cast<long long>(take) + d) <= cnt[b]) {
                    uint64_t cand = static_cast<uint64_t>(static_cast<long long>(take) + d);
                    u128 m = std::max(y_after(cand), n_after(cand));
                    if (m < best_max) {
                        best_max = m;
                        take = cand;
                    }
                }
            }
            y[b] = take;
            yes_pot = y_after(take);
            no_pot = n_after(take);
        }
        return y;
    }
};

// -----------------------------------------------------------------------------
// 7. General k-Cops and Robber Retrograde Solver (k in {1, 2})
// -----------------------------------------------------------------------------

struct GeneralCopsAndRobbers {
    int n = 0;
    int k = 1; // number of cops (1 or 2)
    std::vector<std::vector<int>> adj; // includes stay-in-place self-loop

    explicit GeneralCopsAndRobbers(int n_, int k_cops = 1)
        : n(n_), k(k_cops), adj(n_) {
        assert(n >= 1 && (k == 1 || k == 2));
        for (int u = 0; u < n; ++u) adj[u].push_back(u);
    }

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (u == v) return;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    struct Result {
        bool cops_can_guarantee = false; // exists initial cop placement winning vs all robber starts
        std::vector<int> best_cop_start;
        // dist[side][cop_tuple_id * n + robber]: turns to capture if cops win from robber/cop turn, -1 if draw
        // side 0 = cops to move, side 1 = robber to move
        std::vector<int> cop_dist;
        std::vector<int> robber_dist;
    };

    Result solve() const {
        int cop_states = (k == 1) ? n : (n * n);
        int tot = cop_states * n;
        std::vector<int> dist_c(tot, -1), dist_r(tot, -1);
        std::vector<int> deg_r(tot, 0);

        auto encode = [&](int c1, int c2, int r) -> int {
            int cid = (k == 1) ? c1 : (c1 * n + c2);
            return cid * n + r;
        };

        std::vector<int> cur_c, cur_r;
        for (int c1 = 0; c1 < n; ++c1) {
            int c2_lim = (k == 1) ? 1 : n;
            for (int c2 = 0; c2 < c2_lim; ++c2) {
                for (int r = 0; r < n; ++r) {
                    int s = encode(c1, c2, r);
                    deg_r[s] = static_cast<int>(adj[r].size());
                    if (c1 == r || (k == 2 && c2 == r)) {
                        dist_c[s] = 0;
                        dist_r[s] = 0;
                        cur_c.push_back(s);
                        cur_r.push_back(s);
                    }
                }
            }
        }

        for (int d = 0; !cur_c.empty() || !cur_r.empty(); ++d) {
            for (int s : cur_c) {
                int cid = s / n, r = s % n;
                int c1 = (k == 1) ? cid : (cid / n);
                int c2 = (k == 1) ? 0 : (cid % n);
                for (int pr : adj[r]) {
                    int ps = encode(c1, c2, pr);
                    if (dist_r[ps] != -1) continue;
                    if (--deg_r[ps] == 0) {
                        dist_r[ps] = d;
                        cur_r.push_back(ps);
                    }
                }
            }
            cur_c.clear();

            std::vector<int> next_c;
            for (int s : cur_r) {
                int cid = s / n, r = s % n;
                int c1 = (k == 1) ? cid : (cid / n);
                int c2 = (k == 1) ? 0 : (cid % n);
                for (int pc1 : adj[c1]) if (k == 1) {
                    int ps = encode(pc1, 0, r);
                    if (dist_c[ps] == -1) {
                        dist_c[ps] = d + 1;
                        next_c.push_back(ps);
                    }
                } else {
                    for (int pc2 : adj[c2]) {
                        int ps = encode(pc1, pc2, r);
                        if (dist_c[ps] == -1) {
                            dist_c[ps] = d + 1;
                            next_c.push_back(ps);
                        }
                    }
                }
            }
            cur_r.clear();
            cur_c.swap(next_c);
        }

        Result res;
        int best_worst = 1e9;
        for (int c1 = 0; c1 < n; ++c1) {
            int c2_lim = (k == 1) ? 1 : n;
            for (int c2 = 0; c2 < c2_lim; ++c2) {
                int worst = 0;
                bool ok = true;
                for (int r = 0; r < n; ++r) {
                    int d = dist_c[encode(c1, c2, r)];
                    if (d == -1) {
                        ok = false;
                        break;
                    }
                    worst = std::max(worst, d);
                }
                if (ok && worst < best_worst) {
                    best_worst = worst;
                    res.cops_can_guarantee = true;
                    res.best_cop_start = (k == 1) ? std::vector<int>{c1} : std::vector<int>{c1, c2};
                }
            }
        }
        res.cop_dist = std::move(dist_c);
        res.robber_dist = std::move(dist_r);
        return res;
    }
};

} // namespace cp
