#include "snippets/persistent_treap.hpp"
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <random>
#include <vector>

template <class Compare> void ordered(unsigned seed) {
    std::mt19937 rng(seed);
    Compare cmp;
    cp::OrderedTreap<int, Compare> t(seed);
    cp::PersistentTreap<int, Compare> h(seed);
    std::vector<std::vector<int>> history(1);
    int peak = 0;
    for (int i = 1; i <= 2000; ++i) {
        int parent = i - 1;
        auto a = history.back();
        int val = int(rng() % 41) - 20;
        if (i % 79 == 0) val = INT_MIN;
        if (i % 113 == 0) val = INT_MAX;
        auto it = std::lower_bound(a.begin(), a.end(), val, cmp);
        if (rng() % 2) {
            t.insert(val);
            int next = h.insert(parent, val);
            assert(next == i);
            a.insert(it, val);
        } else {
            bool found = it != a.end() && *it == val;
            int nodes = h.node_count();
            bool removed = t.erase(val);
            int next = h.erase(parent, val);
            assert(next == i && found == removed);
            if (found)
                a.erase(it);
            else
                assert(nodes == h.node_count());
        }
        history.push_back(a);
        int distinct = 0;
        for (int j = 0; j < int(a.size()); ++j)
            distinct += (!j || a[j - 1] != a[j]);
        peak = std::max(peak, distinct);
        assert(t.node_count() == peak);
        int nodes = h.node_count();
        for (int v : {i, int(rng() % i)}) {
            const auto &b = history[v];
            int lo = std::lower_bound(b.begin(), b.end(), val, cmp) - b.begin();
            int hi = std::upper_bound(b.begin(), b.end(), val, cmp) - b.begin();
            auto at = [&](int k) -> std::optional<int> {
                if (k == int(b.size())) return {};
                return b[k];
            };
            int k = b.empty() ? 0 : int(rng() % b.size());
            assert(h.size(v) == int(b.size()) && h.rank(v, val) == lo &&
                   h.rank_upper(v, val) == hi);
            assert(h.count(v, val) == hi - lo && h.lower_bound(v, val) == at(lo) &&
                   h.upper_bound(v, val) == at(hi));
            if (!b.empty()) assert(h.kth(v, k) == b[k]);
            if (v == i) {
                assert(t.size() == int(b.size()) && t.rank(val) == lo && t.rank_upper(val) == hi);
                assert(t.count(val) == hi - lo && t.lower_bound(val) == at(lo) &&
                       t.upper_bound(val) == at(hi));
                if (!b.empty()) assert(t.kth(k) == b[k]);
            }
        }
        assert(nodes == h.node_count());
    }
    for (int i = 0; i < 300; ++i) {
        int src = rng() % history.size();
        int fork = h.fork(src);
        int dst = h.insert(fork, INT_MAX);
        assert(h.count(dst, INT_MAX) == h.count(src, INT_MAX) + 1);
        for (int k = 0; k < int(history[src].size()); ++k)
            assert(h.kth(src, k) == history[src][k] && h.kth(fork, k) == history[src][k]);
    }
}
int main(int argc, char **argv) {
    unsigned seed = argc > 1 ? std::strtoul(argv[1], nullptr, 10) : 20261220;
    ordered<std::less<int>>(seed);
    ordered<std::greater<int>>(seed);
}
