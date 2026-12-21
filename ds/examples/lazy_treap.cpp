#include "snippets/lazy_treap.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a)
        std::cin >> x;
    cp::LazyTreap<> t(a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l;
        if (op == 1) {
            t.erase(l);
            continue;
        }
        std::cin >> r;
        if (op == 0) t.insert(l, r);
        if (op == 2) t.reverse(l, r);
        if (op == 3) {
            int b, c;
            std::cin >> b >> c;
            t.apply(l, r, b, c);
        }
        if (op == 4) std::cout << t.sum(l, r) << '\n';
    }
}
