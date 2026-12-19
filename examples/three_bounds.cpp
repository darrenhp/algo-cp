#include "fps.hpp"
using namespace cp;

int main() {
    int k,n,u;
    std::cin >> k >> n >> u;
    Poly dp(n+1); dp[0] = 1;
    for (int i = 0; i < k; ++i) {
        mint sum = 0;
        Poly next(n+1);
        for (int j = 0; j <= n; ++j) {
            sum += dp[j];
            if(j > u) sum -= dp[j-u-1];
            next[j] = sum;
        }
        dp.swap(next);
    }
    mint ie = 0;
    for (int j = 0; j <= k && j*(u+1) <= n; ++j) {
        mint term = mint::C(k,j)*mint::H(k,n-j*(u+1));
        ie += j%2 ? -term : term;
    }
    Poly factor(std::min(n,u)+1,1);
    std::cout << dp[n] << ' ' << ie << ' ' << factor.pow(k,n+1)[n] << '\n';
}
