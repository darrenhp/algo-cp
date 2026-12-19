#include "snippets/persistent_segtree.hpp"
#include <iostream>
long long combine(long long a, long long b) {
    return a + b;
}
long long zero() {
    return 0;
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a)
        std::cin >> x;
    using Tree = cp::persistent_segtree<long long, combine, zero>;
    Tree t(a);
    std::vector<Tree::Root> roots = {t.get_root()};
    while (q--) {
        int op, k;
        std::cin >> op >> k;
        --k;
        if (op == 1) {
            int pos;
            long long value;
            std::cin >> pos >> value;
            roots[k] = t.set(roots[k], pos - 1, value);
        } else if (op == 2) {
            int l, r;
            std::cin >> l >> r;
            std::cout << t.prod(roots[k], l - 1, r) << '\n';
        } else
            roots.push_back(roots[k]);
    }
}
