#include "snippets/doubling.hpp"
#include <algorithm>
#include <iostream>
#include <limits>
struct Stat {
    long long sum, low;
};
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::uint64_t k;
    std::cin >> n >> k;
    std::vector<int> to(n);
    for (int &v : to)
        std::cin >> v;
    std::vector<Stat> weight(n);
    for (auto &s : weight) {
        std::cin >> s.sum;
        s.low = s.sum;
    }
    auto merge = [](Stat a, Stat b) {
        return Stat{a.sum + b.sum, std::min(a.low, b.low)};
    };
    auto t = cp::make_doubling(to, weight, merge, Stat{0, std::numeric_limits<long long>::max()});
    for (int v = 0; v < n; v++) {
        auto s = t.prod(v, k);
        std::cout << s.sum << ' ' << s.low << '\n';
    }
}
