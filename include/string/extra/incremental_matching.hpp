#pragma once
#include <cassert>
#include <cstddef>
#include <iostream>
#include <list>
#include <string>
#include <utility>
#include <vector>
#include "../../ds/extra/light_forward_list.hpp"

// 增量 AC 自动机 · 增量维护失配指针
// 插入新模式时沿反向失配边查找需要修正的旧状态，再沿失配树累计出现次数。
// 字符编码从 0 开始且小于字母表大小，状态 0 是根。插入后重新统计。
// 参考并致谢 hitonanode/cplib-cpp/string/incremental_matching.hpp
namespace cp {
template <class T, int (*char2int)(char)> struct IncrementalMatching {
    bool built;
    const int D;
    std::vector<T> node;
    IncrementalMatching(int D_) : built(false), D(D_), node(1, D) {}

    void enter_child(int n, int nn, int c) {
        complete_failure(n, nn, c);
        node[n].setch(c, nn);
        int fnn = node[nn].fail;
        node[fnn].inv_fail.push_back(nn);
        complete_inverse(n, nn, c);
    }

    void complete_inverse(const int y, const int nn, const int c) {
        for (auto it = node[y].inv_fail.begin();; it++) {
            while (it != node[y].inv_fail.end() and node[*it].fail != y)
                it = node[y].inv_fail.erase(it);
            if (it == node[y].inv_fail.end())
                return;
            const int x = *it, xx = node[x].Goto(c);
            if (xx) {
                node[xx].fail = nn, node[nn].inv_fail.push_back(xx);
            } else {
                complete_inverse(x, nn, c);
            }
        }
    }

    std::vector<int> endpos;
    // 返回从 0 开始的插入编号，与 match 返回数组一一对应。
    int add(const std::string &keyword) {
        built = false;
        int n = 0;
        assert(!keyword.empty());
        for (const auto &cc : keyword) {
            int c = char2int(cc);
            assert(0 <= c && c < D);
            int nn = node[n].Goto(c);
            if (!nn) {
                nn = node.size();
                node.emplace_back(D), enter_child(n, nn, c);
            }
            n = nn;
        }
        endpos.push_back(n);
        return int(endpos.size()) - 1;
    }

    void complete_failure(int n, int nn, int c) {
        int m = n, Tmc = node[m].Goto(c);
        while (m and !Tmc)
            m = node[m].fail, Tmc = node[m].Goto(c);
        node[nn].fail = Tmc;
    }

    std::vector<int> visorder;
    void build() {
        built = true;
        visorder = {0};
        for (size_t p = 0; p < visorder.size(); p++) {
            for (auto p : node[visorder[p]]) {
                if (p.second)
                    visorder.push_back(p.second);
            }
        }
    }

    int step(int now, int d) {
        while (now and !node[now].Goto(d))
            now = node[now].fail;
        return node[now].Goto(d);
    }

    std::vector<int> match(const std::string &str) {
        if (!built)
            build();
        std::vector<int> freq(node.size());
        int now = 0;
        for (const auto &c : str)
            freq[now = step(now, char2int(c))]++;

        for (auto i = visorder.rbegin(); i != visorder.rend(); i++)
            freq[node[*i].fail] += freq[*i];
        std::vector<int> ret;
        for (auto x : endpos)
            ret.push_back(freq[x]);
        return ret;
    }
};

struct TrieNodeFL {
    static const int B = 8, mask = (1 << B) - 1;
    LightForwardList<unsigned> chlist;
    std::list<int> inv_fail;
    int fail;
    TrieNodeFL(int = 0) : fail(0) {}
    int Goto(int c) {
        for (const auto x : chlist) {
            if ((x & mask) == c)
                return x >> B;
        }
        return 0;
    }
    void setch(int c, int i) { chlist.push_front(c + (unsigned(i) << B)); }
    friend std::ostream &operator<<(std::ostream &os, TrieNodeFL &x) {
        os << '[' << x.fail << '/';
        for (const auto c : x.chlist)
            os << '(' << (c & mask) << ',' << (c >> B) << "),";
        return os << ']';
    }

    struct Iterator {
        LightForwardList<unsigned>::Iterator iter;
        Iterator operator++() { return {++iter}; }
        std::pair<int, int> operator*() {
            unsigned val = *iter;
            return std::make_pair(val & mask, val >> B);
        }
        bool operator!=(const Iterator &rhs) { return iter != rhs.iter; }
    };
    Iterator begin() { return {chlist.begin()}; }
    Iterator end() { return {chlist.end()}; }
};

inline int c2i_0aA(char c) {
    return isdigit(c) ? c - '0' : islower(c) ? c - 'a' + 10 : c - 'A' + 36;
}
} // namespace cp
