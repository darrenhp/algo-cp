#pragma once
#include <algorithm>
#include <chrono>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>

// 输入输出、128 位整数与计时 · 按读写长度线性
// 把多个字段组合为一次读取。128 位整数独立处理符号与十进制转换，计时使用单调时钟。
// line 从当前位置读到行末。parse128 拒绝溢出和非法字符。
namespace cp {
// 从十进制读写有符号 128 位数，允许最小负数。越界或格式错误时返回 false。
inline std::string decimal128(__int128 x) {
    bool sign = x < 0;
    __uint128_t v = sign ? -__uint128_t(x) : __uint128_t(x);
    std::string s;
    do {
        s += char('0' + v % 10);
        v /= 10;
    } while (v);
    if (sign)
        s += '-';
    std::ranges::reverse(s);
    return s;
}
inline bool parse128(std::string_view s, __int128 &out) {
    bool sign = s.starts_with('-');
    if (sign || s.starts_with('+'))
        s.remove_prefix(1);
    if (s.empty())
        return false;
    __uint128_t lim = (__uint128_t(1) << 127) - !sign, x = 0;
    for (char c : s) {
        unsigned v = c - '0';
        if (v >= 10 || x > (lim - v) / 10)
            return false;
        x = x * 10 + v;
    }
    out = __int128(sign ? -x : x);
    return true;
}
struct Reader {
    std::istream &in = std::cin;
    bool read(__int128 &x) {
        std::string s;
        return bool(in >> s) && parse128(s, x);
    }
    template <class T> bool read(T &x) { return bool(in >> x); }
    template <class... Ts> bool operator()(Ts &...xs) { return (read(xs) && ...); }
    // 从当前位置读到行末，保留空行。混用按词读取时，先消耗行尾。
    bool line(std::string &s) { return bool(std::getline(in, s)); }
};
struct Writer {
    std::ostream &out = std::cout;
    void write(__int128 x) { out << decimal128(x); }
    template <class T> void write(const T &x) { out << x; }
    template <class... Ts> void operator()(const Ts &...xs) {
        int i = 0;
        auto item = [&](auto &x) {
            if (i++)
                out << ' ';
            write(x);
        };
        (item(xs), ...);
        out << '\n';
    }
};
struct Timer {
    using Clock = std::chrono::steady_clock;
    Clock::time_point start = Clock::now();
    double seconds() const { return std::chrono::duration<double>(Clock::now() - start).count(); }
    void reset() { start = Clock::now(); }
};
} // namespace cp
