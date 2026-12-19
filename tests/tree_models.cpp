#include "coupon_knapsack.hpp"
#include "descendant_dp.hpp"
#include "virtual_separator.hpp"
#include <iostream>
#include <numeric>
#include <random>
using namespace std;
using ll = long long;
using V = vector<int>;
using L = vector<ll>;
mt19937 rng(815);
int randn(int n) { return rng() % n; }

// Independent oracle: enumerate purchases and coupon submasks.
L shop(const V &p, const L &a, const L &d) {
    int n = p.size();
    L ans(n + 1, 1LL << 60);
    for (int s = 0; s < 1 << n; ++s)
        for (int t = s;; t = (t - 1) & s) {
            ll sum = 0;
            bool ok = true;
            for (int i = 0; i < n; ++i) {
                if (s >> i & 1)
                    sum += a[i];
                if (t >> i & 1) {
                    sum -= d[i];
                    if (i && !(t >> p[i] & 1))
                        ok = false;
                }
            }
            if (ok)
                ans[__builtin_popcount(s)] = min(ans[__builtin_popcount(s)], sum);
            if (!t)
                break;
        }
    return ans;
}
ll brute(const V &p, const V &m, const L &v, const L &e) {
    int n = p.size();
    ll best = 1LL << 60;
    for (int s = 0; s < (1 << (2 * n - 1)); ++s) {
        ll cost = 0;
        int seen = 0, root[12] = {};
        bool ok = true;
        for (int i = 0; i < n; ++i) {
            if (s >> i & 1) {
                if (m[i] || v[i] < 0) {
                    ok = false;
                    break;
                }
                cost += v[i];
                continue;
            }
            root[i] = i;
            if (i && (s >> (n + i - 1) & 1)) {
                if (e[i] < 0) {
                    ok = false;
                    break;
                }
                cost += e[i];
            } else if (i && !(s >> p[i] & 1))
                root[i] = root[p[i]];
            if (m[i]) {
                int bit = 1 << root[i];
                if (seen & bit) {
                    ok = false;
                    break;
                }
                seen |= bit;
            }
        }
        if (ok)
            best = min(best, cost);
    }
    return best == (1LL << 60) ? -1 : best;
}
struct Tree {
    V par, in;
    bool is_ancestor(int a, int b) const {
        while (b > a)
            b = par[b];
        return a == b;
    }
    int lca(int a, int b) const {
        while (!is_ancestor(a, b))
            a = par[a];
        return a;
    }
};
int main() {
    for (int round = 0; round < 800; ++round) {
        int n = 1 + randn(8);
        V p(n, -1), m(n), order(n), keys;
        L a(n), d(n), v(n), e(n);
        for (int i = 0; i < n; ++i) {
            if (i)
                p[i] = randn(i);
            a[i] = 1 + randn(10);
            d[i] = randn(a[i] + 1);
            v[i] = randn(6) - 1;
            e[i] = randn(6) - 1;
            if ((m[i] = randn(2)))
                keys.push_back(i);
        }
        assert(cp::coupon_knapsack(p, a, d) == shop(p, a, d));
        assert(cp::terminal_cut(p, m, v, e) == brute(p, m, v, e));
        Tree tree{p, V(n)};
        int timer = 0;
        auto dfs = [&](auto &self, int u) -> void {
            tree.in[u] = timer;
            order[timer++] = u;
            for (int i = n - 1; i > u; --i)
                if (p[i] == u)
                    self(self, i);
        };
        dfs(dfs, 0);
        if (!keys.empty())
            keys.push_back(keys[0]);
        assert(cp::virtual_separator(tree, keys) == brute(p, m, L(n, 1), L(n, -1)));
        auto dp = cp::descendant_dp<ll, L>(
            p, order,
            [&](int u, const L &bag, bool empty) {
                assert(empty == bag.empty());
                return a[u] + accumulate(bag.begin(), bag.end(), 0LL);
            },
            [](L &bag, int, ll x) { bag.push_back(x); });
        for (int i = n - 1; i >= 0; --i) {
            ll sum = a[i];
            for (int j = i + 1; j < n; ++j)
                if (tree.is_ancestor(i, j))
                    sum += dp[j];
            assert(sum == dp[i]);
        }
    }
    cout << "800 tree model rounds passed\n";
}
