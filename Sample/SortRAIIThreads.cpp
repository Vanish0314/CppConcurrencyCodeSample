#include <iostream>
#include <vector>
#include <thread>
#include <exception>

#ifdef _WIN32
#include <windows.h>
#endif

// RAII 包装类：确保线程在作用域结束时被汇合 (join)
class join_threads {
    std::vector<std::thread>& threads;
public:
    explicit join_threads(std::vector<std::thread>& t) : threads(t) {}
    ~join_threads() {
        std::cout << "[RAII] Ensuring " << threads.size() << " threads are joined..." << std::endl;
        for (auto& t : threads) {
            if (t.joinable()) t.join();
        }
    }
};

void faulty_sorter() {
    std::vector<std::thread> threads;
    join_threads guard(threads); // 即使发生异常，析构时也会 join 所有已启动线程

    threads.push_back(std::thread([]() {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "[Thread] Done." << std::endl;
    }));

    std::cout << "[Main] Simulating internal error..." << std::endl;
    throw std::runtime_error("Unexpected error in sorter!");
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "--- B. RAII for Thread Safety ---" << std::endl;
    try {
        faulty_sorter();
    } catch (const std::exception& e) {
        std::cout << "[Main] Caught: " << e.what() << std::endl;
    }

    // 利用 std::jthread (C++20) 的内置范式
    std::cout << "\nUsing std::jthread (Auto-join on scope exit):" << std::endl;
    {
        std::jthread jt([]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::cout << "[jthread] Cleanly exiting." << std::endl;
        });
        // jt 在此处离开作用域，自动 join，不会崩溃
    }

    return 0;
}
