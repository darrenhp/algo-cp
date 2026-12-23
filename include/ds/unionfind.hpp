#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// 元素从 0 开始编号。
namespace cp {

// 并查集 · 均摊 O(α(n))
// 参考并致谢 hitonanode/cplib-cpp/unionfind/unionfind.hpp
// 元素为 [0,n)。unite 在真正合并时返回 true。
// cp::UnionFind d(4);
// d.unite(1, 3);
// assert(d.same(1, 3) && d.count(1) == 2);
// 下标从 0 开始，按集合大小合并。
struct UnionFind {
    std::vector<int> par, cou;
    UnionFind(int N = 0) : par(N), cou(N, 1) { iota(par.begin(), par.end(), 0); }
    int find(int x) { return (par[x] == x) ? x : (par[x] = find(par[x])); }
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (cou[x] < cou[y]) std::swap(x, y);
        par[y] = x;
        cou[x] += cou[y];
        return true;
    }
    int count(int x) { return cou[find(x)]; }
    bool same(int x, int y) { return find(x) == find(y); }
    std::vector<std::vector<int>> groups() {
        std::vector<std::vector<int>> ret(par.size());
        for (int i = 0; i < int(par.size()); ++i)
            ret[find(i)].push_back(i);
        ret.erase(std::remove_if(ret.begin(), ret.end(),
                                 [&](const std::vector<int> &v) { return v.empty(); }),
                  ret.end());
        return ret;
    }
};


// 需要遍历分量时额外维护一个循环链表。合并只换两条后继，遍历 O(分量大小)。
// 顶点从 0 开始。遍历期间不修改并查集，成员顺序不固定。
class LinkedUnionFind : private UnionFind {
    std::vector<int> next;
public:
    explicit LinkedUnionFind(int n):UnionFind(n),next(n){std::iota(next.begin(),next.end(),0);}
    using UnionFind::same;
    using UnionFind::find;
    using UnionFind::count;
    using UnionFind::groups;
    bool unite(int u,int v){
        if(!UnionFind::unite(u,v))return false;
        std::swap(next[u],next[v]);
        return true;
    }
    template<class Visit> void each(int u,Visit visit)const{
        int i=u;
        do{visit(i);i=next[i];}while(i!=u);
    }
};
}
