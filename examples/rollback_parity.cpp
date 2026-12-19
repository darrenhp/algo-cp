#include "snippets/rollback_parity.hpp"
#include "snippets/time_segment_tree.hpp"
#include <iostream>
#include <map>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    using Edge = std::pair<int, int>;
    std::map<Edge, int> start;
    TimeSegmentTree<Edge> timeline(q);
    for (int i = 0; i < q; ++i) {
        int u, v;
        std::cin >> u >> v;
        Edge e = {u - 1, v - 1};
        auto [it, added] = start.emplace(e, i);
        if (!added) {
            timeline.add(it->second, i, e);
            start.erase(it);
        }
    }
    for (auto [e, l] : start) timeline.add(l, q, e);
    RollbackParity d(n);
    timeline.run(
        d, [](RollbackParity &s, Edge e) { s.merge(e.first, e.second); },
        [](const RollbackParity &s, int) { std::cout << (s.valid() ? "YES" : "NO") << '\n'; });
}
