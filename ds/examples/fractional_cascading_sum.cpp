#include "snippets/fractional_cascading.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (auto &x : a)
        std::cin >> x;
    cp::FractionalCascading<int> t(a, {a.begin(), a.end()});
    while (q--) {
        int l, r, x;
        std::cin >> l >> r >> x;
        auto [cnt, sum] = t.leq(l, r, x);
        std::cout << cnt << ' ' << sum << '\n';
    }
}
