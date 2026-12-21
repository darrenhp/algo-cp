#include "snippets/persistent_unionfind.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    cp::PersistentUnionFind d(n);
    std::vector<int> version(q + 1);
    for (int i = 0; i < q; ++i) {
        int op, k, x, y;
        std::cin >> op >> k >> x >> y;
        if (op == 0)
            version[i + 1] = d.unite(version[k + 1], x, y);
        else
            std::cout << d.same(version[k + 1], x, y) << '\n';
    }
}
