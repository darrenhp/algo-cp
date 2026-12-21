#include "snippets/xor_segtree.hpp"
#include "snippets/monoid.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n;
    using M = cp::MaxSubarrayMonoid<>;
    std::vector<M::S> a(1 << n);
    for (auto &v : a) {
        int x;
        std::cin >> x;
        v = M::leaf(x);
    }
    cp::XorSegTree<M> t(a, 1 << n);
    int mask = 0;
    std::cin >> q;
    while (q--) {
        int k;
        std::cin >> k;
        mask ^= 1 << k;
        std::cout << std::max(0LL, t.all_prod(mask).best) << '\n';
    }
}
