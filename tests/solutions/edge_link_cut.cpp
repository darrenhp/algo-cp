#include "snippets/dynamic/edge_link_cut.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    cp::EdgeLinkCut<> t(n);
    for (int i = 1, u, v, w; i < n; i++) {
        cin >> u >> v >> w;
        t.link(u - 1, v - 1, w);
    }
    cin >> q;
    while (q--) {
        int op, u, x;
        cin >> op >> u >> x;
        if (op == 1)
            t.set(u - 1, x);
        else
            cout << t.prod_path(u - 1, x - 1) << '\n';
    }
}
