#include "snippets/partial_unionfind.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, q;
    std::cin >> n >> m;
    cp::PartialUnionFind d(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        d.unite(a - 1, b - 1);
    }
    std::cin >> q;
    while (q--) {
        int x, y, z;
        std::cin >> x >> y >> z;
        --x;
        --y;
        int l = 0, r = m;
        while (l < r) {
            int t = (l + r) / 2;
            int reach = d.count(t, x) + (d.same(t, x, y) ? 0 : d.count(t, y));
            if (reach >= z)
                r = t;
            else
                l = t + 1;
        }
        std::cout << l << '\n';
    }
}
