#include "snippets/structure/strongly_connected_components.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::SCC g(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        g.arc(u - 1, v - 1);
    }
    cout << g.work() << '\n';
    for (int id : g.cmp) cout << id + 1 << ' ';
    cout << '\n';
}
