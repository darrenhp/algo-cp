#include "snippets/range_xor_basis.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    cp::RangeXorBasis<20> t;
    t.reserve(n);
    for (int i = 0; i < n; i++) {
        int x;
        std::cin >> x;
        t.push(x);
    }
    int q;
    std::cin >> q;
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << t.max_xor(l - 1, r) << '\n';
    }
}
