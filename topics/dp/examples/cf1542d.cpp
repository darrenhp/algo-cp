#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    constexpr int mod = 998244353;
    int n;
    cin >> n;
    vector<int> a(n, -1);
    for (int &x : a) {
        char op;
        cin >> op;
        if (op == '+') cin >> x;
    }
    long long answer = 0;
    auto add = [](int &x, int y) {
        x += y;
        if (x >= mod) x -= mod;
    };
    for (int i = 0; i < n; ++i)
        if (a[i] >= 0) {
            vector<int> f(n + 1);
            f[0] = 1;
            for (int j = 0; j < n; ++j)
                if (j != i) {
                    auto g = f; // skip this operation
                    for (int k = 0; k <= j; ++k)
                        if (f[k]) {
                            if (a[j] < 0) {
                                if (k)
                                    add(g[k - 1], f[k]);
                                else if (j < i)
                                    add(g[0], f[0]);
                            } else {
                                bool smaller = a[j] < a[i] || (a[j] == a[i] && j < i);
                                add(g[k + smaller], f[k]);
                            }
                        }
                    f.swap(g);
                }
            for (int count : f) answer = (answer + 1LL * count * a[i]) % mod;
        }
    cout << answer << '\n';
}
