#include "DateUtil.h"

#include <cstdio>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

int DateUtil::offset_ = 0;

time_t DateUtil::now() {
    return time(nullptr) + (time_t)offset_ * 86400;
}

void DateUtil::advanceDays(int days) {
    offset_ += days;
}

string DateUtil::toDate(time_t t) {
    if (t == 0) {
        return "-";
    }
    tm* local = localtime(&t);
    char buf[32];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d",
             local->tm_year + 1900, local->tm_mon + 1, local->tm_mday);
    return string(buf);
}

int DateUtil::daysBetween(time_t from, time_t to) {
    if (to <= from) {
        return 0;
    }
    // 加 86399 秒再整除，实现“不足一天按一天计”
    return (int)((to - from + 86399) / 86400);
}
