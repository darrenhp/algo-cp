#include "snippets/range_assign_prod.hpp"
#include "snippets/monoid.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    using M = cp::AffineMonoid<>;
    std::vector<M::S> a(n);
    for (auto &f : a)
        std::cin >> f.a >> f.b;
    cp::RangeAssignProd<M> t(a);
    while (q--) {
        int type, l, r, x;
        std::cin >> type >> l >> r >> x;
        if (type == 0) {
            int y;
            std::cin >> y;
            t.assign(l, r, {x, y});
        } else
            std::cout << t.prod(l, r)(x) << '\n';
    }
}
