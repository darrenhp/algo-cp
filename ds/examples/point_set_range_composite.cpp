#include "snippets/monoid.hpp"
#include "snippets/segtree.hpp"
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
    cp::SegTree<M> t(a);
    while (q--) {
        int type, l, r, x;
        std::cin >> type >> l >> r >> x;
        if (type == 0)
            t.set(l, {r, x});
        else
            std::cout << t.prod(l, r)(x) << '\n';
    }
}
