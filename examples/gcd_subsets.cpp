#include "arithmetic.hpp"
using namespace comb;

int main() {
    int n, k, v;
    std::cin >> n >> k >> v;
    std::vector<int> freq(v+1);
    for (int i = 0, x; i < n; ++i) std::cin >> x, ++freq[x];
    auto ans = DivisorTransform(v).gcd_subsets(std::move(freq),k);
    for (int i = 1; i <= v; ++i) std::cout << ans[i] << (i == v ? '\n' : ' ');
}
