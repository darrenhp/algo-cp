#include "snippets/tree/lazy_hld.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    cp::LazyHLD<cp::RangeAddMax> t(n);
    t.read_tree();
    t.work(a);
    while (q--) {
        int op, u, x;
        cin >> op >> u >> x;
        if (op == 1)
            t.set(u - 1, x);
        else
            cout << t.prod_path(u - 1, x - 1) << ' ';
    }
    cout << '\n';
}
