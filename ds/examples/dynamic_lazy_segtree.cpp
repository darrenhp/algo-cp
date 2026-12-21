#include "snippets/dynamic_lazy_segtree.hpp"
#include "snippets/actions.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    cp::DynamicLazySegTree<cp::ModAffineSumAction<>> t(0, n);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 0) {
            int b, c;
            std::cin >> b >> c;
            t.apply(l, r, {b, c});
        } else
            std::cout << t.prod(l, r).sum << '\n';
    }
}
