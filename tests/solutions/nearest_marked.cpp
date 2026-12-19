#include "snippets/tree/nearest_marked.hpp"
#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    cp::NearestMarked t(n);
    t.read_tree();
    t.work();
    t.set(0, true);
    while (q--) {
        int op, u;
        cin >> op >> u;
        --u;
        if (op == 1)
            t.set(u, true);
        else
            cout << t.query(u) << '\n';
    }
}
