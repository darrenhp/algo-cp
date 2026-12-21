#include "snippets/tropical_matrix.hpp"
#include "snippets/segtree.hpp"
#include <iostream>
#include <string>
using M = cp::MinPlus<5, int>;
M::S transition(char c) {
    auto a = M::e();
    for (int i = 0; i < 4; ++i) {
        if (c == "2017"[i]) {
            a[i][i] = 1;
            a[i][i + 1] = 0;
        }
    }
    if (c == '6') a[3][3] = a[4][4] = 1;
    return a;
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    std::vector<M::S> a(n);
    for (int i = 0; i < n; ++i)
        a[i] = transition(s[i]);
    cp::SegTree<M> t(a);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        int ans = t.prod(l - 1, r)[0][4];
        std::cout << (ans == M::unreachable ? -1 : ans) << '\n';
    }
}
