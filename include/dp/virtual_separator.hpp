#pragma once
#include "terminal_cut.hpp"
#include <algorithm>
#include <vector>

// 虚树分离关键点 · k log n
// 每次询问要删除最少的非关键点，让关键点两两不连通。
// 顶点从 0 开始编号。
namespace cp {
template <class Tree> int virtual_separator(const Tree &tree, std::vector<int> keys) {
    auto before = [&](int a, int b) { return tree.in[a] < tree.in[b]; };
    std::sort(keys.begin(), keys.end(), before);
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    if (keys.size() < 2) return 0;
    auto nodes = keys;
    for (int i = 1; i < int(keys.size()); ++i) nodes.push_back(tree.lca(keys[i - 1], keys[i]));
    std::sort(nodes.begin(), nodes.end(), before);
    nodes.erase(std::unique(nodes.begin(), nodes.end()), nodes.end());
    int n = nodes.size(), j = 0;
    std::vector<int> stack, parent(n, -1), marked(n);
    std::vector<long long> edge(n, -1);
    for (int i = 0; i < n; ++i) {
        int u = nodes[i];
        if (j < int(keys.size()) && keys[j] == u) marked[i] = 1, ++j;
        while (!stack.empty() && !tree.is_ancestor(nodes[stack.back()], u)) stack.pop_back();
        if (!stack.empty()) {
            parent[i] = stack.back();
            if (tree.par[u] != nodes[parent[i]]) edge[i] = 1;
        }
        stack.push_back(i);
    }
    return terminal_cut(parent, marked, std::vector<long long>(n, 1), edge);
}
}
