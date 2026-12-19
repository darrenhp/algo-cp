#include "knapsack.hpp"
#include "mitm_knapsack.hpp"
#include <climits>
#include <iostream>
#include <random>
using namespace std;
using ll = long long;
using Items = vector<pair<ll, ll>>;
int main() {
    cp::Knapsack<int> wide(20);
    wide.bounded(1, 600000000, 2);
    assert(wide.f[20] == 1200000000);
    cp::Knapsack<ll> exact(100, LLONG_MIN);
    exact.once(50, 1);
    exact.bounded(1, LLONG_MAX / 3, 2);
    assert(exact.f[52] == 1 + 2 * (LLONG_MAX / 3));
    assert(!exact.reachable(53));
    vector<int> ids;
    assert(cp::mitm_knapsack(LLONG_MAX, Items{{LLONG_MAX, 3}, {1, 2}, {0, 1}}, &ids) == 4);
    assert((ids == vector<int>{0, 2}));
    mt19937 g(888);
    for (int round = 0; round < 1000; ++round) {
        int n = g() % 25, W = g() % 55;
        cp::SparseKnapsack<ll, ll> bag(W, true), plain(W);
        Items items;
        vector<ll> f(W + 1);
        auto verify = [&](const vector<int> &pick, int lim) {
            ll sum = 0, w = 0;
            int last = -1;
            for (int i : pick) {
                assert(last < i && i < int(items.size()));
                sum += items[i].second;
                w += items[i].first;
                last = i;
            }
            assert(w <= lim && sum == f[lim]);
        };
        for (int i = 0; i < n; ++i) {
            int w = g() % 15, v = int(g() % 28) - 9;
            items.emplace_back(w, v);
            for (int j = W; j >= w; --j)
                f[j] = max(f[j], f[j - w] + v);
            bag.once(w, v);
            plain.once(w, v);
            assert(plain.states() == bag.states());
            auto &s = bag.states();
            for (int k = 1; k < int(s.size()); ++k)
                assert(s[k - 1].first < s[k].first && s[k - 1].second < s[k].second);
            for (int j = 0; j <= W; ++j)
                assert(bag.best(j) == f[j]);
            int j = g() % (W + 1);
            verify(bag.chosen(j), j);
        }
        assert(cp::mitm_knapsack<ll>(W, items, &ids) == f[W]);
        assert(cp::mitm_knapsack<ll>(W, items) == f[W]);
        verify(ids, W);
    }
    cout << "1000 frontier and meet-in-the-middle rounds passed\n";
}
