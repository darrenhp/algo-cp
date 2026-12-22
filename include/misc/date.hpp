#pragma once
#include <cassert>
#include <chrono>

// 公历日期与天数换算 · O(1)
// 年限 1 到 9999，月和日从 1 开始。1970 年 1 月 1 日为第 0 天，星期一到日对应 1 到 7。平移后仍需在年限内。
namespace cp {
struct Date {
    int year, month, day;
    std::chrono::year_month_day calendar() const { return std::chrono::year(year) / month / day; }
    bool valid() const {
        return year >= 1 && year <= 9999 && month >= 1 && month <= 12 && day >= 1 && day <= 31 &&
               calendar().ok();
    }
    int serial() const {
        assert(valid());
        return std::chrono::sys_days(calendar()).time_since_epoch().count();
    }
    static Date from_serial(int z) {
        using namespace std::chrono;
        assert(z >= -719162 && z <= 2932896);
        year_month_day d{sys_days{days{z}}};
        return {int(d.year()), int(unsigned(d.month())), int(unsigned(d.day()))};
    }
    Date shift(int delta) const {
        assert(delta >= -719162 - serial() && delta <= 2932896 - serial());
        return from_serial(serial() + delta);
    }
    int operator-(Date other) const { return serial() - other.serial(); }
    int weekday() const {
        assert(valid());
        return std::chrono::weekday(std::chrono::sys_days(calendar())).iso_encoding();
    }
};
} // namespace cp
