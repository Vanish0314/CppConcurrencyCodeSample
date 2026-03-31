#include <iostream>
#include <thread>
#include <future>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

void sorting_task(std::promise<int> result_promise) {
    try {
        std::cout << "[Worker] Sorting complex data..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        // 模拟异常发生
        throw std::runtime_error("Disk read failure during sort");
        
        result_promise.set_value(42); 
    } catch (...) {
        // 使用 std::current_exception() 捕获当前正在处理的异常
        // 并通过 promise 传递给 future
        result_promise.set_exception(std::current_exception());
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "--- C. Promise & std::exception_ptr ---" << std::endl;

    std::promise<int> p;
    std::future<int> f = p.get_future();

    std::thread t(sorting_task, std::move(p));

    try {
        int result = f.get(); // 这里会重新抛出来自子线程的异常
        std::cout << "Result: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "[Main] Caught Exception from worker thread: " << e.what() << std::endl;
    }

    if (t.joinable()) t.join();
    return 0;
}
