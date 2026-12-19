#include "max_length_partition.hpp"
#include "occurrence_cost.hpp"
#include "window_partition.hpp"
#include <iostream>
#include <map>
#include <random>
using namespace std;
using ll = long long;
mt19937 gen(1175);
int rnd(int n) { return gen() % n; }
void lines() {
    int n = 1 + rnd(25), q = 1 + rnd(25);
    vector<ll> m(n), b(n), x(q);
    for (auto &v : m)
        v = rnd(9) - 4;
    for (auto &v : x)
        v = rnd(21) - 10;
    for (auto mode : {cp::OfflineCHT::LineRanges, cp::OfflineCHT::QueryRanges}) {
        bool line = mode == cp::OfflineCHT::LineRanges;
        vector<pair<int, int>> ranges(line ? n : q);
        for (auto &[l, r] : ranges) {
            int size = line ? q : n;
            l = rnd(size + 1);
            r = l + rnd(size + 1 - l);
        }
        cp::OfflineCHT plan(m, x, mode, ranges);
        for (int pass = 0; pass < 4; ++pass) {
            for (auto &v : b)
                v = rnd(21) - 10;
            int first = rnd(n + 1);
            auto got = plan.argmin(b, first);
            for (int i = 0; i < q; ++i) {
                int best = -1;
                auto key = [&](int j) { return make_tuple(m[j] * x[i] + b[j], -m[j], j); };
                for (int j = first; j < n; ++j) {
                    auto [l, r] = ranges[line ? j : i];
                    int p = line ? i : j;
                    if (l <= p && p < r && (best < 0 || key(j) < key(best)))
                        best = j;
                }
                assert(got[i] == best);
            }
        }
    }
}
void check(vector<int> a, int mode) {
    int n = a.size(), sign = mode == 1 ? -1 : 1;
    vector<vector<ll>> w(n + 1, vector<ll>(n + 1));
    for (int l = 0; l < n; ++l)
        for (int r = l + 1; r <= n; ++r) {
            map<int, vector<int>> pos;
            for (int i = l; i < r; ++i)
                pos[a[i]].push_back(i);
            if (mode == 3)
                w[l][r] = ll(r - l) * pos.rbegin()->first;
            else
                for (auto &[v, p] : pos) {
                    ll c = p.size();
                    w[l][r] += mode == 0 ? c * (c - 1) / 2 : mode == 1 ? 1 : p.back() - p.front();
                }
        }
    using C = cp::OccurrenceCost;
    C cost(a, C::Metric(mode % 3));
    if (mode < 3)
        for (int l = n; l >= 0; --l)
            for (int r = l; r <= n; ++r)
                assert(cost(l, r) == w[l][r]);
    vector<ll> dp(n + 1, 1LL << 60);
    dp[0] = 0;
    for (int k = 1; k <= n; ++k) {
        vector<ll> next(n + 1, 1LL << 60);
        for (int i = k; i <= n; ++i)
            for (int j = k - 1; j < i; ++j)
                next[i] = min(next[i], dp[j] + sign * w[j][i]);
        dp.swap(next);
        vector<int> cuts;
        auto better = [&](ll x, ll y) { return x * sign < y * sign; };
        ll got = mode == 3 ? cp::max_length_partition(vector<ll>(a.begin(), a.end()), k, &cuts)
                           : cp::window_partition<ll>(n, k, cost, &cuts, better);
        assert(got * sign == dp[n] && cuts.size() == k + 1 && cuts.front() == 0 && cuts.back() == n);
        for (int i = 1; i <= k; ++i) {
            assert(cuts[i] > cuts[i - 1]);
            got -= w[cuts[i - 1]][cuts[i]];
        }
        assert(got == 0);
    }
}
int main() {
    for (int t = 0; t < 600; ++t) {
        lines();
        vector<int> a(1 + rnd(14));
        for (auto &v : a)
            v = rnd(7) - 3;
        if (t % 5 == 0)
            sort(a.begin(), a.end());
        if (t % 5 == 1)
            sort(a.rbegin(), a.rend());
        if (t % 5 == 2)
            fill(a.begin(), a.end(), a[0]);
        for (int i = 0; i < 4; ++i)
            check(a, i);
    }
    cout << "partition and offline hull checks passed\n";
}
