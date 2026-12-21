#include "snippets/matching/edge_coloring.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int l, r, m;
    cin >> l >> r >> m;
    cp::BipartiteEdgeColoring g;
    while (m--) {
        int a, b;
        cin >> a >> b;
        g.add(a, b);
    }
    auto c = g.colors();
    cout << (c.empty() ? 0 : *max_element(c.begin(), c.end()) + 1) << '\n';
    for (int x : c) cout << x << '\n';
}
