/*
 * --------------------------------------------------------------------------------
 * Copyright (c) 2025 Vanishing Games. All Rights Reserved.
 * @Author: VanishXiao
 * @Date: 2026-03-31 11:38:56
 * @LastEditTime: 2026-03-31 11:45:42
 * --------------------------------------------------------------------------------
 */
/*
 * 示例：前缀和 - 面向 GPU 的步进倍增法 (Hillis-Steele Scan Simulation)
 * 这种方法适合 GPU：通过 log2(N) 次同步步进完成，核心越多越快。
 */
#include <iostream>
#include <vector>
#include <cmath>
#include <thread>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

void gpu_sim_prefix_sum(std::vector<int>& data) {
    const size_t n = data.size();
    std::vector<int> buffer = data;
    
    // 输入和输出缓冲区的指针，通过交换模拟 Ping-pong
    std::vector<int>* src = &data;
    std::vector<int>* dst = &buffer;

    const size_t max_steps = static_cast<size_t>(std::ceil(std::log2(n)));

    for (size_t step = 0; step < max_steps; ++step) {
        size_t offset = 1 << step; // 2^step
        
        // 模拟 GPU 的每一个核心 (线程池执行)
        std::vector<std::thread> threads;
        const size_t num_threads = std::thread::hardware_concurrency();
        const size_t grain_size = (n + num_threads - 1) / num_threads;

        for (size_t t = 0; t < num_threads; ++t) {
            threads.emplace_back([&, t, offset]() {
                size_t start = t * grain_size;
                size_t end = std::min<>(start + grain_size, n);
                
                for (size_t i = start; i < end; ++i) {
                    if (i >= offset) {
                        (*dst)[i] = (*src)[i] + (*src)[i - offset];
                    } else {
                        (*dst)[i] = (*src)[i];
                    }
                }
            });
        }
        for (auto& t : threads) t.join();

        // 交换缓冲区，进入下一轮同步
        std::swap(src, dst);
        
        std::cout << "[Step " << step << "] offset " << offset << " completed." << std::endl;
    }

    // 如果最后一次写入是在 buffer 里，拷贝回 data
    if (src != &data) {
        data = *src;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::vector<int> data(16, 1); // 16个1
    std::cout << "--- GPU Sim (Hillis-Steele) Prefix Sum ---" << std::endl;

    gpu_sim_prefix_sum(data);

    std::cout << "Result: ";
    for (int x : data) std::cout << x << " ";
    std::cout << std::endl;

    return 0;
}
