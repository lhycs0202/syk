#include "Teacher.h"

#include <iostream>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

Teacher::Teacher(const string& id, const string& name, const string& dept,
                 const string& title)
    : Reader(id, name, dept), title_(title) {}

string Teacher::typeName() const { return "教师"; }
int Teacher::maxBorrow() const { return 20; }
int Teacher::extraDays() const { return 15; }   // 教师借期比学生多 15 天

void Teacher::display() const {
    Reader::display();
}

string Teacher::toRecord() const {
    // 教师|工号|姓名|院系|职称
    return Reader::toRecord() + "|" + title_;
}

Teacher* Teacher::fromRecord(const vector<string>& f) {
    // 元素：[0]=READER [1]=教师 [2]=工号 [3]=姓名 [4]=院系 [5]=职称
    if (f.size() != 6) {
        throw "教师记录格式错误";
    }
    return new Teacher(f[2], f[3], f[4], f[5]);
}
