#ifndef LIBRARY_H
#define LIBRARY_H

#include <string>
#include <vector>

#include "BorrowRecord.h"
#include "Reader.h"
#include "Repository.h"
#include "Resource.h"

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 组合类：图书馆，管理全部资源、读者和借阅记录
class Library {
public:
    Library();

    // --- 资源 ---
    void addResource(Resource* r);                       // 添加资源
    void showResources() const;                          // 显示全部资源（多态）
    void changeCount(const string& barcode, int delta);  // 增减馆藏
    void removeResource(const string& barcode);          // 删除资源
    Resource* findResource(const string& barcode) const;

    // --- 读者 ---
    void addReader(Reader* r);                           // 添加读者
    void showReaders() const;                            // 显示全部读者
    void removeReader(const string& id);                 // 删除读者
    Reader* findReader(const string& id) const;

    // --- 借还 ---
    bool lend(const string& readerId, const string& barcode);  // 借书
    bool giveBack(const string& readerId, const string& barcode);  // 还书
    void showRecords(const string& readerId) const;      // 某读者的借阅记录

    // --- 文件 ---
    void save(const string& fileName) const;
    void load(const string& fileName);

private:
    BorrowRecord* findActiveRecord(const string& readerId,
                                   const string& barcode);

    Repository<Resource> resources_;
    Repository<Reader> readers_;
    vector<BorrowRecord> records_;
};

#endif
