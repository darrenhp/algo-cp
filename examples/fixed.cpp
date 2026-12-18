#include "counting.hpp"
using namespace comb;

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<mint> forced(n + 1);
    // 只钦定 j 个位置，其余位置仍可能是不动点。
    for (int j = 0; j <= n; ++j)
        forced[j] = mint::C(n, j) * mint::fac(n - j);
    std::cout << Counting<>::exactly(forced, k) << std::endl;
}
