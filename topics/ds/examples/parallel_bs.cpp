#include "snippets/parallel_bs.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int &x : a)
        std::cin >> x;
    cp::range_kth_smallest t(a);
    while (q--) {
        int l, r, k;
        std::cin >> l >> r >> k;
        t.add_query(l, r, k);
    }
    for (int i : t.solve())
        std::cout << a[i] << '\n';
}
