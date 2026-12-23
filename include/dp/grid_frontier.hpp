#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
#include <cstdint>
#include <numeric>
// 网格连通状态转移 · 逐格 O(w)，整行 O(w²)
// 列号从 0 开始，-1 表示空格，连通标号按首次出现顺序从 0 连续编号。row 的低位对应左列，宽度不超过 64。gone 是封闭分量数，image 将旧标号映射到新标号，消失返回 -1。
namespace cp {
struct GridFrontier {
    std::vector<int> state, image;
    int gone = 0, components = 0;
    static GridFrontier cell(std::vector<int> s, int col, bool fill) {
        int w = s.size();
        assert(0 <= col && col < w);
        int a = s[col], b = col ? s[col - 1] : -1;
        int n = *std::max_element(s.begin(), s.end()) + 1;
        GridFrontier t;
        t.image.assign(n, -1);
        if (fill) {
            if (a >= 0 && b >= 0)
                std::replace(s.begin(), s.end(), b, a);
            s[col] = a >= 0 ? a : b >= 0 ? b : n;
        } else
            s[col] = -1;
        std::vector<int> id(n + 1, -1);
        for (int &x : s)
            if (x != -1) {
                if (id[x] < 0)
                    id[x] = t.components++;
                x = id[x];
            }
        if (fill && a >= 0 && b >= 0)
            id[b] = id[a];
        for (int i = 0; i < n; i++) {
            t.image[i] = id[i];
            t.gone += id[i] < 0;
        }
        t.state = std::move(s);
        return t;
    }
    static GridFrontier row(std::vector<int> s, std::uint64_t mask) {
        int w = s.size();
        assert(w > 0 && w <= 64);
        GridFrontier out;
        out.image.resize(*std::max_element(s.begin(), s.end()) + 1);
        std::iota(out.image.begin(), out.image.end(), 0);
        for (int i = 0; i < w; i++) {
            auto t = cell(std::move(s), i, mask >> i & 1);
            for (int &v : out.image)
                if (v >= 0)
                    v = t.image[v];
            out.gone += t.gone;
            out.components = t.components;
            s = std::move(t.state);
        }
        out.state = std::move(s);
        return out;
    }
};
} // namespace cp
