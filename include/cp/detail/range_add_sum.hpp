#ifndef CPG_RANGE_ADD_SUM
#define CPG_RANGE_ADD_SUM
namespace cp {
struct RangeAddSum {
    using S = long long;
    using F = long long;
    static S identity() { return 0; }
    static S merge(S a, S b) { return a + b; }
    static S apply(F f, S a, int len) { return a + f * len; }
    static F compose(F newer, F older) { return newer + older; }
};
} // namespace cp
#endif
