#pragma once
#include <vector>
#include <utility>
#include <cassert>

// Horn 子句与最小真值赋值 · O(变量数 + 子句总长度)
// 变量从 0 编号。imply 的结论为 −1 表示矛盾，空前提表示无条件成立。solve 返回 {有解,赋值}，可重复调用。
namespace cp {
class HornSat {
    std::vector<std::vector<int>> uses;
    std::vector<int> need, out;

  public:
    explicit HornSat(int n) : uses(n) {}
    void imply(const std::vector<int> &premise, int conclusion) {
        assert(conclusion >= -1 && conclusion < int(uses.size()));
        for (int v : premise)
            uses.at(v).push_back(out.size());
        need.push_back(premise.size());
        out.push_back(conclusion);
    }
    std::pair<bool, std::vector<bool>> solve() const {
        auto left = need;
        std::vector<bool> truth(uses.size());
        std::vector<int> q;
        auto force = [&](int v) {
            if (v < 0)
                return false;
            if (!truth[v]) {
                truth[v] = true;
                q.push_back(v);
            }
            return true;
        };
        for (int i = 0; i < int(out.size()); ++i)
            if (!left[i] && !force(out[i]))
                return {false, {}};
        for (int j = 0; j < int(q.size()); ++j)
            for (int i : uses[q[j]])
                if (!--left[i] && !force(out[i]))
                    return {false, {}};
        return {true, truth};
    }
};
} // namespace cp
