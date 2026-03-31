/*
 * --------------------------------------------------------------------------------
 * Copyright (c) 2025 Vanishing Games. All Rights Reserved.
 * @Author: VanishXiao
 * @Date: 2026-03-31 10:56:25
 * @LastEditTime: 2026-03-31 10:58:37
 * --------------------------------------------------------------------------------
 */
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <stdexcept>
#include <mutex>

#ifdef _WIN32
#include <windows.h>
#endif

// 原子标志位：控制线程早期终止
std::atomic<bool> done_flag(false);
std::mutex exception_mutex;
std::exception_ptr first_exception = nullptr;

void worker_with_exception(int id, int fail_id) {
    try {
        for (int i = 0; i < 10; ++i) {
            // 每次循环前检查早期终止标志位
            if (done_flag.load()) {
                std::cout << "[Worker " << id << "] Aborting work (Early Termination)." << std::endl;
                return;
            }

            std::cout << "[Worker " << id << "] Working... (" << i << ")" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            // 模拟某个线程抛出异常
            if (id == fail_id && i == 3) {
                throw std::runtime_error("Worker " + std::to_string(id) + " encountered a fatal error!");
            }
        }
    } catch (...) {
        // 设置标志位，通知其他线程停止
        done_flag.store(true);
        
        std::lock_guard<std::mutex> lock(exception_mutex);
        if (!first_exception) {
            std::cout << "[Worker " << id << "] THROWING EXCEPTION!" << std::endl;
            first_exception = std::current_exception();
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "--- D. Early Termination on Exception ---" << std::endl;

    std::vector<std::thread> threads;
    const int num_threads = 4;
    const int fail_thread_id = 2;

    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker_with_exception, i, fail_thread_id);
    }

    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }

    // 重新抛出捕获到的第一个异常
    if (first_exception) {
        try {
            std::rethrow_exception(first_exception);
        } catch (const std::exception& e) {
            std::cout << "[Main] Re-thrown: " << e.what() << std::endl;
        }
    }

    return 0;
}
