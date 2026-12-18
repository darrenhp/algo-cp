#include "sets.hpp"
using namespace comb;

// Weight of all partitions into exactly r unordered nonempty blocks.
int main() {
    int k, r;
    std::cin >> k >> r;
    using S = Sets<>;
    S::V block(1 << k);
    for (auto &x : block) std::cin >> x;
    block[0] = 0;
    if (r > k) {
        std::cout << 0 << '\n';
        return 0;
    }
    auto ordered = S::pow(block, r);
    std::cout << ordered.back() * mint::ifac(r) << '\n';
}
