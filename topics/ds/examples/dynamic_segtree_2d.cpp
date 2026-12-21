#include "snippets/dynamic_segtree_2d.hpp"
#include "snippets/monoid.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    cp::DynamicSegTree2D<cp::SumMonoid<long long>> t(0, 1000000001);
    auto add = [&] {
        int x, y, w;
        std::cin >> x >> y >> w;
        t.apply(x, y, w);
    };
    while (n--)
        add();
    while (q--) {
        int op;
        std::cin >> op;
        if (!op)
            add();
        else {
            int l, d, r, u;
            std::cin >> l >> d >> r >> u;
            std::cout << t.prod(l, r, d, u) << '\n';
        }
    }
}
