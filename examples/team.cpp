#include "sets.hpp"
using namespace comb;

// k skills, n candidates, target mask. Count nonempty teams by union or intersection.
int main() {
    int k, n, target;
    std::cin >> k >> n >> target;
    std::vector<long long> freq(1 << k);
    for (int i = 0, mask; i < n; ++i) {
        std::cin >> mask;
        ++freq[mask];
    }
    using S = Sets<>;
    auto by_union = S::selections(freq, S::OR);
    auto by_intersection = S::selections(freq, S::AND);
    std::cout << by_union[target] << ' ' << by_intersection[target] << '\n';
}
