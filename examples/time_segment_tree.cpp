#include "snippets/time_segment_tree.hpp"
#include "snippets/rollback_parity.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, k;
    std::cin >> n >> m >> k;
    using Edge = std::pair<int, int>;
    cp::TimeSegmentTree<Edge> tree(k);
    while (m--) {
        int u, v, l, r;
        std::cin >> u >> v >> l >> r;
        tree.add(l, r, {u - 1, v - 1});
    }
    cp::RollbackParity d(n);
    tree.run(
        d, [](cp::RollbackParity &state, Edge e) { state.merge(e.first, e.second); },
        [](const cp::RollbackParity &state, int) {
            std::cout << (state.valid() ? "Yes" : "No") << '\n';
        });
}
