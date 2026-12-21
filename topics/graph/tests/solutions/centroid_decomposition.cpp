#include "snippets/tree/centroid_decomposition.hpp"
#include <iostream>
#include <tuple>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    cp::Centroid t(n);
    t.read_tree();
    long long ans = 0;
    vector<int> cnt(k + 1), depths;
    vector<tuple<int, int, int>> st;
    cnt[0] = 1;
    t.run(0, [&](int c) {
        int deepest = 0;
        for (int v : t.to[c]) if (t.alive(v)) {
            st.emplace_back(v, c, 1);
            depths.clear();
            while (!st.empty()) {
                auto [u, p, d] = st.back();
                st.pop_back();
                if (d > k) continue;
                ans += cnt[k - d];
                depths.push_back(d);
                deepest = max(deepest, d);
                for (int w : t.to[u]) if (w != p && t.alive(w)) st.emplace_back(w, u, d + 1);
            }
            // 延迟插入，避免同一子树内的两个端点在此重复计数。
            for (int d : depths) ++cnt[d];
        }
        fill(cnt.begin() + 1, cnt.begin() + deepest + 1, 0);
    });
    cout << ans << '\n';
}
