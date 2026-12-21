#pragma once
#include <cassert>
#include <string_view>
#include <utility>
#include <vector>

// 增量 AC 自动机 · 增量维护失配指针
// 插入新模式时沿反向失配边查找需要修正的旧状态，再沿失配树累计出现次数。
// 按无符号字节匹配，状态 0 是根。模式串非空，可重复。
// 参考并致谢 hitonanode/cplib-cpp/string/incremental_matching.hpp
namespace cp {
class IncrementalMatching {
    struct Node {
        int fail = 0, slot = 0;
        std::vector<std::pair<unsigned char, int>> edges;
        std::vector<int> inverse;
        int child(unsigned char c) const {
            for (auto [key, v] : edges)
                if (key == c)
                    return v;
            return 0;
        }
    };
    std::vector<Node> nodes{1};
    std::vector<int> ends, order;

    // 新边 u → v 出现后，只更新反向失配树各分支上最先遇到的同字符边。
    int extend(int u, unsigned char c) {
        int v = nodes.size();
        int fallback = u ? step(nodes[u].fail, c) : 0;
        nodes.emplace_back();
        nodes[u].edges.emplace_back(c, v);
        nodes[v].fail = fallback;
        // 先在旧失配树上收集，再统一改边。否则插入 a 时可能只修正 ba，漏掉 baa。
        std::vector<int> pending{u};
        auto &affected = nodes[v].inverse;
        while (!pending.empty()) {
            int y = pending.back();
            pending.pop_back();
            for (int x : nodes[y].inverse) {
                if (int w = nodes[x].child(c))
                    affected.push_back(w);
                else
                    pending.push_back(x);
            }
        }
        // 交换到末尾再删除，避免反向边随历次插入不断累积。
        for (int i = 0; i < int(affected.size()); ++i) {
            int w = affected[i];
            auto &old = nodes[nodes[w].fail].inverse;
            int pos = nodes[w].slot;
            old[pos] = old.back();
            nodes[old[pos]].slot = pos;
            old.pop_back();
            nodes[w].fail = v;
            nodes[w].slot = i;
        }
        nodes[v].slot = nodes[fallback].inverse.size();
        nodes[fallback].inverse.push_back(v);
        order.clear();
        return v;
    }

  public:
    // 返回从 0 开始的模式编号。重复插入同一个串会得到不同编号。
    int add(std::string_view pattern) {
        assert(!pattern.empty());
        int u = 0;
        for (unsigned char c : pattern) {
            int v = nodes[u].child(c);
            u = v ? v : extend(u, c);
        }
        ends.push_back(u);
        return int(ends.size()) - 1;
    }

    // 从状态 u 读一个字节，无法匹配时回到根 0。
    int step(int u, unsigned char c) const {
        assert(0 <= u && u < int(nodes.size()));
        while (true) {
            int v = nodes[u].child(c);
            if (v || !u)
                return v;
            u = nodes[u].fail;
        }
    }

    // 按模式编号统计出现次数，允许重叠。插入后首次查询自动更新遍历顺序。
    std::vector<int> match(std::string_view text) {
        if (order.empty()) {
            order.push_back(0);
            for (int i = 0; i < int(order.size()); ++i)
                for (auto [c, v] : nodes[order[i]].edges)
                    order.push_back(v);
        }
        std::vector<int> count(nodes.size());
        int u = 0;
        for (unsigned char c : text)
            ++count[u = step(u, c)];
        for (int i = int(order.size()) - 1; i > 0; --i) {
            int v = order[i];
            count[nodes[v].fail] += count[v];
        }
        std::vector<int> result;
        result.reserve(ends.size());
        for (int v : ends)
            result.push_back(count[v]);
        return result;
    }
};
} // namespace cp
