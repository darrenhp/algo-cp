#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<long long> s(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    // Keep the prefix [0,i) and the suffix [i+k,n).
    long long ans = numeric_limits<long long>::lowest();
    for (int i = 0; i + k <= n; ++i) ans = max(ans, s[i] + (s[n] - s[i + k]));
    cout << ans << '\n';
}
