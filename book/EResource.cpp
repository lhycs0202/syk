#include "EResource.h"

#include <iostream>
#include <stdexcept>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

EResource::EResource(const string& barcode, const string& title,
                     const string& isbn, const string& publisher,
                     const string& format, int total)
    : Resource(barcode, title, isbn, publisher, total), format_(format) {}

string EResource::typeName() const {
    return "电子资源";
}

int EResource::borrowDays() const {
    return 15;
}

double EResource::finePerDay() const {
    return 0.10;
}

void EResource::display() const {
    Resource::display();
}

string EResource::toRecord() const {
    return Resource::toRecord() + "|" + format_;
}

EResource* EResource::fromRecord(const vector<string>& f) {
    // 元素：[0]=RESOURCE [1]=电子资源 [2]=条码 [3]=书名 [4]=ISBN
    //       [5]=出版社 [6]=总数 [7]=可借数 [8]=格式
    if (f.size() != 9) {
        throw runtime_error("电子资源记录字段数量不对");
    }
    EResource* e = new EResource(f[2], f[3], f[4], f[5], f[8], stoi(f[6]));
    e->available_ = stoi(f[7]);
    return e;
}
