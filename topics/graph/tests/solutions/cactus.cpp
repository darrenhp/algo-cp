#include "snippets/structure/cactus.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    cp::Cactus g(n);
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        g.add(u - 1, v - 1, w);
    }
    if (!g.work()) return 0;
    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << g.dist(u - 1, v - 1) << '\n';
    }
}
