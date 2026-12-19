#include "dag_fold.hpp"
#include "extremum_partition.hpp"
#include "stacking.hpp"
#include "tropical_power.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace std;
int main() {
    bool called = false;
    assert(!cp::dag_fold({{1}, {0}, {}}, [&](int, int) { called = true; }));
    assert(!called);
    mt19937 gen(34112);
    auto rnd = [&](int n) { return int(gen() % n); };
    const int inf = 1000000000;
    for (int round = 0; round < 500; ++round) {
        int n = 1 + rnd(7), k = rnd(10);
        vector<vector<int>> a(n, vector<int>(n, inf)), d = a, g(n);
        vector<int> best(n), ref(n);
        for (int i = 0; i < n; ++i) {
            d[i][i] = 0;
            for (int j = 0; j < n; ++j)
                if (rnd(2)) {
                    a[i][j] = rnd(15) - 7;
                    if (i < j) g[i].push_back(j), ref[j] = max(ref[j], ref[i] + 1);
                }
        }
        auto order = cp::dag_fold(g, [&](int u, int v) { best[v] = max(best[v], best[u] + 1); });
        assert(order && best == ref);
        for (int t = 0; t < k; ++t) {
            auto e = d;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    e[i][j] = inf;
                    for (int x = 0; x < n; ++x)
                        if (d[i][x] != inf && a[x][j] != inf) e[i][j] = min(e[i][j], d[i][x] + a[x][j]);
                }
            d.swap(e);
        }
        assert(cp::tropical_power(a, k, inf) == d);
        vector<int> x(n), y(n), dp(n + 1);
        vector<tuple<int, int, int>> items;
        for (int i = 0; i < n; ++i) {
            x[i] = rnd(4);
            y[i] = rnd(19) - 9;
            items.emplace_back(rnd(7), rnd(10), y[i]);
            int z = i;
            dp[i + 1] = -inf;
            for (int j = i; j >= 0; --j) {
                if (x[j] < x[z]) z = j;
                dp[i + 1] = max(dp[i + 1], dp[j] + y[z]);
            }
        }
        assert(cp::extremum_partition<int>(x, [&](int i) { return y[i]; }) == dp);
        auto dfs = [&](auto &self, int s, int weight) -> int {
            int ans = 0;
            for (int i = 0; i < n; ++i)
                if (!(s >> i & 1)) {
                    auto [w, limit, value] = items[i];
                    if (weight <= limit) ans = max(ans, value + self(self, s | (1 << i), weight + w));
                }
            return ans;
        };
        assert(cp::best_stack(items) == dfs(dfs, 0, 0));
    }
    cout << "500 transition rounds passed\n";
}
