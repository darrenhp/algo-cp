#include "counting.hpp"
using namespace comb;

int main() {
    int n, k;
    std::cin >> n >> k;
    mint labeled = Counting<>::onto(n, k);
    // 每盒先放一个球。余量拆成至多 k 份，转置后每份至多 k。
    std::vector<mint> dp(n - k + 1);
    dp[0] = 1;
    for (int part = 1; part <= k; ++part)
        for (int s = part; s <= n - k; ++s) dp[s] += dp[s - part];
    std::cout << mint::C(n - 1, k - 1) << ' ' << labeled << ' '
              << labeled * mint::ifac(k) << ' ' << dp.back() << std::endl;
}
