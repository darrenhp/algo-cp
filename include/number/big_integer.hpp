#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// 有符号大整数与长除法 · 加减 O(n)，乘除 O(n²)
// 以万进制低位在前存储，长除法逐位试商，独立维护符号。
// 除法向零截断，余数与被除数同号，除数不能为零。
namespace cp {
// 有符号大整数。小端的万进制位，零的符号为 0。除法向零截断，余数与被除数同号。
class BigInteger {
    static constexpr int B = 10000;
    std::vector<int> a;
    int sign = 0;
    void trim() {
        while (!a.empty() && !a.back())
            a.pop_back();
        if (a.empty())
            sign = 0;
    }
    static int cmp(const BigInteger &x, const BigInteger &y) {
        if (x.a.size() != y.a.size())
            return x.a.size() < y.a.size() ? -1 : 1;
        for (int i = int(x.a.size()) - 1; i >= 0; --i)
            if (x.a[i] != y.a[i])
                return x.a[i] < y.a[i] ? -1 : 1;
        return 0;
    }

  public:
    BigInteger(long long x = 0) : sign((x > 0) - (x < 0)) {
        for (std::uint64_t u = x < 0 ? -std::uint64_t(x) : std::uint64_t(x); u; u /= B)
            a.push_back(u % B);
    }
    explicit BigInteger(std::string_view s) {
        sign = s.starts_with('-') ? -1 : 1;
        if (s.starts_with('+') || s.starts_with('-'))
            s.remove_prefix(1);
        if (s.empty() || s.find_first_not_of("0123456789") != s.npos)
            throw std::invalid_argument("无效整数");
        while (!s.empty()) {
            int x = 0;
            size_t n = std::min<size_t>(4, s.size());
            for (char c : s.substr(s.size() - n))
                x = x * 10 + c - '0';
            a.push_back(x);
            s.remove_suffix(n);
        }
        trim();
    }
    std::string str() const {
        if (!sign)
            return "0";
        std::string s = sign < 0 ? "-" : "";
        s += std::to_string(a.back());
        for (int i = int(a.size()) - 2; i >= 0; --i)
            s += std::to_string(B + a[i]).substr(1);
        return s;
    }
    friend std::ostream &operator<<(std::ostream &os, const BigInteger &x) { return os << x.str(); }
    friend std::istream &operator>>(std::istream &in, BigInteger &x) {
        std::string s;
        if (in >> s)
            x = BigInteger(s);
        return in;
    }
    bool operator==(const BigInteger &) const = default;
    auto operator<=>(const BigInteger &y) const {
        return sign != y.sign ? sign <=> y.sign : sign * cmp(*this, y) <=> 0;
    }
    BigInteger operator-() const {
        auto x = *this;
        x.sign = -sign;
        return x;
    }
    friend BigInteger operator+(const BigInteger &x, const BigInteger &y) {
        if (!y.sign)
            return x;
        if (cmp(x, y) < 0)
            return y + x;
        auto z = x;
        int carry = 0, d = x.sign * y.sign;
        for (size_t i = 0; i < z.a.size(); ++i) {
            int t = z.a[i] + carry + (i < y.a.size() ? d * y.a[i] : 0);
            carry = (t >= B) - (t < 0);
            z.a[i] = t - carry * B;
        }
        if (carry)
            z.a.push_back(carry);
        z.trim();
        return z;
    }
    friend BigInteger operator-(const BigInteger &x, const BigInteger &y) { return x + (-y); }
    friend BigInteger operator*(const BigInteger &x, const BigInteger &y) {
        BigInteger z;
        z.sign = x.sign * y.sign;
        z.a.resize(x.a.size() + y.a.size());
        for (size_t i = 0; i < x.a.size(); ++i) {
            int carry = 0;
            for (size_t j = 0; j < y.a.size(); ++j) {
                int t = z.a[i + j] + x.a[i] * y.a[j] + carry;
                z.a[i + j] = t % B;
                carry = t / B;
            }
            z.a[i + y.a.size()] = carry;
        }
        z.trim();
        return z;
    }
    static std::pair<BigInteger, BigInteger> divmod(BigInteger x, BigInteger y) {
        if (!y.sign)
            throw std::domain_error("除数为零");
        BigInteger q, r;
        q.sign = x.sign * y.sign;
        q.a.resize(x.a.size());
        y.sign = 1;
        for (int i = int(x.a.size()) - 1; i >= 0; --i) {
            r.a.insert(r.a.begin(), x.a[i]);
            r.sign = 1;
            r.trim();
            int l = 0, h = B;
            while (l + 1 < h) {
                int mid = (l + h) / 2;
                (y * mid <= r ? l : h) = mid;
            }
            q.a[i] = l;
            r = r - y * l;
        }
        q.trim();
        r.sign *= x.sign;
        return {q, r};
    }
    friend BigInteger operator/(const BigInteger &x, const BigInteger &y) { return divmod(x, y).first; }
    friend BigInteger operator%(const BigInteger &x, const BigInteger &y) { return divmod(x, y).second; }
};
} // namespace cp
