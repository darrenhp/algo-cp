#pragma once
#include <vector>
#include "../ds/persistent_array.hpp"
#include <algorithm>
#include <utility>

// 整数边标的通用 Trie 失配链接。参考并致谢 maspypy/library/string/aho_corasick_for_general_trie.hpp。
namespace cp {
// g[u] 的元素为 {子节点,字符编号}，根为 0，同父边标互异。根的失配链接为 −1。
// 按 BFS 顺序继承失配节点的转移表，只覆盖真实儿子。时间 O(n log n)，空间 O(n log(σ+1))。
inline std::vector<int> trie_failure(const std::vector<std::vector<std::pair<int, int>>> &g) {
    if (g.empty())
        return {};
    std::vector<int> labels;
    for (const auto &row : g)
        for (auto [v, c] : row)
            labels.push_back(c);
    std::ranges::sort(labels);
    labels.erase(std::unique(labels.begin(), labels.end()), labels.end());
    PersistentArray<int> go(labels.size(), 0);
    std::vector<int> fail(g.size(), -1), version(g.size()), q{0};
    for (int i = 0; i < int(q.size()); ++i) {
        int u = q[i], base = u ? version[fail[u]] : 0;
        version[u] = base;
        for (auto [v, c] : g[u]) {
            int k = std::ranges::lower_bound(labels, c) - labels.begin();
            fail[v] = go.get(base, k);
            version[u] = go.set(version[u], k, v);
            q.push_back(v);
        }
    }
    return fail;
}
} // namespace cp
