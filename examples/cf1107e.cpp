#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s;
    cin >> n >> s;
    vector<long long> score(n + 1);
    for (int i = 1; i <= n; ++i) cin >> score[i];
    vector<long long> memo(n * n * n, -1);
    auto solve = [&](auto &self, int l, int r, int k) -> long long {
        if (l > r) return 0;
        auto &ans = memo[(l * n + r) * n + k];
        if (ans >= 0) return ans;
        ans = score[k + 1] + self(self, l + 1, r, 0);
        for (int j = l + 1; j <= r; ++j)
            if (s[j] == s[l]) {
                long long keep = self(self, l + 1, j - 1, 0) + self(self, j, r, k + 1);
                ans = max(ans, keep);
            }
        return ans;
    };
    cout << solve(solve, 0, n - 1, 0) << '\n';
}
