#include "comb/evaluation.hpp"
#include "number/integer_tools.hpp"
#include "graph/dynamic/lazy_forest.hpp"
#include "graph/tree/restore_tour.hpp"
#include "ds/extra/convex_segments.hpp"
#include "string/extra/substring_blocks.hpp"
#include "number/convex_floor.hpp"
#include "graph/dynamic/affine_tree_sum.hpp"
#include "ds/extra/affine_envelope.hpp"
#include "geometry/fenchel.hpp"
#include "dp/lis.hpp"
#include "ds/slope_trick.hpp"
#include "ds/extra/monotone_envelope.hpp"
#include "number/lattice_moments.hpp"
#include "misc/beam_2d.hpp"
#include "ds/extra/range_linear_min.hpp"
#include "linear/integer_program.hpp"
#include "geometry/convex_dp_order.hpp"
#include "string/suffix_array.hpp"
#include "graph/flow/b-flow.hpp"
#include "comb/fps.hpp"
#include "dp/grid_frontier.hpp"
#include "dp/independent_knapsack.hpp"
#include "dp/shaped_minplus.hpp"
#include "dp/maxmin_partition.hpp"
#include "graph/dynamic/euler_forest.hpp"
#include "ds/extra/fold_map.hpp"
#include "graph/tree/fundamental_cut.hpp"
#include "comb/min25.hpp"
#include "comb/sets.hpp"
#include "graph/asymmetric_trees.hpp"
#include "ds/unionfind.hpp"
#include "number/congruence.hpp"
#include "string/hamming_ntt.hpp"
#include "number/floor_moments.hpp"
#include "linear/diagonalize.hpp"
#include "graph/optimization/maximal_independent_sets.hpp"
#include "geometry/triangulations.hpp"
#include "number/runtime_mod64.hpp"
#include "ds/extra/csr.hpp"
#include "ds/extra/bit_weight.hpp"
#include "string/extra/trie_map.hpp"
#include "string/extra/dfa.hpp"
#include "comb/extra/binomial_prefix.hpp"
#include "comb/extra/small_prime_counts.hpp"
#include "comb/extra/cyclic_tensor.hpp"
#include "comb/extra/block_convolution.hpp"
#include "graph/optimization/bounded_cover.hpp"
#include "graph/structure/almost_bipartite.hpp"
#include "graph/matching/line_matching.hpp"
#include "graph/tree/connected_intervals.hpp"
#include "comb/subgraphs.hpp"
#include "comb/series.hpp"
#include "graph/matching/edge_coloring.hpp"
#include "graph/flow/star_cut.hpp"
#include "graph/dynamic/edge_range_components.hpp"
#include "misc/dice.hpp"
#include "ds/bit_vector.hpp"
#include "ds/extra/persistent_li_chao.hpp"
#include "ds/extra/suffix_changes.hpp"
#include "ds/extra/record_tree.hpp"
#include <bits/stdc++.h>
#include "ds/extra/retro_heap.hpp"
#include "ds/extra/range_xor_mex.hpp"
#include "ds/extra/swag_deque.hpp"
using namespace cp;
using namespace std;
mt19937 rng(860);
int pick(int n) {
    return rng() % n;
}
void retro() {
    for (int n = 1; n <= 45; n++) {
        RetroHeap<> h(n);
        vector<int> a(n, -1);
        for (int i = 0; i < 3000; i++) {
            int t = pick(n), x = pick(12) - 2;
            a[t] = x;
            if (x == -2)
                h.set_pop(t);
            else if (x == -1)
                h.set_noop(t);
            else
                h.set_push(t, x - 4);
            multiset<int> b;
            for (int v : a)
                if (v >= 0)
                    b.insert(v - 4);
                else if (v == -2 && !b.empty())
                    b.erase(b.begin());
            assert(h.size() == int(b.size()) && h.sum() == accumulate(b.begin(), b.end(), 0LL));
            if (!b.empty())
                assert(h.top() == *b.begin());
        }
    }
}
struct Strings {
    using S = string;
    static S op(S a, S b) { return a + b; }
    static S e() { return ""; }
};
void sequence_checks() {
    string s;
    SwagDeque<Strings> q;
    for (int i = 0; i < 5000; i++) {
        string x(1, 'a' + pick(26));
        switch (pick(s.empty() ? 2 : 4)) {
        case 0:
            s = x + s;
            q.push_front(x);
            break;
        case 1:
            s += x;
            q.push_back(x);
            break;
        case 2:
            s.erase(0, 1);
            q.pop_front();
            break;
        case 3:
            s.pop_back();
            q.pop_back();
            break;
        }
        assert(s == q.fold_all());
    }
    for (int n = 0; n < 85; n++) {
        vector<unsigned> a(n);
        for (auto &x : a)
            x = pick(8);
        RangeXorMex<3> m(a);
        for (int r = 0; r <= n; r++)
            for (int x = 0; x < 8; x++) {
                int mex = 0;
                bool seen[9]{};
                for (int l = r; l >= 0; l--) {
                    if (l < r)
                        seen[x ^ a[l]] = true;
                    while (seen[mex])
                        ++mex;
                    assert(m.mex(l, r, x) == mex);
                }
            }
    }
}
void intervals() {
    for (int n = 0; n <= 130; n++) {
        BitVector t(n);
        vector<vector<int>> pos(2);
        for (int i = 0; i < n; i++) {
            int b = pick(2);
            if (b)
                t.set(i);
            pos[b].push_back(i);
        }
        t.build();
        for (int b : {0, 1}) {
            pos[b].push_back(n);
            for (int i = 0; i < int(pos[b].size()); i++)
                assert(t.select(b, i) == pos[b][i]);
        }
    }
    PersistentLiChao t(-7, 13);
    vector<int> roots{0};
    vector<vector<int>> ref(1, vector<int>(20, INT_MAX));
    for (int z = 0; z < 1000; z++) {
        int u = pick(z + 1), l = pick(21) - 7, r = l + pick(14 - l), a = pick(41) - 20,
            b = pick(51) - 25;
        auto v = ref[u];
        for (int x = l; x < r; x++)
            v[x + 7] = min(v[x + 7], a * x + b);
        ref.push_back(v);
        roots.push_back(t.add_segment(roots[u], l, r, a, b));
        for (int x = -7; x < 13; x++) {
            auto [ok, y] = t.get(roots.back(), x);
            assert(ok == (v[x + 7] != INT_MAX) && (!ok || y == v[x + 7]));
        }
    }
    for (int n = 1; n <= 60; n++) {
        SuffixMex mx(n);
        SuffixExtrema<MaxMonoid<int>> ext;
        vector<int> a(n), m(n), ma(n, INT_MIN);
        auto change = [](vector<int> &x) {
            return [&](int l, int r, int u, int v) {
                for (int i = l; i < r; i++)
                    assert(x[i] == u), x[i] = v;
            };
        };
        vector<pair<long long, int>> kv(n);
        RecordTree<SumMonoid<int>> tr(kv);
        for (int i = 0; i < n; i++) {
            a[i] = pick(12) - 2;
            mx.push(a[i], change(m));
            ext.push(a[i], change(ma));
            int hi = INT_MIN, missing = 0;
            set<int> seen;
            for (int j = i; j >= 0; j--) {
                hi = max(hi, a[j]);
                seen.insert(a[j]);
                while (seen.contains(missing))
                    ++missing;
                assert(m[j] == missing && ma[j] == hi && ext.get(j) == hi);
            }
        }
        for (int j = 0; j < 200; j++) {
            int i = pick(n), k = pick(10) - 5, w = pick(20) - 10;
            kv[i] = {k, w};
            tr.set(i, k, w);
            int l = pick(n), r = l + pick(n - l + 1), s = 0;
            long long hi = LLONG_MIN;
            for (int u = l; u < r; u++)
                if (kv[u].first >= hi)
                    hi = kv[u].first, s += kv[u].second;
            assert(tr.prod(l, r) == s);
        }
    }
}

void graphs() {
    set<array<int, 6>> seen;
    for (auto d : Dice{}.orientations())
        seen.insert(d.face);
    assert(seen.size() == 24);
    for (int n = 1; n <= 8; n++)
        for (int z = 0; z < 50; z++) {
            vector<tuple<int, int, long long>> e;
            vector<pair<int, int>> a, qs;
            for (int i = 0; i < 2 * n; i++) {
                int u = pick(n), v = pick(n);
                a.emplace_back(u, v);
                e.emplace_back(u, v, pick(10));
            }
            StarCut g(n, e);
            vector<int> w(n);
            for (int j = 0; j < 30; j++) {
                int i = pick(n);
                w[i] = pick(12);
                int best = INT_MAX;
                for (int mask = 1; mask < (1 << n); mask++) {
                    int s = 0;
                    for (auto [u, v, c] : e)
                        if (((mask >> u) ^ (mask >> v)) & 1)
                            s += c;
                    for (int u = 0; u < n; u++)
                        if (mask >> u & 1)
                            s += w[u];
                    best = min(s, best);
                }
                assert(g.set(i, w[i]) == best);
            }
            vector<int> ans;
            for (int l = 0; l <= 2 * n; l++) {
                vector<int> id(n);
                iota(id.begin(), id.end(), 0);
                for (int r = l; r <= 2 * n; r++) {
                    qs.emplace_back(l, r);
                    ans.push_back(set<int>(id.begin(), id.end()).size());
                    if (r < 2 * n) {
                        auto [u, v] = a[r];
                        int x = id[u], y = id[v];
                        replace(id.begin(), id.end(), x, y);
                    }
                }
            }
            assert(edge_range_components(n, a, qs) == ans);
        }
}

void graph_counts() {
    using G = Series<>;
    assert(G::dag(5)[5] == 29281 && G::eulerian_graphs(4)[4] == 3 && G::unicyclic(4)[4] == 15);
    for (int n = 1; n <= 5; n++) {
        Subgraphs<> g(n);
        vector<pair<int, int>> edges;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++)
                g.edge(i, j), edges.emplace_back(i, j);
        auto t = g.trees(), b = g.bridgeless(), v = g.biconnected(), c = g.cycles();
        for (int s = 1; s < (1 << n); s++) {
            int k = popcount((unsigned)s);
            assert(t[s] == (k < 2 ? mint(1) : mint(k).pow(k - 2)));
            assert(c[s] == (k < 3 ? mint(0) : mint::fac(k - 1) / 2));
            assert(b[s] == G::bridgeless(k)[k]);
            assert(v[s] == (k == 1 ? mint(1) : G::blocks(k)[k]));
        }
    }
    for (int n = 1; n < 30; n++) {
        BipartiteEdgeColoring g;
        vector<pair<int, int>> edges;
        for (int i = 0; i < n; i++) {
            int a = pick(4), b = pick(3);
            g.add(a, b);
            edges.emplace_back(a, b);
        }
        for (int k = 1; k <= 6; k++) {
            auto colors = g.balanced(k);
            vector cnt(7, vector<int>(k));
            for (int i = 0; i < n; i++) {
                auto [a, b] = edges[i];
                cnt[a][colors[i]]++;
                cnt[4 + b][colors[i]]++;
            }
            for (auto &x : cnt)
                assert(ranges::max(x) - ranges::min(x) <= 1);
        }
    }
}

void cover_checks() {
    for (int n = 1; n <= 8; n++)
        for (int z = 0; z < 250; z++) {
            vector<pair<int, int>> e;
            int m = pick(n * 2 + 1);
            vector<int> id(n);
            iota(id.begin(), id.end(), 0);
            for (int i = 0; i < m; i++) {
                int a = pick(n), b = pick(n);
                e.emplace_back(a, b);
                int x = id[a], y = id[b];
                replace(id.begin(), id.end(), x, y);
            }
            int bad = m, k = n;
            for (int mask = 0; mask < (1 << n); mask++) {
                int errors = 0;
                bool ok = true;
                for (auto [u, v] : e) {
                    errors += !(((mask >> u) ^ (mask >> v)) & 1);
                    ok &= ((mask >> u) | (mask >> v)) & 1;
                }
                bad = min(bad, errors);
                if (ok)
                    k = min(k, popcount(unsigned(mask)));
            }
            auto r = almost_bipartite(n, e);
            assert((r.removed == -2) == (bad > 1) && (r.removed == -1) == (bad == 0));
            assert(r.odd_cycle.empty() == (bad == 0));
            if (bad <= 1)
                for (int i = 0; i < m; i++)
                    if (i != r.removed)
                        assert(r.color[e[i].first] != r.color[e[i].second]);
            auto [ok, s] = bounded_vertex_cover(n, e, k);
            assert(ok && int(s.size()) == k && !bounded_vertex_cover(n, e, k - 1).first);
            for (auto [u, v] : e)
                assert(ranges::find(s, u) != s.end() || ranges::find(s, v) != s.end());
            auto pairs = line_graph_matching(n, e);
            vector<int> cnt(n);
            set<int> seen;
            for (auto [u, v] : e)
                cnt[id[u]]++;
            int want = 0;
            for (int x : cnt)
                want += x / 2;
            assert(int(pairs.size()) == want);
            for (auto [i, j] : pairs) {
                assert(seen.insert(i).second && seen.insert(j).second);
                auto [a, b] = e[i];
                auto [c, d] = e[j];
                assert(a == c || a == d || b == c || b == d);
            }
        }
}

void count_checks() {
    using M = mint;
    using V = vector<M>;
    for (int x = -2; x < 4; x++) {
        vector<pair<int, int>> qs;
        V expected;
        for (int n = 0; n < 70; n++) {
            M sum = 0, w = 1;
            for (int i = -1; i <= n + 1; i++) {
                if (i >= 0) {
                    sum += M::C(n, i) * w;
                    w *= x;
                }
                qs.emplace_back(n, i);
                expected.push_back(sum);
            }
        }
        assert(expected == binomial_prefix<M>(qs, x));
    }
    auto check = []<int P>() {
        using F = ModInt<P>;
        SmallPrimeCounts<P> c;
        vector<F> a(141), b(141);
        a[0] = b[0] = 1;
        for (int n = 0; n <= 140; n++) {
            if (n)
                for (int k = n; k >= 0; k--) {
                    a[k] = (k ? a[k - 1] : F(0)) - (n - 1) * a[k];
                    b[k] = (k ? b[k - 1] : F(0)) + k * b[k];
                }
            F sum = 0;
            for (int k = 0; k <= n; k++) {
                assert(c.first(n, k) == a[k]);
                assert(c.second(n, k) == b[k]);
                sum += b[k];
            }
            assert(sum == c.bell(n));
        }
    };
    check.operator()<2>();
    check.operator()<3>();
    check.operator()<5>();
    check.operator()<13>();
    for (int n : {1, 2, 7, 14, 17, 64}) {
        V a(2 * n), b(2 * n), c(2 * n), d(4 * n - 1);
        for (auto &x : a)
            x = pick(100);
        for (auto &x : b)
            x = pick(100);
        for (int i = 0; i < 2 * n; i++)
            for (int j = 0; j < 2 * n; j++) {
                c[(i % n + j % n) % n + n * ((i / n + j / n) % 2)] += a[i] * b[j];
                if (i <= j)
                    d[i + j] += a[i] * b[j];
            }
        assert(cyclic_tensor({n, 2}, a, b) == c);
        assert(block_convolution(a, b, 13) == NTT<>::multiply(a, b));
        assert(triangular_convolution(a, b) == d);
    }
}

void more() {
    for (int z = 0; z < 3000; z++) {
        int l = pick(36) - 18, r = l + pick(28), a = pick(80) - 40, b = pick(80) - 40, m = 1 + pick(15);
        mint p = 1 + pick(6), q = 1 + pick(7);
        auto ans = FloorMoments<mint, 2, 3>(p, q).sum(l, r, a, b, m);
        for (int x = l; x < r; x++) {
            int y = int(floor(double(a * x + b) / m));
            mint w = p.pow(x) * q.pow(y);
            for (int i = 0; i <= 2; i++)
                for (int j = 0; j <= 3; j++)
                    ans[i][j] -= w * mint(x).pow(i) * mint(y).pow(j);
        }
        for (auto row : ans)
            for (auto v : row)
                assert(v == 0);
    }
    using U = uint64_t;
    using M = RuntimeMod64<>;
    mt19937_64 g(333);
    for (int z = 0; z < 5000; z++) {
        U m = g() | 2;
        M::set_mod(m);
        U a = g(), b = g();
        assert((M(a) + M(b)).val() == (__uint128_t(a) + b) % m);
        assert((M(a) - M(b)).val() == (__uint128_t(a % m) + m - b % m) % m);
        assert((M(a) * M(b)).val() == __uint128_t(a) * b % m);
        if (gcd(a, m) == 1)
            assert(M(a).inv() * a == 1);
    }
    for (int n = 0; n <= 10; n++) {
        int c = 0;
        geo::triangulations(n + 3, [&](auto &tri) {
            ++c;
            return true;
        });
        assert(mint(c) == mint::C(2 * n + 2, n + 1) / (n + 2));
    }
    for (int z = 0; z < 60; z++) {
        int n = 1 + pick(9);
        vector<pair<int, int>> e;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++)
                if (pick(2))
                    e.emplace_back(i, j);
        set<int> ans;
        for (int m = 0; m < (1 << n); m++) {
            bool good = true;
            int reach = m;
            for (auto [i, j] : e) {
                if (m >> i & 1)
                    reach |= 1 << j;
                if (m >> j & 1)
                    reach |= 1 << i;
                if ((m >> i) & (m >> j) & 1)
                    good = false;
            }
            if (good && reach == (1 << n) - 1)
                ans.insert(m);
        }
        maximal_independent_sets(n, e, [&](auto mask) { assert(ans.erase(mask)); });
        assert(ans.empty());
        vector<int> weights(200);
        for (auto &x : weights)
            x = pick(10);
        BitWeight<int, 11> bw(weights);
        vector<uint64_t> words{g(), g(), g(), g()};
        for (int l = 0; l < 200; l++) {
            int r = l + pick(201 - l), v = 0;
            for (int i = l; i < r; i++)
                if (words[i / 64] >> (i % 64) & 1)
                    v += weights[i];
            assert(bw.sum(words, l, r) == v);
        }
    }
    assert(!diagonalize_triangular(Matrix<mint>{{1, 1}, {0, 1}}).ok);
}

void ext_checks() {
    vector<int> trees{0, 1, 1, 1, 2, 3, 6, 11, 23, 47, 106, 235, 551};
    for (int n = 0; n < int(trees.size()); n++) {
        int c = 0;
        unlabeled_trees(n, [&](auto &e) {
            assert(int(e.size()) == n - 1);
            c++;
        });
        assert(c == trees[n]);
    }
    for (int n = 1; n <= 125; n++)
        for (int d : {4, 6})
            for (int sum : {0, 1}) {
                Min25<long long> s(n);
                auto [a, b] = s.residue_classes(d, sum);
                int x = 0, y = 0;
                for (int i = 2; i <= n; i++) {
                    bool prime = true;
                    for (int j = 2; j < i; j++)
                        if (i % j == 0)
                            prime = false;
                    if (prime && i % d == 1)
                        x += sum ? i : 1;
                    if (prime && i % d == d - 1)
                        y += sum ? i : 1;
                }
                assert(s.at(a, n) == x && s.at(b, n) == y);
            }
    for (int n = 1; n <= 256; n *= 2) {
        vector<unsigned> a(n), b(n), c(n);
        for (auto &x : a)
            x = rng();
        for (auto &x : b)
            x = rng();
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                c[i ^ j] += a[i] * b[j];
        assert(Sets<unsigned>::xor_no_division(a, b) == c);
    }
    for (int n = 0; n < 500; n++) {
        int x = pick(13 * 7 * 11);
        assert(garner({{x % 13 - 13, 13}, {x % 7, 7}, {x % 11, 11}}, 28) == x % 28);
        string s, t;
        for (int i = 0; i < 23; i++)
            s += "?abc"[pick(4)];
        for (int i = 0; i < 7; i++)
            t += "?abc"[pick(4)];
        auto h = hamming_distances(s, t, '?', true);
        for (int i = 0; i < int(h.size()); i++) {
            int v = 0;
            for (int j = 0; j < 7; j++)
                v += s[i + j] != '?' && t[j] != '?' && s[i + j] != t[j];
            assert(v == h[i]);
        }
    }
}

void dynamic_checks() {
    using A = AffineSumAction<>;
    for (int n = 2; n < 25; n++) {
        vector<set<int>> g(n);
        vector<long long> w(n);
        EulerForest<A> t(vector<A::S>(n, A::leaf(0)));
        auto visit = [&](int u, int p) {
            vector<int> q{u};
            vector<bool> seen(n);
            seen[u] = true;
            if (p >= 0)
                seen[p] = true;
            for (int j = 0; j < int(q.size()); j++)
                for (int v : g[q[j]])
                    if (!seen[v])
                        q.push_back(v), seen[v] = true;
            return q;
        };
        for (int it = 0; it < 1500; ++it) {
            int u = pick(n), v = pick(n), x = pick(30) - 15;
            auto q = visit(u, -1);
            bool conn = ranges::find(q, v) != q.end();
            assert(t.same(u, v) == conn);
            if (!conn) {
                assert(t.link(u, v));
                g[u].insert(v);
                g[v].insert(u);
            } else if (g[u].contains(v) && pick(3) == 0) {
                assert(t.cut(u, v));
                g[u].erase(v);
                g[v].erase(u);
            } else {
                int p = g[u].empty() || pick(4) == 0 ? -1 : *next(g[u].begin(), pick(g[u].size()));
                q = visit(u, p);
                long long s = 0;
                for (int i : q)
                    s += w[i];
                assert(t.subtree(u, p).sum == s);
                if (pick(2)) {
                    t.apply(u, p, A::add(x));
                    for (int i : q)
                        w[i] += x;
                } else
                    t.set(u, A::leaf(x)), w[u] = x;
            }
        }
        HLD h(n);
        for (int i = 1; i < n; i++)
            h.add(i, pick(i));
        h.work();
        vector<pair<int, int>> e;
        for (int i = 0; i < n; i++)
            e.emplace_back(pick(n), pick(n));
        FundamentalCut cuts(h, e);
        vector<int> on(n);
        for (int z = 0; z < 500; z++) {
            int i = pick(n), v = pick(n);
            cuts.set(i, on[i] ^= 1);
            int ans = cuts.query(v);
            bool found = false;
            for (int j = 0; j < n; j++) {
                auto [a, b] = e[j];
                bool ok = on[j] && (h.is_ancestor(v, a) != h.is_ancestor(v, b));
                found |= ok;
                if (ans == j)
                    assert(ok);
            }
            assert(found == (ans != -1));
        }
    }
    FoldMap<int, A> m;
    map<int, long long> ref;
    for (int z = 0; z < 10000; z++) {
        int l = pick(30), r = l + pick(20), x = pick(100);
        if (pick(2)) {
            m.set(l, A::leaf(x));
            ref[l] = x;
        } else if (pick(2))
            assert(m.erase(l) == bool(ref.erase(l)));
        else {
            m.apply(l, r, A::add(x));
            long long s = 0;
            for (auto &[k, v] : ref)
                if (l <= k && k < r)
                    v += x, s += v;
            assert(m.prod(l, r).sum == s);
        }
    }
}

void dp_checks() {
    for (int i = 0; i < 600; i++) {
        int n = 1 + pick(10), m = 1 + pick(20);
        vector<int> a(n), b(m), c(n + m - 1, INT_MAX);
        for (int j = 0; j < n; j++)
            a[j] = (i % 2 ? -1 : 1) * j * j;
        for (int &x : b)
            x = pick(90) - 40;
        for (int j = 0; j < n; j++)
            for (int k = 0; k < m; k++)
                c[j + k] = min(c[j + k], a[j] + b[k]);
        assert(shaped_minplus(a, b, i % 2) == c);
        vector<pair<int, int>> e;
        for (int j = 1; j < n; j++)
            e.emplace_back(j, pick(j));
        vector<long long> v(n), ans(13, LLONG_MIN);
        for (int j = 0; j < n; j++)
            v[j] = pick(24) - 7, a[j] = pick(6);
        for (int s = 0; s < (1 << n); s++) {
            int w = 0;
            long long x = 0;
            bool ok = true;
            for (auto [u, v] : e)
                if ((s >> u) & (s >> v) & 1)
                    ok = false;
            for (int j = 0; j < n; j++)
                if (s >> j & 1)
                    w += a[j], x += v[j];
            if (ok && w <= 12)
                ans[w] = max(ans[w], x);
        }
        assert(ans == independent_knapsack(a, v, e, 12));
    }
    for (int m = 0; m < 4096; m++) {
        vector<int> s(4, -1);
        int count = 0;
        UnionFind uf(12);
        set<int> roots;
        for (int j = 0; j < 3; j++) {
            auto r = GridFrontier::row(s, (m >> (4 * j)) & 15);
            s = r.state;
            count += r.gone;
            if (j == 2)
                count += r.components;
        }
        for (int j = 0; j < 12; j++)
            if (m >> j & 1) {
                if (j >= 4 && (m >> (j - 4) & 1))
                    uf.unite(j, j - 4);
                if (j % 4 && (m >> (j - 1) & 1))
                    uf.unite(j, j - 1);
            }
        for (int j = 0; j < 12; j++)
            if (m >> j & 1)
                roots.insert(uf.find(j));
        assert(int(roots.size()) == count);
    }
}

void cases() {
    for (int it = 0; it < 100; it++) {
        int n = 1 + pick(99);
        vector<pair<long long, long long>> a(n);
        RangeLinearMin b(a);
        for (int t = 0; t < 300; t++) {
            int i = pick(n), r = i + 1 + pick(n - i), x = pick(21) - 10, y = pick(51) - 25;
            if (pick(3) == 0) {
                a[i] = {x, y};
                b.set(i, x, y);
            } else {
                b.add(i, r, x, y);
                for (int j = i; j < r; j++)
                    a[j].second += x * a[j].first + y;
            }
            int l = pick(n);
            r = l + 1 + pick(n - l);
            auto [v, j] = b.minimum(l, r);
            assert(l <= j && j < r && a[j].second == v && b.get(i) == a[i]);
            for (int k = l; k < r; k++)
                assert(v <= a[k].second);
        }
        string s;
        for (int i = 0; i < it; i++)
            s += char('a' + pick(3));
        SuffixArray sa(s);
        auto [row, e] = sa.lcp_changes();
        for (int j = 0; j < it; j++) {
            if (j)
                for (auto [l, r, x] : e[j - 1])
                    fill(row.begin() + l, row.begin() + r, x);
            for (int k = 0; k < it; k++)
                assert(row[k] == sa.lcp(sa.sa[j], sa.sa[k]));
        }
    }
    for (int it = 0; it < 500; it++) {
        IntegerProgram q(3);
        for (int i = 0; i < 3; i++)
            q.bound(i, -3, 3);
        vector<vector<long long>> a(5, vector<long long>(4));
        for (auto &v : a)
            for (auto &x : v)
                x = pick(11) - 5;
        for (int i = 1; i <= 4; i++) {
            auto v = a[i];
            v.pop_back();
            q.le(v, a[i][3]);
        }
        for (bool mx : {false, true}) {
            int best = -1000;
            for (int x = -3; x <= 3; x++)
                for (int y = -3; y <= 3; y++)
                    for (int z = -3; z <= 3; z++) {
                        auto val = [&](int i) { return int(x * a[i][0] + y * a[i][1] + z * a[i][2]); };
                        bool ok = true;
                        for (int i = 1; i <= 4; i++)
                            ok &= val(i) <= a[i][3];
                        if (ok)
                            best = max(best, mx ? val(0) : -val(0));
                    }
            auto c = a[0];
            c.pop_back();
            auto res = q.solve(c, mx);
            assert(res.ok == (best > -1000));
            if (res.ok)
                assert(res.value == (mx ? best : -best));
        }
    }
    FPS<ModInt<2>> f(150);
    f[0] = 1;
    for (int i = 1; i < 150; i++)
        f[i] = pick(2);
    auto g = f * f.inv(150);
    for (int i = 0; i < 150; i++)
        assert(g[i] == (i == 0));
    BFlow<> net(2);
    net.arc(0, 1, 0, 4, 3);
    net.add_supply(0, 2);
    net.add_demand(1, 2);
    auto [ok, cost] = net.solve();
    assert(ok && cost == 6 && net.potential[1] - net.potential[0] == 3);
    Dinic<> d(2);
    d.arc(0, 1, 3);
    assert(d.flow(0, 1) == 3);
    d.arc(0, 1, 4);
    assert(d.flow(0, 1) == 4);
}

void weights() {
    using Line = function<long long(long long)>;
    for (int trial = 0; trial < 80; trial++) {
        MonotoneEnvelope<Line> e(-25, 26);
        vector<Line> lines;
        int l = 0, r = 0;
        for (int i = 0; i < 50; i++) {
            bool back = pick(2);
            int a = back ? --l : ++r, b = pick(101) - 50;
            lines.push_back([=](long long x) { return a * x + b; });
            if (back)
                e.push_back(lines.back());
            else
                e.push_front(lines.back());
            for (int x = -25; x <= 25; x++) {
                long long z = 100000;
                for (auto &f : lines)
                    z = min(z, f(x));
                assert(e.query(x) == z);
            }
        }
    }
    for (int it = 0; it < 500; it++) {
        vector<tuple<long long, long long, long long>> h{{1, 0, 5}, {-1, 0, 5}, {0, 1, 5}, {0, -1, 5}};
        for (int j = 0; j < it % 6; j++)
            h.emplace_back(pick(9) - 4, pick(9) - 4, pick(20) - 5);
        if (it % 2)
            h.push_back(h.back());
        mint p = 1 + pick(3), q = 1 + pick(3);
        auto got = lattice_moments<mint, 2, 3>(h, p, q);
        decltype(got) expected{};
        for (int x = -5; x <= 5; x++)
            for (int y = -5; y <= 5; y++) {
                bool ok = true;
                for (auto [a, b, c] : h)
                    ok &= a * x + b * y <= c;
                if (!ok)
                    continue;
                mint w = (x >= 0 ? p : p.inv()).pow(abs(x)) * (y >= 0 ? q : q.inv()).pow(abs(y));
                for (int i = 0; i <= 2; i++)
                    for (int j = 0; j <= 3; j++)
                        expected[i][j] += w * mint(x).pow(i) * mint(y).pow(j);
            }
        assert(got == expected);
    }
}

void lines() {
    for (int it = 0; it < 120; it++) {
        int n = 1 + pick(60);
        vector<long long> x(n);
        iota(x.begin(), x.end(), -20);
        AffineEnvelope<> a(x);
        AffineEnvelope<true> b(x);
        vector<__int128> y(n, a.inf), z = y;
        for (int i = 0; i < 500; i++) {
            int l = pick(n), r = l + 1 + pick(n - l), u = pick(31) - 15, v = pick(81) - 40;
            if (pick(2)) {
                a.chmin(l, r, u, v);
                b.chmin(l, r, u, v);
                for (int j = l; j < r; j++) {
                    __int128 w = x[j] * u + v;
                    y[j] = min(y[j], w);
                    z[j] = min(z[j], w);
                }
            } else {
                a.add(l, r, v);
                b.add(l, r, u, v);
                for (int j = l; j < r; j++)
                    if (y[j] != a.inf) {
                        y[j] += v;
                        z[j] += u * x[j] + v;
                    }
            }
            l = pick(n);
            r = l + 1 + pick(n - l);
            assert(a.minimum(l, r) == *min_element(y.begin() + l, y.begin() + r));
            assert(b.get(l) == z[l]);
        }
        geo::Polygon<long long> p;
        for (int i = 0; i < n; i++)
            p.push_back({pick(21) - 10, pick(21) - 10});
        for (bool low : {true, false})
            for (auto [l, r, q] : geo::fenchel(p, low)) {
                for (int k = -30; k <= 30; k++)
                    if (l <= k && k < r)
                        for (auto pt : p) {
                            auto val = [&](auto a) { return (low ? -1 : 1) * (a.x * k - a.y); };
                            assert(val(q) >= val(pt));
                        }
            }
    }
    for (int it = 0; it < 500; it++) {
        vector<int> a(10), w(10);
        for (int &i : a)
            i = pick(6);
        for (int &i : w)
            i = pick(16) - 7;
        int l = pick(10), r = l + pick(11 - l);
        auto [v, p] = weighted_lis(a, w, l, r);
        int best = 0;
        for (int m = 0; m < (1 << (r - l)); m++) {
            int s = 0, last = -1;
            for (int i = l; i < r; i++)
                if ((m >> (i - l)) & 1) {
                    if (a[i] <= last) {
                        s = -1000;
                        break;
                    }
                    s += w[i];
                    last = a[i];
                }
            best = max(best, s);
        }
        assert(v == best);
        int last = -1;
        for (int i : p) {
            assert(i >= l && i < r && a[i] > last);
            last = a[i];
            v -= w[i];
        }
        assert(v == 0);
    }
}

void branches() {
    for (int n = 1; n <= 24; n++) {
        TreeFold<> t(n);
        vector<set<int>> g(n);
        vector<long long> w(n);
        for (int it = 0; it < 800; it++) {
            int u = pick(n), v = pick(n), x = pick(51) - 25;
            vector<int> p(n, -1), q{u};
            p[u] = u;
            for (int i = 0; i < int(q.size()); i++)
                for (int j : g[q[i]])
                    if (p[j] < 0)
                        p[j] = q[i], q.push_back(j);
            assert(t.same(u, v) == (p[v] >= 0));
            if (p[v] < 0) {
                assert(t.link(u, v));
                g[u].insert(v);
                g[v].insert(u);
                continue;
            }
            if (pick(6) == 0 && v != u) {
                assert(t.cut(v, p[v]));
                g[v].erase(p[v]);
                g[p[v]].erase(v);
                continue;
            }
            if (pick(3) == 0)
                t.set(v, w[v] = x);
            else {
                t.apply_path(u, v, x);
                for (int j = v;; j = p[j]) {
                    w[j] += x;
                    if (j == u)
                        break;
                }
            }
            vector<long long> sub = w;
            for (int i = int(q.size()) - 1; i > 0; i--)
                sub[p[q[i]]] += sub[q[i]];
            assert(t.subtree(u, v) == sub[v]);
            assert(t.subtree(u, u) == sub[u]);
        }
    }
    using R = AffineTreeSum<mint>;
    for (int n = 2; n <= 23; n++) {
        TreeFold<R> t(n * 2 - 1);
        vector<vector<pair<int, int>>> g(n);
        vector<mint> w(n), a(n), b(n);
        for (int i = 1; i < n; i++) {
            int j = pick(i);
            g[i].emplace_back(j, i);
            g[j].emplace_back(i, i);
            t.link(j, n + i - 1);
            t.link(n + i - 1, i);
            t.set(n + i - 1, R::edge(a[i] = pick(5), b[i] = pick(10)));
        }
        for (int i = 0; i < n; i++)
            t.set(i, R::vertex(w[i] = pick(50)));
        auto dfs = [&](auto &&self, int i, int p, mint k, mint d) -> mint {
            mint ans = w[i] * k + d;
            for (auto [j, e] : g[i])
                if (j != p)
                    ans += self(self, j, i, k * a[e], d + k * b[e]);
            return ans;
        };
        for (int i = 0; i < 300; i++) {
            int j = pick(n), r = pick(n);
            if (j && pick(2))
                t.set(n + j - 1, R::edge(a[j] = pick(5), b[j] = pick(10)));
            else
                t.set(j, R::vertex(w[j] = pick(50)));
            assert(t.subtree(r, r).sum == dfs(dfs, r, -1, 1, 0));
        }
    }
}

void checklast() {
    for (int n = 1; n <= 4; n++) {
        vector<vector<int>> tours;
        vector<int> a;
        auto gen = [&](auto &&self, vector<int> path, int seen) -> void {
            if (int(a.size()) == 2 * n - 1) {
                if (path.size() == 1)
                    tours.push_back(a);
                return;
            }
            if (path.size() >= 2) {
                auto q = path;
                q.pop_back();
                a.push_back(q.back());
                self(self, q, seen);
                a.pop_back();
            }
            for (int i = 0; i < n; i++)
                if (!(seen >> i & 1)) {
                    a.push_back(i);
                    path.push_back(i);
                    self(self, path, seen | (1 << i));
                    path.pop_back();
                    a.pop_back();
                }
        };
        gen(gen, {}, 0);
        set<vector<int>> ok;
        for (auto t : tours)
            for (int m = 0; m < (1 << t.size()); m++) {
                auto b = t;
                for (int i = 0; i < int(b.size()); i++)
                    if (m >> i & 1)
                        b[i] = -1;
                ok.insert(b);
            }
        vector<int> b(2 * n - 1);
        auto go = [&](auto &&self, int i) -> void {
            if (i < int(b.size())) {
                for (int j = -1; j < n; j++) {
                    b[i] = j;
                    self(self, i + 1);
                }
                return;
            }
            auto v = restore_tour(n, b);
            assert(!v.empty() == ok.contains(b));
            if (v.empty())
                return;
            assert(ok.contains(v));
            for (int j = 0; j < i; j++)
                assert(b[j] < 0 || v[j] == b[j]);
        };
        go(go, 0);
    }
    for (int n = 0; n <= 10; n++)
        for (int m = 0; m < (1 << n); m++) {
            string s;
            for (int i = 0; i < n; i++)
                s += char('a' + (m >> i & 1));
            SubstringBlocks b(s);
            map<string, pair<int, int>> ids;
            set<pair<int, int>> cells;
            for (int i = 0; i < n; i++)
                for (int j = i + 1; j <= n; j++) {
                    auto u = s.substr(i, j - i);
                    auto [x, y] = b.position(i, j);
                    auto block = b.blocks.at(b.row.at(x));
                    auto [l, r, c, x1, x2, y1, y2] = block;
                    assert(y >= y1 && y < y1 + b.width.at(x) && x >= x1 && x < x1 + b.height.at(y));
                    assert(s.substr(l + y - y1, r - l - (x - x1) - (y - y1)) == u);
                    int z = 0;
                    for (int k = 0; k < n; k++)
                        z += s.substr(k, j - i) == u;
                    assert(z == c);
                    auto p = pair{x, y};
                    if (ids.contains(u))
                        assert(ids[u] == p);
                    else {
                        ids[u] = p;
                        assert(cells.insert(p).second);
                    }
                    if (y + 1 == y1 + b.width[x])
                        assert(b.right[x] == (j - i == 1 ? -1 : b.position(i + 1, j).first));
                    if (x + 1 == x1 + b.height[y])
                        assert(b.down[y] == (j - i == 1 ? -1 : b.position(i, j - 1).second));
                }
            assert(accumulate(b.width.begin(), b.width.end(), 0) == int(ids.size()));
        }
    for (int it = 0; it < 300; it++) {
        int a = pick(10), b = pick(50), c = pick(30), m = 1 + pick(50), n = pick(1000);
        auto f = [&](long long x) { return (a * x * x + b * x + c) / m; };
        auto v = convex_floor_sum(
            n, [&](auto x, auto y) { return y > f(x); },
            [&](auto x, auto k) { return 2 * a * x + b >= k * m; });
        for (int i = 0; i < n; i++)
            v -= f(i);
        assert(v == 0);
        ConvexSegments<> u(-4, 3), w(-4, 5);
        for (int i = -4; i < 5; i++) {
            u.append(1, i);
            w.append(1, i + 2);
        }
        u.add_abs(pick(13) - 6, 2);
        auto h = u.convolve(w);
        auto sum = u + w;
        for (int i = -4; i <= 5; i++)
            assert(sum(i) == u(i) + w(i));
        for (int i = -8; i <= 10; i++) {
            long long best = 10000;
            for (int j = -4; j <= 5; j++)
                if (-4 <= i - j && i - j <= 5)
                    best = min(best, u(j) + w(i - j));
            assert(h(i) == best);
        }
    }
}

void joint() {
    using A = AffineSumAction<>;
    for (int n = 2; n < 25; n++) {
        LazyForest<> t(n);
        vector<set<int>> g(n);
        vector<long long> w(n);
        for (int it = 0; it < 1200; it++) {
            int u = pick(n), v = pick(n), x = pick(51) - 25;
            vector<int> p(n, -1), q{u};
            p[u] = u;
            for (int i = 0; i < int(q.size()); i++)
                for (int j : g[q[i]])
                    if (p[j] < 0)
                        p[j] = q[i], q.push_back(j);
            if (p[v] < 0) {
                assert(t.link(u, v));
                g[u].insert(v);
                g[v].insert(u);
                continue;
            }
            if (pick(9) == 0 && v != u) {
                assert(t.cut(v, p[v]));
                g[v].erase(p[v]);
                g[p[v]].erase(v);
                continue;
            }
            vector<int> path, sub{v};
            for (int j = v;; j = p[j]) {
                path.push_back(j);
                if (j == u)
                    break;
            }
            for (int i = 0; i < int(sub.size()); i++)
                for (int j : g[sub[i]])
                    if (p[j] == sub[i])
                        sub.push_back(j);
            auto f = pick(2) ? A::add(x) : A::assign(x);
            int op = pick(7);
            if (op <= 1) {
                t.apply_path(u, v, f);
                for (int j : path)
                    w[j] = f.a * w[j] + f.b;
            } else if (op <= 3) {
                t.apply_subtree(u, v, f);
                for (int j : sub)
                    w[j] = f.a * w[j] + f.b;
            } else if (op == 4)
                t.set(v, A::leaf(w[v] = x));
            else if (op == 5) {
                long long s = 0;
                for (int j : sub)
                    s += w[j];
                assert(t.subtree(u, v).sum == s);
            } else {
                long long s = 0;
                for (int j : path)
                    s += w[j];
                assert(t.prod_path(u, v).sum == s);
            }
        }
        for (int i = 0; i < n; i++)
            assert(t.get(i).sum == w[i]);
    }
}

void transposed() {
    for (int n = 0; n <= 120; n++) {
        FPS<> p(n), w(n);
        for (int i = 0; i < n; i++) {
            p[i] = i;
            w[i] = pick(100);
        }
        Evaluation<> e(p);
        auto y = e.transpose(w);
        assert(e.transpose_inverse(y) == w);
        for (int i = 0; i < n; i++) {
            mint a = 0;
            for (int j = 0; j < n; j++)
                a += w[j] * p[j].pow(i);
            assert(a == y[i]);
        }
        for (auto &x : p)
            x = pick(4);
        auto b = Evaluation<>::newton_basis(w, p);
        for (int j = 0; j < 5; j++) {
            mint x = pick(30), s = 0;
            for (int i = n - 1; i >= 0; i--)
                s = s * (x - p[i]) + b[i];
            assert(s == w.eval(x));
        }
    }
    for (int n = 1; n <= 300; n++) {
        vector<mint> a(n + 1), b(n + 1), h(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = pick(20) + 1;
            b[i] = pick(10);
        }
        for (int i = 1; i <= n; i++)
            for (int j = 1; i * j <= n; j++)
                h[i * j] += a[i] * b[j];
        for (auto *v : {&a, &b, &h})
            partial_sum(v->begin(), v->end(), v->begin());
        Min25<> d(n);
        auto table = [&](auto &v) { return d.prefix_table([&](int x) { return v[x]; }); };
        auto f = table(a), g = table(b);
        auto c = d.dirichlet(f, g);
        assert(c == table(h) && d.dirichlet_div(c, f) == g);
    }
    for (int t = 0; t < 500; t++) {
        int m = pick(256), l = pick(256), r = l + pick(257 - l);
        vector<int> v(256);
        xor_intervals(m, l, r, [&](int i, int j) {
            for (; i < j; i++)
                v.at(i)++;
            return true;
        });
        for (int x = 0; x < 256; x++)
            assert(v[x] == (l <= (x ^ m) && (x ^ m) < r));
    }
}

int main() {
    transposed();
    joint();
    checklast();
    branches();
    lines();
    weights();
    cases();
    dp_checks();
    dynamic_checks();
    ext_checks();
    more();
    count_checks();
    cover_checks();
    graph_counts();
    graphs();
    intervals();
    retro();
    sequence_checks();
}
