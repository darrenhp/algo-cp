// 小规模穷举和固定种子对拍，验证跨专题接口与边界。
#include <bits/stdc++.h>
#include "comb/series.hpp"
#include "comb/young.hpp"
#include "ds/monoid.hpp"
#include "ds/extra/dual_unionfind.hpp"
#include "ds/extra/monotone_repair.hpp"
#include "ds/extra/greedy_subtract.hpp"
#include "ds/extra/sorted_kth.hpp"
#include "graph/implicit_order.hpp"
#include "graph/interval_components.hpp"
#include "graph/even_cycle.hpp"
#include "graph/grid_hamiltonian.hpp"
#include "graph/cycle_vertices.hpp"
#include "string/extra/prefix_suffix.hpp"
#include "string/extra/prefix_substring_lcs.hpp"
#include "string/extra/unbordered.hpp"
#include "comb/extra/fibonacci.hpp"
#include "comb/extra/karatsuba.hpp"
#include "graph/required_path.hpp"
#include "misc/knight_distance.hpp"
#include "misc/magic_square.hpp"
#include "misc/manhattan_path.hpp"
#include "misc/coin_counterexample.hpp"
#include "misc/enumerate_multisets.hpp"
#include "misc/sliding_puzzle.hpp"
#include "comb/extra/composed_roots.hpp"
#include "comb/extra/revert_2d.hpp"
using namespace std;
using namespace cp;
mt19937 gen(42);
int rnd(int n) {
    return gen() % n;
}
void structures() {
    for (int rep = 0; rep < 40; ++rep) {
        int n = 1 + rnd(20);
        DualUnionFind<SumMonoid<string>> uf(n);
        vector<int> g(n);
        iota(g.begin(), g.end(), 0);
        vector<string> w(n);
        vector<long long> a(n), b(n);
        MonotoneRepair<> inc(a);
        MonotoneRepair<long long, false> dec(a);
        using Tree = GreedySubtract<SumMonoid<string>>;
        vector<Tree::Item> items(n, {1, 0, "x"});
        Tree t(items);
        for (int step = 0; step < 200; ++step) {
            int i = rnd(n), j = rnd(n);
            string ch(1, 'a' + rnd(26));
            if (rnd(4)) {
                uf.apply(i, ch);
                for (int k = 0; k < n; ++k)
                    if (g[k] == g[i])
                        w[k] += ch;
            } else {
                uf.unite(i, j);
                int old = g[i];
                for (int &v : g)
                    if (v == old)
                        v = g[j];
            }
            assert(uf.get(j) == w[j]);
            int l = rnd(n + 1), r = rnd(n + 1);
            if (l > r)
                swap(l, r);
            if (rnd(2)) {
                int x = rnd(31) - 15;
                inc.add(l, r, x);
                dec.add(l, r, x);
                for (int k = l; k < r; ++k)
                    a[k] += x, b[k] += x;
            } else {
                inc.repair(l, r);
                dec.repair(l, r);
                for (int k = l + 1; k < r; ++k)
                    a[k] = max(a[k], a[k - 1]), b[k] = min(b[k], b[k - 1]);
            }
            for (int k = 0; k < n; ++k)
                assert(inc.get(k) == a[k] && dec.get(k) == b[k]);
            t.set(i, items[i] = {1 + rnd(20), rnd(6), ch});
            int rem = rnd(100);
            auto q = t.buy(l, r, rem);
            string s;
            for (int k = l; k < r; ++k)
                for (int c = 0; c < items[k].count && rem >= items[k].price; ++c) {
                    rem -= items[k].price;
                    s += items[k].value;
                }
            assert(q.value == s && q.count == int(s.size()) && q.left == rem);
        }
    }
    for (int rep = 0; rep < 100; ++rep) {
        vector<vector<int>> a(1 + rnd(12));
        vector<pair<int, int>> all;
        for (int i = 0; i < int(a.size()); ++i) {
            a[i].resize(rnd(12));
            for (int &v : a[i]) {
                v = rnd(20) - 10;
                all.emplace_back(v, i);
            }
            ranges::sort(a[i]);
        }
        ranges::sort(all);
        vector<int> cnt(a.size());
        for (int i = 0; i < int(all.size()); ++i) {
            ++cnt[all[i].second];
            auto [x, take] = sorted_kth(a, i);
            assert(x == all[i].first && cnt == take);
        }
    }
}
void strings_check() {
    for (int n = 0; n <= 10; ++n) {
        int count = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            string s;
            for (int i = 0; i < n; ++i)
                s += char('a' + (mask >> i & 1));
            auto [lo, hi] = prefix_suffix_lengths(s);
            for (int i = 1; i <= n; ++i) {
                string a = s.substr(0, i), b = a;
                for (int j = 1; j < i; ++j) {
                    a = min(a, s.substr(j, i - j));
                    b = max(b, s.substr(j, i - j));
                }
                assert(lo[i] == int(a.size()) && hi[i] == int(b.size()));
            }
            bool border = false;
            vector<int> nd;
            for (int i = 1; i <= n; ++i) {
                auto a = s.substr(n - i);
                border |= i < n && s.starts_with(a);
                bool ok = true;
                for (int j = 0; j < n; ++j) {
                    auto b = s.substr(j);
                    if (b < a && !a.starts_with(b))
                        ok = false;
                }
                if (ok)
                    nd.push_back(i);
            }
            assert(nd == non_dominated_suffixes(s));
            count += !border;
        }
        assert(count == unbordered_counts(n, 2)[n]);
    }
    for (int it = 0; it < 130; ++it) {
        int n = rnd(12), m = rnd(14);
        string a(n, 'a'), b(m, 'a');
        for (auto &c : a)
            c += rnd(4);
        for (auto &c : b)
            c += rnd(4);
        PrefixSubstringLCS q(a, b);
        for (int l = 0; l <= m; ++l) {
            vector d(n + 1, vector<int>(m + 1));
            for (int i = 0; i <= n; ++i)
                for (int j = l; j <= m; ++j) {
                    if (i && j > l)
                        d[i][j] =
                            a[i - 1] == b[j - 1] ? 1 + d[i - 1][j - 1] : max(d[i - 1][j], d[i][j - 1]);
                    assert(q.query(i, l, j) == d[i][j]);
                }
        }
    }
}
void graph_check() {
    for (int h = 1; h <= 14; ++h)
        for (int w = 1; w <= 14; ++w)
            for (int i = 0; i < h; ++i)
                for (int j = 0; j < w; ++j) {
                    auto a = grid_hamiltonian(h, w, i, j);
                    bool ok = h == 1 || w == 1 ? (i + j == 0 || i + j == h + w - 2)
                                               : !(w * h % 2 && (i + j) % 2);
                    assert(!a.empty() == ok);
                    if (!ok)
                        continue;
                    assert(int(a.size()) == h * w && a.front() == pair(i, j) &&
                           set(a.begin(), a.end()).size() == a.size());
                    auto [x, y] = a.front();
                    for (auto [u, v] : a) {
                        assert(0 <= u && u < h && 0 <= v && v < w && abs(x - u) + abs(y - v) <= 1);
                        x = u;
                        y = v;
                    }
                    if (h > 1 && w > 1 && h * w % 2 == 0)
                        assert(abs(x - i) + abs(y - j) == 1);
                }
    for (int n = 1; n <= 6; ++n)
        for (int mask = 0; mask < 1 << (n * (n - 1) / 2); ++mask) {
            vector<pair<int, int>> e;
            vector<vector<int>> g(n);
            int k = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j)
                    if (mask >> k++ & 1)
                        e.emplace_back(i, j), g[i].push_back(j), g[j].push_back(i);
            auto [v, es] = even_cycle(n, e);
            auto dfs = [&](auto &&self, int s, int u, unsigned seen) -> bool {
                for (int x : g[u]) {
                    if (x == s && popcount(seen) >= 4 && popcount(seen) % 2 == 0)
                        return true;
                    if (x > s && !(seen >> x & 1) && self(self, s, x, seen | (1u << x)))
                        return true;
                }
                return false;
            };
            bool ok = false;
            for (int i = 0; i < n; ++i)
                ok |= dfs(dfs, i, i, 1u << i);
            assert(ok == !es.empty());
            if (ok) {
                assert(es.size() % 2 == 0 && v.size() == es.size() + 1 && v.front() == v.back() &&
                       set(v.begin(), v.end()).size() == es.size());
                for (int i = 0; i < int(es.size()); ++i)
                    assert(minmax(v[i], v[i + 1]) == minmax(e[es[i]].first, e[es[i]].second));
            }
        }
}
void math_check() {
    mint a = 0, b = 1;
    for (int i = 0; i <= 2000; ++i) {
        assert(fibonacci_pair<mint>(i) == pair(a, b) && lucas_number<mint>(i) == 2 * b - a);
        mint c = a + b;
        a = b;
        b = c;
    }
    for (int it = 0; it < 200; ++it) {
        vector<int> x(rnd(160)), y(rnd(130));
        for (int &v : x)
            v = rnd(10);
        for (int &v : y)
            v = rnd(12);
        using Y = YoungDiagram<>;
        auto [p, q] = Y::rsk(x);
        assert(Y::inverse_rsk(p, q) == x);
        vector<int> z(x.empty() || y.empty() ? 0 : x.size() + y.size() - 1);
        for (size_t i = 0; i < x.size(); ++i)
            for (size_t j = 0; j < y.size(); ++j)
                z[i + j] += x[i] * y[j];
        assert(z == karatsuba(x, y));
    }
}
void puzzles() {
    using Board = vector<vector<int>>;
    auto check = [](Board a, Board b, bool ok) {
        auto p = sliding_puzzle(a, b);
        assert(!p.empty() == ok);
        for (int i = 0; i < int(p.size()); ++i) {
            auto [x, y] = p[i];
            if (i) {
                auto [r, c] = p[i - 1];
                assert(abs(x - r) + abs(y - c) == 1);
                swap(a[x][y], a[r][c]);
            }
            assert(a[x][y] == -1);
        }
        if (ok)
            assert(a == b);
    };
    for (int dup = 0; dup < 2; dup++) {
        Board b{{-1, 0, 1}, {2, 3, 4 - dup}};
        set<Board> seen{b};
        queue<Board> q;
        q.push(b);
        while (!q.empty()) {
            auto a = q.front();
            q.pop();
            for (int i = 0; i < 6; i++)
                if (a[i / 3][i % 3] == -1)
                    for (int j = 0; j < 6; j++)
                        if (abs(i / 3 - j / 3) + abs(i % 3 - j % 3) == 1) {
                            auto c = a;
                            swap(c[i / 3][i % 3], c[j / 3][j % 3]);
                            if (seen.insert(c).second)
                                q.push(c);
                        }
        }
        vector<int> v{-1, 0, 1, 2, 3, 4 - dup};
        do {
            Board a{{v[0], v[1], v[2]}, {v[3], v[4], v[5]}};
            check(a, b, seen.contains(a));
        } while (next_permutation(v.begin(), v.end()));
    }
    for (int h = 1; h <= 4; ++h)
        for (int w = 1; w <= 4; ++w)
            for (int it = 0; it < 12; ++it) {
                Board a(h, vector<int>(w));
                int x = rnd(h), y = rnd(w);
                for (int i = 0; i < h * w; ++i)
                    a[i / w][i % w] = i;
                a[x][y] = -1;
                auto b = a;
                for (int j = 0; j < 230; ++j) {
                    int r = x, c = y;
                    (rnd(2) ? r : c) += rnd(2) ? 1 : -1;
                    if (r >= 0 && r < h && c >= 0 && c < w) {
                        swap(a[x][y], a[r][c]);
                        x = r;
                        y = c;
                    }
                }
                check(a, b, true);
            }
}
void constructs() {
    for (int n = 1; n <= 35; ++n) {
        auto a = magic_square(n);
        if (n == 2) {
            assert(a.empty());
            continue;
        }
        set<int> s;
        int target = n * (n * n + 1) / 2, u = 0, v = 0;
        for (int i = 0; i < n; ++i) {
            int x = 0, y = 0;
            u += a[i][i];
            v += a[i][n - 1 - i];
            for (int j = 0; j < n; ++j) {
                x += a[i][j];
                y += a[j][i];
                s.insert(a[i][j]);
            }
            assert(x == target && y == x);
        }
        assert(u == target && v == u && int(s.size()) == n * n && *s.begin() == 1 &&
               *s.rbegin() == n * n);
    }
    map<pair<int, int>, int> d;
    queue<pair<int, int>> q;
    q.emplace(0, 0);
    d[{0, 0}] = 0;
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        int k = d[{x, y}];
        assert(knight_distance(x, y) == k);
        if (k == 12)
            continue;
        for (int i = -2; i <= 2; ++i)
            for (int j = -2; j <= 2; ++j)
                if (i * i + j * j == 5 && d.emplace(pair(x + i, y + j), k + 1).second)
                    q.emplace(x + i, y + j);
    }
    for (int it = 0; it < 1500; ++it) {
        vector<long long> a(rnd(10) + 1);
        for (auto &x : a)
            x = 1 + rnd(30);
        a[0] = 1;
        auto ans = coin_counterexample(a);
        sort(a.rbegin(), a.rend());
        int best = -1, dp[61] = {};
        for (int i = 1; i <= 60; ++i) {
            int cnt = 0, r = i;
            dp[i] = i;
            for (auto x : a) {
                cnt += r / x;
                r %= x;
                if (x <= i)
                    dp[i] = min(dp[i], dp[i - x] + 1);
            }
            if (cnt > dp[i]) {
                best = i;
                break;
            }
        }
        assert(ans == best);
        using P = pair<long long, long long>;
        P s = {rnd(30) - 15, rnd(30) - 15}, t = {rnd(30) - 15, rnd(30) - 15};
        auto dis = [](P a, P b) { return abs(a.first - b.first) + abs(a.second - b.second); };
        vector<long long> steps(rnd(10));
        long long sum = 0, mx = 0;
        for (auto &x : steps) {
            x = rnd(12);
            sum += x;
            mx = max(mx, x);
        }
        auto p = manhattan_path(s, t, steps);
        auto z = dis(s, t);
        assert(!p.empty() == (z <= sum && z >= 2 * mx - sum && (sum - z) % 2 == 0));
        if (p.empty())
            continue;
        assert(p.front() == s && p.back() == t && p.size() == steps.size() + 1);
        for (int i = 0; i < int(steps.size()); ++i)
            assert(dis(p[i], p[i + 1]) == steps[i]);
    }
}
void directed() {
    for (int rep = 0; rep < 500; ++rep) {
        int n = rnd(9) + 1;
        vector<pair<int, int>> e;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (rnd(5) == 0)
                    e.emplace_back(i, j);
        auto reach = [&](int skip) {
            vector a(n, vector<int>(n));
            for (auto [u, v] : e)
                if (u != skip && v != skip)
                    a[u][v] = 1;
            for (int k = 0; k < n; ++k)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        a[i][j] |= a[i][k] & a[k][j];
            return a;
        };
        auto cyclic = [&](int skip) {
            auto a = reach(skip);
            for (int i = 0; i < n; ++i)
                if (a[i][i])
                    return true;
            return false;
        };
        struct View {
            vector<vector<int>> a;
            vector<int> dead;
            void erase(int i) { dead[i] = 1; }
            int next(int i) {
                for (int j : a[i])
                    if (!dead[j])
                        return j;
                return -1;
            }
        };
        auto make = [&](bool rev) {
            View g{vector<vector<int>>(n), vector<int>(n)};
            for (auto [u, v] : e)
                g.a[rev ? v : u].push_back(rev ? u : v);
            return g;
        };
        auto a = reach(-1);
        auto id = implicit_scc(n, make);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                assert((id[i] == id[j]) == (i == j || (a[i][j] && a[j][i])));
        vector<int> ans;
        if (cyclic(-1)) {
            for (int i = 0; i < n; ++i)
                if (!cyclic(i))
                    ans.push_back(i);
        } else {
            auto o = implicit_toposort(n, make);
            for (auto [u, v] : e)
                assert(ranges::find(o, u) < ranges::find(o, v));
        }
        assert(cycle_vertices(n, e) == ans);
    }
}
void poly_check() {
    using F = FPS<>;
    for (int rep = 0; rep < 100; ++rep) {
        F a{2}, b{3}, s{1}, p{1};
        vector<int> x(rnd(13)), y(rnd(13));
        for (int &v : x) {
            v = rnd(11) - 5;
            a *= F{-v, 1};
        }
        for (int &v : y) {
            v = rnd(11) - 5;
            b *= F{-v, 1};
        }
        for (int u : x)
            for (int v : y) {
                s *= F{-u - v, 1};
                p *= F{-u * v, 1};
            }
        a.resize(a.size() + 2);
        assert(composed_sum(a, b) == s && composed_product(a, b) == p);
    }
    // 按 x 次数做 Horner 回代，检查 F(G(x,y),y)。
    for (int n = 2; n < 16; ++n) {
        vector f(n, vector<mint>(n));
        f[1][0] = 3;
        for (int i = 2; i < n; ++i)
            for (int j = 0; j <= i; ++j)
                f[i][j] = rnd(7);
        auto g = revert_2d(f);
        vector a(n, vector<mint>(n));
        for (int i = n - 1; i >= 0; --i) {
            auto b = a;
            for (int j = 0; j < n; ++j) {
                a[j].assign(n, 0);
                for (int k = 0; k < j; ++k)
                    for (int l = 0; l < n; ++l)
                        for (int r = 0; r + l < n; ++r)
                            a[j][l + r] += b[k][l] * g[j - k][r];
            }
            a[0] = f[i];
        }
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                assert(a[i][j] == (i == 1 && j == 0));
    }
    assert(Series<>::strong_digraphs(5) == F({0, 1, 1, 18, 1606, 565080}));
    assert(Series<>::bridgeless(5) == F({0, 1, 0, 1, 10, 253}));
}
void paths_check() {
    for (int it = 0; it < 400; ++it) {
        int n = rnd(8) + 1, s = rnd(n), t = rnd(n), need = 0;
        vector<int> w;
        vector<pair<int, int>> e;
        vector a(n, vector<int>(n));
        for (int i = 0; i < n; ++i) {
            if (rnd(3) == 0) {
                w.push_back(i);
                need |= 1 << i;
            }
            for (int j = 0; j < i; ++j)
                if (rnd(2)) {
                    a[i][j] = a[j][i] = 1;
                    e.emplace_back(i, j);
                }
        }
        int best = n + 2;
        auto dfs = [&](auto &&self, int v, int mask, int len) -> void {
            if (v == t && len > 1) {
                if ((mask & need) == need)
                    best = min(best, len);
                return;
            }
            for (int i = 0; i < n; ++i)
                if (a[v][i] && (!(mask >> i & 1) || (i == t && s == t && len >= 3)))
                    self(self, i, mask | 1 << i, len + 1);
        };
        dfs(dfs, s, 1 << s, 1);
        auto p = required_path(n, e, s, t, w);
        assert(p.empty() == (best == n + 2));
        if (p.empty())
            continue;
        assert(p.front() == s && p.back() == t && int(p.size()) == best);
        int seen = 0;
        for (int i = 0; i < best; ++i) {
            if (i)
                assert(a[p[i - 1]][p[i]]);
            seen |= 1 << p[i];
        }
        assert((seen & need) == need && popcount(unsigned(seen)) == best - (s == t));
    }
}
int main() {
    poly_check();
    paths_check();
    puzzles();
    constructs();
    directed();
    structures();
    strings_check();
    graph_check();
    math_check();
    cout << "目录补充对拍通过\n";
}
