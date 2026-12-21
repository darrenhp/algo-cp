#include "snippets/tree/tree_mo.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n), cnt(n), ans(q);
    for (int &x : a) cin >> x;
    auto xs = a;
    sort(xs.begin(), xs.end());
    for (int &x : a) x = lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    cp::TreeMo t(n);
    t.read_tree();
    t.work();
    cp::TreeMo::Queries queries(q);
    for (auto &[u, v] : queries) {
        cin >> u >> v;
        --u;
        --v;
    }
    int distinct = 0;
    t.run(
        queries, [&](int u) { distinct += cnt[a[u]]++ == 0; },
        [&](int u) { distinct -= --cnt[a[u]] == 0; }, [&](int i) { ans[i] = distinct; });
    for (int x : ans) cout << x << '\n';
}
