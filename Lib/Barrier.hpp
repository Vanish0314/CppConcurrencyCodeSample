#pragma once

#include <atomic>
#include <thread>

namespace Vanish {

/**
 * @brief 支持动态退出的屏障类 (Barrier)
 * 
 * 这种屏障允许线程通过 done_waiting() 永久退出，
 * 从而在后续的轮次中减少需要等待的线程总数。
 */
class Barrier {
    std::atomic<unsigned> count;      // 当前活跃的线程总数
    std::atomic<unsigned> spaces;     // 本轮尚未到达屏障的空位
    std::atomic<unsigned> generation; // 代次，用于区分不同轮次的等待

public:
    explicit Barrier(unsigned count_) 
        : count(count_), spaces(count_), generation(0) {}

    /**
     * @brief 等待所有活跃线程到达屏障
     */
    void wait() {
        unsigned const my_generation = generation.load();
        // 最后一个到达的线程负责重置状态并开启下一代
        if (!--spaces) {
            spaces = count.load();
            ++generation;
        } else {
            // 未到齐的线程循环等待代次更新
            while (generation.load() == my_generation) {
                std::this_thread::yield();
            }
        }
    }

    /**
     * @brief 线程完成所有工作，永久退出屏障
     * 
     * 该操作会减少 count，并视同到达了一次屏障（减少 spaces）。
     */
    void done_waiting() {
        --count;
        if (!--spaces) {
            spaces = count.load();
            ++generation;
        }
    }

    unsigned get_active_count() const {
        return count.load();
    }
};

} // namespace Vanish
