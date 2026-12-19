#include "snippets/tree/hld.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    cp::TreeSum t(n);
    t.read_tree();
    t.work();
    for (int i = 0; i < n; i++) t.set(i, a[i]);
    while (q--) {
        int op, u;
        cin >> op >> u;
        --u;
        if (op == 1) {
            long long x;
            cin >> x;
            t.set(u, x);
        } else
            cout << t.prod_path(0, u) << '\n';
    }
}
