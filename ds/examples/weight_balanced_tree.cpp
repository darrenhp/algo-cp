#include "snippets/weight_balanced_tree.hpp"
#include "snippets/monoid.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    cp::WeightBalancedTree<cp::MaxMonoid<int>> t;
    std::vector<int> root(q + 1);
    for (int i = 1; i <= q; i++) {
        int op, v;
        std::cin >> op >> v;
        int p = root[v + 1];
        if (!op) {
            int x;
            std::cin >> x;
            root[i] = t.insert(p, t.size(p), x);
        } else {
            std::cout << t.get(p, 0) << '\n';
            root[i] = t.erase(p, 0);
        }
    }
}
