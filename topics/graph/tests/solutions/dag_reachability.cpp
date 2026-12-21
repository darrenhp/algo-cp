#include "snippets/paths/dag_reachability.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    cp::AdjGraph<> g(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        g.arc(u - 1, v - 1);
    }
    vector<pair<int, int>> queries(q);
    for (auto &[u, v] : queries) {
        cin >> u >> v;
        --u;
        --v;
    }
    for (int ok : cp::offline_reachability(g, std::move(queries)))
        cout << (ok ? "YES" : "NO") << '\n';
}
