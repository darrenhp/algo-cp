#pragma once
#include <cassert>
#include <string_view>
#include <utility>
#include <vector>
#include "../../ds/wavelet_matrix.hpp"

// 前缀与子串的批量 LCS · 预处理 O(nm log(m+1))，查询 O(log(m+1))
// query(i,l,r) 对应 S[0,i) 和 T[l,r)，空串返回 0。保留每行索引，适合中等规模和大量询问。
namespace cp {
class PrefixSubstringLCS {
    std::vector<WaveletMatrix<int>> rows;
    int m;

  public:
    PrefixSubstringLCS(std::string_view s, std::string_view t) : m(t.size()) {
        if (!m)
            return;
        rows.reserve(s.size());
        std::vector<int> v(m);
        for (int j = 0; j < m; ++j)
            v[j] = j;
        for (char c : s) {
            int left = -1;
            for (int j = 0; j < m; ++j)
                if (c == t[j] || left > v[j])
                    std::swap(left, v[j]);
            rows.emplace_back(v);
        }
    }
    int query(int i, int l, int r) const {
        assert(0 <= l && l <= r && r <= m && i >= 0);
        if (!i || l == r)
            return 0;
        return rows.at(i - 1).range_freq(l, r, l);
    }
};
} // namespace cp
