/*
 * --------------------------------------------------------------------------------
 * Copyright (c) 2025 Vanishing Games. All Rights Reserved.
 * @Author: VanishXiao
 * @Date: 2026-03-31 11:38:46
 * @LastEditTime: 2026-03-31 11:41:57
 * --------------------------------------------------------------------------------
 */
/*
 * 示例：前缀和 - 面向 CPU 的数据块流水线 (Two-Pass Parallel Scan)
 * 这种方法适合 CPU：通过分块减少线程间竞争，利用局部性。
 */
#include <chrono>
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>


#ifdef _WIN32
#include <windows.h>
#endif

void cpu_parallel_prefix_sum(std::vector<int>& data)
{
    const size_t n = data.size();
    const size_t num_threads = std::thread::hardware_concurrency();
    const size_t block_size = (n + num_threads - 1) / num_threads;

    std::vector<int> block_sums(num_threads, 0);
    std::vector<std::thread> threads;

    // 第一遍 (Pass 1)：计算每个块的局部前缀和，并记录每个块的总和
    for (size_t i = 0; i < num_threads; ++i) {
        threads.emplace_back([&, i]() {
            size_t start = i * block_size;
            size_t end = std::min<>(start + block_size, n);
            if (start >= end)
                return;

            int sum = 0;
            for (size_t j = start; j < end; ++j) {
                sum += data[j];
                data[j] = sum;
            }
            block_sums[i] = sum; // 记录该块的总和
        });
    }
    for (auto& t : threads)
        t.join();
    threads.clear();

    // 计算块偏移量 (Scan on block sums)
    std::vector<int> offsets(num_threads, 0);
    int current_offset = 0;
    for (size_t i = 0; i < num_threads; ++i) {
        offsets[i] = current_offset;
        current_offset += block_sums[i];
    }

    // 第二遍 (Pass 2)：将前一个块的偏移量累加到当前块的每个元素上
    for (size_t i = 1; i < num_threads; ++i) { // 第0块不需要加偏移量
        threads.emplace_back([&, i]() {
            size_t start = i * block_size;
            size_t end = std::min<>(start + block_size, n);
            int offset = offsets[i];
            for (size_t j = start; j < end; ++j) {
                data[j] += offset;
            }
        });
    }
    for (auto& t : threads)
        t.join();
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::vector<int> data(20, 1); // 20个1，前缀和应为 1, 2, 3... 20
    std::cout << "CPU Pipeline Prefix Sum (Data: all 1s)" << std::endl;

    cpu_parallel_prefix_sum(data);

    for (int x : data)
        std::cout << x << " ";
    std::cout << std::endl;

    return 0;
}
