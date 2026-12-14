#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

#include "Reader.h"

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 派生类：学生读者（最多借 10 本）
class Student : public Reader {
public:
    Student(const string& id, const string& name, const string& dept,
            const string& major);

    string typeName() const override;
    int maxBorrow() const override;
    void display() const override;
    string toRecord() const override;

    static Student* fromRecord(const vector<string>& f);

private:
    string major_;  // 专业
};

#endif
