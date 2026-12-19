#pragma once
#include "modint.hpp"
#include <stdexcept>
#include <utility>

namespace cp {
// A fixed partition. Rows and columns use zero-based indices.
template <class M = mint> class YoungDiagram {
    std::vector<int> rows, columns;
    int cells = 0;
    M inv_hooks = 1;
public:
    explicit YoungDiagram(std::vector<int> lambda) : rows(std::move(lambda)) {
        for (int i = 0; i < int(rows.size()); ++i) {
            if(rows[i] < 0 || (i && rows[i] > rows[i-1])) throw std::invalid_argument("invalid partition");
            if(rows[i] >= M::mod()-cells) throw std::length_error("YoungDiagram: need size < modulus");
            cells += rows[i];
        }
        while (!rows.empty() && !rows.back()) rows.pop_back();
        if(rows.empty()) return;
        columns.resize(rows[0]);
        M product = 1;
        for (auto it = rows.rbegin(); it != rows.rend(); ++it)
            for (int j = 0; j < *it; ++j) product *= *it-j+columns[j]++;
        inv_hooks = product.inv();
    }
    int size() const { return cells; }
    const std::vector<int> &partition() const & { return rows; }
    std::vector<int> partition() && { return std::move(rows); }
    const std::vector<int> &transpose() const & { return columns; }
    std::vector<int> transpose() && { return std::move(columns); }
    int hook(int i, int j) const {
        if(i < 0 || i >= int(rows.size()) || j < 0 || j >= rows[i]) throw std::out_of_range("invalid cell");
        return rows[i]-j+columns[j]-i-1;
    }
    M tableaux() const { return M::fac(cells)*inv_hooks; }
    M schur(int m) const {
        if(m < int(rows.size())) return 0;
        M r = inv_hooks;
        for (int i = 0; i < int(rows.size()); ++i)
            for (int j = 0; j < rows[i]; ++j) r *= M(m)+j-i;
        return r;
    }
    // Weakly increasing rows, strictly increasing columns for repeated letters.
    static std::vector<int> shape(const std::vector<int> &word) {
        std::vector<std::vector<int>> rows;
        for (int x : word) {
            int i = 0;
            for (; i < int(rows.size()); ++i) {
                auto &r = rows[i];
                auto it = std::upper_bound(r.begin(),r.end(),x);
                if(it == r.end()) { r.push_back(x); break; }
                std::swap(*it,x);
            }
            if(i == int(rows.size())) rows.push_back({x});
        }
        std::vector<int> ans; for (auto &r : rows) ans.push_back(int(r.size()));
        return ans;
    }
};
} // namespace cp
