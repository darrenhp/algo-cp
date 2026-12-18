#include "sets.hpp"
using namespace comb;

// a[S] counts objects that satisfy all conditions in S, possibly more.
int main() {
    int k;
    std::cin >> k;
    using S = Sets<>;
    S::V a(1 << k), by_size(k + 1);
    for (auto &x : a) std::cin >> x;
    S::superset_mobius(a);
    for (int mask = 0; mask < (1 << k); ++mask)
        by_size[__builtin_popcount(mask)] += a[mask];
    for (int i = 0; i <= k; ++i)
        std::cout << by_size[i] << (i == k ? '\n' : ' ');
}
