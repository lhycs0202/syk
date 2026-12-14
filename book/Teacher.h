#ifndef TEACHER_H
#define TEACHER_H

#include <string>
#include <vector>

#include "Reader.h"

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 派生类：教师读者（最多借 20 本，借期比学生多 15 天）
class Teacher : public Reader {
public:
    Teacher(const string& id, const string& name, const string& dept,
            const string& title);

    string typeName() const override;
    int maxBorrow() const override;
    int extraDays() const override;
    void display() const override;
    string toRecord() const override;

    static Teacher* fromRecord(const vector<string>& f);

private:
    string title_;  // 职称
};

#endif
