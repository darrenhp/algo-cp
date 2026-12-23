#pragma once
#include "modint.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

// 杨图。行和列的下标均从 0 开始。
namespace cp {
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
        for (int width : rows | std::views::reverse)
            for (int j = 0; j < width; ++j) product *= width-j+columns[j]++;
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
    // 标准多米诺杨表数。每次删除使剩余形状仍为杨图的相邻两格，空图计 1。
    M domino_tableaux() const {
        if (cells % 2) return 0;
        // 由小到大扫描 beta 数，按奇偶拆成两条轨道。可移动的距离即商分拆的行长。
        std::vector<int> part[2];
        int n = rows.size() + rows.size() % 2;
        for (int i = n - 1; i >= 0; --i) {
            long long b = (i < int(rows.size()) ? rows[i] : 0LL) + n - 1 - i;
            auto &p = part[b % 2];
            p.push_back(int(b / 2) - int(p.size()));
        }
        if (part[0].size() != part[1].size()) return 0;
        M ans = M::fac(cells / 2);
        for (auto &p : part) {
            std::ranges::reverse(p);
            ans *= YoungDiagram(std::move(p)).inv_hooks;
        }
        return ans;
    }
    M schur(int m) const {
        if(m < int(rows.size())) return 0;
        M r = inv_hooks;
        for (int i = 0; i < int(rows.size()); ++i)
            for (int j = 0; j < rows[i]; ++j) r *= M(m)+j-i;
        return r;
    }
    using Tableau = std::vector<std::vector<int>>;
    // RSK 行插入。P 保存元素，Q 保存从 0 开始的插入次序。允许输入有重复值。
    static std::pair<Tableau, Tableau> rsk(const std::vector<int> &word) {
        Tableau p, q;
        for (int t = 0; t < int(word.size()); ++t) {
            int x = word[t], i = 0;
            for (; i < int(p.size()); ++i) {
                auto it = std::ranges::upper_bound(p[i], x);
                if (it == p[i].end()) break;
                std::swap(*it, x);
            }
            if (i == int(p.size())) { p.emplace_back(); q.emplace_back(); }
            p[i].push_back(x);
            q[i].push_back(t);
        }
        return {std::move(p), std::move(q)};
    }
    // 输入须为合法的同形插入表和记录表。按时间逆序删角，逐行换回最右侧较小值。
    static std::vector<int> inverse_rsk(Tableau p, const Tableau &q) {
        int n = 0;
        for (const auto &r : q) n += r.size();
        std::vector<int> row(n), word(n);
        for (int i = 0; i < int(q.size()); ++i)
            for (int t : q[i]) row.at(t) = i;
        for (int t = n - 1; t >= 0; --t) {
            int i = row[t], x = p[i].back();
            p[i].pop_back();
            while (i > 0) {
                auto &r = p[--i];
                auto it = std::ranges::lower_bound(r, x);
                std::swap(*--it, x);
            }
            word[t] = x;
        }
        return word;
    }
    static std::vector<int> shape(const std::vector<int> &word) {
        std::vector<int> ans;
        for (auto tables = rsk(word); const auto &r : tables.first) ans.push_back(int(r.size()));
        return ans;
    }
};
}
