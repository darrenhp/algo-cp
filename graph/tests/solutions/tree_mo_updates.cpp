#include "snippets/tree/tree_mo_updates.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    vector<long long> v(m), w(n), ans;
    vector<int> a(n), cnt(m);
    for (auto &x : v) cin >> x;
    for (auto &x : w) cin >> x;
    cp::TreeMoUpdates<> t(n);
    t.read_tree();
    t.work();
    for (int &x : a) {
        cin >> x;
        --x;
    }
    while (q--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op) {
            t.query(x - 1, y - 1);
            ans.push_back(0);
        } else
            t.set(x - 1, y - 1);
    }
    long long sum = 0;
    t.run(
        a, [&](int, int c) { sum += v[c] * w[cnt[c]++]; },
        [&](int, int c) { sum -= v[c] * w[--cnt[c]]; }, [&](int id) { ans[id] = sum; });
    for (auto x : ans) cout << x << '\n';
}
