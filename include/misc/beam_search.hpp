#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 束搜索 · 每层 K 个候选，排序 O(K log K)
// 宽度为正。初始状态也参与筛选，返回最后一层，提前无后继返回空。评分越大越好，不保证全局最优。
namespace cp {
template <class State, class Expand, class Score>
std::vector<State> beam_search(std::vector<State> beam, int steps, int width, Expand expand,
                               Score score) {
    assert(steps >= 0 && width > 0);
    auto keep = [&]() {
        std::stable_sort(beam.begin(), beam.end(),
                         [&](const auto &a, const auto &b) { return score(a) > score(b); });
        if (int(beam.size()) > width)
            beam.erase(beam.begin() + width, beam.end());
    };
    keep();
    for (int layer = 0; layer < steps && !beam.empty(); ++layer) {
        std::vector<State> next;
        for (const auto &x : beam)
            expand(x, layer, [&](State y) { next.push_back(std::move(y)); });
        beam.swap(next);
        keep();
    }
    return beam;
}
} // namespace cp
