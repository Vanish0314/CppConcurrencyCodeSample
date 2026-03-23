/*
 * --------------------------------------------------------------------------------
 * Copyright (c) 2025 Vanishing Games. All Rights Reserved.
 * @Author: VanishXiao
 * @Date: 2026-03-23 10:29:57
 * @LastEditTime: 2026-03-23 10:34:03
 * --------------------------------------------------------------------------------
 */
#include <iostream>
#include <thread>
#include <vector>
#include "LockFreeQueue.hpp"

int main() {
    Vanish::LockFreeQueue<int> queue;

    std::thread t1([&]() {
        for (int i = 0; i < 10; ++i) {
            queue.push(i);
            std::cout << "Pushed: " << i << std::endl;
        }
    });

    std::thread t2([&]() {
        for (int i = 0; i < 10; ++i) {
            auto res = queue.pop();
            while (!res) {
                res = queue.pop();
            }
            std::cout << "Popped: " << *res << std::endl;
        }
    });

    t1.join();
    t2.join();

    return 0;
}
