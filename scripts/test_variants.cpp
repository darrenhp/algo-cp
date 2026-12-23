// 新增模板与合并接口的独立对拍。固定种子，断言失败时可直接重跑。
#include <bits/stdc++.h>
#include <cassert>
#include "ds/actions.hpp"
#include "ds/odt.hpp"
#include "ds/extra/splay.hpp"
#include "ds/extra/compressed_trie.hpp"
#include "ds/extra/kd_range.hpp"
#include "ds/extra/dynamic_dual.hpp"
#include "ds/extra/offline_set_intersection.hpp"
#include "graph/weighted_centroid.hpp"
#include "graph/contour_tree.hpp"
#include "graph/tree_wavelet.hpp"
#include "graph/st_numbering.hpp"
#include "graph/stable_roommates.hpp"
#include "graph/rank_maximal.hpp"
#include "graph/degree_sequence.hpp"
#include "graph/weighted_antichain.hpp"
#include "string/extra/inverse_string.hpp"
#include "string/extra/deque_hash.hpp"
#include "string/extra/online_z.hpp"
#include "string/manacher.hpp"
#include "string/suffix_array.hpp"
#include "comb/order.hpp"
#include "comb/permutation.hpp"
#include "comb/sets.hpp"
#include "graph/tournament.hpp"
#include "graph/paths/shortest_path.hpp"
#include "ds/extra/function_monoid.hpp"
#include "ds/extra/dual_segtree_2d.hpp"

#include "ds/extra/cuboid_union.hpp"
using namespace std;
mt19937 gen(20261222);
int pick(int n) {
    assert(n > 0);
    return gen() % n;
}
void strings() {
    for (int n = 0; n <= 10; ++n)
        for (int mask = 0; mask < (1 << n); ++mask) {
            string s;
            cp::OnlineZ online;
            for (int i = 0; i < n; ++i) {
                s += char('a' + (mask >> i & 1));
                online.push(s.back());
                auto z = cp::z_function(s);
                for (int j = 0; j <= i; ++j)
                    assert(online.get(j) == z[j]);
            }
            auto z = cp::z_function(s);
            auto [ok, a] = cp::inverse_z(z);
            assert(ok && cp::z_function(a) == z);
            cp::Manacher m(s);
            auto [valid, b] = cp::inverse_manacher(m.odd, m.even);
            assert(valid);
            cp::Manacher r(string(b.begin(), b.end()));
            assert(m.odd == r.odd && m.even == r.even);
            cp::SuffixArray sa(s);
            auto [good, c] = cp::inverse_sa(sa.sa);
            assert(good && cp::SuffixArray(string(c.begin(), c.end())).sa == sa.sa);
        }
    cp::DequeHash h;
    string s;
    for (int i = 0; i < 3000; ++i) {
        char c = pick(256);
        switch (pick(s.empty() ? 2 : 4)) {
        case 0:
            h.push_front(c);
            s = c + s;
            break;
        case 1:
            h.push_back(c);
            s += c;
            break;
        case 2:
            h.pop_front();
            s.erase(s.begin());
            break;
        case 3:
            h.pop_back();
            s.pop_back();
        }
        int l = pick(s.size() + 1), r = l + pick(s.size() - l + 1);
        auto ans = h.e();
        for (int j = l; j < r; ++j)
            ans = h.op(ans, h.leaf(s[j]));
        assert(ans == h.get(l, r));
    }
}
void structures() {
    using A = cp::AffineSumAction<>;
    cp::Splay<A> t;
    int root = 0;
    vector<long long> a;
    for (int i = 0; i < 5000; ++i) {
        int n = a.size(), l = pick(n + 1), r = l + pick(n - l + 1), x = pick(20) - 10;
        switch (pick(n ? 7 : 1)) {
        case 0:
            t.insert(root, l, A::leaf(x));
            a.insert(a.begin() + l, x);
            break;
        case 1:
            l = pick(n);
            t.erase(root, l);
            a.erase(a.begin() + l);
            break;
        case 2:
            t.reverse(root, l, r);
            reverse(a.begin() + l, a.begin() + r);
            break;
        case 3:
            t.apply(root, l, r, A::add(x));
            for (int j = l; j < r; ++j)
                a[j] += x;
            break;
        case 4:
            t.apply(root, l, r, A::assign(x));
            fill(a.begin() + l, a.begin() + r, x);
            break;
        case 5: {
            auto [u, v] = t.split(root, l);
            root = t.merge(v, u);
            rotate(a.begin(), a.begin() + l, a.end());
            break;
        }
        default:
            assert(t.prod(root, l, r).sum == accumulate(a.begin() + l, a.begin() + r, 0LL));
        }
        assert(t.size(root) == int(a.size()));
        for (int j = 0; j < int(a.size()); ++j)
            assert(t.get(root, j).sum == a[j]);
    }
    cp::CompressedTrie<unsigned> tr;
    multiset<unsigned> ms;
    for (int i = 0; i < 2000; ++i) {
        unsigned x = pick(3) ? pick(50) : gen();
        if (pick(2)) {
            tr.insert(x);
            ms.insert(x);
        } else {
            assert(tr.erase_one(x) == ms.contains(x));
            if (ms.contains(x))
                ms.erase(ms.find(x));
        }
        assert(tr.size() == int(ms.size()) && tr.count(x) == int(ms.count(x)));
        if (!ms.empty()) {
            int k = pick(ms.size());
            vector<unsigned> b;
            for (auto y : ms)
                b.push_back(x ^ y);
            ranges::sort(b);
            assert(tr.kth_xor(x, k) == b[k]);
        }
    }
    vector<pair<int, int>> p(40);
    for (auto &[x, y] : p)
        x = pick(8), y = pick(8);
    cp::KdRange<A> kd(p, vector<A::S>(40, A::leaf(0)));
    vector<int> vals(40), linear(50);
    cp::DynamicDual<A> dual(-25, 25, A::leaf(0));
    cp::IntervalSet intervals;
    vector<int> present(50);
    for (int i = 0; i < 2000; ++i) {
        int x = pick(9), y = pick(9), r = pick(9), b = pick(9);
        if (x > r)
            swap(x, r);
        if (y > b)
            swap(y, b);
        int k = pick(12);
        bool assign = pick(2);
        auto f = assign ? A::assign(k) : A::add(k);
        kd.apply(x, r, y, b, f);
        long long sum = 0;
        for (int j = 0; j < 40; ++j) {
            auto [u, v] = p[j];
            if (x <= u && u < r && y <= v && v < b) {
                vals[j] = assign ? k : vals[j] + k;
                sum += vals[j];
            }
            assert(kd.get(j).sum == vals[j]);
        }
        assert(kd.prod(x, r, y, b).sum == sum);
        int l = pick(51);
        r = l + pick(51 - l);
        dual.apply(l - 25, r - 25, f);
        intervals.assign(l - 25, r - 25, assign);
        for (int j = l; j < r; ++j)
            linear[j] = assign ? k : linear[j] + k, present[j] = assign;
        for (int j = 0; j < 50; ++j) {
            assert(dual.get(j - 25).sum == linear[j]);
            assert(intervals.contains(j - 25) == present[j]);
            int e = j;
            while (e < 50 && present[e])
                ++e;
            assert(intervals.next_missing(j - 25) == e - 25);
        }
        assert(intervals.size() == accumulate(present.begin(), present.end(), 0));
    }
}
void trees() {
    for (int rep = 0; rep < 120; ++rep) {
        int n = pick(25) + 1;
        cp::HLD h(n);
        cp::ContourTree<> t(n);
        for (int i = 1; i < n; ++i) {
            int j = pick(i);
            h.add(i, j);
            t.add_edge(i, j);
        }
        h.work();
        t.build();
        cp::WeightedCentroid c(h);
        vector<int> a(n);
        for (int &x : a)
            x = pick(9) - 4;
        cp::TreeWavelet<int> wm(h, a), we(h, a, {}, true);
        vector<int> w(n);
        for (int it = 0; it < 50; ++it) {
            int u = pick(n), v = pick(n), delta = pick(10) - w[u];
            w[u] += delta;
            c.add(u, delta);
            t.add(u, delta);
            int l = pick(n + 1), r = l + pick(n - l + 2), center = c.get();
            long long pairs = 0, sum = 0, cnt = 0;
            vector<int> vs, es;
            map<int, int> parts;
            for (int i = 0; i < n; ++i) {
                int d = h.dist(i, v);
                if (l <= d && d < r)
                    sum += d * w[i], cnt += w[i];
                for (int j = 0; j < i; ++j)
                    pairs += w[i] * w[j] * h.dist(i, j);
                if (h.dist(u, i) + d == h.dist(u, v)) {
                    vs.push_back(a[i]);
                    if (i != h.lca(u, v))
                        es.push_back(a[i]);
                }
                if (i != center)
                    parts[h.is_ancestor(center, i) ? h.up(i, h.dep[i] - h.dep[center] - 1) : -1] += w[i];
            }
            for (auto [id, x] : parts)
                assert(x * 2 <= accumulate(w.begin(), w.end(), 0));
            assert(t.pair_sum() == pairs && t.range(v, l, r) == make_pair(cnt, sum));
            auto check = [&](auto &tree, auto b) {
                ranges::sort(b);
                auto q = tree.path(u, v);
                for (int j = 0; j < int(b.size()); ++j)
                    assert(tree.kth(q, j) == b[j]);
                int count = 0;
                long long total = 0;
                for (int x : b)
                    if (-2 <= x && x < 3)
                        ++count, total += x;
                assert(tree.range(q, -2, 3) == make_pair(count, total));
            };
            check(wm, vs);
            check(we, es);
        }
    }
}
void matching() {
    for (int rep = 0; rep < 1400; ++rep) {
        int n = 2 + 2 * pick(4);
        vector<vector<int>> p(n), rank(n, vector<int>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j)
                if (i != j)
                    p[i].push_back(j);
            ranges::shuffle(p[i], gen);
            for (int j = 0; j < n - 1; ++j)
                rank[i][p[i][j]] = j;
        }
        auto stable = [&](const vector<int> &x) {
            for (int i = 0; i < n; ++i) {
                assert(x[x[i]] == i && x[i] != i);
                for (int j = 0; j < i; ++j)
                    if (rank[i][j] < rank[i][x[i]] && rank[j][i] < rank[j][x[j]])
                        return false;
            }
            return true;
        };
        vector<int> x(n, -1);
        auto brute = [&](auto &&self, int i) -> bool {
            if (i == n)
                return stable(x);
            if (x[i] >= 0)
                return self(self, i + 1);
            for (int j = i + 1; j < n; ++j)
                if (x[j] < 0) {
                    x[j] = i;
                    x[i] = j;
                    if (self(self, i + 1))
                        return true;
                    x[i] = x[j] = -1;
                }
            return false;
        };
        auto [ok, m] = cp::stable_roommates(p);
        assert(ok == brute(brute, 0));
        if (ok)
            assert(stable(m));
    }
    for (int rep = 0; rep < 250; ++rep) {
        int n = pick(5) + 1;
        vector<pair<int, int>> e;
        vector<tuple<int, int, int>> arcs;
        vector<vector<int>> a(n, vector<int>(n, -1));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (pick(2))
                    arcs.emplace_back(i, j, a[i][j] = pick(3));
        auto p = cp::rank_maximal<3>(n, n, arcs);
        array<int, 3> got{}, best{}, cnt{};
        set<int> seen;
        for (int i = 0; i < n; ++i)
            if (p[i] >= 0) {
                assert(seen.insert(p[i]).second);
                got.at(a[i][p[i]])++;
            }
        auto dfs = [&](auto &&self, int i, int mask) -> void {
            if (i == n) {
                best = max(best, cnt);
                return;
            }
            self(self, i + 1, mask);
            for (int j = 0; j < n; ++j)
                if (!(mask >> j & 1) && a[i][j] >= 0) {
                    ++cnt[a[i][j]];
                    self(self, i + 1, mask | 1 << j);
                    --cnt[a[i][j]];
                }
        };
        dfs(dfs, 0, 0);
        assert(got == best);
    }
}
#include "comb/extra/online_fps.hpp"
#include "comb/extra/partial_fractions.hpp"
#include "comb/multivariate.hpp"
#include "linear/frobenius.hpp"
#include "linear/matrix_update.hpp"
#include "ds/extra/coefficient_query_2d.hpp"
#include "geometry/triangle_count.hpp"
#include "geometry/range_closest.hpp"
#include "geometry/edge_voronoi.hpp"
#include "misc/date.hpp"
#include "misc/random_cases.hpp"
#include "misc/beam_search.hpp"
void algebra() {
    using M = cp::mint;
    using Mat = cp::Matrix<M>;
    using F = cp::FPS<M>;
    for (int n = 1; n <= 6; ++n)
        for (int it = 0; it < 15; ++it) {
            Mat a(n, n);
            for (auto &r : a.a)
                for (auto &x : r)
                    x = pick(it % 4 + 1);
            if (it % 3 == 1)
                a[0] = a[n - 1];
            auto [p, f, d] = cp::frobenius_form(a);
            assert(p.rank() == n && (a * p).a == (p * f).a);
            for (int i = 1; i < int(d.size()); ++i)
                assert(d[i].divmod(d[i - 1]).second.empty());
            auto b = cp::adjugate(a);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    Mat z(n - 1, n - 1);
                    for (int x = 0; x < n - 1; ++x)
                        for (int y = 0; y < n - 1; ++y)
                            z[x][y] = a[x + (x >= j)][y + (y >= i)];
                    assert(b[i][j] == M((i + j) % 2 ? -1 : 1) * z.determinant());
                }
        }
    cp::LowRankUpdate<M> u(Mat::identity(2));
    assert(!u.update({{-1}, {0}}, {{1, 0}}) && u.det() == 1);
    int n = 90;
    F a(n);
    for (auto &x : a)
        x = pick(100);
    a[0] = 1;
    F l = a.log(n), p = a.pow(3, n), b = a.inv(n), s = a * a;
    cp::OnlineFPS<> exp, log, pow, inv, sq;
    for (int i = 0; i < n; ++i) {
        assert(log.log(a[i]) == l[i] && pow.pow(a[i], 3) == p[i] && inv.inv(a[i]) == b[i] &&
               exp.exp(l[i]) == a[i] && sq.square(a[i]) == s[i]);
    }
    for (int w = 1; w <= 5; ++w) {
        cp::MultiFPS<M> t({w, 4});
        F v(4 * w);
        for (auto &x : v)
            x = pick(10);
        v[0] = 0;
        assert(t.log(t.exp(v)) == v && t.pow(v, 2) == t.multiply(v, v));
    }
    vector<tuple<long long, long long, M>> terms;
    vector<pair<long long, long long>> qs;
    for (int i = 0; i < 80; ++i) {
        terms.emplace_back(pick(20) - 10, pick(20) - 10, pick(100));
        qs.emplace_back(pick(20) - 10, pick(20) - 10);
    }
    auto ans = cp::coefficient_query_2d<2, 3>(terms, qs);
    for (int i = 0; i < 80; ++i) {
        auto [x, y] = qs[i];
        M val = 0;
        for (auto [u, v, c] : terms)
            if (u <= x && v <= y)
                val += c * (1 + x - u) * (1 + y - v) * (2 + y - v) / 2;
        assert(val == ans[i]);
    }
}
void graphs() {
    for (int n = 2; n <= 5; ++n)
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            vector<pair<int, int>> e;
            vector<int> deg(n);
            int k = 0;
            vector<vector<int>> g(n);
            for (int i = 0; i < n; ++i)
                for (int j = i + 1; j < n; ++j)
                    if (mask >> k++ & 1) {
                        e.emplace_back(i, j);
                        ++deg[i];
                        ++deg[j];
                        g[i].push_back(j);
                    }
            auto [ok, r] = cp::realize_degrees(deg);
            assert(ok);
            for (auto [i, j] : r) {
                --deg[i];
                --deg[j];
            }
            assert(deg == vector<int>(n));
            auto check = [&](const vector<int> &p) {
                vector<int> idx(n), L(n), R(n);
                for (int i = 0; i < n; ++i)
                    idx[p[i]] = i;
                for (auto [u, v] : e) {
                    if (idx[u] > idx[v])
                        swap(u, v);
                    L[v] = R[u] = 1;
                }
                return accumulate(L.begin(), L.end(), 0) == n - 1 &&
                       accumulate(R.begin(), R.end(), 0) == n - 1;
            };
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            bool exists = false;
            do {
                exists |= check(p);
            } while (next_permutation(p.begin() + 1, p.end() - 1));
            auto st = cp::st_numbering(n, e, 0, n - 1);
            assert(!st.empty() == exists && (!exists || check(st)));
            cp::DAGClosure d(g);
            assert(d.valid);
            vector<vector<int>> a(n, vector<int>(n));
            for (auto [i, j] : e)
                a[i][j] = 1;
            for (int h = 0; h < n; ++h)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        a[i][j] |= a[i][h] & a[h][j];
            int cnt = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    assert(d.reachable(i, j) == a[i][j]);
                    bool need = a[i][j];
                    for (int h = 0; h < n; ++h)
                        need &= !(a[i][h] && a[h][j]);
                    cnt += need;
                }
            assert(cnt == int(d.edges.size()));
            vector<long long> w(n);
            for (auto &x : w)
                x = pick(9);
            int best = 0;
            for (int m = 0; m < 1 << n; ++m) {
                bool valid = true;
                int val = 0;
                for (int i = 0; i < n; ++i)
                    if (m >> i & 1) {
                        val += w[i];
                        for (int j = i + 1; j < n; ++j)
                            if (m >> j & 1)
                                valid &= !a[i][j];
                    }
                if (valid)
                    best = max(best, val);
            }
            auto sol = cp::weighted_antichain(w, e);
            for (int i : sol) {
                best -= w[i];
                for (int j : sol)
                    assert(!a[i][j]);
            }
            assert(best == 0);
        }
}
void planes() {
    for (int it = 0; it < 80; ++it) {
        vector<geo::IPoint> p;
        while (p.size() < 12) {
            geo::IPoint a{pick(8), pick(8)};
            if (ranges::find(p, a) == p.end())
                p.push_back(a);
        }
        geo::TriangleCount t(p);
        geo::RangeClosest c(p);
        for (auto a : p)
            assert((a - a).norm2() == 0);
        for (int i = 0; i < 12; ++i)
            for (int j = 0; j < i; ++j) {
                auto [d, u, v] = c.query(j, i + 1);
                assert(j <= u && u < v && v <= i && d == (p[u] - p[v]).norm2());
                for (int x = j; x < i; ++x)
                    for (int y = x + 1; y <= i; ++y)
                        assert(d <= (p[x] - p[y]).norm2());
                for (int k = 0; k < j; ++k) {
                    auto a = p[i], b = p[j], c = p[k];
                    int ans = 0;
                    for (auto x : p) {
                        auto s = (b - a).det(x - a), q = (c - b).det(x - b), r = (a - c).det(x - c);
                        ans += (s > 0 && q > 0 && r > 0) || (s < 0 && q < 0 && r < 0);
                    }
                    assert(t.inside(i, j, k) == ans);
                }
            }
    }
    long double area = 0;
    for (auto cell : geo::edge_voronoi({{0, 0}, {3, 0}, {3, 2}, {0, 2}}))
        for (int i = 0; i < int(cell.size()); ++i)
            area += cell[i].det(cell[(i + 1) % cell.size()]);
    assert(abs(area - 12) < 1e-8);
}
void utilities() {
    cp::RandomCases rng(42);
    for (int n = 1; n <= 30; ++n) {
        int m = pick(n * (n - 1) / 2 + 1);
        auto e = rng.graph(n, m);
        assert(int(e.size()) == m && int(set(e.begin(), e.end()).size()) == m);
        for (auto [u, v] : e)
            assert(0 <= u && u < v && v < n);
        auto a = rng.monge(n, n);
        for (int i = 1; i < n; ++i)
            for (int j = 1; j < n; ++j)
                assert(a[i][j] + a[i - 1][j - 1] <= a[i - 1][j] + a[i][j - 1]);
        int bal = 0;
        for (char ch : rng.brackets(n)) {
            bal += ch == '(' ? 1 : -1;
            assert(bal >= 0);
        }
        assert(!bal);
    }
    for (int i = -719162; i <= 2932896; i += 137)
        assert(cp::Date::from_serial(i).serial() == i);
    assert(!(cp::Date{1900, 2, 29}.valid()) && (cp::Date{2000, 2, 29}.valid()));
    auto v = cp::beam_search<int>({2, 3, 1}, 0, 2, [](int, int, auto) {}, [](int) { return 0; });
    assert((v == vector{2, 3}));
}
// 枚举所有小排列的 k 次幂作为真值，同时检查无解判定和返回的根。
void permutation_roots() {
    for (int n = 0; n <= 7; ++n)
        for (int k : {1, 2, 3, 4, 6, 12}) {
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            auto power = [&](const vector<int> &q) {
                vector<int> a(n);
                iota(a.begin(), a.end(), 0);
                for (int i = 0; i < k; ++i)
                    for (auto &x : a)
                        x = q[x];
                return a;
            };
            set<vector<int>> results;
            do {
                results.insert(power(p));
            } while (next_permutation(p.begin(), p.end()));
            do {
                auto [ok, q] = cp::Permutation::kth_root(p, k);
                assert(ok == results.contains(p));
                if (ok) {
                    assert(is_permutation(q.begin(), q.end(), p.begin(), p.end()));
                    assert(power(q) == p);
                }
            } while (next_permutation(p.begin(), p.end()));
        }
    assert(!cp::Permutation::kth_root({1, 0}, 1LL << 62).first);
}
void online_subsets() {
    using S = cp::Sets<int>;
    for (int n = 1; n <= 83; ++n) {
        S::OnlineOr f(n);
        S::OnlineMobius inv(n);
        S::OnlineZeta z(n);
        vector<int> a(n), b(n), ans(n);
        for (int i = 0; i < n; ++i) {
            a[i] = pick(9) - 4;
            b[i] = pick(9) - 4;
        }
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if ((i | j) < n)
                    ans[i | j] += a[i] * b[j];
        for (int i = 0; i < n; ++i) {
            int val = 0;
            for (int j = 0; j <= i; ++j)
                if ((i & j) == j)
                    val += a[j];
            assert(z.push(a[i]) == val && inv.push(val) == a[i] && f.push(a[i], b[i]) == ans[i]);
        }
    }
}
void function_ranges() {
    using B = cp::BitwiseMonoid<unsigned>;
    using D = cp::AddDivideMonoid<>;
    using G = cp::DihedralMonoid<7>;
    for (int it = 0; it < 500; ++it) {
        int x = pick(201) - 100;
        unsigned u = pick(256);
        auto bits = B::e();
        auto div = D::e();
        auto g = G::e();
        int y = x, r = pick(7), v = r;
        unsigned w = u;
        for (int j = 0; j < 8; ++j) {
            unsigned mask = pick(256);
            auto a = j % 3 == 0 ? B::bit_and(mask) : j % 3 == 1 ? B::bit_or(mask) : B::bit_xor(mask);
            bits = B::op(bits, a);
            w = a(w);
            D::S d{pick(19) - 9, pick(6) + 1};
            div = D::op(div, d);
            y = int(floor(double(y + d.add) / d.div));
            G::S h{pick(7), bool(pick(2))};
            g = G::op(g, h);
            v = h(v);
            assert(bits(u) == w && div(x) == y && g(r) == v && G::inverse(g)(v) == r);
        }
    }
    for (int n = 1; n <= 12; ++n)
        for (int m = 1; m <= 8; ++m) {
            cp::DualSegTree2D<cp::SumMonoid<int>> t(n, m);
            vector a(n, vector<int>(m));
            for (int z = 0; z < 90; ++z) {
                int l = pick(n + 1), r = pick(n + 1), b = pick(m + 1), e = pick(m + 1);
                if (l > r)
                    swap(l, r);
                if (b > e)
                    swap(b, e);
                int d = pick(11) - 5;
                t.apply(l, r, b, e, d);
                for (int i = l; i < r; ++i)
                    for (int j = b; j < e; ++j)
                        a[i][j] += d;
                int x = pick(n), y = pick(m);
                assert(t.get(x, y) == a[x][y]);
            }
        }
}
void tournaments() {
    for (int n = 1; n <= 5; ++n)
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            cp::Tournament g(n);
            vector a(n, vector<int>(n));
            int k = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j) {
                    int u = i, v = j;
                    if (mask >> k++ & 1)
                        swap(u, v);
                    a[u][v] = 1;
                    g.add(u, v);
                }
            auto p = g.path();
            for (int i = 1; i < n; ++i)
                assert(a[p[i - 1]][p[i]]);
            auto [x, y, z] = g.triangle();
            if (x >= 0)
                assert(a[x][y] && a[y][z] && a[z][x]);
            for (int h = 0; h < n; ++h)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        a[i][j] |= a[i][h] & a[h][j];
            auto c = g.components();
            bool cycle = false;
            for (int i = 0; i < n; ++i) {
                cycle |= a[i][i];
                for (int j = 0; j < n; ++j)
                    if (i != j)
                        assert(bool(a[i][j]) == (c[i] <= c[j]));
            }
            assert((x >= 0) == cycle);
        }
}
void nearest_sources() {
    for (int it = 0; it < 300; ++it) {
        int n = 1 + pick(12);
        cp::ShortestPath<long long, 10000> g(n);
        vector a(n, vector<int>(n, 10000));
        for (int i = 0; i < n; ++i) {
            a[i][i] = 0;
            for (int j = 0; j < n; ++j)
                if (pick(4) == 0) {
                    int w = pick(6);
                    g.arc(i, j, w);
                    a[i][j] = min(a[i][j], w);
                }
        }
        for (int h = 0; h < n; ++h)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    a[i][j] = min(a[i][j], a[i][h] + a[h][j]);
        vector<tuple<int, long long, int>> src;
        for (int k = pick(18); k > 0; --k)
            src.emplace_back(pick(n), pick(4), pick(5));
        auto r = g.nearest_two(src);
        for (int i = 0; i < n; ++i) {
            vector<pair<long long, int>> best(5, {10000, -1});
            for (auto [s, d, c] : src)
                best[c] = min(best[c], pair{a[s][i] + d, c});
            ranges::sort(best);
            assert(best[0] == r[i][0] && best[1] == r[i][1]);
        }
    }
}
// 用离散单位格覆盖核对每次插入、共用下界和一般长方体。
void box_unions() {
    for (int it = 0; it < 180; ++it) {
        cp::IncrementalRectangleUnion<> s;
        cp::CuboidUnion<> boxes;
        set<pair<int, int>> area;
        set<tuple<int, int, int>> volume;
        assert(s.area() == 0 && boxes.solve() == 0);
        for (int i = 0; i < 20; ++i) {
            int x = pick(9), y = pick(9), z = pick(9);
            for (int a = 0; a < x; ++a)
                for (int b = 0; b < y; ++b)
                    area.emplace(a, b);
            assert(s.insert(x, y) == int(area.size()));
            int u = it % 2 ? pick(9) : 0, v = it % 2 ? pick(9) : 0, w = it % 2 ? pick(9) : 0;
            if (u > x)
                swap(u, x);
            if (v > y)
                swap(v, y);
            if (w > z)
                swap(w, z);
            boxes.add(u - 3, x - 3, v - 4, y - 4, w - 2, z - 2);
            for (int a = u; a < x; ++a)
                for (int b = v; b < y; ++b)
                    for (int c = w; c < z; ++c)
                        volume.emplace(a, b, c);
            if (i % 5 == 4)
                assert(boxes.solve() == int(volume.size()));
        }
    }
}
int main() {
    box_unions();
    permutation_roots();
    online_subsets();
    function_ranges();
    tournaments();
    nearest_sources();
    strings();
    structures();
    trees();
    matching();
    graphs();
    algebra();
    planes();
    utilities();
    cout << "变体对拍通过\n";
}
