#include "snippets/persistent_affine.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (auto &x : a)
        std::cin >> x;
    cp::PersistentAffine<> t(a);
    // v[i+1] 对应第 i 次操作产生的版本，v[0] 对应初始版本 -1。
    std::vector<int> v(q + 1);
    for (int i = 0; i < q; i++) {
        int op, k, l, r;
        std::cin >> op >> k;
        if (op == 0) {
            int b, c;
            std::cin >> l >> r >> b >> c;
            v[i + 1] = t.apply(v[k + 1], l, r, b, c);
        } else if (op == 1) {
            int s;
            std::cin >> s >> l >> r;
            v[i + 1] = t.copy(v[k + 1], v[s + 1], l, r);
        } else {
            std::cin >> l >> r;
            std::cout << t.sum(v[k + 1], l, r) << '\n';
        }
    }
}
