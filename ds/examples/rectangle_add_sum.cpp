#include "snippets/rectangle_add_sum.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    cp::RectangleAddSum<__int128> t;
    int n, q, l, d, r, u, w;
    std::cin >> n >> q;
    while (n--) {
        std::cin >> l >> d >> r >> u >> w;
        t.add(l, r, d, u, w);
    }
    while (q--) {
        std::cin >> l >> d >> r >> u;
        t.add_query(l, r, d, u);
    }
    for (auto x : t.solve())
        std::cout << int(x % 998244353) << '\n';
}
