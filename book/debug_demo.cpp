// 断点调试演示程序：不需要键盘输入，直接跑完"借书 -> 逾期 -> 还书"
// 编译：g++ -std=c++17 -g debug_demo.cpp Book.cpp Magazine.cpp EResource.cpp
//        Resource.cpp Reader.cpp Student.cpp Teacher.cpp Library.cpp DateUtil.cpp Utils.cpp -o debug_demo.exe
#include <iostream>

#include "Book.h"
#include "DateUtil.h"
#include "Library.h"
#include "Student.h"

#ifdef _WIN32
namespace win_api {  // 隔离 windows.h，避免 byte 冲突
#include <windows.h>
}
#endif

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

int main() {
#ifdef _WIN32
    win_api::SetConsoleOutputCP(65001);
#endif
    Library lib;
    lib.addResource(new Book("B001", "C++ Primer", "978-7-121-15535-2",
                             "电子工业出版社", "Lippman", 3));
    lib.addReader(new Student("2024001", "张三", "计算机学院", "软件工程"));

    cout << "===== 借书 =====\n";
    lib.lend("2024001", "B001");        // 断点 1：这里进入 Library::lend()

    DateUtil::advanceDays(40);          // 模拟过去 40 天

    cout << "===== 还书 =====\n";
    lib.giveBack("2024001", "B001");    // 断点 2：这里进入 Library::giveBack()
    return 0;
}
