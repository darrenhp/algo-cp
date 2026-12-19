#include "snippets/range_parallel_unionfind.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    cp::RangeParallelUnionFind d(n);
    std::vector<long long> sum(n);
    for (auto &x : sum)
        std::cin >> x;
    constexpr int mod = 998244353;
    long long ans = 0;
    while (q--) {
        int len, a, b;
        std::cin >> len >> a >> b;
        d.unite(a, b, len, [&](int x, int y) {
            ans = (ans + sum[x] * sum[y]) % mod;
            sum[x] = (sum[x] + sum[y]) % mod;
        });
        std::cout << ans << '\n';
    }
}
