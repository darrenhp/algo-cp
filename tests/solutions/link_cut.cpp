#include "snippets/dynamic/link_cut.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    cp::LinkCut t(n);
    for (int u = 0; u < n; u++) {
        long long x;
        cin >> x;
        t.set(u, x);
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        t.link(u, v);
    }
    while (q--) {
        int op, u;
        cin >> op >> u;
        if (op == 0) {
            int v, w, x;
            cin >> v >> w >> x;
            t.cut(u, v);
            t.link(w, x);
        } else if (op == 1) {
            long long x;
            cin >> x;
            t.add_value(u, x);
        } else {
            int v;
            cin >> v;
            cout << t.prod_path(u, v) << '\n';
        }
    }
}
