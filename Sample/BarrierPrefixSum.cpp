/*
 * --------------------------------------------------------------------------------
 * Copyright (c) 2025 Vanishing Games. All Rights Reserved.
 * @Author: VanishXiao
 * @Date: 2026-03-31 11:41:53
 * @LastEditTime: 2026-03-31 11:46:30
 * --------------------------------------------------------------------------------
 */
#include <iostream>
#include <vector>
#include <thread>
#include <algorithm>
#include "Barrier.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace Vanish;

/**
 * @brief 演示步进倍增前缀和算法
 * 
 * 核心技术：
 * 1. 屏障 (Barrier)：保证每一轮的数据一致性。
 * 2. 乒乓缓冲 (Ping-Pong Buffering)：彻底隔离读写操作。
 * 3. 动态退出 (Dynamic Exit)：提前完成工作的线程主动减少屏障基数。
 */
void parallel_prefix_sum(std::vector<int>& data) {
    const size_t n = data.size();
    if (n == 0) return;

    std::vector<int> buffer(n);
    Barrier b(static_cast<unsigned>(n));
    std::vector<std::thread> threads;

    auto worker = [&](size_t id) {
        int* src = data.data();
        int* dst = buffer.data();

        // Hillis-Steele 步进倍增法需要 log2(n) 轮
        for (size_t step = 0, stride = 1; stride < n; ++step, stride <<= 1) {
            // 只要 id >= stride，就需要进行累加计算
            if (id >= stride) {
                dst[id] = src[id] + src[id - stride];
            } else {
                // 如果当前位置已经稳定（不需要再累加了），也要拷贝到 dst
                dst[id] = src[id];
            }

            // --- 重要：同步点 ---
            // 所有线程必须算完这一步，才能交换角色进入下一步
            b.wait();

            // 交换缓冲区角色（Ping-Pong）
            std::swap(src, dst);

            // --- 动态退出优化 ---
            if (id < (stride << 1)) {
                // 如果结果此时在 buffer 数组里（即 src 指向 buffer）
                // 必须拷回 data，因为 main 函数最后只打印 data
                if (src == buffer.data()) {
                    data[id] = buffer[id];
                }
                b.done_waiting();
                return; 
            }
        }
    };

    // 为数组每个元素分配一个线程（演示用，实际生产应使用线程池/分块）
    for (size_t i = 0; i < n; ++i) {
        threads.emplace_back(worker, i);
    }

    for (auto& t : threads) t.join();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::vector<int> data = {1, 1, 1, 1, 1, 1, 1, 1}; // 2^3 个元素
    std::cout << "--- Barrier Prefix Sum (Hillis-Steele) ---" << std::endl;
    std::cout << "Input: ";
    for (int x : data) std::cout << x << " ";
    std::cout << std::endl;

    parallel_prefix_sum(data);

    std::cout << "Result: ";
    for (int x : data) std::cout << x << " ";
    std::cout << "\n[Main] Program finished safely." << std::endl;

    return 0;
}
