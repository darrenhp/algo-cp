#include <algorithm>
#include <array>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> cnt(m + 1);
    for (int i = 0, x; i < n; ++i) {
        cin >> x;
        ++cnt[x];
    }
    using Table = array<array<int, 3>, 3>;
    Table f, g;
    for (auto &row : f) row.fill(-1);
    f[0][0] = 0;
    for (int i = 1; i <= m; ++i) {
        for (auto &row : g) row.fill(-1);
        for (int x = 0; x < 3; ++x)
            for (int y = 0; y < 3; ++y)
                if (f[x][y] >= 0)
                    for (int z = 0; z < 3 && x + y + z <= cnt[i]; ++z)
                        g[y][z] = max(g[y][z], f[x][y] + z + (cnt[i] - x - y - z) / 3);
        f = g;
    }
    cout << f[0][0] << '\n';
}
