#pragma once
#include <cstdlib>

// CI 保留原始样例。指定环境变量可复现随机测试输入。
inline unsigned test_seed(unsigned fallback) {
    const char *s = std::getenv("CP_DS_SEED");
    return s ? static_cast<unsigned>(std::strtoul(s, nullptr, 10)) : fallback;
}
