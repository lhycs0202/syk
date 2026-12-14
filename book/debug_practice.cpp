// ================== 断点调试练习 ==================
// 这个小程序里有 2 个 bug，故意留给你用断点抓出来：
//   bug A：罚款金额被算成了整数（类型问题）
//   bug B：借满 30 天的书被当成逾期（边界问题）
// 每行输出后面都写了“正确答案”，运行一遍看哪几行对不上，
// 然后按代码里的“断点建议”下断点，一步步看变量的值。
//
// 编译：g++ -std=c++17 -g debug_practice.cpp -o debug_practice.exe
// 注意：一定要带 -g，否则断点和变量都看不到。
#include <iostream>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 逾期罚款：每天 0.2 元，最多罚 20 元
double fineFor(int overdueDays) {
    if (overdueDays <= 0) {
        return 0.0;
    }
    int fine = overdueDays * 0.2;      // <-- bug A 就在这一行
    if (fine > 20) {
        return 20.0;                   // 断点建议：断在这里，看 fine 的类型和值
    }
    return fine;
}

// 统计一串借阅天数里有几次逾期：超过 30 天才算逾期
int countOverdue(const int days[], int n) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (days[i] >= 30) {           // <-- bug B 就在这一行
            ++count;                   // 断点建议：断在这里，加条件 days[i] == 30
        }
    }
    return count;
}

int main() {
    cout << "=== 罚款计算 ===" << '\n';
    cout << "逾期 0 天   -> " << fineFor(0) << " 元    （应为 0）" << '\n';
    cout << "逾期 1 天   -> " << fineFor(1) << " 元    （应为 0.2）" << '\n';
    cout << "逾期 14 天  -> " << fineFor(14) << " 元    （应为 2.8）" << '\n';
    cout << "逾期 200 天 -> " << fineFor(200) << " 元   （应为 20，封顶）" << '\n';

    cout << '\n';
    cout << "=== 逾期次数统计 ===" << '\n';
    const int days[5] = {10, 30, 31, 45, 60};   // 只有 31/45/60 算逾期，共 3 次
    cout << "5 条借阅记录（10/30/31/45/60 天）逾期 "
         << countOverdue(days, 5) << " 次    （应为 3）" << '\n';
    return 0;
}
