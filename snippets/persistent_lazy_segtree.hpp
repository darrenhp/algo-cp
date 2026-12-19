#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 可持久化懒线段树 · O(log n) · CP DS
// 版本 0 是全零数组。add(v,l,r,d) 返回新版本，sum(v,l,r) 查询 [l,r)。查询不分配节点。
// cp::PersistentLazySegTree<> t(5);
// int a=t.add(0,0,5,5);
// int b=t.add(a,1,4,-2);
// assert(t.sum(a,0,5)==25 && t.sum(b,0,5)==19);
// 区间加与求和。父节点的增量始终留在原处，两个儿子的和均不含它。
template<class T=long long>class PersistentLazySegTree{
 struct Node{int a=0,b=0;T sum{},add{};};
 int n;
 std::vector<Node> t={{}};
 std::vector<int> roots={0};
 int change(int p,int l,int r,int x,int y,T d){
 if(y<=l||r<=x)return p;
 int q=t.size();t.push_back(t[p]);
 if(x<=l&&r<=y){t[q].add+=d;t[q].sum+=d*(r-l);return q;}
 int m=l+(r-l)/2;
 int a=change(t[p].a,l,m,x,y,d),b=change(t[p].b,m,r,x,y,d);
 t[q].a=a;t[q].b=b;t[q].sum=t[a].sum+t[b].sum+t[q].add*(r-l);
 return q;}
 T read(int p,int l,int r,int x,int y,T carry)const{
 if(y<=l||r<=x)return T{};
 if(x<=l&&r<=y)return t[p].sum+carry*(r-l);
 carry+=t[p].add;int m=l+(r-l)/2;
 return read(t[p].a,l,m,x,y,carry)+read(t[p].b,m,r,x,y,carry);}
 void check(int v,int l,int r)const{assert(0<=v&&v<int(roots.size())&&0<=l&&l<=r&&r<=n);}
 public:
 explicit PersistentLazySegTree(int n):n(n){assert(n>=0);}
 int add(int v,int l,int r,T d){check(v,l,r);roots.push_back(l==r?roots[v]:change(roots[v],0,n,l,r,d));return int(roots.size())-1;}
 T sum(int v,int l,int r)const{check(v,l,r);return l==r?T{}:read(roots[v],0,n,l,r,T{});}
};

} // namespace cp
