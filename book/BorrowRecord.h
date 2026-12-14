#ifndef BORROWRECORD_H
#define BORROWRECORD_H

#include <ctime>
#include <string>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 借阅记录：一条借阅只保存编号和时间，不保存对象指针
struct BorrowRecord {
    string readerId;   // 读者编号
    string barcode;    // 资源条码号
    time_t borrowTime; // 借出时间
    time_t dueTime;    // 应还时间
    time_t returnTime; // 归还时间，0 表示未归还
};

#endif
