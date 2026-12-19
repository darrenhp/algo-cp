#include "trees.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace std;

int main() {
    mt19937 gen(932);
    using T = long long;
    for (int trial = 0; trial < 500; ++trial) {
        int n = 1 + gen() % 70;
        cp::HLD tree(n);
        for (int v = 1; v < n; ++v)
            tree.add(v, gen() % v);
        tree.work(gen() % n);
        vector<T> a(n), b(n), want(n);
        vector<int> keys, marked(n), parent(n, -1);
        for (int i = 0; i < n; ++i) {
            a[i] = int(gen() % 21) - 10;
            b[i] = int(gen() % 21) - 10;
            if (i)
                parent[i] = tree.in[tree.par[tree.rev[i]]];
            if (gen() % 5 == 0) {
                keys.push_back(i);
                marked[tree.in[i]] = 1;
            }
        }
        int full = cp::terminal_cut(parent, marked, vector<T>(n, 1), vector<T>(n, -1));
        assert(cp::virtual_separator(tree, keys) == full);
        auto dp = cp::descendant_dp<T, cp::LineContainer>(
            tree.par, tree.rev,
            [&](int u, const auto &h, bool empty) { return empty ? 0LL : T(h.get(a[u])); },
            [&](auto &h, int u, T cost) { h.add_line(b[u], cost); });
        for (int i = n - 1; i >= 0; --i) {
            int v = tree.rev[i];
            T best = 1LL << 60;
            for (int j = 0; j < n; ++j)
                if (j != v && tree.is_ancestor(v, j))
                    best = min(best, want[j] + a[v] * b[j]);
            want[v] = best == (1LL << 60) ? 0 : best;
        }
        assert(dp == want);
    }
    int n = 100000;
    cp::HLD chain(n);
    for (int i = 1; i < n; ++i)
        chain.add(i - 1, i);
    chain.work();
    assert(cp::virtual_separator(chain, {0, n - 1}) == 1);
    assert(cp::virtual_separator(chain, {n - 2, n - 1}) == -1);
    cout << "500 cross-library tree rounds and deep chain passed\n";
}
