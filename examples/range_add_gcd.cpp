#include "snippets/range_add_gcd.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a)
        std::cin >> x;
    cp::RangeAddGCD t(a);
    while (q--) {
        char op;
        int l, r;
        std::cin >> op >> l >> r;
        if (op == 'C') {
            long long d;
            std::cin >> d;
            t.add(l - 1, r, d);
        } else
            std::cout << t.gcd(l - 1, r) << '\n';
    }
}
