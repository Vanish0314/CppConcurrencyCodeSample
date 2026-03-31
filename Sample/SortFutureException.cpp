#include <iostream>
#include <vector>
#include <algorithm>
#include <future>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

// 并行快速排序函数：演示 std::future 传播异常
template<typename T>
std::vector<T> parallel_quick_sort(std::vector<T> v) {
    if (v.size() <= 1) return v;

    // 模拟一个错误：如果遇到特定数值，抛出异常
    if (v.size() > 100) { 
        throw std::runtime_error("Sort payload too large (Simulated Error)");
    }

    T pivot = v[0];
    auto it = std::partition(v.begin() + 1, v.end(), [&](const T& x) { return x < pivot; });

    std::vector<T> lower(v.begin() + 1, it);
    std::vector<T> higher(it, v.end());

    // 使用 std::async 异步执行前半部分
    // std::async 会捕获 lower_handle 任务中的任何异常
    std::future<std::vector<T>> lower_handle = std::async(std::launch::async, 
        parallel_quick_sort<T>, std::move(lower));

    auto sorted_higher = parallel_quick_sort(std::move(higher));
    
    std::vector<T> result;
    try {
        // 当调用 get() 时，如果异步任务抛出了异常，这里会重新抛出该异常
        auto sorted_lower = lower_handle.get(); 
        result.insert(result.end(), sorted_lower.begin(), sorted_lower.end());
    } catch (const std::exception& e) {
        std::cerr << "[Thread] Exception caught during lower_handle.get(): " << e.what() << std::endl;
        throw; // 继续向上层传播
    }

    result.push_back(pivot);
    result.insert(result.end(), sorted_higher.begin(), sorted_higher.end());

    return result;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::vector<int> data(150, 1); // 触发模拟错误
    std::cout << "--- A. Future Exception Propagation ---" << std::endl;

    try {
        auto sorted = parallel_quick_sort(data);
    } catch (const std::exception& e) {
        std::cout << "[Main] Final catch: " << e.what() << std::endl;
    }

    return 0;
}
