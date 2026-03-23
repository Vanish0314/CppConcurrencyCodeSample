#pragma once
#include <exception>
#include <memory>
#include <mutex>
#include <stack>

namespace LF {

/**
 * @brief 自定义异常类，当尝试从空栈中弹出元素时抛出
 */
struct EmptyStack : std::exception {
    const char* what() const noexcept override {
        return "Empty stack";
    }
};

/**
 * @brief 线程安全的栈实现
 */
template <typename T>
class ThreadSafeStack {
private:
    std::stack<T> data;           
    mutable std::mutex m;         

public:
    /**
     * @brief 默认构造函数
     */
    ThreadSafeStack() = default;

    /**
     * @brief 析构函数
     * 注意：析构本身不是线程安全的。在销毁对象时，应确保没有其他线程正在访问它。
     */
    ~ThreadSafeStack() = default;

    /**
     * @brief 拷贝构造函数
     * 在拷贝过程中会对源对象加锁
     */
    ThreadSafeStack(const ThreadSafeStack& other) {
        std::lock_guard<std::mutex> lock(other.m);
        data = other.data;
    }

    /**
     * @brief 移动构造函数
     * 在移动过程中会对源对象加锁，确保移动操作的原子性
     */
    ThreadSafeStack(ThreadSafeStack&& other) noexcept {
        std::lock_guard<std::mutex> lock(other.m);
        data = std::move(other.data);
    }

    /**
     * @brief 拷贝赋值操作符
     * 使用 std::scoped_lock (C++17) 同时对两个对象加锁，防止死锁
     */
    ThreadSafeStack& operator=(const ThreadSafeStack& other) {
        if (this != &other) {
            std::scoped_lock lock(m, other.m);
            data = other.data;
        }
        return *this;
    }

    /**
     * @brief 移动赋值操作符
     */
    ThreadSafeStack& operator=(ThreadSafeStack&& other) noexcept {
        if (this != &other) {
            std::scoped_lock lock(m, other.m);
            data = std::move(other.data);
        }
        return *this;
    }

    /**
     * @brief 入栈操作
     */
    void push(T new_value) {
        std::lock_guard<std::mutex> lock(m);
        data.push(std::move(new_value));
    }

    /**
     * @brief 弹出并返回栈顶元素（智能指针版本）
     */
    std::shared_ptr<T> pop() {
        std::lock_guard<std::mutex> lock(m);
        if (data.empty()) throw EmptyStack();
        
        std::shared_ptr<T> const res(std::make_shared<T>(std::move(data.top())));
        data.pop();
        return res;
    }

    /**
     * @brief 尝试弹出元素（引用版本）
     */
    bool try_pop(T& value) {
        std::lock_guard<std::mutex> lock(m);
        if (data.empty()) return false;
        value = std::move(data.top());
        data.pop();
        return true;
    }

    /**
     * @brief 检查栈是否为空
     */
    bool empty() const {
        std::lock_guard<std::mutex> lock(m);
        return data.empty();
    }
};

} // namespace LF
