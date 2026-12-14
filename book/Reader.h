#ifndef READER_H
#define READER_H

#include <string>
#include <vector>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

class Resource;

// 基类：借阅人（学生、教师的共同部分）
class Reader {
public:
    Reader(const string& id, const string& name, const string& dept);

    virtual ~Reader() {}                          // 虚析构
    virtual string typeName() const = 0;          // 纯虚：学生 / 教师
    virtual int maxBorrow() const = 0;            // 纯虚：最多借几本
    virtual int extraDays() const { return 0; }   // 借期延长天数（教师重写）
    virtual void display() const;                 // 显示读者信息
    virtual string toRecord() const;              // 存文件用

    const string& getId() const;
    const string& getName() const;
    int borrowedCount() const;
    bool hasBorrowed(const string& barcode) const;
    void attach(Resource* r);      // 借阅登记（依赖关系：传指针）
    void detach(Resource* r);      // 归还登记

protected:
    vector<Resource*> borrowed_;  // 已借资源（只保存指针，不负责释放）

private:
    string id_;    // 学号 / 工号
    string name_;  // 姓名
    string dept_;  // 院系
};

#endif
