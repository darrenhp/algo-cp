// 固定种子对拍，对返回的路径、分解和计数分别验证。
#include <bits/stdc++.h>
#include "linear/binary_matrix.hpp"
#include "comb/sieve.hpp"
#include "ds/extra/xor_sparse_table.hpp"
#include "graph/bracket_tree.hpp"
#include "graph/induced_path3.hpp"
#include "graph/complete_decomposition.hpp"
#include "geometry/fermat_distance.hpp"
#include "number/linear_residue.hpp"
#include "number/pythagorean.hpp"
#include "misc/sidon.hpp"
#include "misc/periodic_extremum.hpp"
#include "ds/extra/xor_submask.hpp"
#include "comb/extra/series_products.hpp"
#include "comb/extra/permutation_series.hpp"
#include "comb/extra/zeta_even.hpp"
#include "comb/extra/xor_sequence_count.hpp"
#include "comb/extra/sperner_chain.hpp"
#include "linear/column_ranks.hpp"
#include "number/modular_subset_sum.hpp"
#include "graph/short_paths_count.hpp"
#include "misc/alphametic.hpp"
#include "misc/poker.hpp"
#include "ds/extra/subset_interval.hpp"
using namespace std;
using namespace cp;
mt19937 gen(20261223);
int rnd(int n) {
    return gen() % n;
}
void graph_tests() {
    for (int n = 1; n <= 6; ++n)
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            vector<vector<int>> g(n);
            int bit = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j)
                    if (mask >> bit++ & 1) {
                        g[i].push_back(j);
                        g[j].push_back(i);
                    }
            auto counts = short_paths_count(g);
            auto edge = [&](int a, int b) { return ranges::find(g[a], b) != g[a].end(); };
            bool found = false;
            for (int s = 0; s < n; ++s) {
                int p[6]{}, c[6]{};
                auto dfs = [&](auto &&self, int v, int seen, int len) -> void {
                    ++p[len];
                    if (edge(s, v))
                        ++c[len];
                    else if (len == 3)
                        found = true;
                    if (len < 5)
                        for (int w : g[v])
                            if (!(seen >> w & 1))
                                self(self, w, seen | 1 << w, len + 1);
                };
                dfs(dfs, s, 1 << s, 1);
                auto a = counts[s];
                assert(a.p3 == p[3] && a.p4 == p[4] && a.p5 == p[5] && a.c3 * 2 == c[3] &&
                       a.c4 * 2 == c[4]);
            }
            auto [x, y, z] = induced_path3(g);
            assert((x >= 0) == found);
            if (found)
                assert(x != z && edge(x, y) && edge(y, z) && !edge(x, z));
        }
    for (int n = 1; n <= 50; ++n) {
        set<pair<int, int>> seen;
        auto add = [&](int x, int y) {
            assert(x >= 0 && x < n && y >= 0 && y < n && x != y && seen.insert(minmax(x, y)).second);
        };
        auto walk = [&](const vector<int> &p, bool cycle) {
            assert(int(p.size()) == n && int(set<int>(p.begin(), p.end()).size()) == n);
            for (int i = 1; i < n; ++i)
                add(p[i - 1], p[i]);
            if (cycle)
                add(p.back(), p[0]);
        };
        auto full = [&] {
            assert(int(seen.size()) == n * (n - 1) / 2);
            seen.clear();
        };
        for (auto &p : CompleteDecomposition::walks(n))
            walk(p, n % 2);
        full();
        if (n % 2)
            continue;
        for (auto &round : CompleteDecomposition::matchings(n)) {
            set<int> s;
            for (auto [x, y] : round) {
                add(x, y);
                s.insert(x);
                s.insert(y);
            }
            assert(s.size() == n);
        }
        full();
        auto [cycles, matching] = CompleteDecomposition::cycles_and_matching(n);
        for (auto &p : cycles)
            walk(p, true);
        for (auto [x, y] : matching)
            add(x, y);
        full();
    }
}
void arithmetic_tests() {
    for (int it = 0; it < 12000; ++it) {
        int m = 1 + rnd(90), a = rnd(500) - 250, b = rnd(500) - 250, l = rnd(500) - 250,
            r = l + 1 + rnd(120);
        LinearResidue f(a, b, m);
        int first = -1;
        auto mod = [&](int x) { return (x % m + m) % m; };
        for (int x = 0; x < m; ++x)
            if (mod(a * x + b - l) < r - l) {
                first = x;
                break;
            }
        assert(f.first(l, r) == first);
        int lo = l, hi = l;
        auto v = [&](int x) { return mod(a * x + b); };
        for (int x = l; x < r; ++x) {
            if (v(x) < v(lo))
                lo = x;
            if (v(x) > v(hi))
                hi = x;
        }
        assert(f.min(l, r) == pair(1LL * lo, v(lo)) && f.max(l, r) == pair(1LL * hi, v(hi)));
        vector<int> w(m);
        for (auto &z : w)
            z = rnd(6);
        auto [best, i] = periodic_extremum(m, [&](int j) { return w.at(j); });
        assert(best == w[i] && best <= w[mod(i - 1)] && best <= w[mod(i + 1)]);
    }
    for (int m = 1; m <= 270; ++m) {
        vector<long long> a(12);
        for (auto &x : a)
            x = rnd(800) - 400;
        ModularSubsetSum t(m, a);
        vector<int> seen(m);
        for (int mask = 0; mask < (1 << a.size()); ++mask) {
            int sum = 0;
            for (int i = 0; i < int(a.size()); ++i)
                if (mask >> i & 1)
                    sum += a[i];
            seen[(sum % m + m) % m] = 1;
        }
        for (int i = 0; i < m; ++i) {
            assert(t.can(i) == seen[i]);
            if (!seen[i])
                continue;
            int last = -1, sum = 0;
            for (int x : t.restore(i)) {
                assert(x > last);
                last = x;
                sum += a.at(x);
            }
            assert((sum % m + m) % m == i);
        }
    }
    set<array<int, 3>> triples;
    pythagorean(300, [&](int a, int b, int c) { assert(triples.insert({a, b, c}).second); });
    for (int a = 1; a <= 300; ++a)
        for (int b = a; b <= 300; ++b) {
            int c = sqrt(a * a + b * b);
            if (c <= 300 && c * c == a * a + b * b)
                assert(triples.erase({a, b, c}));
        }
    assert(triples.empty());
    auto seq = sidon(300);
    set<long long> s;
    for (int i = 0; i < 300; ++i)
        for (int j = 0; j <= i; ++j)
            assert(s.insert(seq[i] + seq[j]).second);
    assert(abs(geo::fermat_distance({0, 0}, {1, 0}, {0.5L, sqrt(3.L) / 2}) - sqrt(3.L)) < 1e-12L);
}
void binary_tests() {
    for (int it = 0; it < 500; ++it) {
        int n = rnd(65), m = rnd(65);
        vector<uint64_t> a(n);
        for (auto &x : a)
            x = (uint64_t(gen()) << 32) | gen();
        auto b = bit_transpose(a, m);
        for (int j = 0; j < m; ++j) {
            uint64_t v = 0;
            for (int i = 0; i < n; ++i)
                v |= ((a[i] >> j) & 1) << i;
            assert(b[j] == v);
        }
        vector<bitset<64>> c(n);
        for (int i = 0; i < n; ++i)
            c[i] = a[i];
        auto inv = f2_inverse(c);
        assert(n == 0 || !inv.empty() == bool(f2_determinant(c)));
        if (!inv.empty()) {
            auto p = f2_matmul(c, inv);
            for (int i = 0; i < n; ++i)
                assert(p[i] == (1ULL << i));
        }
        auto q = boolean_matmul(c, c);
        for (int i = 0; i < n; ++i) {
            uint64_t bits = 0;
            for (int j = 0; j < n; ++j)
                if (c[i][j])
                    bits |= a[j];
            assert(q[i] == bits);
        }
    }
    for (int it = 0; it < 120; ++it) {
        int n = rnd(9), m = rnd(9);
        vector a(n, vector<mint>(m));
        for (auto &r : a)
            for (auto &x : r)
                x = rnd(3);
        auto ans = column_ranks(m, a);
        for (int mask = 0; mask < (1 << m); ++mask) {
            auto b = a;
            int r = 0;
            for (int j = 0; j < m; ++j)
                if (mask >> j & 1) {
                    int p = r;
                    while (p < n && b[p][j] == 0)
                        ++p;
                    if (p == n)
                        continue;
                    swap(b[p], b[r]);
                    for (int i = r + 1; i < n; ++i) {
                        auto x = b[i][j] / b[r][j];
                        for (int k = j; k < m; ++k)
                            b[i][k] -= x * b[r][k];
                    }
                    ++r;
                }
            assert(ans[mask] == r);
        }
    }
}
void comb_tests() {
    using F = FPS<>;
    for (int lim = 0; lim < 32; ++lim) {
        F a(32);
        a[0] = 1;
        for (int n = 0; n <= 9; ++n) {
            F b(32);
            for (int x = 0; x < 32; ++x) {
                assert(xor_sequence_count<>(n, lim, x) == a[x]);
                for (int i = 0; i < lim; ++i)
                    b[x ^ i] += a[x];
            }
            a.swap(b);
        }
    }
    for (int it = 0; it < 100; ++it) {
        int n = 1 + rnd(28), k = rnd(12);
        mint r = rnd(5) - 1;
        F a(n);
        a[0] = 1;
        for (int j = 1; j < n; ++j)
            a[j] = rnd(9);
        F p = F{1}.pre(n), b = a;
        for (int i = 0; i < k; ++i) {
            p = (p * b).pre(n);
            for (int j = 1; j < n; ++j)
                b[j] *= r.pow(j);
        }
        assert(scaled_product(a, r, k) == p);
        vector<F> f(k), g(k);
        for (int i = 0; i < k; ++i) {
            f[i] = a.pre(rnd(6) + 1);
            g[i] = b.pre(rnd(6) + 1);
        }
        F s;
        for (int i = 0; i <= k; ++i) {
            F q{1};
            for (int j = 0; j < k; ++j)
                q *= j < i ? f[j] : g[j];
            s += q;
        }
        assert(s == split_products(f, g));
    }
    auto [u, v] = permutation_series<>(8);
    for (int n = 1; n <= 8; ++n) {
        vector<int> a(n);
        iota(a.begin(), a.end(), 0);
        int x = 0, y = 0;
        do {
            bool indep = true, simple = n >= 4;
            for (int l = 0; l < n; ++l) {
                int lo = n, hi = -1;
                for (int r = l; r < n; ++r) {
                    lo = min(lo, a[r]);
                    hi = max(hi, a[r]);
                    if (l == 0 && hi == r && r < n - 1)
                        indep = false;
                    if (r > l && r - l < n - 1 && hi - lo == r - l)
                        simple = false;
                }
            }
            x += indep;
            y += simple;
        } while (next_permutation(a.begin(), a.end()));
        assert(u[n] == x && v[n] == y);
    }
}
void set_tests() {
    for (unsigned a = 0; a < 64; ++a)
        for (unsigned b = 0; b < 64; ++b)
            for (unsigned m = 0; m < 64; ++m) {
                auto [x, ok] = xor_submask_lower_bound(a, b, m);
                unsigned y = a;
                while (y < 64 && ((y ^ b) & ~m))
                    ++y;
                assert(ok == (y < 64) && (!ok || x == y));
            }
    for (int n = 0; n <= 9; ++n) {
        int N = 1 << n;
        SubsetInterval<int> t(n, gen());
        vector<int> a(N);
        for (int it = 0; it < 500; ++it) {
            int hi = rnd(N), lo = rnd(N) & hi, x = rnd(61) - 30;
            t.add(lo, hi, x);
            for (int j = 0; j < N; ++j) {
                if ((lo & j) == lo && (hi & j) == j)
                    a[j] += x;
                assert(t.get(j) == a[j]);
            }
        }
        vector<string> s(N);
        for (auto &v : s)
            v = char('a' + rnd(26));
        XorSparseTable<SumMonoid<string>> st(s);
        for (int it = 0; it < 500; ++it) {
            int l = rnd(N + 1), r = rnd(N + 1), mask = rnd(N);
            if (l > r)
                swap(l, r);
            string p;
            for (int i = l; i < r; ++i)
                p += s[i ^ mask];
            assert(st.prod(l, r, mask) == p);
        }
        for (int mask = 0; mask < N; ++mask) {
            vector<int> v(n);
            for (int i = 0; i < n; ++i)
                v[i] = mask >> i & 1;
            auto [b, add, k] = sperner_chain(v);
            auto w = b;
            assert(2 * accumulate(b.begin(), b.end(), 0) + int(add.size()) == n);
            for (int i = 0; i <= int(add.size()); ++i) {
                if (i == k)
                    assert(w == v);
                auto z = sperner_chain(w);
                assert(z.base == b && z.add == add && z.step == i);
                if (i < int(add.size()))
                    w[add[i]] = 1;
            }
        }
    }
}
void poker_tests() {
    array<string, 52> deck;
    for (int i = 0; i < 52; ++i) {
        deck[i] += "23456789TJQKA"[i / 4];
        deck[i] += "CDHS"[i % 4];
    }
    array<int, 9> counts{};
    for (int a = 0; a < 52; ++a)
        for (int b = 0; b < a; ++b)
            for (int c = 0; c < b; ++c)
                for (int d = 0; d < c; ++d)
                    for (int e = 0; e < d; ++e)
                        ++counts.at(poker_score({deck[a], deck[b], deck[c], deck[d], deck[e]})[0]);
    assert((counts == array<int, 9>{1302540, 1098240, 123552, 54912, 10200, 5108, 3744, 624, 40}));
}
int main() {
    poker_tests();
    graph_tests();
    arithmetic_tests();
    binary_tests();
    comb_tests();
    set_tests();
    cout << "补充模板对拍通过\n";
}
