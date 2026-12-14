#ifndef ERESOURCE_H
#define ERESOURCE_H

#include <string>
#include <vector>

#include "Resource.h"

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 派生类：电子资源（借期 15 天，罚款 0.10 元/天）
class EResource : public Resource {
public:
    EResource(const string& barcode, const string& title, const string& isbn,
              const string& publisher, const string& format, int total);

    string typeName() const override;
    int borrowDays() const override;
    double finePerDay() const override;
    void display() const override;
    string toRecord() const override;

    static EResource* fromRecord(const vector<string>& f);

private:
    string format_;  // 文件格式：PDF / EPUB ...
};

#endif
