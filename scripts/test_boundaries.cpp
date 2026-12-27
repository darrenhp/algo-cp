#include "graph/tree/active_diameter.hpp"
#include "geometry/indexed_hull.hpp"
#include "geometry/convex_hull.hpp"
#include "ds/piecewise_constant.hpp"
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
#include "ds/sparse_table.hpp"
#include "ds/segtree.hpp"
#include "ds/lazy_segtree.hpp"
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

struct IncreasingAffine : AffineSumAction<> {
    static long long mapping(F f, long long x) { return f.a * x + f.b; }
};

// 只保留首尾元素，结合且幂等，但交换合并顺序会改变结果。
struct FirstLast {
    using S = pair<int, int>;
    static S e() { return {-1, -1}; }
    static S op(S x, S y) {
        if (x == e()) return y;
        if (y == e()) return x;
        return {x.first, y.second};
    }
};

// 逐个移动端点，独立验证分段顺序、闭区间截断和是否计入空段。
template <class Tree, class Query, class Proj = identity>
void check_runs(Tree &t, int n, int p, Query query, Proj proj = {}) {
    auto brute = [&](int from, int to, bool left) {
        vector<ProdRun<int>> runs;
        for (int i = from; i <= to; ++i) {
            int v = left ? query(i, p) : query(p, i);
            if (!runs.empty() && runs.back().value == v)
                runs.back().to = i;
            else
                runs.push_back({v, i, i});
        }
        if (left) ranges::reverse(runs);
        return runs;
    };
    assert(t.right_runs(p, proj) == brute(p + 1, n, false));
    assert(t.left_runs(p, proj) == brute(0, p - 1, true));
    for (int from = p; from <= n; ++from)
        for (int to = from; to <= n; ++to)
            assert(t.right_runs(p, from, to, proj) == brute(from, to, false));
    for (int to = p; to >= 0; --to)
        for (int from = 0; from <= to; ++from)
            assert(t.left_runs(p, from, to, proj) == brute(from, to, true));
}

bool equal_six(int g) { return g == 6; }

void test_prod_runs() {
    {
        // 范围内的查询值不回返，越过指定端点后才变回旧值。二分不能读到范围外。
        const SegTree<SumMonoid<int>> a(vector<int>{4, 0, 7, -7}), b(vector<int>{-7, 7, 0, 4});
        const vector<ProdRun<int>> right{{4, 1, 2}, {11, 3, 3}}, left{{4, 2, 3}, {11, 1, 1}};
        assert(a.right_runs(0, 1, 3) == right);
        assert(b.left_runs(4, 1, 3) == left);

        using A = AffineSumAction<int>;
        auto x = make_lazy_segtree<A>(vector<int>{4, 0, 8, -6});
        auto y = make_lazy_segtree<A>(vector<int>{-6, 8, 0, 4});
        x.apply(2, 4, A::add(-1));
        y.apply(0, 2, A::add(-1));
        assert(x.right_runs(0, 1, 3, &A::S::sum) == right);
        assert(y.left_runs(4, 1, 3, &A::S::sum) == left);

        const MinSparseTable<int> down({3, 2, 1}), up({1, 2, 3});
        auto parity = [](int v) { return v & 1; };
        assert((down.right_runs(0, 1, 2, parity) == vector<ProdRun<int>>{{1, 1, 1}, {0, 2, 2}}));
        assert((up.left_runs(3, 1, 2, parity) == vector<ProdRun<int>>{{1, 2, 2}, {0, 1, 1}}));
    }
    {
        vector<int> a{12, 18, 6, 9, 3};
        const GcdSparseTable<int> st(a);
        const SegTree<GcdMonoid<int>> tree(a);
        // 判定对单位元不成立，传入已经算好的 [0,2) 作为初值。
        assert(st.max_right<equal_six>(2, st.prod(0, 2)) == 3);
        assert(tree.max_right<equal_six>(2, tree.prod(0, 2)) == 3);
        assert(st.min_left<equal_six>(2, st.prod(2, 3)) == 0);
        assert(tree.min_left<equal_six>(2, tree.prod(2, 3)) == 0);
        assert((tree.right_runs(0, 2, 4) == vector<ProdRun<int>>{{6, 2, 3}, {3, 4, 4}}));
        assert((st.left_runs(4) == vector<ProdRun<int>>{{9, 3, 3}, {3, 0, 2}}));
        assert(st.right_runs(2, 4, 3).empty() && tree.left_runs(4, 1, 0).empty());
        // 和的合并不幂等，已有区间若重复合并，下面的段界会偏移。
        SegTree<SumMonoid<int>> sum(vector<int>{0, 0, 5, 0, 0, 2});
        assert((sum.right_runs(0) == vector<ProdRun<int>>{{0, 1, 2}, {5, 3, 5}, {7, 6, 6}}));
        assert((sum.left_runs(6) == vector<ProdRun<int>>{{2, 3, 5}, {7, 0, 2}}));
    }
    mt19937 rng(125);
    for (int n = 0; n <= 14; ++n) {
        vector<int> a(n);
        SegTree<GcdMonoid<int>> seg(a);
        using A = AddMinCountAction<int>;
        // 空段的 min 字段是 0，保持实值为正，显式计入空段时也不会变回 0。
        vector<int> b(n, 1);
        auto lazy = make_lazy_segtree<A>(b);
        for (int rep = 0; rep < 12; ++rep) {
            if (n && rep) {
                int i = rng() % n, x = rng() % 10;
                seg.set(i, a[i] = 6 * x);
                int r = i + 1 + rng() % (n - i);
                lazy.apply(i, r, x);
                for (int j = i; j < r; ++j) b[j] += x;
            }
            const GcdSparseTable<int> st(a);
            auto g = [&](int l, int r) {
                return accumulate(a.begin() + l, a.begin() + r, 0, gcd<int, int>);
            };
            auto mn = [&](int l, int r) {
                return l == r ? 0 : *min_element(b.begin() + l, b.begin() + r);
            };
            for (int p = 0; p <= n; ++p) {
                check_runs(st, n, p, g);
                check_runs(as_const(seg), n, p, g);
                check_runs(lazy, n, p, mn, &A::S::min);
                auto ok = [](int v) { return v % 12 == 0; };
                int l = p, r = p;
                while (r < n && ok(g(p, r + 1))) ++r;
                while (l && ok(g(l - 1, p))) --l;
                assert(st.max_right(p, ok) == r && st.min_left(p, ok) == l);
            }
        }
        vector<FirstLast::S> items;
        for (int i = 0; i < n; ++i) items.emplace_back(i, i);
        const SparseTable<FirstLast> st(items);
        const SegTree<FirstLast> seg2(items);
        for (int p = 0; p <= n; ++p) {
            auto last = [](int l, int r) { return l == r ? -1 : (r - 1) / 3; };
            auto first = [](int l, int r) { return l == r ? -1 : l / 3; };
            auto by_first = [](auto v) { return v.first == -1 ? -1 : v.first / 3; };
            auto by_last = [](auto v) { return v.second == -1 ? -1 : v.second / 3; };
            check_runs(st, n, p, first, by_first);
            check_runs(st, n, p, last, by_last);
            check_runs(seg2, n, p, first, by_first);
            check_runs(seg2, n, p, last, by_last);
            for (int i = p; i <= n; ++i)
                assert(st.max_right(p, [i](auto v) { return v.second < i; }) == i);
            for (int i = 0; i <= p; ++i)
                assert(st.min_left(p, [i](auto v) { return v.first < 0 || v.first >= i; }) == i);
        }
    }
}

int main() {
    test_prod_runs();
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
    // 密集数组逐项模拟平移、整段作用和闭窗口，检查所有极大段的边界。
    mt19937 window_rng(4612);
    for (int rep = 0; rep < 140; ++rep) {
        int l = -9;
        vector<int> a(24);
        PiecewiseConstant<int> t(l, l + 24, 0);
        for (int step = 0; step < 220; ++step) {
            int n = a.size(), x = window_rng() % n, y = window_rng() % n;
            if (x > y)
                swap(x, y);
            ++y;
            int v = int(window_rng() % 9) - 4;
            int op = window_rng() % 10;
            if (op < 3) {
                t.assign(l + x, l + y, v);
                fill(a.begin() + x, a.begin() + y, v);
            } else if (op < 6) {
                t.apply(l + x, l + y, v);
                for (int i = x; i < y; ++i)
                    a[i] += v;
            } else if (op == 6) {
                t.shift(v);
                l += v;
            } else if (op == 7 || n <= 3) {
                int m = window_rng() % 9;
                l -= m;
                t.extend_left(l, v);
                a.insert(a.begin(), m, v);
            } else {
                int d = window_rng() % min(9, n);
                if (op == 8)
                    t.slide_min(v, v + d);
                else
                    t.slide_max(v, v + d);
                l -= v;
                for (int i = 0; i + d < n; ++i) {
                    auto [u, w] = minmax_element(a.begin() + i, a.begin() + i + d + 1);
                    a[i] = op == 8 ? *u : *w;
                }
                a.resize(n - d);
            }
            n = a.size();
            assert(t.domain() == pair(l + 0LL, l + n + 0LL));
            vector<tuple<long long, long long, int>> expected;
            for (int i = 0, j; i < n; i = j) {
                j = i + 1;
                while (j < n && a[i] == a[j])
                    ++j;
                expected.emplace_back(l + i, l + j, a[i]);
            }
            assert(t.runs() == expected);
            x = window_rng() % n;
            y = window_rng() % n;
            if (x > y)
                swap(x, y);
            auto [u, w] = minmax_element(a.begin() + x, a.begin() + y + 1);
            assert(t.minmax(l + x, l + y + 1) == pair(*u, *w) && t.get(l + x) == a[x]);
        }
    }
    {
        PiecewiseConstant<> t(-1000000000000LL, 1000000000000LL, 0);
        for (int i = 0; i < 200; i += 2)
            t.assign(i, i + 1, 1);
        t.slide_min(0, 1);
        assert(t.size() == 1 && t.get(0) == 0);
    }
    // 每次增删后重建静态凸包，并对照所有存活点计算线性最值。
    mt19937 hull_rng(9917);
    for (int m : {1, 2, 3, 7, 16, 37}) {
        vector<long long> xs(m);
        iota(xs.begin(), xs.end(), -12);
        geo::IndexedHull t(xs);
        vector<geo::IPoint> input;
        vector<int> active;
        for (int rep = 0; rep < 2000; ++rep) {
            if (active.empty() || hull_rng() % 2) {
                geo::IPoint p{xs[hull_rng() % m], int(hull_rng() % 19) - 9};
                active.push_back(t.insert(p));
                input.push_back(p);
            } else {
                int i = hull_rng() % active.size(), id = active[i];
                assert(t.erase(id) && !t.erase(id));
                active.erase(active.begin() + i);
            }
            geo::Polygon<long long> ps;
            for (int i : active)
                ps.push_back(input[i]);
            assert(t.hull() == geo::convex_hull(ps));
            assert(t.size() == int(ps.size()));
            if (ps.empty())
                continue;
            geo::IPoint dir{int(hull_rng() % 15) - 7, int(hull_rng() % 15) - 7};
            auto [low, high] = ranges::minmax(ps | views::transform([&](auto p) { return p.dot(dir); }));
            assert(t.linear_max(dir.x, dir.y) == high && t.linear_min(dir.x, dir.y) == low);
            int l = int(hull_rng() % 42) - 14, r = int(hull_rng() % 42) - 14;
            if (l > r)
                swap(l, r);
            int got = t.support(l, r, dir.x, dir.y);
            bool any = false;
            if (got != -1)
                assert(l <= input[got].x && input[got].x < r);
            for (auto p : ps)
                if (l <= p.x && p.x < r) {
                    any = true;
                    assert(got != -1 && dir.dot(input[got]) >= dir.dot(p));
                }
            assert(any == (got != -1));
            auto lower = t.lower();
            for (int i : lower)
                assert(t.lower_side(input[i]) == 0);
            for (auto p : ps)
                assert(t.lower_side(p) >= 0);
            assert(ranges::find(active, t.support(dir.x, dir.y)) != active.end());
        }
    }

    {
        geo::IndexedHull t({-1, 0, 1});
        int a = t.insert({0, 2}), b = t.insert({0, 2});
        assert(t.erase({0, 2}) && !t.erase(a) && t.support(0, 1) == b);
        assert(t.erase(b) && t.empty() && !t.erase({2, 0}));
    }
    {
        PersistentSequence<A> t({A::leaf(2), A::leaf(5), A::leaf(3), A::leaf(1)});
        t.apply(0, 4, {2, 1});
        t.reverse(0, 4);
        auto old = t;
        t.erase(1, 3);
        assert(t.max_prefix([](auto s) { return s.sum <= 3; }) == 1);
        vector<long long> out;
        old.for_each([&](auto s) { out.push_back(s.sum); });
        assert(out == vector<long long>({3, 7, 11, 5}));
        assert(old.max_prefix([](auto s) { return s.sum <= 10; }) == 2);
        ImplicitTreap<TextMonoid> words({"abc", "def", "g", "h"});
        words.reverse(1, 4);
        assert(words.max_prefix([](const string &s) { return string_view("abchg").starts_with(s); }) ==
               3);
    }

    // 以每个启用点为起点走树，对照负边、空集、点开关和边权变化。
    for (int n = 1; n <= 36; ++n) {
        AdjGraph<> g(n);
        vector<vector<pair<int, int>>> adj(n);
        for (int i = 1; i < n; ++i) {
            int p = pick(i);
            g.arc(p, i);
            adj[p].emplace_back(i, i - 1);
            adj[i].emplace_back(p, i - 1);
        }
        StaticTopTree st(g);
        ActiveDiameter info(vector<long long>(n - 1, 1), false);
        StaticTopTreeDP dp(st, info);
        assert(dp.all_prod().diameter == -1);
        for (int rep = 0; rep < 250; ++rep) {
            if (n == 1 || pick(2)) {
                int u = pick(n);
                info.active[u].flip();
                dp.update_vertex(u);
            } else {
                int e = pick(n - 1);
                info.weight[e] = pick(21) - 10;
                dp.update_edge(e);
            }
            long long best = -1;
            auto dfs = [&](auto &&self, int u, int from, long long d) -> void {
                if (info.active[u])
                    best = max(best, d);
                for (auto [v, e] : adj[u])
                    if (v != from)
                        self(self, v, u, d + info.weight[e]);
            };
            for (int i = 0; i < n; ++i)
                if (info.active[i])
                    dfs(dfs, i, -1, 0);
            assert(dp.all_prod().diameter == best);
        }
    }
    {
        int n = 100000;
        AdjGraph<> g(n);
        for (int i = 1; i < n; ++i)
            g.arc(i - 1, i);
        StaticTopTree st(g);
        ActiveDiameter info(vector<long long>(n - 1, 1));
        StaticTopTreeDP dp(st, info);
        assert(dp.all_prod().diameter == n - 1);
        info.weight[n / 2] = 2;
        assert(dp.update_edge(n / 2).diameter == n);
    }
    {
        // 穷举长度七的三值序列，验证不交换的标记复合和闭窗口。

        for (int mask = 0; mask < 2187; ++mask)
            for (int d = 0; d <= 6; ++d) {
                cp::PiecewiseConstant<long long, IncreasingAffine> p(0, 7, 0);
                int a[7], t = mask;
                for (int i = 0; i < 7; ++i, t /= 3)
                    p.assign(i, i + 1, a[i] = t % 3);
                p.apply(0, 7, {2, 1});
                p.apply(2, 6, {3, -2});
                for (int i = 0; i < 7; ++i) {
                    a[i] = a[i] * 2 + 1;
                    if (i >= 2 && i < 6)
                        a[i] = 3 * a[i] - 2;
                }
                p.slide_max(-1, d - 1);
                for (int i = 0; i < 7 - d; ++i)
                    assert(p.get(i + 1) == *max_element(a + i, a + i + d + 1));
            }
        long long c = 1000000000000000000LL;
        geo::IndexedHull h({-c, 0, c});
        for (long long x : {-c, 0LL, c})
            for (long long y : {-c, 0LL, c})
                h.insert({x, y});
        assert(h.hull().size() == 4 && h.linear_max(c, c) == __int128(c) * c * 2);
        assert(h.lower_side({0, -c}) == 0 && h.lower_side({0, c}) == 1);
    }
}
