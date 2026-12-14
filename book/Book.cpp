#include "Book.h"

#include <iostream>
#include <stdexcept>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

Book::Book(const string& barcode, const string& title, const string& isbn,
           const string& publisher, const string& author, int total)
    : Resource(barcode, title, isbn, publisher, total), author_(author) {}

string Book::typeName() const {
    return "一般图书";
}

int Book::borrowDays() const {
    return 30;
}

double Book::finePerDay() const {
    return 0.20;
}

void Book::display() const {
    Resource::display();
}

string Book::toRecord() const {
    return Resource::toRecord() + "|" + author_;
}

Book* Book::fromRecord(const vector<string>& f) {
    // 元素：[0]=RESOURCE [1]=一般图书 [2]=条码 [3]=书名 [4]=ISBN
    //       [5]=出版社 [6]=总数 [7]=可借数 [8]=作者
    if (f.size() != 9) {
        throw runtime_error("图书记录字段数量不对");
    }
    Book* b = new Book(f[2], f[3], f[4], f[5], f[8], stoi(f[6]));
    b->available_ = stoi(f[7]);
    return b;
}
