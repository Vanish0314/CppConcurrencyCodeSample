/*
 * 示例：任务窃取与互助 (Work-Stealing / Helping)
 * 演示：当一个工作线程处于“等待”状态时，它会主动处理队列中的其他任务，而不是简单的阻塞。
 */
#include <iostream>
#include <vector>
#include <thread>
#include <deque>
#include <mutex>
#include <atomic>
#include <future>
#include "ThreadSafeStack.hpp" // 使用项目中已有的线程安全容器

#ifdef _WIN32
#include <windows.h>
#endif

// 模拟任务
struct Task {
    int id;
    void execute() {
        std::cout << "[Thread " << std::this_thread::get_id() << "] Executing Task " << id << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
};

LF::ThreadSafeStack<Task> global_tasks;
std::atomic<bool> stop_flag(false);

// 模拟互助/窃取逻辑：当线程没有自己的特定工作时，去全局池子取
void worker_loop() {
    while (!stop_flag.load()) {
        Task t;
        if (global_tasks.try_pop(t)) {
            t.execute();
        } else {
            // 如果没任务了，休息一下防止空跑
            std::this_thread::yield(); 
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "--- Work-Stealing / Helping Example ---" << std::endl;

    // 1. 添加一大堆任务
    for (int i = 0; i < 20; ++i) {
        global_tasks.push({i});
    }

    // 2. 启动多个线程来共同消耗任务
    const int thread_count = 4;
    std::vector<std::thread> pool;
    for (int i = 0; i < thread_count; ++i) {
        pool.emplace_back(worker_loop);
    }

    // 3. 模拟主线程“互助”：主线程在做完自己的事后，也去帮工作线程干活
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    std::cout << "[Main] I finished my UI work. Now I'll HELP the pool..." << std::endl;
    
    Task help_task;
    while(global_tasks.try_pop(help_task)) {
        std::cout << "[Main] Helping! ";
        help_task.execute();
    }

    std::cout << "[Main] All tasks cleared. Shutting down pool." << std::endl;
    stop_flag.store(true);
    for (auto& t : pool) t.join();

    return 0;
}
