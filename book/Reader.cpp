#include "Reader.h"

#include <algorithm>
#include <iostream>

#include "Resource.h"

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

Reader::Reader(const string& id, const string& name, const string& dept)
    : id_(id), name_(name), dept_(dept) {}

// 显示读者信息（派生类先调用本函数，再补充自己的字段）
void Reader::display() const {
    cout << "[" << typeName() << "] 编号：" << id_
         << " | 姓名：" << name_
         << " | 院系：" << dept_
         << " | 已借：" << borrowed_.size() << "/" << maxBorrow() << " 本";
    for (Resource* r : borrowed_) {
        cout << " 《" << r->getTitle() << "》(" << r->getBarcode() << ")";
    }
    cout << '\n';
}

string Reader::toRecord() const {
    // 类型|编号|姓名|院系（派生类在后面追加自己的字段）
    return typeName() + "|" + id_ + "|" + name_ + "|" + dept_;
}

const string& Reader::getId() const { return id_; }
const string& Reader::getName() const { return name_; }
int Reader::borrowedCount() const { return (int)borrowed_.size(); }

bool Reader::hasBorrowed(const string& barcode) const {
    for (Resource* r : borrowed_) {
        if (r->getBarcode() == barcode) {
            return true;
        }
    }
    return false;
}

void Reader::attach(Resource* r) {
    borrowed_.push_back(r);
}

void Reader::detach(Resource* r) {
    auto it = find(borrowed_.begin(), borrowed_.end(), r);
    if (it != borrowed_.end()) {
        borrowed_.erase(it);
    }
}
