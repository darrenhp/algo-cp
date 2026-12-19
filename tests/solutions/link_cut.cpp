#include "snippets/dynamic/link_cut.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    cp::LinkCut t(n);
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    t.read_tree(cin, 0);
    t.work(a);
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
