#include "dependency_knapsack.hpp"
#include "deque_game.hpp"
#include "diameter_cuts.hpp"
#include "hu_tucker.hpp"
#include "independent_path.hpp"
#include "interval_merge.hpp"
#include "knapsack2d.hpp"
#include "ordered_matching.hpp"
#include "permanent.hpp"
#include "set_cover.hpp"
#include "value_knapsack.hpp"
#include <iostream>
#include <numeric>
#include <random>
using namespace std;
int main() {
    mt19937 gen(17656);
    auto rnd = [&](int n) { return int(gen() % n); };
    auto check = [](const vector<int> &a) {
        int n = a.size();
        vector<int> s(n + 1);
        partial_sum(a.begin(), a.end(), s.begin() + 1);
        vector<vector<int>> split;
        auto f = cp::interval_merge<int>(n, [&](int l, int, int r) { return s[r] - s[l]; }, &split);
        assert(cp::hu_tucker(a) == f);
        auto trace = [&](auto &self, int l, int r) -> int {
            if (r - l <= 1) return 0;
            int m = split[l][r];
            assert(l < m && m < r);
            return s[r] - s[l] + self(self, l, m) + self(self, m, r);
        };
        assert(trace(trace, 0, n) == f);
    };
    for (int n = 0; n <= 9; ++n) {
        vector<int> a(n);
        auto dfs = [&](auto &self, int i) -> void {
            if (i == n) return check(a);
            for (int x : {0, 1, 4}) a[i] = x, self(self, i + 1);
        };
        dfs(dfs, 0);
    }
    for (int rep = 0; rep < 600; ++rep) {
        vector<int> weights(rnd(44));
        for (auto &x : weights) x = rnd(10000);
        check(weights);
        int n = 1 + rnd(9), W = rnd(13), k = rnd(n + 1);
        vector<int> parent(n, -1), cost(n), v(n), b(n);
        vector<pair<int, int>> items, sets;
        cp::Knapsack2D<int> bag(W, W);
        int bits = rnd(6);
        for (int i = 0; i < n; ++i) {
            if (i) parent[i] = rnd(i);
            cost[i] = rnd(7);
            v[i] = rnd(14) - 4;
            b[i] = rnd(6);
            items.emplace_back(cost[i], max(v[i], 0));
            sets.emplace_back(rnd(1 << bits), cost[i]);
            bag.once(cost[i], b[i], v[i]);
        }
        int nonadj = 0, one = 0, two = 0, dependency = 0, cover = 1000000;
        for (int s = 0; s < (1 << n); ++s) {
            bool ok = true;
            int weight = 0, h = 0, x = 0, mask = 0;
            for (int j = 0; j < n; ++j)
                if (s >> j & 1) {
                    if (j && !(s >> parent[j] & 1)) ok = false;
                    weight += cost[j];
                    h += b[j];
                    x += v[j];
                    mask |= sets[j].first;
                }
            if (mask == (1 << bits) - 1) cover = min(cover, weight);
            if (!(s & (s << 1))) nonadj = max(nonadj, x);
            if (weight <= W) {
                one = max(one, x);
                if (h <= W) two = max(two, x);
                if (ok) dependency = max(dependency, x);
            }
        }
        assert(cp::value_knapsack(W, items) == one);
        assert(bag.f[W][W] == two);
        assert(cp::dependency_knapsack(W, parent, cost, v).back() == dependency);
        auto selection = cp::set_cover<int>(bits, sets);
        if (cover == 1000000)
            assert(!selection);
        else {
            assert(selection && selection->first == cover);
            int mask = 0, total = 0;
            for (auto id : selection->second) mask |= sets[id].first, total += sets[id].second;
            assert(total == cover && mask == (1 << bits) - 1);
        }
        auto [best, ids] = cp::independent_path(v);
        int prev = -2;
        assert(nonadj == best);
        for (int i : ids) {
            assert(i > prev + 1);
            best -= v[i];
            prev = i;
        }
        assert(best == 0);
        auto play = [&](auto &self, int l, int r) -> int {
            if (l == r) return 0;
            return max(v[l] - self(self, l + 1, r), v[r - 1] - self(self, l, r - 1));
        };
        assert(cp::deque_game(v) == play(play, 0, n));

        int cuts = 0;
        for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
            vector<vector<int>> d(n, vector<int>(n, 100));
            for (int i = 1; i < n; ++i)
                if (mask >> (i - 1) & 1) d[i][parent[i]] = d[parent[i]][i] = 1;
            for (int r = 0; r < n; ++r)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) d[i][j] = min(d[i][j], d[i][r] + d[r][j]);
            int mx = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j)
                    if (d[i][j] < 100) mx = max(mx, d[i][j]);
            cuts += mx <= k;
        }
        assert(cp::diameter_cuts<int>(parent, k) == cuts);
        int m = rnd(8);
        vector<vector<int>> a(m, vector<int>(m));
        for (auto &r : a)
            for (auto &x : r) x = rnd(5) - 2;
        vector<int> p(m);
        iota(p.begin(), p.end(), 0);
        int total = 0;
        do {
            int x = 1;
            for (int i = 0; i < m; ++i) x *= a[i][p[i]];
            total += x;
        } while (next_permutation(p.begin(), p.end()));
        assert(cp::permanent(a) == total);
        int need = rnd(m + 1), ans = 1000000;
        for (int mask = 0; mask < (1 << m); ++mask)
            if (__builtin_popcount(mask) == need) {
                int u = 0, x = 0;
                for (int i = 0; i < m; ++i)
                    if (mask >> i & 1) x += a[u++][i];
                ans = min(ans, x);
            }
        assert(cp::ordered_matching<int>(need, m, [&](int i, int j) { return a[i][j]; }) == make_pair(true, ans));
    }
    cp::Knapsack2D<int> bag(3, 4);
    bag.unlimited(0, 2, 3);
    bag.unlimited(1, 0, 2);
    assert(bag.f[3][4] == 12);
    assert(cp::hu_tucker(vector<long long>(1 << 16, 1)) == 16LL * (1 << 16));
    cout << "29524 exhaustive merge cases and 600 model rounds passed\n";
}
