/*
 * 示例：超额订阅 (Oversubscription)
 * 演示：在 I/O 密集型任务中，增加线程数以填充 CPU 因等待 I/O 产生的空闲时间。
 */
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <atomic>

#ifdef _WIN32
#include <windows.h>
#endif

// 模拟 I/O 密集型任务：90% 时间在等待 (Sleep)，10% 时间在计算 (CPU)
void io_bound_task(int id, std::atomic<int>& completed) {
    // 模拟等待 I/O (如磁盘读取或数据库响应)
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    // 模拟少量的 CPU 计算
    volatile int dummy = 0;
    for(int i = 0; i < 1000000; ++i) dummy += i;

    completed++;
}

void run_test(int thread_count, const std::string& label) {
    std::vector<std::thread> threads;
    std::atomic<int> completed(0);
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < thread_count; ++i) {
        threads.emplace_back(io_bound_task, i, std::ref(completed));
    }

    for (auto& t : threads) t.join();

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    std::cout << "[" << label << "] Threads: " << thread_count 
              << ", Time: " << diff.count() << "s, Completed: " << completed << std::endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const int cores = std::thread::hardware_concurrency();
    std::cout << "系统核心数: " << cores << std::endl;

    // 情况 A: 线程数 = 核心数 (在 I/O 阻塞时，核心会处于闲置状态)
    run_test(cores, "Match Cores");

    // 情况 B: 超额订阅 (当线程 A 阻塞时，OS 调度线程 B 运行，保持 CPU 繁忙)
    run_test(cores * 5, "Oversubscription (x5)");

    std::cout << "\n注意：超额订阅能提高 I/O 密集型任务的吞吐量，"
              << "\n但也带来了上下文切换开销。如果线程过多（如核心数 x 1000），"
              << "\nCPU 将忙于切换线程（抖动），导致整体性能下降。" << std::endl;

    return 0;
}
