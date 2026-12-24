#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <span>
#include <type_traits>
#include <utility>
#include <string>
#include <string_view>
#include <vector>

namespace cp {

namespace detail {
// 返回 a 与 b 的每个前缀的 LCS 长度，反向时两段都从末尾读。
template<class X, class Y>
std::vector<int> lcs_row(const X &a, int l, int r, const Y &b, int u, int v, bool rev) {
  std::vector<int> f(v-u+1);
  for (int i=0;i<r-l;i++) {
    int last=0;
    for (int j=1;j<=v-u;++j) {
      int old=f[j];
      f[j]=a[rev?r-1-i:l+i]==b[rev?v-j:u+j-1] ? last+1 : std::max(f[j],f[j-1]);
      last=old;
    }
  }
  return f;
}
}
inline int lcs_length(std::string_view a, std::string_view b) {
  if (a.size() < b.size()) a.swap(b);
  return detail::lcs_row(a,0,a.size(),b,0,b.size(),false).back();
}

// Hirschberg 分治还原一条最长公共子序列。每对是两个输入中匹配元素的 0 基下标。
// O(nm) 时间，除输出外 O(min(n,m)+log(max(n,m)+1)) 空间。支持字符串和可随机访问的序列。
template<class X, class Y>
std::vector<std::pair<int,int>> lcs_indices(const X &a, const Y &b) {
  std::vector<std::pair<int,int>> ans;
  auto solve=[&](const auto& x,const auto& y,bool swapped){
    auto visit=[&](auto&& self,int l,int r,int u,int v)->void{
      if(l==r||u==v)return;
      if(l+1==r){
        for(int j=u;j<v;j++)if(x[l]==y[j]){
          ans.emplace_back(swapped?j:l,swapped?l:j);
          break;
        }
        return;
      }
      int m=std::midpoint(l,r),cut=0;
      {
        auto left=detail::lcs_row(x,l,m,y,u,v,false);
        auto right=detail::lcs_row(x,m,r,y,u,v,true);
        for(int j=1;j<=v-u;j++)
          if(left[j]+right[v-u-j]>left[cut]+right[v-u-cut])cut=j;
      }
      self(self,l,m,u,u+cut);
      self(self,m,r,u+cut,v);
    };
    visit(visit,0,x.size(),0,y.size());
  };
  auto view=[](const auto& s) -> decltype(auto) {
    if constexpr(std::is_array_v<std::remove_reference_t<decltype(s)>> &&
                 std::is_same_v<std::remove_cvref_t<decltype(s[0])>,char>)
      return std::string_view(s,std::size(s)-(s[std::size(s)-1]==0));
    else if constexpr(std::is_array_v<std::remove_reference_t<decltype(s)>>) return std::span(s);
    else return (s);
  };
  auto&& x=view(a);
  auto&& y=view(b);
  if(x.size()<y.size())solve(y,x,true);
  else solve(x,y,false);
  return ans;
}
inline int edit_distance(std::string_view a, std::string_view b) {
  if (a.size() < b.size()) a.swap(b);
  std::vector<int> f(b.size() + 1); std::ranges::iota(f, 0);
  for (char x : a) {
    int last = f[0]++;
    for (int j = 1; j <= (int)b.size(); ++j) {
      int old = f[j];
      f[j] = std::min({last + (x != b[j - 1]), old + 1, f[j - 1] + 1});
      last = old;
    }
  }
  return f.back();
}

// 只需要公共子序列本身时，按还原的下标配对取字符。
inline std::string lcs(std::string_view a, std::string_view b) {
  std::string ans;
  for (auto [i,j] : lcs_indices(a,b)) ans += a[i];
  return ans;
}
// 带状 Levenshtein DP。超出 k 时返回 k+1。
inline int bounded_edit_distance(std::string_view a, std::string_view b, int k) {
  assert(k >= 0);
  if (a.size() < b.size()) a.swap(b);
  int n = a.size(), m = b.size();
  if (n - m > k) return k + 1;
  if (k >= n) return edit_distance(a, b);
  const int inf = k + 1;
  // 对角线下标 d=j-i+k+1，0 和 2k+2 是哨兵。
  std::vector<int> f(2 * k + 3, inf), g = f;
  for (int j = 0; j <= std::min(k, m); ++j) f[j + k + 1] = j;
  for (int i = 1; i <= n; ++i) {
    std::ranges::fill(g, inf);
    for (int j = std::max(0, i - k); j <= std::min(m, i + k); ++j) {
      int d = j - i + k + 1;
      g[d] =
          j == 0 ? i : std::min({inf, f[d + 1] + 1, g[d - 1] + 1, f[d] + (a[i - 1] != b[j - 1])});
    }
    f.swap(g);
  }
  return f[m - n + k + 1];
}

}
