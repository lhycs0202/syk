#include <fstream>
#include <iostream>
#include <string>

#include "Book.h"
#include "DateUtil.h"
#include "EResource.h"
#include "Library.h"
#include "Magazine.h"
#include "Student.h"
#include "Teacher.h"
#include "Utils.h"

#ifdef _WIN32
// windows.h 里有 typedef byte，和 C++17 的 std::byte 冲突，放进独立命名空间隔离
namespace win_api {
#include <windows.h>
}
#endif

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

const string ONE = "==========";
const string DATA_FILE = "library_data.txt";

#ifdef _WIN32
// 判断一段字节是不是合法的 UTF-8
bool isUtf8(const string& s) {
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = (unsigned char)s[i];
        int len;
        if (c < 0x80) {
            len = 1;
        } else if ((c & 0xE0) == 0xC0) {
            len = 2;
        } else if ((c & 0xF0) == 0xE0) {
            len = 3;
        } else if ((c & 0xF8) == 0xF0) {
            len = 4;
        } else {
            return false;
        }
        if (i + len > s.size()) {
            return false;
        }
        for (int k = 1; k < len; ++k) {
            if (((unsigned char)s[i + k] & 0xC0) != 0x80) {
                return false;
            }
        }
        i += len;
    }
    return true;
}

// 控制台把中文送进 stdin 时用的是本地代码页（中文 Windows 是 936/GBK），
// 而程序内部一律用 UTF-8。若不转换，GBK 字节被当成 UTF-8 打印，
// 就会变成 ♦♦♦♦（替换字符），存进文件也是乱码。
string toUtf8(const string& s) {
    if (s.empty() || isUtf8(s)) {     // 本来就是 UTF-8（比如重定向了 UTF-8 文件）就不用转
        return s;
    }
    unsigned int cp = win_api::GetConsoleCP();   // 控制台输入代码页
    if (cp == 0 || cp == 65001) {
        cp = 936;                            // 拿不到就按中文 Windows 的默认值
    }
    int wlen = win_api::MultiByteToWideChar(cp, 0, s.c_str(), (int)s.size(), nullptr, 0);
    if (wlen <= 0) {
        return s;
    }
    wstring w(wlen, L'\0');
    win_api::MultiByteToWideChar(cp, 0, s.c_str(), (int)s.size(), &w[0], wlen);
    int ulen = win_api::WideCharToMultiByte(65001, 0, w.c_str(), wlen, nullptr, 0, nullptr, nullptr);
    if (ulen <= 0) {
        return s;
    }
    string out(ulen, '\0');
    win_api::WideCharToMultiByte(65001, 0, w.c_str(), wlen, &out[0], ulen, nullptr, nullptr);
    return out;
}
#else
bool isUtf8(const string&) {
    return true;
}
string toUtf8(const string& s) {
    return s;
}
#endif

// 读一行文字（可以带空格）
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {   // 输入结束（比如重定向的文件读完了）
        cout << '\n';
        exit(0);
    }
    return Utils::trim(toUtf8(line));   // 先把控制台的 GBK 转成 UTF-8，再去掉首尾空格
}

// 读一个整数：一直读到合法数字为止
int readInt(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        try {
            return stoi(s);
        } catch (...) {
            cout << "请输入数字！\n";
        }
    }
}

// 读文字：空输入就重新问
string readText(const string& prompt) {
    string s = readLine(prompt);
    while (s.empty()) {
        cout << "不能为空，请重新输入！\n";
        s = readLine(prompt);
    }
    return s;
}

// 演示数据（没有数据文件时使用）
void loadDemoData(Library& lib) {
    lib.addResource(new Book("B001", "C++ Primer", "978-7-121-15535-2",
                             "电子工业出版社", "Lippman", 3));
    lib.addResource(new Book("B002", "Effective C++", "978-7-121-12345-0",
                             "电子工业出版社", "Meyers", 2));
    lib.addResource(new Magazine("M001", "读者 2026年第5期", "",
                                 "读者杂志社", "2026年第5期", 5));
    lib.addResource(new EResource("E001", "C++17 标准文档", "",
                                  "ISO/IEC 14882", "PDF", 1));
    lib.addReader(new Student("2024001", "张三", "计算机学院", "软件工程"));
    lib.addReader(new Teacher("T1001", "王老师", "计算机学院", "副教授"));
    lib.lend("2024001", "B001");   // 演示一条未归还记录
}

// ---------------------------- 三个子菜单 ----------------------------
void menuResource(Library& lib) {
    while (true) {
        cout << "\n--- 资源管理 ---\n"
             << "1. 查看全部资源\n"
             << "2. 新增图书\n"
             << "3. 修改馆藏数量（正数增加，负数减少）\n"
             << "4. 删除资源\n"
             << "0. 返回\n";
        int choice = readInt("请选择：");
        if (choice == 0) {
            return;
        } else if (choice == 1) {
            lib.showResources();
        } else if (choice == 2) {
            lib.addResource(new Book(readText("条码号："), readText("书名："),
                                     readLine("ISBN（可留空）："),
                                     readText("出版社："), readText("作者："),
                                     readInt("馆藏数量：")));
            cout << "添加完成。\n";
        } else if (choice == 3) {
            string barcode = readText("条码号：");
            lib.changeCount(barcode, readInt("增加几本（减少填负数）："));
        } else if (choice == 4) {
            lib.removeResource(readText("要删除的条码号："));
        }
    }
}

void menuReader(Library& lib) {
    while (true) {
        cout << "\n--- 读者管理 ---\n"
             << "1. 查看全部读者\n"
             << "2. 新增学生\n"
             << "3. 删除读者\n"
             << "0. 返回\n";
        int choice = readInt("请选择：");
        if (choice == 0) {
            return;
        } else if (choice == 1) {
            lib.showReaders();
        } else if (choice == 2) {
            // 先把四条信息分别读入变量，再一次性构造 Student。
            // 不能写成 new Student(readText(...), readText(...), ...)：
            // C++ 不规定函数实参的求值顺序（GCC 是从右往左），
            // 那样提示语和输入会错位，导致学号/姓名/院系/专业张冠李戴。
            string id = readText("学号：");
            string name = readText("姓名：");
            string dept = readText("院系：");
            string major = readText("专业：");
            lib.addReader(new Student(id, name, dept, major));
            cout << "添加完成。\n";
        } else if (choice == 3) {
            lib.removeReader(readText("要删除的编号："));
        }
    }
}

void menuBorrow(Library& lib) {
    while (true) {
        cout << "\n--- 借阅管理 ---\n"
             << "1. 借书\n"
             << "2. 还书（自动计算逾期罚款）\n"
             << "3. 查看某读者的借阅记录\n"
             << "0. 返回\n";
        int choice = readInt("请选择：");
        if (choice == 0) {
            return;
        } else if (choice == 1) {
            string readerId = readText("读者编号：");
            string barcode = readText("资源条码号：");
            lib.lend(readerId, barcode);
        } else if (choice == 2) {
            string readerId = readText("读者编号：");
            string barcode = readText("资源条码号：");
            lib.giveBack(readerId, barcode);
        } else if (choice == 3) {
            lib.showRecords(readText("读者编号："));
        }
    }
}

// ---------------------------- 主函数 ----------------------------
int main() {
#ifdef _WIN32
    win_api::SetConsoleOutputCP(65001);   // 控制台按 UTF-8 输出中文
#endif
    Library lib;
    ifstream test(DATA_FILE);
    if (test.is_open()) {          // 有数据文件就加载，否则用演示数据
        test.close();
        lib.load(DATA_FILE);
    } else {
        loadDemoData(lib);
    }

    while (true) {
        cout << "\n" << Utils::repeat(ONE, 3) << "\n"
             << "        图书借阅管理系统\n"
             << "  当前日期：" << DateUtil::toDate(DateUtil::now()) << "\n"
             << Utils::repeat(ONE, 3) << "\n"
             << "1. 资源管理\n"
             << "2. 读者管理\n"
             << "3. 借阅管理\n"
             << "4. 保存数据\n"
             << "5. 模拟推进日期（测试逾期）\n"
             << "0. 退出\n";
        int choice = readInt("请选择：");
        if (choice == 0) {
            lib.save(DATA_FILE);
            cout << "再见！\n";
            break;
        } else if (choice == 1) {
            menuResource(lib);
        } else if (choice == 2) {
            menuReader(lib);
        } else if (choice == 3) {
            menuBorrow(lib);
        } else if (choice == 4) {
            lib.save(DATA_FILE);
        } else if (choice == 5) {
            DateUtil::advanceDays(readInt("向后推进几天："));
            cout << "现在日期：" << DateUtil::toDate(DateUtil::now()) << '\n';
        }
    }
    return 0;
}
