#include "snippets/persistent_dynamic_segtree.hpp"
#include "snippets/monoid.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long long n;
    int q, v = 0;
    std::cin >> n >> q;
    cp::PersistentDynamicSegTree<cp::AffineMonoid<>> t(0, n);
    while (q--) {
        int op;
        std::cin >> op;
        if (op == 0) {
            long long p;
            int a, b;
            std::cin >> p >> a >> b;
            v = t.set(v, p, {a, b});
        } else {
            long long l, r;
            int x;
            std::cin >> l >> r >> x;
            std::cout << t.prod(v, l, r)(x) << '\n';
        }
    }
}
