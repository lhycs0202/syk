#include "Resource.h"

#include <cctype>
#include <iostream>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

Resource::Resource(const string& barcode, const string& title,
                   const string& isbn, const string& publisher, int total)
    : barcode_(barcode), title_(title), publisher_(publisher),
      total_(total), available_(total) {
    if (checkISBN(isbn)) {   // 非法 ISBN 不保存，避免脏数据
        isbn_ = isbn;
    }
}

void Resource::display() const {
    cout << "[" << typeName() << "] 条码号：" << barcode_
         << " | 书名：" << title_
         << " | ISBN：" << (isbn_.empty() ? "（未录入）" : isbn_)
         << " | 出版社：" << publisher_
         << " | 数量：" << available_ << "/" << total_
         << " | 借期：" << borrowDays() << " 天\n";
}

string Resource::toRecord() const {
    // 存文件格式：类型|条码|书名|ISBN|出版社|总数|可借数（派生类在后面追加自己的字段）
    return typeName() + "|" + barcode_ + "|" + title_ + "|" + isbn_ + "|" +
           publisher_ + "|" + to_string(total_) + "|" + to_string(available_);
}

const string& Resource::getBarcode() const { return barcode_; }
const string& Resource::getTitle() const { return title_; }
int Resource::getAvailable() const { return available_; }

bool Resource::lend() {
    if (available_ <= 0) {
        return false;
    }
    --available_;
    return true;
}

bool Resource::giveBack() {
    if (available_ >= total_) {
        return false;
    }
    ++available_;
    return true;
}

bool Resource::checkISBN(const string& isbn) {
    // 去掉 - 和空格，长度只能是 10 或 13
    string s;
    for (char ch : isbn) {
        if (ch != '-' && ch != ' ') {
            s.push_back(ch);
        }
    }
    if (s.size() == 10) {   // ISBN-10：加权和能被 11 整除
        int sum = 0;
        for (int i = 0; i < 10; ++i) {
            int value = (i == 9 && s[i] == 'X') ? 10 : (s[i] - '0');
            sum += value * (10 - i);
        }
        return sum % 11 == 0;
    }
    if (s.size() == 13) {   // ISBN-13：奇数位 x1、偶数位 x3 求和能被 10 整除
        int sum = 0;
        for (int i = 0; i < 13; ++i) {
            sum += (s[i] - '0') * (i % 2 == 0 ? 1 : 3);
        }
        return sum % 10 == 0;
    }
    return false;
}
