#pragma once
#include <string_view>
#include <vector>

// 括号序列的嵌套树 · O(n)
// 根为 0，父节点为 −1，表示全串。其余节点按左括号顺序编号，区间 [l,r) 包含一整对括号。非法输入返回空数组。
namespace cp {
struct BracketNode {
    int parent, l, r;
    std::vector<int> children;
};
inline std::vector<BracketNode> bracket_tree(std::string_view s) {
    int u = 0, n = s.size();
    std::vector<BracketNode> t{{-1, 0, n, {}}};
    for (int i = 0; i < n; ++i) {
        if (s[i] == '(') {
            int v = t.size();
            t[u].children.push_back(v);
            t.push_back({u, i, -1, {}});
            u = v;
        } else if (s[i] == ')' && u) {
            t[u].r = i + 1;
            u = t[u].parent;
        } else
            return {};
    }
    if (u)
        return {};
    return t;
}
} // namespace cp
