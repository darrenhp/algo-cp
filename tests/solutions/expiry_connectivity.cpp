#include "snippets/dynamic/expiry_connectivity.hpp"
#include <map>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    cp::ExpiryConnectivity g(n, k + 1);
    map<pair<int, int>, int> start;
    for (int i = 1 - m; i <= k; i++) {
        int type = 1, u, v;
        if (i > 0) cin >> type;
        cin >> u >> v;
        if (u > v) swap(u, v);
        --u;
        --v;
        if (type == 1)
            start[{u, v}] = max(i, 0);
        else {
            g.add(start.at({u, v}), i, u, v);
            start.erase({u, v});
        }
    }
    for (auto [edge, l] : start) g.add(l, k + 1, edge.first, edge.second);
    g.work([](int, const auto &d) { cout << d.components << ' '; });
    cout << '\n';
}
