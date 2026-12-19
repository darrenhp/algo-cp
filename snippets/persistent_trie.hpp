#pragma once
#include <cassert>
#include <cstdint>
#include <vector>

// CUT begin
namespace cp {

// 可持久化 01 Trie · 每次 O(B) 时间，追加分配 B+1 个节点。
// cp::PersistentTrie<8> t;
// t.push(3);
// t.push(6);
// assert(t.max_xor(0, 2, 1) == 7);
template <int B = 32> class PersistentTrie {
    static_assert(1 <= B && B <= 32);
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
    void push(std::uint32_t x) {
        assert((std::uint64_t(x) >> B) == 0);
        int p = clone(roots.back());
        roots.push_back(p);
        for (int i = B - 1; i >= 0; i--) {
            int b = x >> i & 1;
            int q = clone(t[p].ch[b]);
            t[p].ch[b] = q;
            p = q;
        }
    }
    // 返回异或值，要求 [l,r) 非空
    std::uint32_t max_xor(int l, int r, std::uint32_t x) const {
        assert(0 <= l && l < r && r <= size() && (std::uint64_t(x) >> B) == 0);
        int a = roots[l], b = roots[r];
        std::uint32_t ans = 0;
        for (int i = B - 1; i >= 0; i--) {
            int c = 1 - (x >> i & 1);
            if (t[t[b].ch[c]].cnt > t[t[a].ch[c]].cnt)
                ans |= std::uint32_t(1) << i;
            else
                c ^= 1;
            a = t[a].ch[c];
            b = t[b].ch[c];
        }
        return ans;
    }
};

} // namespace cp
