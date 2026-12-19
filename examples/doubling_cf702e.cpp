#include "snippets/doubling.hpp"
#include "snippets/monoid.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::uint64_t k;
    std::cin >> n >> k;
    std::vector<int> to(n);
    for (int &v : to)
        std::cin >> v;
    using M = cp::ProductMonoid<cp::SumMonoid<long long>, cp::MinMonoid<long long>>;
    std::vector<M::S> weight(n);
    for (auto &[sum, low] : weight) {
        std::cin >> sum;
        low = sum;
    }
    auto t = cp::make_doubling<M>(to, weight);
    for (int v = 0; v < n; v++) {
        auto [sum, low] = t.prod(v, k);
        std::cout << sum << ' ' << low << '\n';
    }
}
