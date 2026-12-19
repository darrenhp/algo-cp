#include "sets.hpp"
using namespace comb;

// The two rows give each worker's number of plans for each exact task set.
int main() {
    int k;
    std::cin >> k;
    using S = Sets<>;
    S::V a(1 << k); for (auto &x : a) std::cin >> x;
    S::V b(1 << k); for (auto &x : b) std::cin >> x;
    auto cover = S::convolve(a, b, S::OR);
    auto disjoint = S::subset(a, b);
    std::cout << cover.back() << ' ' << disjoint.back() << '\n';
}
