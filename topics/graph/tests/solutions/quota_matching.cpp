#include "snippets/matching/quota_matching.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cp::QuotaMatching g(n, n);
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++) {
            int w;
            cin >> w;
            g.add(u, v, w);
        }
    auto ans = g.work(n);
    cout << ans->cost << '\n';
    for (int id : ans->ids) cout << id / n + 1 << ' ' << id % n + 1 << '\n';
}
