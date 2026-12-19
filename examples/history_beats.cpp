#include "snippets/history_beats.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a)
        std::cin >> x;
    cp::HistoryBeats t(a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        --l;
        if (op <= 2) {
            long long x;
            std::cin >> x;
            if (op == 1)
                t.add(l, r, x);
            else
                t.chmin(l, r, x);
        } else
            std::cout << (op == 3 ? t.sum(l, r) : op == 4 ? t.max(l, r) : t.history(l, r)) << '\n';
    }
}
