#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int S = 1 << 17, inf = 1000000;
    int mask[60] = {}, bit = 1;
    for (int p = 2; p < 60; ++p)
        if (!mask[p]) {
            for (int j = p; j < 60; j += p) mask[j] |= bit;
            bit <<= 1;
        }
    int n;
    cin >> n;
    vector<vector<unsigned char>> pick(n, vector<unsigned char>(S));
    vector<int> f(S, inf), g(S), a(n);
    f[0] = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        fill(g.begin(), g.end(), inf);
        for (int v = 1; v < 60; ++v) {
            int avail = (S - 1) ^ mask[v], cost = abs(a[i] - v);
            for (int s = avail;; s = (s - 1) & avail) {
                int t = s | mask[v];
                if (f[s] + cost < g[t]) g[t] = f[s] + cost, pick[i][t] = v;
                if (!s) break;
            }
        }
        f.swap(g);
    }
    int s = min_element(f.begin(), f.end()) - f.begin();
    for (int i = n - 1; i >= 0; --i) {
        a[i] = pick[i][s];
        s ^= mask[a[i]];
    }
    for (int i = 0; i < n; ++i) cout << a[i] << (i + 1 == n ? '\n' : ' ');
}
