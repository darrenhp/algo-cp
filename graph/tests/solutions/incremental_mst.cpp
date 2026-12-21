#include "snippets/dynamic/incremental_mst.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    cp::IncrementalMST g(n);
    for (int i = 0; i < n - 1 + q; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g.add(u - 1, v - 1, w);
        if (i >= n - 1) cout << g.cost() << '\n';
    }
}
