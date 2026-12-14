#ifndef MAGAZINE_H
#define MAGAZINE_H

#include <string>
#include <vector>

#include "Resource.h"

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 派生类：杂志（借期 7 天，罚款 0.50 元/天）
class Magazine : public Resource {
public:
    Magazine(const string& barcode, const string& title, const string& isbn,
             const string& publisher, const string& issue, int total);

    string typeName() const override;
    int borrowDays() const override;
    double finePerDay() const override;
    void display() const override;
    string toRecord() const override;

    static Magazine* fromRecord(const vector<string>& f);

private:
    string issue_;  // 期号
};

#endif
