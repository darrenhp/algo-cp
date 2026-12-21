#include "snippets/tree/edge_decomposition.hpp"
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    cp::EdgeDecomposition t(n);
    t.read_tree();
    t.work();
    vector<int> cnt(k + 1);
    long long ans = 0;
    t.for_each_split([&](const auto &a, const auto &b) {
        for (auto p : a) if (p.hops <= k) ++cnt[p.hops];
        for (auto p : b) if (p.hops <= k) ans += cnt[k - p.hops];
        for (auto p : a) if (p.hops <= k) --cnt[p.hops];
    });
    cout << ans << '\n';
}
