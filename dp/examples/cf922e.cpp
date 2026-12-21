#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long W, B, X;
    cin >> n >> W >> B >> X;
    vector<int> count(n);
    for (int &x : count) cin >> x;
    vector<long long> f{W};
    for (int c : count) {
        long long price;
        cin >> price;
        vector<long long> g(f.size() + c, -1);
        for (int j = 0; j < int(f.size()); ++j)
            if (f[j] >= 0) {
                for (int k = 0; k <= c && k * price <= f[j]; ++k) {
                    long long next = min(W + B * (j + k), f[j] - k * price + X);
                    g[j + k] = max(g[j + k], next);
                }
            }
        f.swap(g);
    }
    while (f.back() < 0) f.pop_back();
    cout << f.size() - 1 << '\n';
}
