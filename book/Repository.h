#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <cstddef>
#include <vector>

// 使用标准命名空间，精简代码中的 std:: 前缀
using namespace std;

// 类模板 + vector：管理一堆同类型对象的指针，并负责释放
// 禁止拷贝，避免两个容器 delete 同一批对象
template <class T>
class Repository {
public:
    ~Repository() { clear(); }

    Repository() = default;
    Repository(const Repository&) = delete;
    Repository& operator=(const Repository&) = delete;

    void add(T* item) {
        items_.push_back(item);   // 接管所有权
    }

    size_t size() const {
        return items_.size();
    }

    T* at(size_t i) const {
        return items_[i];
    }

    // 按条件查找，找不到返回 nullptr
    template <class Pred>
    T* find(Pred pred) const {
        for (T* item : items_) {
            if (pred(*item)) {
                return item;
            }
        }
        return nullptr;
    }

    // 按条件删除（先 delete 再 erase）
    template <class Pred>
    bool eraseIf(Pred pred) {
        for (auto it = items_.begin(); it != items_.end(); ++it) {
            if (pred(**it)) {
                delete *it;
                items_.erase(it);
                return true;
            }
        }
        return false;
    }

    void clear() {
        for (T* item : items_) {
            delete item;
        }
        items_.clear();
    }

private:
    vector<T*> items_;
};

#endif
