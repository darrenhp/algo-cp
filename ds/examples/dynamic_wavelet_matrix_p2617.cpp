#include "snippets/dynamic_wavelet_matrix.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int &x : a)
        std::cin >> x;
    cp::DynamicWaveletMatrix<int> t(a);
    while (q--) {
        char op;
        int l, r;
        std::cin >> op >> l >> r;
        if (op == 'C')
            t.set(l - 1, r);
        else {
            int k;
            std::cin >> k;
            std::cout << *t.kth_smallest(l - 1, r, k - 1) << '\n';
        }
    }
}
