// 与逐项展开、全排列和离散网格对拍。
#include <bits/stdc++.h>
#include "comb/young.hpp"
#include "number/linear_residue.hpp"
#include "ds/rectangle_union.hpp"
#include "geometry/rectangle_union.hpp"
#include "number/redundant_binary.hpp"
#include "number/floor_product.hpp"
#include "number/egz.hpp"
#include "number/farey_index.hpp"
#include "graph/walk_series.hpp"
#include "graph/interval_cycle_cost.hpp"
#include "misc/beam_extremum.hpp"
#include "geometry/integer_support.hpp"
#include "graph/flow/lengthen_shortest_path.hpp"
using namespace std;
using namespace cp;
mt19937 gen(719);
int rnd(int n) {
    return gen() % n;
}
void number_tests() {
    for (int it = 0; it < 6000; ++it) {
        int n = rnd(23), a = rnd(60), b = rnd(50), m = 1 + rnd(60);
        string ans(b / m, 'y');
        for (int i = 1; i <= n; ++i) {
            ans.append((i * a + b) / m - ((i - 1) * a + b) / m, 'y');
            ans += 'x';
        }
        assert(floor_product<SumMonoid<string>>(n, a, b, m, "x", "y") == ans);
        for (bool mx : {false, true}) {
            vector<int> w, v;
            for (auto [p, d, k] : LinearResidue(a, b, m).records(mx))
                for (int j = 0; j < k; ++j)
                    w.push_back(p + j * d);
            int best = mx ? -1 : m;
            for (int i = 0; i < m; ++i) {
                int x = (a * i + b) % m;
                if (mx ? x > best : x < best) {
                    v.push_back(i);
                    best = x;
                }
            }
            assert(v == w);
        }
    }
    for (int n = 1; n <= 60; ++n) {
        FareyIndex f(n);
        vector<pair<int, int>> v;
        for (int j = 1; j <= n; ++j)
            for (int i = 0; i < j; ++i)
                if (gcd(i, j) == 1)
                    v.emplace_back(i, j);
        sort(v.begin(), v.end(), [](auto x, auto y) { return x.first * y.second < y.first * x.second; });
        assert(f.count(1, 1) == v.size());
        for (int i = 0; i < int(v.size()); ++i) {
            auto [a, b] = v[i];
            assert(f.kth(i) == v[i] && f.count(2 * a, 2 * b) == i);
        }
        assert(f.kth(v.size()).first == -1);
    }
    for (int n = 1; n <= 160; ++n)
        for (int it = 0; it < 8; ++it) {
            vector<long long> a(2 * n - 1);
            for (auto &x : a)
                x = rnd(10000) - 5000;
            auto v = egz(a);
            assert(v.size() == n && set<int>(v.begin(), v.end()).size() == n);
            long long s = 0;
            for (int i : v)
                s += a.at(i);
            assert(s % n == 0);
        }
    RedundantBinary b;
    long long cur = 0;
    for (int i = 0; i < 10000; ++i) {
        int k = rnd(36), v = rnd(41) - 20;
        b.add(k, v);
        cur += v * (1LL << k);
        assert(b.sign() == (cur > 0) - (cur < 0));
        for (int j = 0; j < 63; ++j)
            assert(b.bit(j) == ((cur >> j) & 1));
    }
}
void diagrams() {
    map<vector<int>, int> cnt{{{}, 1}};
    for (int size = 0; size <= 12; size += 2) {
        map<vector<int>, int> next;
        for (auto [a, v] : cnt) {
            assert(YoungDiagram<>(a).domino_tableaux() == v);
            for (int i = 0; i <= int(a.size()); ++i)
                for (int h = 1; h <= 2; ++h) {
                    vector<int> b = a;
                    b.resize(max(int(a.size()), i + h));
                    if (h == 2 && b[i] != b[i + 1])
                        continue;
                    for (int j = 0; j < h; ++j)
                        b[i + j] += 2 / h;
                    if (is_sorted(b.rbegin(), b.rend()))
                        next[b] += v;
                }
        }
        cnt.swap(next);
    }
}
void network() {
    for (int it = 0; it < 500; ++it) {
        int n = 2 + rnd(5), m = rnd(12), L = rnd(6);
        LengthenShortestPath g(n);
        vector<array<int, 4>> e;
        for (int i = 0; i < m; ++i) {
            int u = rnd(n), v = rnd(n), w = rnd(5), p = rnd(6);
            if (u == v)
                continue;
            g.add(u, v, w, p);
            e.push_back({u, v, w, p});
        }
        auto [value, len] = g.solve(0, n - 1, L);
        int cost = 0;
        vector<int> d(n, 100000);
        d[0] = 0;
        for (int i = 0; i < int(e.size()); ++i) {
            auto [u, v, w, p] = e[i];
            assert(len[i] >= w);
            cost += (len[i] - w) * p;
        }
        assert(value == cost);
        for (int j = 1; j < n; ++j)
            for (int i = 0; i < int(e.size()); ++i) {
                auto [u, v, w, p] = e[i];
                d[v] = min(d[v], int(d[u] + len[i]));
            }
        assert(d.back() >= L);
        int best = INT_MAX;
        d[0] = 0;
        d.back() = L;
        auto dfs = [&](auto &&self, int i) -> void {
            if (i == n - 1) {
                int s = 0;
                for (auto [u, v, w, p] : e)
                    s += p * max(0, d[v] - d[u] - w);
                best = min(best, s);
                return;
            }
            for (d[i] = 0; d[i] <= L; ++d[i])
                self(self, i + 1);
        };
        dfs(dfs, 1);
        assert(value == best);
    }
    for (int it = 0; it < 100; ++it) {
        int n = 1 + rnd(8);
        vector<pair<long long, long long>> a(n);
        for (auto &[l, r] : a) {
            l = rnd(20);
            r = rnd(20);
        }
        long long ans = LLONG_MAX;
        auto result = interval_cycle_cost(a);
        sort(a.begin() + 1, a.end());
        do {
            long long v = 0;
            for (int i = 0; i < n; ++i)
                v += abs(a[i].second - a[(i + 1) % n].first);
            ans = min(ans, v);
        } while (next_permutation(a.begin() + 1, a.end()));
        assert(ans == result);
        WalkSeries<> g(n);
        for (int i = 0; i < n * 2; ++i)
            g.add(rnd(n), rnd(n), rnd(5));
        auto [p, q] = g.solve(0, n - 1);
        vector<mint> b(n);
        b[0] = 1;
        for (int i = 0; i < 32; ++i) {
            assert(Recurrence<>::coeff(p, q, i) == b.back());
            vector<mint> c(n);
            for (auto [u, v, w] : g.edges)
                c[v] += w * b[u];
            b.swap(c);
        }
    }
}
void geometry_tests() {
    for (int it = 0; it < 500; ++it) {
        vector<geo::IPoint> p;
        for (int j = 0; j < 15; ++j)
            p.push_back({rnd(15) - 7, rnd(17) - 8});
        auto h = geo::lower_integer_hull(p);
        for (int i = 1; i < int(h.size()); ++i) {
            auto u = h[i - 1], v = h[i];
            assert(u.x < v.x && (v.y - u.y) % (v.x - u.x) == 0);
            for (long long x = u.x; x <= v.x; ++x) {
                long long best = LLONG_MIN;
                for (int k = -25; k <= 25; ++k) {
                    long long y = LLONG_MAX;
                    for (auto z : p)
                        y = min(y, z.y + k * (x - z.x));
                    best = max(best, y);
                }
                assert(best == u.y + (v.y - u.y) / (v.x - u.x) * (x - u.x));
            }
        }
        for (auto &v : h)
            v.x += 10;
        auto w = geo::min_slope_sum(h, h);
        for (auto a : h)
            for (auto b : h)
                assert(w.y * (a.x + b.x) <= w.x * (a.y + b.y));
        AreaOfUnionOfRectangles<long long> s;
        vector<geo::Box<long long>> a;
        set<pair<int, int>> cells;
        int n = rnd(12);
        while (n--) {
            int l = rnd(12) - 6, r = l + rnd(6) + 1, b = rnd(12) - 6, t = b + rnd(6) + 1;
            s.add_rectangle(l, r, b, t);
            a.push_back({l, b, r, t});
            for (int x = l; x < r; ++x)
                for (int y = b; y < t; ++y)
                    cells.emplace(x, y);
        }
        assert(s.solve() == cells.size() && geo::rectangle_union(a).area == cells.size());
    }
}
int main() {
    number_tests();
    diagrams();
    network();
    geometry_tests();
    cout << "数列、路径与几何对拍通过\n";
}
