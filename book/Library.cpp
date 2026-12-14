#include "Library.h"

#include <fstream>
#include <iostream>

#include "Book.h"
#include "DateUtil.h"
#include "EResource.h"
#include "Magazine.h"
#include "Student.h"
#include "Teacher.h"
#include "Utils.h"

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

Library::Library() {}

// ===================== 资源 =====================
void Library::addResource(Resource* r) {
    resources_.add(r);
}

Resource* Library::findResource(const string& barcode) const {
    return resources_.find([&barcode](const Resource& r) {
        return r.getBarcode() == barcode;
    });
}

void Library::showResources() const {
    cout << "\n--- 全部资源（共 " << resources_.size() << " 种）---\n";
    for (size_t i = 0; i < resources_.size(); ++i) {
        resources_.at(i)->display();   // 基类指针调用虚函数 = 多态
    }
}

void Library::changeCount(const string& barcode, int delta) {
    Resource* r = findResource(barcode);
    if (r == nullptr) {
        cout << "没有这个条码号的资源。\n";
        return;
    }
    // 用借/还函数增减，能保证数量不会变成负数
    bool ok = true;
    for (int i = 0; i < delta; ++i) {
        ok = r->lend() && ok;
    }
    for (int i = 0; i > delta; --i) {
        ok = r->giveBack() && ok;
    }
    cout << (ok ? "数量修改成功。" : "数量超出范围，修改失败。") << '\n';
}

void Library::removeResource(const string& barcode) {
    bool ok = resources_.eraseIf([&barcode](const Resource& r) {
        return r.getBarcode() == barcode;
    });
    cout << (ok ? "资源已删除。" : "删除失败：没有这个条码号的资源。") << '\n';
}

// ===================== 读者 =====================
void Library::addReader(Reader* r) {
    readers_.add(r);
}

Reader* Library::findReader(const string& id) const {
    return readers_.find([&id](const Reader& r) { return r.getId() == id; });
}

void Library::showReaders() const {
    cout << "\n--- 全部读者（共 " << readers_.size() << " 名）---\n";
    for (size_t i = 0; i < readers_.size(); ++i) {
        readers_.at(i)->display();
    }
}

void Library::removeReader(const string& id) {
    bool ok = readers_.eraseIf([&id](const Reader& r) { return r.getId() == id; });
    cout << (ok ? "读者已删除。" : "删除失败：没有这个编号的读者。") << '\n';
}

// ===================== 借还 =====================
bool Library::lend(const string& readerId, const string& barcode) {
    Reader* reader = findReader(readerId);
    Resource* resource = findResource(barcode);
    if (reader == nullptr || resource == nullptr) {
        cout << "借书失败：读者或资源不存在。\n";
        return false;
    }
    if (reader->borrowedCount() >= reader->maxBorrow()) {
        cout << "借书失败：已达借阅上限。\n";
        return false;
    }
    if (reader->hasBorrowed(barcode)) {
        cout << "借书失败：这本书已经借过了。\n";
        return false;
    }
    if (!resource->lend()) {
        cout << "借书失败：这本书已经没有可借的了。\n";
        return false;
    }

    reader->attach(resource);   // 依赖关系：读者记下这本书
    BorrowRecord record;
    record.readerId = readerId;
    record.barcode = barcode;
    record.borrowTime = DateUtil::now();
    int days = resource->borrowDays() + reader->extraDays();  // 借期
    record.dueTime = record.borrowTime + (time_t)days * 86400;
    record.returnTime = 0;
    records_.push_back(record);

    cout << "借书成功：《" << resource->getTitle() << "》，借期 " << days
         << " 天，应还日期 " << DateUtil::toDate(record.dueTime) << "。\n";
    return true;
}

BorrowRecord* Library::findActiveRecord(const string& readerId,
                                        const string& barcode) {
    for (BorrowRecord& r : records_) {
        if (r.readerId == readerId && r.barcode == barcode &&
            r.returnTime == 0) {
            return &r;
        }
    }
    return nullptr;
}

bool Library::giveBack(const string& readerId, const string& barcode) {
    Reader* reader = findReader(readerId);
    Resource* resource = findResource(barcode);
    BorrowRecord* record = findActiveRecord(readerId, barcode);
    if (reader == nullptr || resource == nullptr || record == nullptr) {
        cout << "还书失败：没有这条借阅记录。\n";
        return false;
    }

    time_t now = DateUtil::now();
    int overdue = DateUtil::daysBetween(record->dueTime, now);  // 逾期天数
    double fine = overdue * resource->finePerDay();            // 罚款（多态）

    record->returnTime = now;
    resource->giveBack();
    reader->detach(resource);

    cout << "还书成功。";
    if (overdue > 0) {
        cout << "已逾期 " << overdue << " 天，罚款 " << fine << " 元。";
    }
    cout << '\n';
    return true;
}

void Library::showRecords(const string& readerId) const {
    cout << "\n--- 读者 " << readerId << " 的借阅记录 ---\n";
    bool found = false;
    for (const BorrowRecord& r : records_) {
        if (r.readerId != readerId) {
            continue;
        }
        found = true;
        Resource* resource = findResource(r.barcode);
        cout << "《" << (resource ? resource->getTitle() : "已删除") << "》"
             << " 借出：" << DateUtil::toDate(r.borrowTime)
             << " 应还：" << DateUtil::toDate(r.dueTime)
             << (r.returnTime == 0 ? " 尚未归还"
                                   : " 已归还");
        if (r.returnTime != 0) {
            cout << DateUtil::toDate(r.returnTime);
        }
        cout << '\n';
    }
    if (!found) {
        cout << "没有记录。\n";
    }
}

// ===================== 文件 =====================
void Library::save(const string& fileName) const {
    ofstream out(fileName);
    if (!out.is_open()) {
        cout << "保存失败：打不开文件 " << fileName << '\n';
        return;
    }
    int lines = 0;
    for (size_t i = 0; i < resources_.size(); ++i) {
        out << "RESOURCE|" << resources_.at(i)->toRecord() << '\n';
        ++lines;
    }
    for (size_t i = 0; i < readers_.size(); ++i) {
        out << "READER|" << readers_.at(i)->toRecord() << '\n';
        ++lines;
    }
    for (const BorrowRecord& r : records_) {
        out << "RECORD|" << r.readerId << '|' << r.barcode << '|'
            << (long long)r.borrowTime << '|' << (long long)r.dueTime << '|'
            << (long long)r.returnTime << '\n';
        ++lines;
    }
    out.close();
    cout << "已保存到 " << fileName << "（" << lines << " 条记录）\n";
}

void Library::load(const string& fileName) {
    ifstream in(fileName);
    if (!in.is_open()) {
        cout << "没有找到数据文件，使用演示数据。\n";
        return;
    }
    string line;
    while (getline(in, line)) {                 // 一次读一行
        vector<string> f = Utils::split(Utils::trim(line), '|');
        if (f.size() < 2) {
            continue;                           // 空行或坏行跳过
        }
        if (f[0] == "RESOURCE" && f.size() == 9) {          // 资源
            if (f[1] == "一般图书") {
                resources_.add(Book::fromRecord(f));
            } else if (f[1] == "杂志") {
                resources_.add(Magazine::fromRecord(f));
            } else if (f[1] == "电子资源") {
                resources_.add(EResource::fromRecord(f));
            }
        } else if (f[0] == "READER" && f.size() == 6) {     // 读者
            if (f[1] == "学生") {
                readers_.add(Student::fromRecord(f));
            } else if (f[1] == "教师") {
                readers_.add(Teacher::fromRecord(f));
            }
        } else if (f[0] == "RECORD" && f.size() == 6) {     // 借阅记录
            BorrowRecord r;
            r.readerId = f[1];
            r.barcode = f[2];
            r.borrowTime = (time_t)stoll(f[3]);
            r.dueTime = (time_t)stoll(f[4]);
            r.returnTime = (time_t)stoll(f[5]);
            records_.push_back(r);
        }
    }
    in.close();

    // 未还的书要重新挂到读者身上（文件里只存了编号）
    for (const BorrowRecord& r : records_) {
        if (r.returnTime != 0) {
            continue;
        }
        Reader* reader = findReader(r.readerId);
        Resource* resource = findResource(r.barcode);
        if (reader != nullptr && resource != nullptr) {
            reader->attach(resource);
        }
    }
    cout << "加载完成：资源 " << resources_.size() << " 种，读者 "
         << readers_.size() << " 名，记录 " << records_.size() << " 条。\n";
}
