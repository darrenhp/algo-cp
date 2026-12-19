#include "snippets/lazy_segtree.hpp"
#include <iostream>
struct Info {
    long long zeros, ones, inv;
};
Info combine(Info a, Info b) {
    return {a.zeros + b.zeros, a.ones + b.ones, a.inv + b.inv + a.ones * b.zeros};
}
Info empty_segment() {
    return {};
}
Info flip_bits(bool flip, Info s) {
    if (!flip) return s;
    return {s.ones, s.zeros, s.zeros * s.ones - s.inv};
}
bool compose(bool newer, bool older) {
    return newer != older;
}
bool no_flip() {
    return false;
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<Info> a(n);
    for (auto &s : a) {
        int x;
        std::cin >> x;
        s = {1 - x, x, 0};
    }
    atcoder::lazy_segtree<Info, combine, empty_segment, bool, flip_bits, compose, no_flip> t(a);
    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 1)
            t.apply(l - 1, r, true);
        else
            std::cout << t.prod(l - 1, r).inv << '\n';
    }
}
