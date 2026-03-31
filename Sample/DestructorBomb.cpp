/*
 * --------------------------------------------------------------------------------
 * Copyright (c) 2025 Vanishing Games. All Rights Reserved.
 * @Author: VanishXiao
 * @Date: 2026-03-31 10:46:49
 * @LastEditTime: 2026-03-31 10:54:26
 * --------------------------------------------------------------------------------
 */
#include <iostream>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif

void worker() {
    std::cout << "[Worker] Thread started, will run for 2 seconds..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "[Worker] Thread finished." << std::endl;
}

void destructor_bomb_demo() {
    std::cout << "\n--- Triggering Destructor Bomb ---" << std::endl;
    
    // 1. 创建并启动线程
    std::thread t(worker);
    
    // 2. 检查线程是否可结合 (joinable)
    // 只要线程启动且未被 join 或 detach，joinable() 就为 true
    std::cout << "[Main] Thread t is joinable: " << std::boolalpha << t.joinable() << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // 3. 离开作用域，t 对象被析构
    // 因为没有调用 t.join() 或 t.detach()，析构函数内部会调用 std::terminate()
    std::cout << "[Main] t is going out of scope WITHOUT join() or detach()..." << std::endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "说明：'析构炸弹' 指的是 std::thread 对象在析构时，如果仍处于 joinable 状态，" << std::endl;
    std::cout << "其析构函数会强制调用 std::terminate()，导致整个程序崩溃。" << std::endl;

    // 为了演示崩溃，我们直接调用演示函数
    destructor_bomb_demo();

    // 下面的代码永远不会执行
    std::cout << "[Main] This line will NEVER be printed." << std::endl;
    
    return 0;
}
