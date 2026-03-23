#pragma once

#include "ThreadSafeStack.hpp"
#include <algorithm>
#include <atomic>
#include <future>
#include <list>
#include <thread>
#include <vector>
#include <chrono>

namespace Vanish {

/**
 * @brief 内部排序器类，封装了并行快排的状态和逻辑
 * 
 * 使用显式任务栈 (Explicit Task Stack) 模式：
 * 1. 每个待排序的部分 (Chunk) 被封装成一个任务放入栈中。
 * 2. 多个工作线程从栈中提取任务并并行处理。
 * 3. 任务通过 std::promise 和 std::future 进行同步和结果传递。
 */
template <typename T>
struct Sorter {
    /**
     * @brief 待排序的任务块
     */
    struct ChunkToSort {
        std::list<T> data;               // 待排序的数据
        std::promise<std::list<T>> promise; // 用于交付排序后的结果
    };

    LF::ThreadSafeStack<ChunkToSort> chunks; // 线程安全的任务栈
    std::vector<std::thread> threads;      // 工作线程池
    unsigned const maxThreadCount;         // 最大并发线程数
    std::atomic<bool> endOfData;           // 控制线程生命周期的原子标志

    /**
     * @brief 构造函数：初始化最大线程数
     */
    Sorter()
        : maxThreadCount(std::thread::hardware_concurrency() > 0 ? std::thread::hardware_concurrency() - 1 : 0)
        , endOfData(false)
    {
    }

    /**
     * @brief 析构函数：停止所有线程并汇合
     */
    ~Sorter() {
        endOfData = true; // 设置标志，让各工作线程在完成当前任务后退出循环
        for (auto& t : threads) {
            if (t.joinable()) {
                t.join();
            }
        }
    }

    /**
     * @brief 尝试从任务栈中取出一个块并开始排序
     */
    void trySortChunk() {
        ChunkToSort chunk;
        if (chunks.try_pop(chunk)) { // 如果栈不为空，取出一个任务
            sortChunk(std::make_shared<ChunkToSort>(std::move(chunk)));
        }
    }

    /**
     * @brief 核心排序逻辑（递归入口）
     * 
     * 该函数实现经典的快排逻辑，但增加了并发分支：
     * 1. 划分数据为低位部分和高位部分。
     * 2. 将低位部分作为新任务压入栈中，允许其他空闲线程窃取。
     * 3. 本线程继续处理高位部分。
     * 4. 在等待低位部分结果的同时，尝试处理栈中其他任务，避免线程阻塞。
     */
    std::list<T> doSort(std::list<T>& chunkData) {
        if (chunkData.empty()) {
            return chunkData;
        }

        std::list<T> result;
        // 1. 选择基准值并从原链表中移除
        result.splice(result.begin(), chunkData, chunkData.begin());
        T const& partitionVal = *result.begin();

        // 2. 划分数据：将小于基准值的元素移到前面
        auto dividePoint = std::partition(chunkData.begin(), chunkData.end(),
            [&](T const& val) { return val < partitionVal; });

        // 3. 将划分出来的“低位部分”封装成新任务
        ChunkToSort newLowerChunk;
        newLowerChunk.data.splice(newLowerChunk.data.end(),
            chunkData, chunkData.begin(),
            dividePoint);

        std::future<std::list<T>> newLower = newLowerChunk.promise.get_future();
        chunks.push(std::move(newLowerChunk)); // 压入任务栈

        // 4. 如果还有 CPU 核心可用，启动一个新工作线程来帮忙处理
        if (threads.size() < maxThreadCount) {
            threads.push_back(std::thread(&Sorter<T>::sortThread, this));
        }

        // 5. 本线程递归处理剩余的“高位部分”
        std::list<T> newHigher(doSort(chunkData));
        result.splice(result.end(), newHigher);

        // 6. 等待刚才压入栈的低位部分处理完成
        // 在等待期间，本线程不会闲着，而是会尝试去帮其他任务干活 (Help First 模式)
        while (newLower.wait_for(std::chrono::seconds(0)) != std::future_status::ready) {
            trySortChunk();
        }

        // 7. 合并最终结果
        result.splice(result.begin(), newLower.get());
        return result;
    }

    /**
     * @brief 辅助函数：对单个块执行排序并设置结果
     */
    void sortChunk(std::shared_ptr<ChunkToSort> const& chunk) {
        chunk->promise.set_value(doSort(chunk->data));
    }

    /**
     * @brief 工作线程的入口点：循环从栈中拿活干
     */
    void sortThread() {
        while (!endOfData) {
            trySortChunk();
            std::this_thread::yield(); // 避免紧凑循环过度占用 CPU
        }
    }
};

/**
 * @brief 并行快速排序接口函数
 * 
 * @param input 待排序的 std::list
 * @return 排序后的新链表
 */
template <typename T>
std::list<T> ParallelQuickSort(std::list<T> input) {
    if (input.empty()) {
        return input;
    }
    Sorter<T> s;
    return s.doSort(input);
}

} // namespace Vanish
