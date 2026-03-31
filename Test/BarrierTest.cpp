#include <gtest/gtest.h>
#include <vector>
#include <thread>
#include <atomic>
#include "Barrier.hpp"

using namespace Vanish;

// 测试屏障的基础同步功能
TEST(BarrierTest, BasicSync) {
    const int num_threads = 4;
    Barrier b(num_threads);
    std::atomic<int> counter(0);
    std::vector<std::thread> threads;

    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&]() {
            counter++;
            b.wait();
            // 到达这里说明所有线程都已经执行了 counter++
            EXPECT_EQ(counter.load(), num_threads);
        });
    }

    for (auto& t : threads) t.join();
}

// 测试动态退出功能
TEST(BarrierTest, DynamicExit) {
    const int initial_threads = 4;
    Barrier b(initial_threads);
    std::atomic<int> stage1_count(0);
    std::atomic<int> stage2_count(0);

    // 线程 0：只参与第一轮，然后退出
    std::thread t0([&]() {
        stage1_count++;
        b.done_waiting(); // 永久退出
    });

    // 线程 1-3：参与两轮
    std::vector<std::thread> others;
    for (int i = 0; i < 3; ++i) {
        others.emplace_back([&]() {
            stage1_count++;
            b.wait(); // 第一轮同步

            stage2_count++;
            b.wait(); // 第二轮同步（此时屏障基数应已变为 3）
        });
    }

    t0.join();
    for (auto& t : others) t.join();

    EXPECT_EQ(stage1_count.load(), 4);
    EXPECT_EQ(stage2_count.load(), 3);
    EXPECT_EQ(b.get_active_count(), 3);
}
