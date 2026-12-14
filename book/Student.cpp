#include "Student.h"

#include <iostream>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

Student::Student(const string& id, const string& name, const string& dept,
                 const string& major)
    : Reader(id, name, dept), major_(major) {}

string Student::typeName() const { return "学生"; }
int Student::maxBorrow() const { return 10; }

void Student::display() const {
    Reader::display();  // 先输出读者公共信息（内部会调用虚函数 typeName）
}

string Student::toRecord() const {
    // 学生|学号|姓名|院系|专业
    return Reader::toRecord() + "|" + major_;
}

Student* Student::fromRecord(const vector<string>& f) {
    // 元素：[0]=READER [1]=学生 [2]=学号 [3]=姓名 [4]=院系 [5]=专业
    if (f.size() != 6) {
        throw "学生记录格式错误";
    }
    return new Student(f[2], f[3], f[4], f[5]);
}
