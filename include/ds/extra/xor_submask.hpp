#pragma once
#include <concepts>
#include <limits>
#include <utility>

// 异或子掩码的最小下界解 · O(字长)
// 无符号整数。返回 {值,是否有解}，最大无符号值也可能是合法解。允许空子掩码。
namespace cp {
template <std::unsigned_integral U>
constexpr std::pair<U, bool> xor_submask_lower_bound(U lower, U base, U mask) {
    U best = 0, fixed = base & ~mask;
    bool ok = false;
    for (int i = std::numeric_limits<U>::digits - 1; i >= 0; --i) {
        U bit = U(1) << i;
        if (!(lower & bit) && ((base | mask) & bit)) {
            best = (lower & ~(bit - 1)) | bit | (fixed & (bit - 1));
            ok = true;
        }
        if (!(mask & bit) && ((lower ^ base) & bit))
            return {best, ok};
    }
    return {lower, true};
}
} // namespace cp
