#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 通用字符串工具（读文件、用户输入时使用）
namespace Utils {
string trim(const string& s);                    // 去掉首尾空格
vector<string> split(const string& s, char sep);  // 按分隔符切分
string repeat(const string& s, int times);        // 重复字符串（用于菜单分隔线）
}  // namespace Utils

#endif
