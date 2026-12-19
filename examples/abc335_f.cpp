#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int mod = 998244353;
    auto add = [](int &x, int y) {
        x += y;
        if (x >= mod) x -= mod;
    };
    int n;
    cin >> n;
    int B = int(sqrt(n)) + 1;
    vector<vector<int>> bucket(B, vector<int>(B));
    vector<int> f(n);
    f[0] = 1;
    int ans = 0;
    for (int i = 0, d; i < n; ++i) {
        cin >> d;
        for (int b = 1; b < B; ++b) add(f[i], bucket[b][i % b]);
        add(ans, f[i]); // stop here
        if (d < B)
            add(bucket[d][i % d], f[i]);
        else
            for (int j = i + d; j < n; j += d) add(f[j], f[i]);
    }
    cout << ans << '\n';
}
