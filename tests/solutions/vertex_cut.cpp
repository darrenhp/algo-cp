#include "snippets/flow/vertex_cut.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    cp::VertexCut g(n);
    for (int i = 0, u, v; i < m; i++) {
        cin >> u >> v;
        g.add(u - 1, v - 1);
    }
    vector<long long> cost(n);
    for (auto &x : cost) cin >> x;
    auto ans = g.work(0, n - 1, cost);
    cout << ans->cost << '\n' << ans->vertices.size() << '\n';
    for (int u : ans->vertices) cout << u + 1 << ' ';
    cout << '\n';
}
