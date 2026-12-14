#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

class Reader;  // 借用时才需要，这里提前声明

// 基类：所有图书资源的共同部分（抽象类，实验三、四）
class Resource {
public:
    Resource(const string& barcode, const string& title,
             const string& isbn, const string& publisher, int total);
    virtual ~Resource() {}  // 虚析构：delete 基类指针时派生类也能析构

    // 纯虚函数：派生类必须实现的接口
    virtual string typeName() const = 0;
    virtual int borrowDays() const = 0;      // 借期（天）
    virtual double finePerDay() const = 0;   // 逾期每天罚款

    // 公用虚函数：默认实现够用，派生类不重写
    virtual void display() const;            // 显示一行信息（内部调用虚函数）
    virtual string toRecord() const;         // 实验六：存文件用的一行文本

    // 基础操作（派生类继承）
    const string& getBarcode() const;
    const string& getTitle() const;
    int getAvailable() const;
    bool lend();        // 借出一本：可借数 -1
    bool giveBack();    // 归还一本：可借数 +1

    static bool checkISBN(const string& isbn);  // 校验 ISBN-10 / 13

protected:
    string barcode_;   // 条码号
    string title_;     // 书名
    string isbn_;      // ISBN（不合法时为空串）
    string publisher_; // 出版社
    int total_;        // 馆藏总数
    int available_;    // 当前可借数
};

#endif
