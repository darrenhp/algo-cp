#pragma once
#include <vector>
#include <map>
#include <cassert>
// 确定自动机最小化与输出等价 · 最坏 O(σ n² log n)
// 状态和字母均从 0 开始，转移表必须完整。输出为任意整数。minimized 返回新自动机，新初态为 0。
namespace cp {
struct Dfa {
    int start;
    std::vector<std::vector<int>> go;
    std::vector<int> output;
    int eval(const std::vector<int> &w) const {
        int u = start;
        for (int c : w)
            u = go[u][c];
        return output[u];
    }
    Dfa minimized() const {
        int n = go.size();
        assert(start >= 0 && start < n && int(output.size()) == n);
        std::vector<int> order{start}, id(n, -1), next(n, -1);
        id[start] = 0;
        for (int i = 0; i < int(order.size()); i++) {
            int u = order[i];
            assert(go[u].size() == go[start].size());
            for (int v : go[u]) {
                assert(0 <= v && v < n);
                if (id[v] < 0)
                    id[v] = 0, order.push_back(v);
            }
        }
        int total = 0;
        do {
            std::map<std::vector<int>, int> m;
            for (int u : order) {
                std::vector<int> key{output[u]};
                for (int v : go[u])
                    key.push_back(id[v]);
                next[u] = m.try_emplace(std::move(key), int(m.size())).first->second;
            }
            total = m.size();
            if (next == id)
                break;
            id.swap(next);
        } while (true);
        Dfa out{0, {}, {}};
        for (int u : order)
            if (id[u] == int(out.go.size())) {
                out.output.push_back(output[u]);
                out.go.emplace_back();
                for (int v : go[u])
                    out.go.back().push_back(id[v]);
            }
        return out;
    }
};
} // namespace cp
