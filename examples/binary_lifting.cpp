#include "snippets/binary_lifting.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> to(n);
    for (auto &v : to) {
        std::cin >> v;
        --v;
    }
    cp::BinaryLifting t(to);
    while (q--) {
        int v;
        std::uint64_t k;
        std::cin >> v >> k;
        std::cout << t.jump(v - 1, k) + 1 << '\n';
    }
}
