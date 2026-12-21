#pragma once
#include <cassert>
#include <cstdint>
#include <type_traits>
#include <vector>

// CUT begin
namespace cp {

// 可持久化 01 Trie · 每次 O(B) 时间，追加分配 B+1 个节点。
// cp::PersistentTrie<8> t;
// t.push(3);
// t.push(6);
// assert(t.max_xor(0, 2, 1) == 7);
template <int B = 32> class PersistentTrie {
    static_assert(1 <= B && B <= 64);
    using U = std::conditional_t<(B <= 32), std::uint32_t, std::uint64_t>;
    static bool fits(std::uint64_t x) {
        if constexpr (B == 64)
            return true;
        else
            return (x >> B) == 0;
    }
    struct Node {
        int ch[2] = {}, cnt = 0;
    };
    std::vector<Node> t = {{}};
    std::vector<int> roots = {0};
    int clone(int p) {
        t.push_back(t[p]);
        ++t.back().cnt;
        return int(t.size()) - 1;
    }

  public:
    int size() const { return int(roots.size()) - 1; }
    void push(U x) {
        assert(fits(x));
        int p = clone(roots.back());
        roots.push_back(p);
        for (int i = B - 1; i >= 0; i--) {
            int b = x >> i & 1;
            int q = clone(t[p].ch[b]);
            t[p].ch[b] = q;
            p = q;
        }
    }
    // 按 [l,r) 内的异或值升序选择，k 从 0 开始。
    U kth_xor(int l, int r, U x, int k) const {
        assert(0 <= l && l <= r && r <= size() && fits(x) && 0 <= k && k < r - l);
        int a = roots[l], b = roots[r];
        U ans = 0;
        for (int i = B - 1; i >= 0; --i) {
            int c = (x >> i) & 1;
            int cnt = t[t[b].ch[c]].cnt - t[t[a].ch[c]].cnt;
            if (k >= cnt) {
                k -= cnt;
                ans |= U(1) << i;
                c ^= 1;
            }
            a = t[a].ch[c];
            b = t[b].ch[c];
        }
        return ans;
    }
    U min_xor(int l, int r, U x) const { return kth_xor(l, r, x, 0); }
    U max_xor(int l, int r, U x) const { return kth_xor(l, r, x, r - l - 1); }
    int count_less_xor(int l, int r, U x, std::uint64_t limit) const {
        assert(0 <= l && l <= r && r <= size() && fits(x));
        if (!fits(limit)) return r - l;
        int a = roots[l], b = roots[r], ans = 0;
        for (int i = B - 1; i >= 0 && a != b; --i) {
            int c = (x >> i) & 1;
            if ((limit >> i) & 1) {
                ans += t[t[b].ch[c]].cnt - t[t[a].ch[c]].cnt;
                c ^= 1;
            }
            a = t[a].ch[c];
            b = t[b].ch[c];
        }
        return ans;
    }
};

} // namespace cp
