#ifndef CP_DP_LIS_HPP
#define CP_DP_LIS_HPP
#include <algorithm>
#include <vector>
#include <utility>
#include <cassert>

// LIS 与路径还原 · n log n
// 维护每个长度下最小的结尾，保留前驱下标。
namespace cp {
template <class Key>
std::vector<int> lis_indices_by(int n, Key &&key, bool strict = true) {
    std::vector<int> tail, prev(n, -1);
    for (int i = 0; i < n; ++i) {
        auto it = std::partition_point(tail.begin(), tail.end(), [&](int j) {
            return strict ? key(j) < key(i) : !(key(i) < key(j));
        });
        if (it != tail.begin()) prev[i] = it[-1];
        if (it == tail.end()) tail.push_back(i);
        else *it = i;
    }
    std::vector<int> ans;
    for (int i = tail.empty() ? -1 : tail.back(); i >= 0; i = prev[i])
        ans.push_back(i);
    std::reverse(ans.begin(), ans.end());
    return ans;
}

template <class T>
std::vector<int> lis_indices(const std::vector<T> &a, bool strict = true) {
    return lis_indices_by(a.size(), [&](int i) -> decltype(auto) { return a[i]; }, strict);
}

// 带权严格上升子序列，0 基区间 [l,r)，允许空序列。返回最大权值与原数组下标。
// 单次 O(m log m)，m=r-l。对大量重叠区间会重复计算。
template<class T,class W>
std::pair<W,std::vector<int>> weighted_lis(const std::vector<T>&a,const std::vector<W>&w,int l,int r){
    assert(a.size()==w.size()&&0<=l&&l<=r&&r<=int(a.size()));
    std::vector<T> xs(a.begin()+l,a.begin()+r);
    std::sort(xs.begin(),xs.end());
    int n=r-l;
    using P=std::pair<W,int>;
    std::vector<P>bit(n+1,P{W{},-1});
    std::vector<int>prev(n);
    P best{W{},-1};
    for(int i=l;i<r;i++){
        int k=std::lower_bound(xs.begin(),xs.end(),a[i])-xs.begin();
        P cur{W{},-1};
        for(int j=k;j;j-=j&-j)cur=std::max(cur,bit[j]);
        prev[i-l]=cur.second;
        cur={cur.first+w[i],i};
        best=std::max(best,cur);
        for(int j=k+1;j<=n;j+=j&-j)bit[j]=std::max(bit[j],cur);
    }
    std::vector<int>path;
    for(int i=best.second;i>=0;i=prev[i-l])path.push_back(i);
    std::reverse(path.begin(),path.end());
    return {best.first,path};
}
}
#endif
