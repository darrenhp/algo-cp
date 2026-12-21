#include "snippets/dynamic_kth.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int &x : a)
        std::cin >> x;
    cp::DynamicKth<int> t(a);
    while (q--) {
        char op;
        int l, r;
        std::cin >> op >> l >> r;
        if (op == 'C')
            t.set(l - 1, r);
        else {
            int k;
            std::cin >> k;
            t.query(l - 1, r, k - 1);
        }
    }
    for (int x : t.solve())
        std::cout << x << '\n';
}
