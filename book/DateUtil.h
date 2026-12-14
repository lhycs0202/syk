#ifndef DATEUTIL_H
#define DATEUTIL_H

#include <ctime>
#include <string>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 日期工具：当前时间、日期格式、逾期天数（不足一天按一天计）
class DateUtil {
public:
    static time_t now();                         // 当前时间（真实时间 + 模拟偏移）
    static void advanceDays(int days);           // 模拟日期向后推进 days 天
    static string toDate(time_t t);              // time_t -> "yyyy-mm-dd"
    static int daysBetween(time_t from, time_t to);  // 相差天数，不足一天按一天计

private:
    static int offset_;  // 模拟偏移天数
};

#endif
