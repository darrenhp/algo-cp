#pragma once
#include <cassert>
#include <numeric>
#include <span>
#include <vector>
#include <utility>
// 压缩行存储与稀疏邻接表 · 构造 O(n+m)，取行 O(1)
// 行号从 0 开始，operator[] 返回只读视图，同一行保持原输入顺序。视图的生命周期不超过原对象。
namespace cp {
template <class T> class Csr {
    std::vector<int> pos;
    std::vector<T> data;

  public:
    Csr(int n, std::vector<std::pair<int, T>> values) : pos(n + 1) {
        for (auto &[r, x] : values) {
            assert(0 <= r && r < n);
            ++pos[r + 1];
        }
        std::partial_sum(pos.begin(), pos.end(), pos.begin());
        auto next = pos;
        std::vector<int> ord(values.size());
        for (int i = 0; i < int(values.size()); ++i)
            ord[next[values[i].first]++] = i;
        data.reserve(values.size());
        for (int i : ord)
            data.emplace_back(std::move(values[i].second));
    }
    int size() const { return int(pos.size()) - 1; }
    std::span<const T> operator[](int i) const {
        assert(0 <= i && i < size());
        return std::span<const T>(data).subspan(pos[i], pos[i + 1] - pos[i]);
    }
};
} // namespace cp
