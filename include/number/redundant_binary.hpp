#pragma once
#include <cassert>
#include <map>
#include <iterator>

// 稀疏带符号二进制与局部进位 · 单次 ±2ᵏ 均摊 O(log s)，读位 O(log s)，s 为非零位数
// 位号从 0 起。bit(k) 返回无限补码的第 k 位，sign() 返回 −1、0、1。add(k,c) 加 c·2ᵏ，最高位下标须在 long long 内。
namespace cp {
class RedundantBinary {
    std::map<long long, int> d;

  public:
    int sign() const { return d.empty() ? 0 : d.rbegin()->second; }
    int bit(long long k) const {
        assert(k >= 0);
        auto it = d.lower_bound(k);
        bool present = it != d.end() && it->first == k;
        bool borrow = it != d.begin() && std::prev(it)->second < 0;
        return present != borrow;
    }
    void add(long long k, long long c = 1) {
        assert(k >= 0);
        __int128 x = c;
        while (x) {
            x += d[k];
            if (x % 2)
                d[k] = int(x % 2);
            else
                d.erase(k);
            x /= 2;
            if (x)
                ++k;
        }
    }
    void sub(long long k) { add(k, -1); }
};
} // namespace cp
