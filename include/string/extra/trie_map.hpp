#pragma once
#include <map>
#include <vector>
// 任意有序键的前缀树 · 串长 L，O(L log σ)
// 根编号 0，find 不存在返回 -1。erase 删一次，节点不回收。支持重复序列和空序列。
namespace cp {
template <class K> class TrieMap {
    struct Node {
        std::map<K, int> next;
        int pass = 0, end = 0;
    };
    std::vector<Node> t{1};

  public:
    int step(int u, const K &x) const {
        auto it = t[u].next.find(x);
        return it == t[u].next.end() || !t[it->second].pass ? -1 : it->second;
    }
    int find(const auto &s) const {
        int u = 0;
        for (auto &x : s) {
            u = step(u, x);
            if (u < 0)
                break;
        }
        return u;
    }
    int prefix_count(const auto &s) const {
        int u = find(s);
        return u < 0 ? 0 : t[u].pass;
    }
    int count(const auto &s) const {
        int u = find(s);
        return u < 0 ? 0 : t[u].end;
    }
    int insert(const auto &s) {
        int u = 0;
        ++t[u].pass;
        for (auto &x : s) {
            auto [it, added] = t[u].next.try_emplace(x, int(t.size()));
            u = it->second;
            if (added)
                t.emplace_back();
            ++t[u].pass;
        }
        ++t[u].end;
        return u;
    }
    bool erase(const auto &s) {
        int u = 0;
        std::vector<int> path{0};
        for (auto &x : s) {
            u = step(u, x);
            if (u < 0)
                return false;
            path.push_back(u);
        }
        if (!t[u].end)
            return false;
        --t[u].end;
        for (int v : path)
            --t[v].pass;
        return true;
    }
};
} // namespace cp
