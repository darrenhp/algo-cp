#include "multivariate.hpp"
using namespace cp;

int main() {
    int n,m;
    std::cin >> n >> m;
    Poly dp(m+1,1);
    for (int i = 1; i <= n; ++i) {
        mint diag = 1;
        for (int j = 1; j <= m; ++j) {
            mint old = dp[j];
            dp[j] += dp[j-1]+diag;
            diag = old;
        }
    }
    mint sum = 0;
    for (int j = 0; j <= std::min(n,m); ++j)
        sum += mint::C(n,j)*mint::C(n+m-j,n);
    mint rational = MultiBostan<>::coeff({{{0,0},1}},
        {{{0,0},1},{{1,0},-1},{{0,1},-1},{{1,1},-1}},{n,m});
    std::cout << dp[m] << ' ' << sum << ' ' << rational << '\n';
}
