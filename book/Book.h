#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>

#include "Resource.h"

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 派生类：一般图书（借期 30 天，罚款 0.20 元/天）
class Book : public Resource {
public:
    Book(const string& barcode, const string& title, const string& isbn,
         const string& publisher, const string& author, int total);

    string typeName() const override;
    int borrowDays() const override;
    double finePerDay() const override;
    void display() const override;
    string toRecord() const override;

    static Book* fromRecord(const vector<string>& f);  // 从文件记录还原对象

private:
    string author_;  // 作者
};

#endif
