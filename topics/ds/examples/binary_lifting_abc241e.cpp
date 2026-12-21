#include "snippets/binary_lifting.hpp"
#include <functional>
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::uint64_t k;
    std::cin >> n >> k;
    std::vector<int> to(n);
    std::vector<long long> w(n);
    for (int i = 0; i < n; i++) {
        std::cin >> w[i];
        to[i] = (i + w[i]) % n;
    }
    auto t = cp::make_binary_lifting(to, w, std::plus<long long>{}, 0LL);
    std::cout << t.prod(0, k) << '\n';
}
