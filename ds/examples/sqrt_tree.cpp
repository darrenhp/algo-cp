#include "snippets/sqrt_tree.hpp"
#include "snippets/monoid.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int &x : a)
        std::cin >> x;
    cp::SqrtTree<cp::MinMonoid<int>> t(a);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << t.prod(l, r) << '\n';
    }
}
