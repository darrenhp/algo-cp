// 对照小规模穷举，覆盖模板组合、空区间和需要回退的状态。
#include <cassert>
#include <bits/stdc++.h>
#include "ds/extra/fibonacci_heap.hpp"
#include "ds/xor_basis.hpp"
#include "ds/beats.hpp"
#include "ds/slope_trick.hpp"
#include "ds/extra/undo_monoid_unionfind.hpp"
#include "ds/extra/range_tree_monoid.hpp"
#include "ds/extra/moment_deque.hpp"
#include "graph/flow/submodular_optimization_via_graph_cut.hpp"
#include "ds/extra/gcd_beats.hpp"
#include "ds/extra/hilbert.hpp"
#include "ds/extra/permutation_tree.hpp"
#include "ds/extra/radix_heap.hpp"
#include "ds/extra/sparse_table_2d.hpp"
#include "dp/extra/monge_layers.hpp"
#include "graph/network_simplex.hpp"
#include "graph/weighted_independent_set.hpp"
#include "graph/tree_walk.hpp"
#include "greedy/extra/convex_sum.hpp"
#include "linear/blackbox.hpp"
#include "linear/hafnian.hpp"
#include "linear/hessenberg.hpp"
#include "linear/pfaffian.hpp"
#include "number/big_integer.hpp"
#include "string/extra/doubling_sa.hpp"
#include "string/extra/incremental_matching.hpp"
#include "graph/shortest_cycle_01.hpp"
#include "graph/nonzero_path.hpp"
#include "graph/bitset_scc.hpp"
#include "misc/tsp_bound.hpp"
#include "misc/symmetric_tsp.hpp"
#include "number/partitions.hpp"
#include "number/stern_brocot.hpp"
#include "comb/extra/weighted_polynomial.hpp"
using namespace std;

mt19937 rng(487215);
int pick(int n) {
    return int(rng() % n);
}

void check_ranges() {
    for (int q = 0; q < 200; ++q) {
        int n = pick(20) + 1;
        vector<int> a(n);
        iota(a.begin(), a.end(), 0);
        ranges::shuffle(a, rng);
        cp::PermutationTree pt(a);
        for (auto &t : pt.nodes) {
            assert(t.to - t.from + 1 == t.size());
            for (int i = t.l; i < t.r; ++i)
                assert(t.from <= a[i] && a[i] <= t.to);
            int at = t.l;
            for (int u : t.child) {
                assert(pt.nodes[u].l == at);
                at = pt.nodes[u].r;
            }
            if (!t.child.empty())
                assert(at == t.r);
        }
        using A = cp::GcdBeatsAction;
        auto seg = cp::make_beats<A>(a);
        for (int z = 0; z < 100; ++z) {
            int l = pick(n + 1), r = pick(n + 1);
            if (l > r)
                swap(l, r);
            int x = pick(30), op = pick(3);
            if (op < 2) {
                seg.apply(l, r, op ? A::gcd(x) : A::update(x));
                for (int i = l; i < r; ++i)
                    a[i] = op ? gcd(x, a[i]) : x;
            }
            auto s = seg.prod(l, r);
            assert(s.sum == accumulate(a.begin() + l, a.begin() + r, 0ULL));
            assert(s.max == unsigned(l == r ? 0 : *max_element(a.begin() + l, a.begin() + r)));
        }
        int m = 1 + pick(12);
        vector grid(n, vector<int>(m));
        for (auto &row : grid)
            for (int &x : row)
                x = pick(100);
        cp::MinSparseTable2D<int> st(grid);
        for (int z = 0; z < 100; ++z) {
            int l = pick(n), r = l + 1 + pick(n - l), b = pick(m), e = b + 1 + pick(m - b), ans = 100;
            for (int i = l; i < r; ++i)
                for (int j = b; j < e; ++j)
                    ans = min(ans, grid[i][j]);
            assert(st.prod(l, r, b, e) == ans);
        }
    }
    for (unsigned bits = 1; bits <= 4; ++bits) {
        vector<array<unsigned, 3>> pos(1u << (3 * bits));
        unsigned n = 1u << bits;
        for (unsigned x = 0; x < n; ++x)
            for (unsigned y = 0; y < n; ++y)
                for (unsigned z = 0; z < n; ++z) {
                    array<unsigned, 3> a{x, y, z};
                    pos[cp::hilbert_order(a, bits)] = a;
                }
        for (size_t i = 1; i < pos.size(); ++i) {
            int d = 0;
            for (int j = 0; j < 3; ++j)
                d += abs(int(pos[i][j]) - int(pos[i - 1][j]));
            assert(d == 1);
        }
    }
}

void heaps() {
    for (int rep = 0; rep < 60; ++rep) {
        using H = cp::FibonacciHeap<pair<int, int>>;
        H h;
        vector<H::Handle> handles;
        set<pair<int, int>> s;
        for (int i = 0; i < 120; ++i) {
            int x = pick(10000);
            s.emplace(x, i);
            handles.push_back(h.push({x, i}));
        }
        while (!s.empty()) {
            for (int j = 0; j < 5; ++j) {
                auto it = next(s.begin(), pick(s.size()));
                auto [x, i] = *it;
                s.erase(it);
                x -= pick(20) + 1;
                s.emplace(x, i);
                assert(h.decrease(handles[i], {x, i}));
            }
            assert(h.top() == *s.begin());
            h.pop();
            s.erase(s.begin());
        }
        cp::IndexedRadixHeap<unsigned> r(50);
        set<pair<unsigned, int>> t;
        vector<unsigned> key(50, UINT_MAX);
        unsigned last = 0;
        for (int j = 0; j < 1000; ++j) {
            if (t.empty() || pick(3)) {
                int i = pick(50);
                unsigned k = last + pick(200);
                r.decrease(i, k);
                t.erase({key[i], i});
                key[i] = min(key[i], k);
                t.emplace(key[i], i);
            } else {
                auto [k, i] = r.pop();
                assert(t.begin()->first == k && key[i] == k);
                t.erase({k, i});
                key[i] = UINT_MAX;
                last = k;
            }
        }
    }
}

void flow() {
    for (int rep = 0; rep < 2000; ++rep) {
        int n = 1 + pick(5), m = pick(8);
        cp::NetworkSimplex g(n);
        for (int i = 1; i < n; ++i) {
            int x = pick(5) - 2;
            g.balance[i] = x;
            g.balance[0] -= x;
        }
        if (pick(12) == 0)
            ++g.balance[0];
        for (int i = 0; i < m; ++i) {
            int cap = pick(4);
            g.add_edge(pick(n), pick(n), cap, pick(11) - 5, pick(cap + 1));
        }
        auto b = g.balance;
        long long best = LLONG_MAX;
        auto dfs = [&](auto &&self, int i, long long c) -> void {
            if (i == m) {
                if (ranges::count(b, 0) == n)
                    best = min(best, c);
                return;
            }
            auto e = g.edges[i];
            for (int f = 0; f <= e.cap; ++f) {
                b[e.u] -= f;
                b[e.v] += f;
                self(self, i + 1, c + (f + g.lower[i]) * e.cost.second);
                b[e.u] += f;
                b[e.v] -= f;
            }
        };
        dfs(dfs, 0, 0);
        auto r = g.solve();
        assert(r.feasible == (best != LLONG_MAX));
        if (r.feasible)
            assert(r.cost == best);
    }
}

void graphs() {
    for (int rep = 0; rep < 300; ++rep) {
        int n = 1 + pick(10);
        vector<int> w(n);
        for (auto &x : w)
            x = pick(15) - 3;
        cp::WeightedIndependentSet<int> g(w);
        vector<pair<int, int>> edges;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j)
                if (pick(2)) {
                    g.add_edge(i, j);
                    edges.emplace_back(i, j);
                }
        int best = 0;
        for (int s = 0; s < (1 << n); ++s) {
            int val = 0;
            for (int i = 0; i < n; ++i)
                if (s >> i & 1)
                    val += w[i];
            for (auto [x, y] : edges)
                if ((s >> x & 1) && (s >> y & 1))
                    val = -1;
            best = max(best, val);
        }
        assert(g.solve() == best);
        cp::TwoEdgePaths paths(n, edges);
        vector<int> seen(edges.size());
        auto check = [&](int u, int v, int i) {
            auto [x, y] = edges.at(i);
            assert(minmax(x, y) == minmax(u, v));
            ++seen[i];
        };
        for (auto [u, v, z, i, j] : paths.paths) {
            check(u, v, i);
            check(v, z, j);
        }
        for (int i : paths.unused)
            ++seen.at(i);
        assert(ranges::count(seen, 1) == int(edges.size()));
    }
}

void test_spaces() {
    for (int rep = 0; rep < 200; ++rep) {
        cp::XorBasis<8> a, b;
        for (int i = 0; i < 10; ++i)
            (pick(2) ? a : b).insert(pick(256));
        auto c = a.intersection(b);
        for (int i = 0; i < 256; ++i)
            assert(c.contains(i) == (a.contains(i) && b.contains(i)));
    }
    using T = cp::mint;
    cp::BlackBox<T> solver(42);
    for (int n = 1; n <= 8; ++n)
        for (int m = 1; m <= 8; ++m) {
            cp::SparseMatrix<T> a(n, m);
            vector<T> v(m);
            for (auto &x : v)
                x = pick(11);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < m; ++j)
                    if (pick(2))
                        a.add(i, j, pick(7) - 3);
            auto [ok, sol] = solver.solve(m, a, [&](auto &x) { return a.transpose_mul(x); }, a(v));
            assert(ok && a(sol) == a(v));
        }
}
void matrices() {
    using T = cp::mint;
    for (int n = 1; n <= 8; ++n)
        for (int rep = 0; rep < 30; ++rep) {
            cp::Matrix<T> a(n, n), b(n, n);
            for (auto &row : a.a)
                for (auto &v : row)
                    v = pick(7) - 3;
            for (auto &row : b.a)
                for (auto &v : row)
                    v = pick(3) - 1;
            auto p = cp::characteristic_poly(a), q = cp::pencil_determinant(a.a, b.a);
            for (int x = 0; x <= n; ++x) {
                auto c = a, d = a;
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) {
                        c[i][j] = T(i == j ? x : 0) - a[i][j];
                        d[i][j] += b[i][j] * x;
                    }
                auto eval = [&](auto &poly) {
                    T v = 0;
                    for (T y : views::reverse(poly))
                        v = v * x + y;
                    return v;
                };
                assert(eval(p) == c.determinant());
                assert(eval(q) == d.determinant());
            }
            if (n % 2)
                continue;
            for (int i = 0; i < n; ++i) {
                a[i][i] = 0;
                for (int j = 0; j < i; ++j)
                    a[i][j] = -a[j][i];
            }
            T pf = cp::pfaffian(a.a);
            assert(pf * pf == a.determinant());
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j)
                    a[i][j] = a[j][i];
            auto rec = [&](auto &&self, unsigned s) -> T {
                if (!s)
                    return 1;
                int i = countr_zero(s);
                s ^= 1u << i;
                T v = 0;
                for (int j = i + 1; j < n; ++j)
                    if (s >> j & 1)
                        v += a[i][j] * self(self, s ^ (1u << j));
                return v;
            };
            assert(cp::hafnian(a.a) == rec(rec, (1u << n) - 1));
        }
}

void numeric() {
    using I = cp::BigInteger;
    for (int i = 0; i < 3000; ++i) {
        long long a = pick(2000000) - 1000000, b = pick(1000000) + 1;
        if (pick(2))
            b = -b;
        auto [q, r] = I::divmod(a, b);
        assert(q == a / b && r == a % b);
        assert(I(a) * I(b) == a * b && I(a) + I(b) == a + b);
    }
    for (int i = 0; i < 200; ++i) {
        int n = pick(24) + 2;
        auto cost = [](int a, int b) { return (b - a) * (b - a); };
        auto opt = cp::monge_layers<int>(n, n - 1, cost);
        for (int k = 1; k < n; ++k) {
            int x = (n - 1) / k, y = (n - 1) % k;
            assert(opt[k - 1] == x * x * (k - y) + (x + 1) * (x + 1) * y);
        }
        vector<cp::ConvexQuadratic> f{{pick(4), pick(10) - 4, 0, -2, 4},
                                      {pick(4), pick(10) - 4, 1, -1, 3}};
        int target = pick(15) - 4;
        long long best = LLONG_MAX;
        for (int x = -2; x <= 4; ++x)
            for (int y = -2; y <= 4; ++y)
                for (int z = -1; z <= 3; ++z)
                    if (x + y + z == target)
                        best = min(best, f[0].eval(x) + f[0].eval(y) + f[1].eval(z));
        assert(cp::convex_sum({2, 1}, f, target).first == best);
    }
}

void strings() {
    for (int i = 0; i < 100; ++i) {
        string s;
        for (int j = 0; j < 30; ++j)
            s += 'a' + pick(3);
        auto a = cp::doubling_sa(s);
        vector<int> b(s.size());
        iota(b.begin(), b.end(), 0);
        ranges::sort(b, {}, [&](int x) { return s.substr(x); });
        assert(a == b);
        cp::IncrementalMatching ac;
        vector<int> counts;
        for (int k = 0; k < 18; ++k) {
            string w = s.substr(pick(25), 1 + pick(6));
            int cnt = 0;
            for (size_t j = 0; j + w.size() <= s.size(); ++j)
                cnt += s.compare(j, w.size(), w) == 0;
            assert(ac.add(w) == k);
            counts.push_back(cnt);
            assert(ac.match(s) == counts);
        }
    }
}
void graph_variants() {
    for (int rep = 0; rep < 500; ++rep) {
        int n = 3 + pick(5);
        cp::ShortestCycle01 g(n);
        cp::ShortestNonzeroPath<int, 1000000, int> nz(n);
        vector<vector<int>> adj(n, vector<int>(n, 100000)), label(n, vector<int>(n));
        vector<bitset<8>> out(n), in(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (pick(2)) {
                    out[i][j] = in[j][i] = true;
                    if (i < j) {
                        int x = pick(2), l = pick(5) - 2;
                        adj[i][j] = adj[j][i] = x;
                        label[i][j] = l;
                        label[j][i] = -l;
                        nz.add_bi_edge(i, j, x, l);
                        g.add_edge(i, j, x);
                    }
                }
        cp::BitsetSCC<8> s(out, in);
        assert(cp::BitsetSCC<8>(out).cmp == s.cmp);
        for (int i = 0; i < n; ++i)
            out[i][i] = 1;
        for (int i = 0; i < n; ++i)
            for (auto &row : out)
                if (row[i])
                    row |= out[i];
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                assert((s.cmp[i] == s.cmp[j]) == (out[i][j] && out[j][i]));
        int best = g.INF;
        vector<int> ans(n, 1000000);
        auto dfs = [&](auto &&self, int v, unsigned st, int w, int total) -> void {
            if (total)
                ans[v] = min(ans[v], w);
            if (popcount(st) >= 3 && adj[v][0] < 100000)
                best = min(best, w + adj[v][0]);
            for (int i = 1; i < n; ++i)
                if (!(st >> i & 1) && adj[v][i] < 100000)
                    self(self, i, st | (1u << i), w + adj[v][i], total + label[v][i]);
        };
        dfs(dfs, 0, 1, 0, 0);
        assert(g.solve(0).first == best);
        nz.solve(0);
        for (int i = 1; i < n; ++i)
            assert(nz.dist[i] == ans[i]);
    }
}

void traveling() {
    for (int rep = 0; rep < 50; ++rep) {
        int n = 4 + pick(5);
        vector<vector<long long>> a(n, vector<long long>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j)
                a[i][j] = a[j][i] = 1 + pick(40);
        cp::DenseDistanceMatrix<long long> d(a);
        auto e = cp::build_adjacent_info(d, n - 1);
        cp::SymmetricTSP t(d, e);
        auto s = t.nearest_neighbor(0);
        t.two_opt(s);
        assert(s.cost == t.eval(s));
        t.three_opt(s);
        assert(s.cost == t.eval(s));
        auto [lb, pi] = cp::held_karp_lower_bound(d);
        long long best = LLONG_MAX;
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        do {
            long long cost = 0;
            for (int i = 0; i < n; ++i)
                cost += a[order[i]][order[(i + 1) % n]];
            best = min(cost, best);
        } while (next_permutation(order.begin() + 1, order.end()));
        assert(lb <= best && best <= s.cost);
    }
}
void check_numbers() {
    for (int n = 1; n <= 40; ++n) {
        auto a = cp::cyclotomic(n);
        vector<long long> prod{1};
        for (int i = 1; i <= n; ++i)
            if (n % i == 0) {
                auto f = cp::cyclotomic(i);
                vector<long long> next(prod.size() + f.size() - 1);
                for (int j = 0; j < int(prod.size()); ++j)
                    for (int k = 0; k < int(f.size()); ++k)
                        next[j + k] += prod[j] * f[k];
                prod = next;
            }
        assert(prod.front() == -1 && prod.back() == 1 && ranges::count(prod, 0) == n - 1);
    }
    for (int k = 1; k < 30; ++k)
        for (int i = 1; i <= 60; ++i) {
            int p = pick(50) + 1, q = pick(50) + 1;
            auto [lo, hi] = cp::rational_approximation(k, p, q);
            assert(lo.first * q <= p * lo.second && hi.first * q >= hi.second * p);
            for (int x = 0; x <= k; ++x)
                for (int y = 1; y <= k; ++y) {
                    if (x * q <= p * y)
                        assert(x * lo.second <= y * lo.first);
                    if (x * q >= p * y)
                        assert(x * hi.second >= y * hi.first);
                }
        }
    using T = cp::mint;
    for (int r = 0; r < 5; ++r)
        for (int d = 0; d <= 6; ++d) {
            vector<T> a;
            for (int i = 0; i <= d; ++i)
                a.push_back(T(i).pow(d));
            T v = 0;
            for (int i = 0; i < 40; ++i) {
                assert(cp::exponential_sum<T>(r, a, i) == v);
                v += T(i).pow(d) * T(r).pow(i);
            }
        }
}

void check_interfaces() {
    // 两种合并方向都要保留平移量和常数项。逐点用绝对值和核对结果。
    for (int n = 0; n <= 8; ++n) {
        cp::SlopeTrick<long long> f, g;
        for (int i = 0; i < 8; ++i)
            (i < n ? f : g).add_abs(i);
        f.translate(3).add_const(-4);
        g.translate(-1).add_const(6);
        f.merge_destructive(g);
        assert(g.get_min().min == 0 && g.size_l() == 0 && g.size_r() == 0);
        for (int x = -5; x <= 15; ++x) {
            long long expected = 2;
            for (int i = 0; i < 8; ++i) expected += abs(x - i - (i < n ? 3 : -1));
            auto copy = f;
            assert(copy.get_destructive(x) == expected);
        }
    }

    using Sum = cp::SumMonoid<long long>;
    cp::UndoMonoidUnionFind<Sum> d({3, 5, 7});
    assert(d.unite(0, 1));
    int t = d.snapshot();
    assert(!d.unite(1, 0) && d.snapshot() == t + 1);
    d.apply(1, -3);
    assert(d.unite(2, 0) && d.prod(1) == 12);
    d.rollback(t);
    assert(d.size(1) == 2 && d.prod(0) == 8 && d.prod(2) == 7);
    d.undo();
    assert(d.prod(0) == 3 && d.prod(1) == 5);

    // 坐标可为负数，登记重复点和连续赋值都只保留一份贡献。
    cp::RangeTreeMonoid<Sum> empty({});
    assert(empty.prod(-1, 4, 0, 1) == 0);
    vector<pair<int, int>> pts{{0, 0}, {0, 0}, {-4, 3}, {0, 3}, {-1, -2}, {5, -2}};
    cp::RangeTreeMonoid<Sum> tree(pts);
    map<pair<int, int>, long long> a;
    cp::MomentDeque<long long> moments;
    deque<long long> q;
    for (int i = 0; i < 3000; ++i) {
        auto p = pts[pick(pts.size())];
        long long v = pick(100) - 50;
        tree.set(p.first, p.second, a[p] = v);
        int l = pick(13) - 6, r = l + pick(12), b = pick(9) - 4, e = b + pick(8);
        long long sum = 0;
        for (auto [pt, x] : a)
            if (l <= pt.first && pt.first < r && b <= pt.second && pt.second < e)
                sum += x;
        assert(tree.prod(l, r, b, e) == sum);
        switch (pick(q.empty() ? 2 : 4)) {
        case 0:
            moments.push_back(v);
            q.push_back(v);
            break;
        case 1:
            moments.push_front(v);
            q.push_front(v);
            break;
        case 2:
            moments.pop_back();
            q.pop_back();
            break;
        case 3:
            moments.pop_front();
            q.pop_front();
            break;
        }
        long long x = 0, y = 0, z = 0;
        for (int j = 0; j < int(q.size()); ++j) {
            x += q[j];
            y += q[j] * j;
            z += q[j] * j * j;
        }
        assert(moments.m0 == x && moments.m1 == y && moments.m2 == z);
    }

    using B = cp::ClampAddAction<>;
    assert(B::repeat(-3, 0).sz == 0 && B::repeat(-3, 4).sum == -12);
    cp::GraphCut<> cut;
    auto u = cut.make_int_var({0, 1}, 100);
    cut.impose(u, {7, -2, 3});
    auto res = cut.work();
    assert(res.solved && res.total_cost == -2 && !res.x.at(0) && res.x.at(1));
    cp::IncrementalMatching suffix;
    suffix.add("baa");
    suffix.add("a");
    assert((suffix.match("baa") == vector<int>{1, 2}));
    cp::IncrementalMatching ac;
    assert(ac.match("").empty());
    string bytes{"\0\xff\0", 3};
    ac.add(bytes);
    ac.add(string_view(bytes).substr(0, 1));
    ac.add(bytes);
    assert((ac.match(bytes + bytes) == vector<int>{2, 4, 2}));
    assert((ac.match("") == vector<int>{0, 0, 0}));
    cp::BitsetSCC<4> s(vector<bitset<4>>{2, 5, 0});
    assert(s.scc_num == 2 && s.cmp[0] == s.cmp[1] && s.cmp[1] < s.cmp[2]);
}

int main() {
    test_spaces();
    graph_variants();
    traveling();
    check_numbers();
    check_ranges();
    heaps();
    flow();
    graphs();
    matrices();
    numeric();
    strings();
    check_interfaces();
    cout << "扩展模板随机对拍通过\n";
}
