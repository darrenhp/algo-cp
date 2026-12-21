#include "ds/rollback_li_chao.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    struct Query {
        int type = 0;
        long long l, r, a, b;
    };
    std::vector<Query> ops(n + q);
    std::vector<long long> xs;
    for (int i = 0; i < n + q; ++i) {
        auto &[op, l, r, a, b] = ops[i];
        if (i >= n) std::cin >> op;
        if (op) {
            std::cin >> l;
            xs.push_back(l);
        } else
            std::cin >> l >> r >> a >> b;
    }
    cp::RollbackLiChao<> t(std::move(xs));
    for (auto [op, l, r, a, b] : ops) {
        if (!op)
            t.add_segment(l, r, a, b);
        else if (auto [ok, ans] = t.get(l); ok)
            std::cout << static_cast<long long>(ans) << '\n';
        else
            std::cout << "INFINITY\n";
    }
}
