#include <iostream>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif

void worker(const std::string& method) {
    std::cout << "[Worker] (" << method << ") Started..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << "[Worker] (" << method << ") Finished." << std::endl;
}

void fix_with_join() {
    std::cout << "\n--- Fixing with join() ---" << std::endl;
    std::thread t(worker, "join");
    // 主线程等待子线程完成
    t.join(); 
    std::cout << "[Main] join() called, thread t is now joinable: " << std::boolalpha << t.joinable() << std::endl;
}

void fix_with_detach() {
    std::cout << "\n--- Fixing with detach() ---" << std::endl;
    std::thread t(worker, "detach");
    // 分离线程，主线程不再管理
    t.detach(); 
    std::cout << "[Main] detach() called, thread t is now joinable: " << std::boolalpha << t.joinable() << std::endl;
    // 注意：detach 后主线程退出可能导致子线程被操作系统强制终止，这里稍微等一下方便观察
    std::this_thread::sleep_for(std::chrono::milliseconds(600));
}

void fix_with_jthread() {
    std::cout << "\n--- Fixing with std::jthread (C++20) ---" << std::endl;
    // std::jthread 在析构时会自动调用 join()
    std::jthread jt(worker, "jthread");
    std::cout << "[Main] std::jthread object jt created. It will auto-join on destructor." << std::endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "演示如何修复或避免 '析构炸弹'：" << std::endl;

    fix_with_join();
    fix_with_detach();
    fix_with_jthread();

    std::cout << "\n[Main] Program finished safely." << std::endl;
    return 0;
}
