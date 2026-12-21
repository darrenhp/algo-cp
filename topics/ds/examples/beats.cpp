#include "snippets/beats.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a)
        std::cin >> x;
    using A = cp::ClampAddAction<>;
    auto t = cp::make_beats<A>(a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 3)
            std::cout << t.prod(l, r).sum << '\n';
        else {
            long long x;
            std::cin >> x;
            t.apply(l, r, op == 0 ? A::chmin(x) : op == 1 ? A::chmax(x) : A::add(x));
        }
    }
}
