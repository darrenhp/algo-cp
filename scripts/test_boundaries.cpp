#include "ds/beats.hpp"
#include "dp/branch_bound_knapsack.hpp"
#include "dp/mitm_knapsack.hpp"
#include "graph/cycle_vertices.hpp"
#include "graph/grid_graph.hpp"
#include "geometry/minkowski_sum.hpp"
#include "ds/inversions.hpp"
#include "graph/paths/dag_reachability.hpp"
#include "misc/iteration.hpp"
#include "ds/dynamic_bitset.hpp"
#include "ds/kd_tree.hpp"
#include "ds/extra/compressed_trie.hpp"
#include "ds/range_xor_basis.hpp"
#include "string/sequence_dp.hpp"
#include "string/lyndon.hpp"
#include "graph/flow/line_flow.hpp"
#include "graph/flow/b-flow.hpp"
#include "ds/actions.hpp"
#include "ds/dynamic_segtree.hpp"
#include "ds/dynamic_lazy_segtree.hpp"
#include "ds/persistent_lazy_segtree.hpp"
#include "ds/extra/splay.hpp"
#include <bits/stdc++.h>
using namespace std;
using namespace cp;

struct TextMonoid {
    using S = string;
    static S op(const S &a, const S &b) { return a + b; }
    static S e() { return {}; }
};

int main() {
    mt19937 rng(207);
    auto pick = [&](int n) { return int(rng() % n); };
    using A = AffineSumAction<>;
    for (int n = 0; n <= 55; n++) {
        const int off = 23;
        DynamicLazySegTree<A> d(-off, n - off);
        PersistentLazySegTree<A> p(-off, n - off);
        Splay<A> s;
        int root = 0;
        vector<vector<int>> saved(1, vector<int>(n));
        for (int i = 0; i < n; i++)
            s.insert(root, i, A::leaf(0));
        for (int t = 0; t < 400; t++) {
            int l = pick(n + 1), r = l + pick(n - l + 1), x = pick(8), v = saved.size() - 1;
            auto a = saved.back();
            if (l < r && pick(3) == 0) {
                d.set(l - off, A::leaf(x));
                s.set(root, l, A::leaf(x));
                p.set(v, l - off, A::leaf(x));
                a[l] = x;
            } else {
                auto tag = pick(2) ? A::add(x) : A::assign(x);
                d.apply(l - off, r - off, tag);
                p.apply(v, l - off, r - off, tag);
                s.apply(root, l, r, tag);
                for (int i = l; i < r; i++)
                    a[i] = a[i] * tag.a + tag.b;
            }
            saved.push_back(a);
            int m = pick(n + 1), limit = pick(100);
            auto pred = [&](auto u) { return u.sum <= limit; };
            auto check = [&](auto &b, auto right, auto left) {
                int sum = 0, j = m;
                while (j < n && sum + b[j] <= limit)
                    sum += b[j++];
                assert(j == right);
                j = m;
                sum = 0;
                while (j > 0 && sum + b[j - 1] <= limit)
                    sum += b[--j];
                assert(j == left);
            };
            int dn = d.node_count(), pn = p.node_count();
            check(a, d.max_right(m - off, pred) + off, d.min_left(m - off, pred) + off);
            int k = pick(saved.size());
            check(saved[k], p.max_right(k, m - off, pred) + off, p.min_left(k, m - off, pred) + off);
            assert(dn == d.node_count() && pn == p.node_count());
            if (pick(2)) {
                s.reverse(root, l, r);
                reverse(a.begin() + l, a.begin() + r);
            }
            auto hi = s.max_right(root, m, pred);
            auto lo = s.min_left(root, m, pred);
            check(a, hi, lo);
            if (a != saved.back())
                s.reverse(root, l, r);
        }
    }
    for (int n = 1; n <= 45; n++) {
        DynamicSegTree<string, TextMonoid::op, TextMonoid::e> d(0, n);
        Splay<TextMonoid> s;
        int root = 0;
        string a;
        for (int i = 0; i < n; i++) {
            string x(1, 'a' + pick(3));
            d.set(i, x);
            s.insert(root, i, x);
            a += x;
        }
        for (int t = 0; t < 100; t++) {
            int l = pick(n + 1), r = l + pick(n - l + 1);
            string pattern = a.substr(l, r - l);
            auto pre = [&](const string &x) { return pattern.starts_with(x); };
            auto suf = [&](const string &x) { return pattern.ends_with(x); };
            assert(d.max_right(l, pre) == r && d.min_left(r, suf) == l);
            assert(s.max_right(root, l, pre) == r && s.min_left(root, r, suf) == l);
        }
    }
    DynamicLazySegTree<A> d(-1000000000000LL, 1000000000000LL);
    d.apply(-1000000000000LL, 1000000000000LL, A::assign(1));
    assert(d.max_right(-3, [](auto s) { return s.sum < 100; }) == 96);
    assert(d.node_count() == 1);
    // 每次增删后从零建模，比较最优费用。
    for (int n = 1; n <= 8; n++)
        for (int t = 0; t < 15; t++) {
            vector<long long> r(n - 1), l(n - 1);
            for (int i = 0; i < n - 1; i++)
                r[i] = pick(5), l[i] = pick(5);
            LineFlow<> f(r, l);
            map<tuple<int, int, int>, int> ports;
            for (int it = 0; it < 100; it++) {
                int v = pick(n), d = pick(2), c = pick(21) - 10, k = 1 + pick(3);
                if (!ports.empty() && pick(2)) {
                    auto q = next(ports.begin(), pick(ports.size()));
                    tie(v, d, c) = q->first;
                    k = -min(k, q->second);
                }
                if (!(ports[{v, d, c}] += k))
                    ports.erase({v, d, c});
                if (d)
                    f.sink(v, c, k);
                else
                    f.source(v, c, k);
                BFlow<> g(n + 1);
                for (int i = 0; i < n - 1; i++) {
                    g.arc(i, i + 1, 0, r[i], 0);
                    g.arc(i + 1, i, 0, l[i], 0);
                }
                for (auto [key, b] : ports) {
                    auto [x, y, w] = key;
                    g.arc(y ? x : n, y ? n : x, 0, b, w);
                }
                auto [ok, ans] = g.solve();
                assert(ok && ans == f.cost());
            }
        }
    for (int n = 0; n <= 12; n++)
        for (int m = 0; m < (1 << n); m++) {
            OnlineLyndon online;
            string s;
            for (int j = 0; j < n; j++) {
                char c = 'a' + (m >> j & 1);
                s += c;
                online.push(c);
            }
            for (int j = 0; j <= n; j++)
                assert(online.factors(j) == lyndon(s.substr(0, j)));
        }
    for (int t = 0; t < 2000; t++) {
        string x, y;
        int a = pick(17), b = pick(17);
        for (int i = 0; i < a; i++)
            x += char(pick(5));
        for (int j = 0; j < b; j++)
            y += char(pick(5));
        vector d(a + 1, vector<int>(b + 1));
        for (int i = 0; i < a; i++)
            for (int j = 0; j < b; j++)
                d[i + 1][j + 1] = max({d[i][j + 1], d[i + 1][j], d[i][j] + (x[i] == y[j])});
        assert(lcs_length(x, y) == d[a][b]);
        auto ans = lcs_indices(x, y);
        assert(int(ans.size()) == d[a][b]);
        int l = -1, r = -1;
        for (auto [i, j] : ans) {
            assert(l < i && r < j && x[i] == y[j]);
            l = i;
            r = j;
        }
    }
    assert(lcs_indices("a", "bb").empty());
    assert(lcs_indices(vector<int>{1, 2, 1}, vector<int>{2, 1}).size() == 2);
    for (int n : {0, 1, 2, 31, 63, 64, 65, 95, 127, 128, 129, 255, 256, 257}) {
        DynamicBitset b(n);
        vector<int> a(n);
        for (int i = 0; i < n; i++)
            b.set(i, a[i] = pick(2));
        for (int it = 0; it < 300; it++) {
            int l = pick(n + 1), r = l + pick(n - l + 1), m = pick(n - (r - l) + 1);
            auto orig = a;
            int op = pick(7);
            if (op == 5) {
                b.flip_range(l, r);
                for (int i = l; i < r; i++)
                    a[i] ^= 1;
            } else if (op == 6) {
                bool x = pick(2);
                b.set_range(l, r, x);
                fill(a.begin() + l, a.begin() + r, x);
            } else {
                b.combine(l, r, b, m, DynamicBitset::Op(op));
                for (int i = l; i < r; i++) {
                    int x = a[i], y = orig[m + i - l];
                    a[i] = array{y, x | y, x & y, x ^ y, x & !y}[op];
                }
            }
            assert(b.count(l, r) == accumulate(a.begin() + l, a.begin() + r, 0));
            assert(b.count() == accumulate(a.begin(), a.end(), 0));
            auto u = b.reversed();
            int k = pick(n + 80);
            auto v = b << k, w = b >> k;
            assert((~b).count() == n - b.count() && (b ^ b).none() && (b | ~b).all());
            assert(b.dot(u) == (b & u).count());
            vector<int> common;
            b.each_intersection(u, [&](int i) { common.push_back(i); });
            assert(common.size() == b.dot(u) && b.intersects(u) == !common.empty());
            int prev = -1;
            for (int i = 0; i < n; i++) {
                if (a[i])
                    prev = i;
                assert(b.prev(i) == prev && b.test(i) == a[i] && u[n - 1 - i] == a[i]);
                assert(v[i] == (i >= k && a[i - k]) && w[i] == (i + k < n && a[i + k]));
            }
            auto z = b;
            z.resize(l);
            z.resize(n, true);
            assert(z.count(l, n) == n - l);
        }
    }
    mt19937_64 bits(884);
    for (int t = 0; t < 120; t++) {
        CompressedTrie<uint64_t> tr;
        vector<uint64_t> a;
        for (int j = 0; j < 240; j++) {
            uint64_t key = pick(2) ? bits() : pick(50);
            if (a.size() && pick(2)) {
                int k = pick(a.size());
                assert(tr.erase_one(a[k]));
                a.erase(a.begin() + k);
            } else {
                tr.insert(key);
                a.push_back(key);
            }
            uint64_t v = pick(2) ? bits() : pick(32), lim = pick(2)   ? bits()
                                                            : pick(5) ? pick(32)
                                                                      : UINT64_MAX;
            vector<uint64_t> y;
            for (auto x : a)
                y.push_back(x ^ v);
            ranges::sort(y);
            auto it = lower_bound(y.begin(), y.end(), lim), end = upper_bound(y.begin(), y.end(), lim);
            assert(tr.count_less_xor(v, lim) == it - y.begin());
            auto [ok, x] = tr.lower_bound_xor(v, lim);
            assert(ok == (it != y.end()) && (!ok || x == *it));
            auto [found, z] = tr.floor_xor(v, lim);
            assert(found == (end != y.begin()) && (!found || z == end[-1]));
        }
    }
    for (int n = 0; n <= 90; n++) {
        vector<pair<int, int>> p(n);
        for (auto &[x, y] : p)
            x = pick(21), y = pick(21);
        KdTree<int> t(p);
        for (int i = 0; i < 300; i++) {
            int x = pick(40) - 10, y = pick(40) - 10, skip = pick(n + 1) - 1;
            pair<int, int> best{INT_MAX, -1};
            for (int j = 0; j < n; j++)
                if (j != skip) {
                    auto [a, b] = p[j];
                    best = min(best, pair{(x - a) * (x - a) + (y - b) * (y - b), j});
                }
            assert(t.nearest(x, y, skip) == best.second);
        }
    }
    for (int i = 0; i < 250; i++) {
        vector<int> a(10);
        RangeXorBasis<8> b;
        for (auto &x : a)
            b.push(x = pick(32));
        for (int l = 0; l <= 10; l++)
            for (int r = l; r <= 10; r++) {
                auto q = b.basis(l, r);
                set<int> s;
                for (int m = 1; m < (1 << (r - l)); m++) {
                    int v = 0;
                    for (int j = l; j < r; j++)
                        if (m >> (j - l) & 1)
                            v ^= a[j];
                    s.insert(v);
                }
                int k = 0;
                for (auto v : s) {
                    auto [ok, x] = q.kth_nonempty(k++);
                    assert(ok && x == v);
                }
                assert(!q.kth_nonempty(k).first);
            }
    }

    for (int n = 0; n <= 7; ++n) {
        int limit = 1;
        for (int i = 0; i < n; ++i)
            limit *= 3;
        for (int code = 0; code < limit; ++code) {
            vector<int> a(n);
            int x = code;
            for (int &v : a)
                v = x % 3, x /= 3;
            auto rot = rotation_inversions(a);
            auto table = all_range_inversions(a);
            auto b = a;
            ranges::sort(b);
            assert(adjacent_swap_distance(a, b) == table[0][n]);
            for (int l = 0; l <= n; ++l)
                for (int r = l; r <= n; ++r) {
                    int cnt = 0;
                    for (int i = l; i < r; ++i)
                        for (int j = i + 1; j < r; ++j)
                            cnt += a[i] > a[j];
                    assert(table[l][r] == cnt);
                }
            for (int i = 0; i < n; ++i) {
                int cnt = 0;
                for (int j = 0; j < n; ++j)
                    for (int k = j + 1; k < n; ++k)
                        cnt += a[j] > a[k];
                assert(rot[i] == cnt);
                rotate(a.begin(), a.begin() + 1, a.end());
            }
        }
    }
    assert(adjacent_swap_distance<int>({1, 2, 2}, {2, 1, 1}) == -1);
    assert(adjacent_swap_distance<int>({1}, {}) == -1);
    for (long long target : {LLONG_MIN, -1LL, 0LL, 7LL, LLONG_MAX - 1, LLONG_MAX})
        assert(exponential_first(LLONG_MIN, LLONG_MAX, [&](auto x) { return x >= target; }) == target);
    assert(exponential_first(0ULL, ULLONG_MAX, [](auto) { return false; }) == ULLONG_MAX);
    assert(discrete_argmin(-10, 11, [](int i) { return max(0, abs(i) - 2); }) == -2);
    assert(abs(ternary_argmin(-5., 9., [](double x) { return (x - 3) * (x - 3); }) - 3) < 1e-9);
    for (unsigned mask = 0; mask < 256; ++mask) {
        vector<set<uint64_t>> s(9);
        for_each_submask(mask, [&](auto x) {
            assert((mask & x) == x);
            assert(s[popcount(x)].insert(x).second);
        });
        int count = 0;
        for (int k = 0; k <= 8; ++k) {
            for_each_submask(mask, k, [&](auto x) {
                assert(s[k].erase(x));
                ++count;
            });
            assert(s[k].empty());
        }
        assert(count == (1 << popcount(mask)));
    }
    int full = 0;
    for_each_submask(UINT64_MAX, 64, [&](auto x) {
        assert(x == UINT64_MAX);
        ++full;
    });
    assert(full == 1);
    AdjGraph<> dag(4);
    dag.arc(1, 0);
    dag.arc(0, 3);
    assert(topological_sort(dag, true) == vector<int>({1, 0, 2, 3}));
    dag.arc(3, 1);
    assert(topological_sort(dag, true) == vector<int>{2});

    assert(dag_shortest_path(dag, 0, 100).empty());
    mt19937 graph_rng(9901);
    for (int n : {0, 1, 5, 63, 64, 65, 129})
        for (int rep = 0; rep < 12; ++rep) {
            AdjGraph<> g(n);
            vector reach(n, vector<int>(n));
            vector<int> d(n, 1000000);
            for (int u = 0; u < n; ++u) {
                reach[u][u] = 1;
                if (!u)
                    d[u] = 0;
                for (int v = 0; v < n; ++v)
                    if ((rep % 2 || u < v) && graph_rng() % 35 == 0) {
                        int w = int(graph_rng() % 19) - 9;
                        g.arc(u, v, w);
                        reach[u][v] = 1;
                        if (d[u] != 1000000)
                            d[v] = min(d[v], d[u] + w);
                    }
            }
            if (n && rep % 2 == 0)
                assert(dag_shortest_path(g, 0, 1000000) == d);
            for (int k = 0; k < n; ++k)
                for (int u = 0; u < n; ++u)
                    if (reach[u][k])
                        for (int v = 0; v < n; ++v)
                            reach[u][v] |= reach[k][v];
            auto actual = count_reachable(g);
            for (int u = 0; u < n; ++u)
                assert(actual[u] == accumulate(reach[u].begin(), reach[u].end(), 0));
        }
    // 穷举四点有向图，用逐点删除后判环作为独立基准。
    auto check_cycles = [](int n, const vector<pair<int, int>> &edges) {
        vector<int> expected;
        auto cyclic = [&](int skip) {
            vector<vector<int>> g(n);
            for (auto [u, v] : edges)
                if (u != skip && v != skip)
                    g[u].push_back(v);
            vector<int> state(n);
            auto dfs = [&](auto &&self, int u) -> bool {
                if (state[u])
                    return state[u] == 1;
                state[u] = 1;
                for (int v : g[u])
                    if (self(self, v))
                        return true;
                state[u] = 2;
                return false;
            };
            for (int u = 0; u < n; ++u)
                if (dfs(dfs, u))
                    return true;
            return false;
        };
        if (cyclic(-1))
            for (int u = 0; u < n; ++u)
                if (!cyclic(u))
                    expected.push_back(u);
        assert(cp::cycle_vertices(n, edges) == expected);
    };
    for (int mask = 0; mask < (1 << 16); ++mask) {
        vector<pair<int, int>> es;
        for (int i = 0; i < 16; ++i)
            if (mask >> i & 1)
                es.emplace_back(i / 4, i % 4);
        check_cycles(4, es);
    }
    mt19937 sample_rng(67389);
    for (int rep = 0; rep < 10000; ++rep) {
        int n = 5 + sample_rng() % 10;
        vector<pair<int, int>> es;
        for (int i = 0, m = sample_rng() % (3 * n); i < m; ++i)
            es.emplace_back(sample_rng() % n, sample_rng() % n);
        check_cycles(n, es);
    }
    {
        int n = 100000;
        vector<pair<int, int>> ring;
        for (int i = 0; i < n; ++i)
            ring.emplace_back(i, (i + 1) % n);
        assert(int(cp::cycle_vertices(n, ring).size()) == n);
    }
    // 每删一条边，重建剩余边的连通分量。
    for (int h = 1; h <= 7; ++h)
        for (int w = 1; w <= 7; ++w)
            for (int rep = 0; rep < 10; ++rep) {
                cp::GridDecrementalConnectivity grid(h, w);
                vector<pair<int, int>> es;
                for (int i = 0; i < h * w; ++i)
                    grid.neighbors(i, [&](int j) {
                        if (i < j)
                            es.emplace_back(i, j);
                    });
                shuffle(es.begin(), es.end(), sample_rng);
                while (!es.empty()) {
                    auto [a, b] = es.back();
                    es.pop_back();
                    if (sample_rng() % 2)
                        swap(a, b);
                    auto [x, y] = grid.position(a);
                    auto [r, c] = grid.position(b);
                    cp::UnionFind uf(h * w);
                    int num = h * w;
                    for (auto [u, v] : es)
                        num -= uf.unite(u, v);
                    assert(grid.adjacent(x, y, r, c));
                    assert(grid.cut(x, y, r, c) == !uf.same(a, b));
                    assert(!grid.adjacent(r, c, x, y) && !grid.cut(r, c, x, y));
                    assert(grid.components() == num);
                    for (int u = 0; u < h * w; ++u) {
                        auto [i, j] = grid.position(u);
                        assert(grid.size(i, j) == uf.count(u));
                        assert(grid.same(i, j, x, y) == uf.same(u, a));
                    }
                }
            }
    // 枚举子集，验证最优值和还原的下标。
    for (int rep = 0; rep < 1800; ++rep) {
        int n = sample_rng() % 13;
        geo::Polygon<int> a(n);
        for (auto &v : a)
            v = {int(sample_rng() % 9) - 4, int(sample_rng() % 9) - 4};
        auto [best, ids] = geo::max_norm_sum(a);
        geo::IPoint sum{};
        vector<bool> used(n);
        for (int i : ids) {
            assert(0 <= i && i < n && !used[i]);
            used[i] = true;
            sum = sum + geo::IPoint{a[i].x, a[i].y};
        }
        assert(sum.norm2() == best);
        for (int mask = 0; mask < (1 << n); ++mask) {
            geo::Point2d<int> p{};
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1)
                    p = p + a[i];
            assert(p.norm2() <= best);
        }
    }

    for (int rep = 0; rep < 3000; ++rep) {
        vector<pair<long long, long long>> items(sample_rng() % 22);
        for (auto &[w, v] : items) {
            w = sample_rng() % 15;
            v = int(sample_rng() % 40) - 10;
        }
        long long cap = sample_rng() % 90;
        assert(branch_bound_knapsack(cap, items) == mitm_knapsack(cap, items));
    }
    assert(branch_bound_knapsack(LLONG_MAX, {{LLONG_MAX, 12}, {LLONG_MAX - 1, 13}, {1, 1}}) == 14);
    assert(branch_bound_knapsack(0, {{0, 3}, {0, -4}, {0, 1}}) == 4);

    // 只允许本次截断发出变化，后续查询触发的标记下传不能重复计数。
    for (int n : {1, 2, 7, 32, 65}) {
        using Rule = ClampAddAction<>;
        vector<long long> a(n);
        for (auto &v : a)
            v = int(sample_rng() % 17) - 8;
        auto t = make_beats<Rule>(a);
        for (int rep = 0; rep < 3000; ++rep) {
            int l = sample_rng() % (n + 1), r = sample_rng() % (n + 1), op = sample_rng() % 4;
            if (l > r)
                swap(l, r);
            if (rep % 6 == 0)
                l = 0, r = n;
            long long x = int(sample_rng() % 17) - 8;
            map<pair<long long, long long>, int> expected, actual;
            auto emit = [&](long long u, long long v, int count) {
                assert(count > 0 && u != v);
                actual[{u, v}] += count;
            };
            if (op == 0)
                Rule::chmin_each(t, l, r, x, emit);
            if (op == 1)
                Rule::chmax_each(t, l, r, x, emit);
            if (op == 2) {
                l = sample_rng() % n;
                r = l + 1;
                Rule::set_each(t, l, x, emit);
            }
            if (op == 3)
                t.apply(l, r, Rule::add(x));
            for (int i = l; i < r; ++i) {
                auto old = a[i];
                a[i] = op == 0 ? min(old, x) : op == 1 ? max(old, x) : op == 2 ? x : old + x;
                if (op != 3 && old != a[i])
                    ++expected[{old, a[i]}];
            }
            assert(expected == actual);
            assert(t.prod(0, n).sum == accumulate(a.begin(), a.end(), 0LL));
            if (rep % 11 == 0)
                for (int i = 0; i < n; ++i)
                    assert(t.get(i).lo == a[i]);
        }
    }
}
