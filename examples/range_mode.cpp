#include "snippets/range_mode.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (auto &x : a)
        std::cin >> x;
    cp::RangeMode<int> t(a);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        auto [x, c] = t.query(l, r);
        std::cout << x << ' ' << c << '\n';
    }
}
