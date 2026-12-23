#pragma once
#include "../suffix_array.hpp"
#include <map>
#include <string>
#include <tuple>
// 按出现位置分解不同子串 · 构造 O(n log n)，定位 O(log n)，空间 O(n)
// 非空子串用 0 基 [l,r)。块按出现次数降序排列。行号增加表示删右端，列号增加表示删左端。right 与 down 给出越过阶梯边界后所在行或列，−1 表示到达空串。
namespace cp {
class SubstringBlocks {
    int n;
    SuffixArray forward, back;
    std::map<std::pair<int, int>, int> index;
    // 全部出现位置的公共前缀长度，以及保持出现次数的最大可删长度加一。
    static auto span(const SuffixArray &s, int l, int r) {
        auto [a, b] = s.interval(l, r);
        int outside = std::max(s.height[a], b < s.n ? s.height[b] : 0);
        return std::pair{s.lcp(s.sa[a], s.sa[b - 1]), r - l - outside};
    }

  public:
    struct Block {
        int l, r, count, x1, x2, y1, y2;
    };
    std::vector<Block> blocks;
    std::vector<int> row, col, width, height, right, down;
    std::pair<int, int> position(int l, int r) const {
        int a = span(forward, l, r).first - (r - l);
        int b = span(back, n - r, n - l).first - (r - l);
        auto [k, end] = forward.interval(l - b, r + a);
        const auto &v = blocks[index.at({k, r + a - l + b})];
        return {v.x1 + a, v.y1 + b};
    }
    explicit SubstringBlocks(std::string_view s)
        : n(s.size()), forward(s), back(std::string(s.rbegin(), s.rend())) {
        if (!n)
            return;
        std::vector<std::tuple<int, int, int>> list{{-1, forward.rank[0], n}};
        for (int i = 1; i < n; i++) {
            int len = forward.height[i];
            if (!len)
                continue;
            int l = forward.sa[i], r = l + len;
            auto [a, b] = forward.interval(l, r);
            if (i != a + 1 && forward.height[i - 1] == len)
                continue;
            if (span(back, n - r, n - l).first == len)
                list.emplace_back(a - b, a, len);
        }
        std::ranges::sort(list);
        for (auto [neg, k, len] : list) {
            if (index.contains({k, len}))
                continue;
            int l = forward.sa[k];
            int r = l + len, x = row.size(), y = col.size(), id = blocks.size();
            int h = span(forward, l, r).second, w = span(back, n - r, n - l).second;
            index[{k, len}] = id;
            blocks.push_back({l, r, -neg, x, x + h, y, y + w});
            row.resize(x + h, id);
            col.resize(y + w, id);
        }
        for (auto [l, r, num, x1, x2, y1, y2] : blocks) {
            for (int x = x1; x < x2; x++) {
                int j = r - (x - x1), w = span(back, n - j, n - l).second;
                width.push_back(w);
                right.push_back(l + w == j ? -1 : position(l + w, j).first);
            }
            for (int y = y1; y < y2; y++) {
                int i = l + (y - y1), h = span(forward, i, r).second;
                height.push_back(h);
                down.push_back(i == r - h ? -1 : position(i, r - h).second);
            }
        }
    }
};
} // namespace cp
