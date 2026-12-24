#include "dp/unimodal.hpp"
#include "ds/actions.hpp"
#include "ds/lazy_segtree.hpp"
#include "ds/monoid.hpp"
#include "ds/prefix_sums.hpp"
#include "graph/structure/four_cycles.hpp"
#include "number/lattice_count.hpp"
#include "string/suffix_array.hpp"
#include "string/trie_failure.hpp"
#include "string/z_function.hpp"
#include <bits/stdc++.h>

using namespace std;
mt19937 gen(712345);
int rnd(int n) {
    return gen() % n;
}
void check_strings() {
    for (int n = 0; n <= 10; ++n)
        for (int mask = 0; mask < (1 << n); ++mask) {
            string s;
            for (int i = 0; i < n; ++i)
                s += 'a' + (mask >> i & 1);
            cp::SuffixArray sa(s);
            int k = rnd(n + 1);
            auto ranks = sa.substring_ranks(k);
            vector<string> words;
            vector<int> periods;
            for (int l = 0; l <= n; ++l) {
                if (l && s.substr(l) == s.substr(0, n - l))
                    periods.push_back(l);
                for (int r = l; r <= n; ++r) {
                    int d = 1;
                    while (d < r - l && s.substr(l, d) != s.substr(r - d, d))
                        ++d;
                    assert(sa.shortest_border(l, r) == min(r - l, d));
                    if (r > l && r - l <= k)
                        words.push_back(s.substr(l, r - l));
                }
            }
            assert(cp::periods(s) == periods);
            erase_if(periods, [&](int d) { return n % d; });
            assert(cp::periods(s, true) == periods);
            ranges::sort(words);
            words.erase(unique(words.begin(), words.end()), words.end());
            for (int i = 0; i < n; ++i)
                for (int d = 1; d <= k && i + d <= n; ++d)
                    assert(ranks[i][d] == ranges::lower_bound(words, s.substr(i, d)) - words.begin());
            string t(s.rbegin(), s.rend());
            cp::StringCompare c({s, t, ""});
            auto table = cp::all_pairs_lcp(s, t);
            for (int i = 0; i <= n; ++i)
                for (int j = 0; j <= n; ++j) {
                    int len = 0;
                    while (i + len < n && j + len < n && s[i + len] == t[j + len])
                        ++len;
                    if (i < n && j < n)
                        assert(table[i][j] == len);
                    assert(c.lcp({0, i, n}, {1, j, n}) == len);
                    string a = s.substr(i) + t.substr(0, j), b = t.substr(j) + s.substr(0, i);
                    assert(c.compare_concat({{0, i, n}, c.whole(2), {1, 0, j}},
                                            {{1, j, n}, {0, 0, i}}) == (a > b) - (a < b));
                }
        }
    cp::PeriodicTail<long long> a({3, 5, 8, 10, 13}, true), b({8, 2, 3, 2, 3});
    assert(a[1000000] == 2500003 && b[1000000] == 3);
    for (int it = 0; it < 300; ++it) {
        vector<vector<pair<int, int>>> g(1);
        vector<string> key{""};
        for (int j = 0; j < 100; ++j) {
            int u = rnd(g.size()), c = rnd(6);
            string s = key[u] + char(c);
            if (ranges::find(key, s) != key.end())
                continue;
            g[u].emplace_back(g.size(), 1000000 * c - 7);
            g.emplace_back();
            key.push_back(s);
        }
        auto fail = cp::trie_failure(g);
        assert(fail[0] == -1);
        for (int i = 1; i < int(g.size()); ++i) {
            int best = 0;
            for (int j = 1; j < int(g.size()); ++j)
                if (i != j && key[i].ends_with(key[j]) && key[j].size() > key[best].size())
                    best = j;
            assert(fail[i] == best);
        }
    }
}
struct Join {
    using S = string;
    static S e() { return {}; }
    static S op(S a, S b) { return a + b; }
};
void check_ranges() {
    using A = cp::RangeStatsAction<>;
    using M = cp::TopTwoMonoid<int>;
    assert((cp::all_except<Join>({"a", "b", "c"}) == vector<string>{"bc", "ac", "ab"}));
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rnd(30);
        vector<long long> a(n);
        auto st = cp::make_lazy_segtree<A>(a);
        for (int it = 0; it < 100; ++it) {
            int l = rnd(n), r = l + 1 + rnd(n - l);
            A::F f{rnd(3) - 1, rnd(9) - 4};
            st.apply(l, r, f);
            for (int i = l; i < r; ++i)
                a[i] = a[i] * f.a + f.b;
            l = rnd(n);
            r = l + 1 + rnd(n - l);
            auto s = st.prod(l, r);
            auto first = a.begin() + l, last = a.begin() + r;
            assert(s.sum == accumulate(first, last, 0LL) && s.sum == cp::PrefixSum<>(a).sum(l, r));
            assert(s.lo == *min_element(first, last) && s.argmin == min_element(first, last) - first);
            assert(s.hi == *max_element(first, last) && s.argmax == max_element(first, last) - first);
        }
        vector<vector<int>> v(n, vector<int>(n));
        M::S m = M::e();
        vector<pair<int, int>> items;
        for (auto &row : v) {
            auto z = M::e();
            for (int &x : row) {
                x = rnd(10);
                int k = rnd(6);
                items.emplace_back(x, k);
                z = M::op(z, M::leaf(x, k));
            }
            m = M::op(m, z);
        }
        ranges::stable_sort(items, {}, &pair<int, int>::first);
        set<int> keys;
        int i = 0;
        for (auto x : items)
            if (keys.insert(x.second).second && i < 2) {
                assert(m.best[i] == x);
                ++i;
            }
        assert(m.size == i);
        cp::PrefixSum2D<> p(v);
        for (int j = 0; j < 50; ++j) {
            int u = rnd(n + 1), d = u + rnd(n + 1 - u), l = rnd(n + 1), r = l + rnd(n + 1 - l);
            int total = 0;
            for (int x = u; x < d; ++x)
                for (int y = l; y < r; ++y)
                    total += v[x][y];
            assert(p.sum(u, d, l, r) == total);
        }
    }
}
void check_graph() {
    for (int mask = 0; mask < (1 << 15); ++mask) {
        cp::FourCycles g(6);
        int bits[6] = {}, id = 0;
        for (int i = 0; i < 6; ++i)
            for (int j = 0; j < i; ++j)
                if (mask >> id++ & 1) {
                    g.add(i, j);
                    bits[i] |= 1 << j;
                    bits[j] |= 1 << i;
                }
        int count = 0;
        for (unsigned s = 0; s < 64; ++s)
            if (popcount(s) == 4) {
                bool ok = true;
                for (int i = 0; i < 6; ++i)
                    if (s >> i & 1)
                        ok &= popcount(s & bits[i]) == 3;
                count += ok;
            }
        assert(count == g.count_k4());
    }
}
void check_lattice() {
    assert(cp::lattice_count({{1, 1, 0}, {-1, -1, 0}}) == 0);
    assert(cp::lattice_count({{-1, 0, 0}, {0, -1, 0}, {1, 1, 1000000000}}) == 500000001500000001LL);
    for (int t = 0; t < 5000; ++t) {
        vector<tuple<long long, long long, long long>> h{{1, 0, 8}, {-1, 0, 8}, {0, 1, 8}, {0, -1, 8}};
        for (int j = rnd(15); j > 0; --j)
            h.emplace_back(rnd(13) - 6, rnd(13) - 6, rnd(51) - 15);
        int count = 0;
        for (int x = -8; x <= 8; ++x)
            for (int y = -8; y <= 8; ++y) {
                bool ok = true;
                for (auto [a, b, c] : h)
                    ok &= a * x + b * y <= c;
                count += ok;
            }
        assert(cp::lattice_count(h) == count);
    }
}
int main() {
    for (int i = -100; i <= 100; ++i) {
        int calls = 0;
        auto [x, y] = cp::golden_search(-50., 50., [&](double t) {
            ++calls;
            return (t - i) * (t - i);
        });
        assert(calls == 66 && abs(x - clamp(i, -50, 50)) < 1e-5 && y == (x - i) * (x - i));
    }
    check_strings();
    check_ranges();
    check_graph();
    check_lattice();
}
