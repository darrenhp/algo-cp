#include "snippets/sortable_segtree.hpp"
#include "snippets/monoid.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    using M = cp::AffineMonoid<>;
    std::vector<int> keys(n);
    std::vector<M::S> values(n);
    for (int i = 0; i < n; i++)
        std::cin >> keys[i] >> values[i].a >> values[i].b;
    cp::SortableSegTree<M> t(keys, values);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 0) {
            int a, b;
            std::cin >> a >> b;
            t.set(l, r, {a, b});
        } else if (op == 1) {
            int x;
            std::cin >> x;
            std::cout << t.prod(l, r)(x) << '\n';
        } else
            t.sort(l, r, op == 3);
    }
}
