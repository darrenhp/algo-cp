#include "snippets/lazy_segtree.hpp"
#include "snippets/actions.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<cp::FlipInversions::S> a(n);
    for (auto &s : a) {
        int x;
        std::cin >> x;
        s = cp::FlipInversions::leaf(x);
    }
    cp::LazySegTree<cp::FlipInversions> t(a);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 1)
            t.apply(l - 1, r, true);
        else
            std::cout << t.prod(l - 1, r).inv << '\n';
    }
}
