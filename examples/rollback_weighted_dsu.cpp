#include "snippets/rollback_weighted_dsu.hpp"
#include <iostream>
struct Mint {
    static constexpr int mod = 998244353;
    int v = 0;
    Mint operator+(Mint x) const { return {(v + x.v) % mod}; }
    Mint operator-(Mint x) const { return {(v - x.v + mod) % mod}; }
    bool operator==(Mint x) const { return v == x.v; }
};
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    cp::RollbackWeightedDSU<Mint> d(n);
    while (q--) {
        int op, u, v;
        std::cin >> op >> u >> v;
        if (op == 0) {
            int x;
            std::cin >> x;
            int s = d.snapshot();
            bool ok = d.merge(v, u, {x});
            if (!ok) d.rollback(s);
            std::cout << ok << '\n';
        } else {
            auto x = d.diff(v, u);
            std::cout << (x ? x->v : -1) << '\n';
        }
    }
}
