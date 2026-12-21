#include "snippets/matching/kuhn_munkres.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::KM g(n);
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        g.add(u - 1, v - 1, w);
    }
    auto ans = g.perfect().value(); // 题目保证存在完美匹配
    cout << ans.weight << '\n';
    for (int u : ans.match_r) cout << u + 1 << ' ';
    cout << '\n';
}
