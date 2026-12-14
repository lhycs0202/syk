#include "Magazine.h"

#include <iostream>
#include <stdexcept>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

Magazine::Magazine(const string& barcode, const string& title,
                   const string& isbn, const string& publisher,
                   const string& issue, int total)
    : Resource(barcode, title, isbn, publisher, total), issue_(issue) {}

string Magazine::typeName() const {
    return "杂志";
}

int Magazine::borrowDays() const {
    return 7;
}

double Magazine::finePerDay() const {
    return 0.50;
}

void Magazine::display() const {
    Resource::display();
}

string Magazine::toRecord() const {
    return Resource::toRecord() + "|" + issue_;
}

Magazine* Magazine::fromRecord(const vector<string>& f) {
    // 元素：[0]=RESOURCE [1]=杂志 [2]=条码 [3]=书名 [4]=ISBN
    //       [5]=出版社 [6]=总数 [7]=可借数 [8]=期号
    if (f.size() != 9) {
        throw runtime_error("杂志记录字段数量不对");
    }
    Magazine* m = new Magazine(f[2], f[3], f[4], f[5], f[8], stoi(f[6]));
    m->available_ = stoi(f[7]);
    return m;
}
