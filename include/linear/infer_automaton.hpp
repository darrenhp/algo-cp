#pragma once
#include <cassert>
#include <map>
#include <string>
#include <string_view>
#include <vector>
#include "matrix.hpp"

// 从样本推断字符串矩阵 DP · P 个前缀，S 个后缀，逐字符做 S 次 P×S 消元
// 后缀列表第 0 项必须为空串。使用精确域。fit 失败表示样本矛盾，成功也须用未参与建模的串检验。问号表示任意单个字母，字母表非空且不重复。
namespace cp {
template <class T> class InferredAutomaton {
    std::map<char, Matrix<T>> trans;
    std::vector<T> init;

  public:
    template <class F>
    bool fit(std::string_view alphabet, const std::vector<std::string> &prefixes,
             const std::vector<std::string> &suffixes, F value) {
        assert(!alphabet.empty() && !suffixes.empty() && suffixes[0].empty());
        trans.clear();
        int n = prefixes.size(), d = suffixes.size();
        init.resize(d);
        Matrix<T> a(n, d), sum(d, d);
        for (int j = 0; j < d; ++j) {
            init[j] = value(suffixes[j]);
            for (int i = 0; i < n; ++i)
                a[i][j] = value(prefixes[i] + suffixes[j]);
        }
        for (char c : alphabet) {
            assert(c != '?' && !trans.contains(c));
            Matrix<T> m(d, d);
            for (int j = 0; j < d; ++j) {
                std::vector<T> b(n);
                for (int i = 0; i < n; ++i)
                    b[i] = value(prefixes[i] + c + suffixes[j]);
                auto sol = a.solve(b);
                if (!sol) {
                    trans.clear();
                    return false;
                }
                m[j] = sol->x;
                for (int k = 0; k < d; ++k)
                    sum[j][k] += m[j][k];
            }
            trans.emplace(c, m);
        }
        trans.emplace('?', sum);
        return true;
    }
    T eval(std::string_view word) const {
        assert(!trans.empty());
        auto x = init;
        for (char c : word) {
            auto &m = trans.at(c);
            std::vector<T> y(x.size());
            for (int i = 0; i < m.n; ++i)
                for (int j = 0; j < m.m; ++j)
                    y[i] += m[i][j] * x[j];
            x.swap(y);
        }
        return x[0];
    }
};
} // namespace cp
