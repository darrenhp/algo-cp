#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> value(n, vector<int>(n, -1));
    vector<int> dp(n + 1, n);
    dp[0] = 0;
    for (int r = 0; r < n; ++r) {
        cin >> value[r][r];
        for (int l = r; l >= 0; --l) {
            for (int k = l; k < r; ++k) {
                int x = value[l][k];
                if (x >= 0 && x == value[k + 1][r]) {
                    value[l][r] = x + 1;
                    break;
                }
            }
            if (value[l][r] >= 0) dp[r + 1] = min(dp[r + 1], dp[l] + 1);
        }
    }
    cout << dp[n] << '\n';
}
