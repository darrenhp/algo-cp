#include "snippets/range_mod.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a)
        std::cin >> x;
    cp::RangeModulo t(a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 1)
            std::cout << t.sum(l - 1, r) << '\n';
        else if (op == 2) {
            long long x;
            std::cin >> x;
            t.mod(l - 1, r, x);
        } else
            t.set(l - 1, r);
    }
}
