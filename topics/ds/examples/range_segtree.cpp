#include "ds/range_segtree.hpp"
#include <iostream>

// 区间加、区间赋值、区间求和。输入的闭区间 [from,to] 从 1 开始。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto &x : a) std::cin >> x;
    cp::RangeSegTree t(a);
    while (q--) {
        int type, from, to;
        std::cin >> type >> from >> to;
        int l = from - 1, r = to;  // 换成从 0 开始的 [l,r)
        if (type == 3) {
            std::cout << t.sum(l, r) << '\n';
        } else {
            long long x;
            std::cin >> x;
            if (type == 1) t.add(l, r, x);
            else t.assign(l, r, x);
        }
    }
}
