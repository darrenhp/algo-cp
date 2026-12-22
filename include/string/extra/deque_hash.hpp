#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
#include "../../ds/string_hash_monoid.hpp"

// 双端滚动哈希 · 两端操作均摊 O(1)
// 下标从 0 开始，查询 [l,r)。get 返回与 StringHashMonoid 相同的双向摘要。指纹判等存在碰撞概率。
namespace cp {
class DequeHash : public StringHashMonoid {
    struct Stack {
        std::vector<unsigned char> c;
        std::vector<U> h{0}, g{0}, pw{1};
        static U inverse_base() {
            static U result = []() {
                U b = base(), x = 1;
                for (U k = mod - 2; k; k >>= 1, b = mul(b, b))
                    if (k & 1)
                        x = mul(x, b);
                return x;
            }();
            return result;
        }
        std::vector<U> inv{1};
        void push(unsigned char x) {
            c.push_back(x);
            h.push_back((mul(h.back(), base()) + 1 + x) % mod);
            g.push_back((g.back() + mul(pw.back(), 1 + x)) % mod);
            pw.push_back(mul(pw.back(), base()));
            inv.push_back(mul(inv.back(), inverse_base()));
        }
        void pop() {
            c.pop_back();
            h.pop_back();
            g.pop_back();
            pw.pop_back();
            inv.pop_back();
        }
        S get(int l, int r) const {
            return {(h[r] + mod - mul(h[l], pw[r - l])) % mod, mul((g[r] + mod - g[l]) % mod, inv[l]),
                    pw[r - l], r - l};
        }
    } a, b;
    static void drop(Stack &x, Stack &y) {
        if (x.c.empty()) {
            assert(!y.c.empty());
            auto c = std::move(y.c);
            y = Stack{};
            int k = (c.size() + 1) / 2;
            for (int i = k; i-- > 0;)
                x.push(c[i]);
            for (int i = k; i < int(c.size()); ++i)
                y.push(c[i]);
        }
        x.pop();
    }

  public:
    int size() const { return a.c.size() + b.c.size(); }
    void push_front(unsigned char c) { a.push(c); }
    void push_back(unsigned char c) { b.push(c); }
    void pop_front() { drop(a, b); }
    void pop_back() { drop(b, a); }
    S get(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        int n = a.c.size();
        return op(reverse(a.get(std::max(n - r, 0), std::max(n - l, 0))),
                  b.get(std::max(l - n, 0), std::max(r - n, 0)));
    }
};
} // namespace cp
