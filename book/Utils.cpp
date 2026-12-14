#include "Utils.h"

#include <cctype>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

namespace Utils {

string trim(const string& s) {
    size_t begin = 0;
    size_t end = s.size();
    while (begin < end && isspace((unsigned char)s[begin])) {
        ++begin;
    }
    while (end > begin && isspace((unsigned char)s[end - 1])) {
        --end;
    }
    return s.substr(begin, end - begin);
}

// 按分隔符切分字符串（用下标循环，避免 range-for 中途扩容导致迭代器失效）
vector<string> split(const string& s, char sep) {
    vector<string> result;
    string item;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == sep) {
            result.push_back(item);
            item.clear();
        } else {
            item.push_back(s[i]);
        }
    }
    result.push_back(item);
    return result;
}

string repeat(const string& s, int times) {
    string result;
    for (int i = 0; i < times; ++i) {
        result += s;
    }
    return result;
}

}  // namespace Utils
