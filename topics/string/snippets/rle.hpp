#pragma once
#include <concepts>
#include <functional>
#include <ranges>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {

// 按连续相等元素分组，保留原元素类型。传入左值时视图引用原序列。
template <std::ranges::viewable_range R>
  requires std::ranges::forward_range<R> &&
           (!std::is_array_v<std::remove_reference_t<R>> || !std::same_as<std::ranges::range_value_t<R>, char>)
auto rle_view(R &&s) {
  using T = std::ranges::range_value_t<R>;
  auto groups = std::forward<R>(s) | std::views::chunk_by(std::equal_to<>{});
  return std::move(groups) | std::views::transform([](auto group) {
    return std::pair<T, int>{group.front(), int(std::ranges::distance(group))};
  });
}
template <std::size_t N> auto rle_view(const char (&s)[N]) {
  return rle_view(std::string_view(s, N - (s[N-1] == 0)));
}
inline std::vector<std::pair<char, int>> rle(std::string_view s) {
  return cp::rle_view(s) | std::ranges::to<std::vector>();
}

} // namespace cp
