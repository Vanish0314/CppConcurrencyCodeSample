#pragma once
#include <exception>
#include <memory>
#include <mutex>
#include <stack>

namespace LF {

struct EmptyStack : std::exception {
    const char* what() const noexcept override {
        return "Empty stack";
    }
};

template <typename T>
class ThreadSafeStack {
private:
    std::stack<T> data;
    mutable std::mutex m;

public:
    ThreadSafeStack() {}
    ThreadSafeStack(const ThreadSafeStack& other) {
        std::lock_guard<std::mutex> lock(other.m);
        data = other.data;
    }

    ThreadSafeStack& operator=(const ThreadSafeStack&) = delete;

    void push(T new_value) {
        std::lock_guard<std::mutex> lock(m);
        data.push(std::move(new_value));
    }

    std::shared_ptr<T> pop() {
        std::lock_guard<std::mutex> lock(m);
        if (data.empty()) throw EmptyStack();
        std::shared_ptr<T> const res(std::make_shared<T>(std::move(data.top())));
        data.pop();
        return res;
    }

    bool try_pop(T& value) {
        std::lock_guard<std::mutex> lock(m);
        if (data.empty()) return false;
        value = std::move(data.top());
        data.pop();
        return true;
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(m);
        return data.empty();
    }
};

} // namespace LF
