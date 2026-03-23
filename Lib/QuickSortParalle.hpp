#pragma once

#include "ThreadSafeStack.hpp"
#include <algorithm>
#include <atomic>
#include <future>
#include <list>
#include <thread>
#include <vector>
#include <chrono>
#include <mutex>

namespace Vanish {

template <typename T>
struct Sorter {
    struct ChunkToSort {
        std::list<T> data;
        std::promise<std::list<T>> promise;
    };

    LF::ThreadSafeStack<ChunkToSort> chunks;
    std::vector<std::thread> threads;
    std::mutex threads_mutex;           // 保护 threads 向量的互斥锁
    unsigned const maxThreadCount;
    std::atomic<bool> endOfData;

    Sorter()
        : maxThreadCount(std::thread::hardware_concurrency() > 0 ? std::thread::hardware_concurrency() - 1 : 0)
        , endOfData(false)
    {
    }

    ~Sorter() {
        endOfData = true;
        std::lock_guard<std::mutex> lock(threads_mutex);
        for (auto& t : threads) {
            if (t.joinable()) {
                t.join();
            }
        }
    }

    void trySortChunk() {
        ChunkToSort chunk;
        if (chunks.try_pop(chunk)) {
            sortChunk(std::make_shared<ChunkToSort>(std::move(chunk)));
        }
    }

    std::list<T> doSort(std::list<T>& chunkData) {
        if (chunkData.empty()) {
            return chunkData;
        }

        std::list<T> result;
        result.splice(result.begin(), chunkData, chunkData.begin());
        T const& partitionVal = *result.begin();

        auto dividePoint = std::partition(chunkData.begin(), chunkData.end(),
            [&](T const& val) { return val < partitionVal; });

        ChunkToSort newLowerChunk;
        newLowerChunk.data.splice(newLowerChunk.data.end(),
            chunkData, chunkData.begin(),
            dividePoint);

        std::future<std::list<T>> newLower = newLowerChunk.promise.get_future();
        chunks.push(std::move(newLowerChunk));

        // 使用锁保护线程池的检查和创建
        {
            std::lock_guard<std::mutex> lock(threads_mutex);
            if (threads.size() < maxThreadCount) {
                threads.push_back(std::thread(&Sorter<T>::sortThread, this));
            }
        }

        std::list<T> newHigher(doSort(chunkData));
        result.splice(result.end(), newHigher);

        while (newLower.wait_for(std::chrono::seconds(0)) != std::future_status::ready) {
            trySortChunk();
        }

        result.splice(result.begin(), newLower.get());
        return result;
    }

    void sortChunk(std::shared_ptr<ChunkToSort> const& chunk) {
        chunk->promise.set_value(doSort(chunk->data));
    }

    void sortThread() {
        while (!endOfData) {
            trySortChunk();
            std::this_thread::yield();
        }
    }
};

template <typename T>
std::list<T> ParallelQuickSort(std::list<T> input) {
    if (input.empty()) {
        return input;
    }
    Sorter<T> s;
    return s.doSort(input);
}

} // namespace Vanish
