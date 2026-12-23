#pragma once
#include <algorithm>
#include <array>
#include <string>
#include <cassert>

// 字母加法算式求解 · 最坏 O(10! · L)，L 为列数
// 十进制，输入为非空单字节字符串，多位数禁止前导零。回调依次接收三个数字串，可保留超过 64 位的解。递归深度为 O(L)。
namespace cp {
template <class Emit> void alphametic(std::string a, std::string b, std::string c, Emit emit) {
    assert(!a.empty() && !b.empty() && !c.empty());
    int n = c.size();
    if (std::max(a.size(), b.size()) > c.size() || std::max(a.size(), b.size()) + 1 < c.size())
        return;
    std::array<int, 256> d;
    d.fill(-1);
    std::array<bool, 256> lead{};
    int used = 0;
    for (auto *s : {&a, &b, &c})
        if (s->size() > 1)
            lead[(unsigned char)s->front()] = true;
    auto word = [&](std::string s) {
        for (char &x : s)
            x = char('0' + d[(unsigned char)x]);
        return s;
    };
    auto dfs = [&](auto &&self, int col, int part, int sum) -> void {
        if (col == n) {
            if (!sum)
                emit(word(a), word(b), word(c));
            return;
        }
        const auto &s = part == 0 ? a : part == 1 ? b : c;
        if (col >= int(s.size())) {
            self(self, col, part + 1, sum);
            return;
        }
        unsigned char ch = s[s.size() - 1 - col];
        auto next = [&](int x) {
            if (part < 2)
                self(self, col, part + 1, sum + x);
            else if (sum % 10 == x)
                self(self, col + 1, 0, sum / 10);
        };
        if (d[ch] >= 0) {
            next(d[ch]);
            return;
        }
        for (int x = lead[ch]; x <= 9; ++x)
            if (!(used >> x & 1) && (part != 2 || sum % 10 == x)) {
                d[ch] = x;
                used |= 1 << x;
                next(x);
                used ^= 1 << x;
                d[ch] = -1;
            }
    };
    dfs(dfs, 0, 0, 0);
}
} // namespace cp
