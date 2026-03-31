/*
 * 示例：异步 I/O (Asynchronous I/O)
 * 演示：主线程发起 I/O 请求后不被阻塞，而是继续执行其他 CPU 任务，直到需要结果时才同步。
 */
#include <iostream>
#include <string>
#include <future>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif

// 模拟异步读取文件的耗时 I/O 操作
std::string async_read_from_database(const std::string& query) {
    std::cout << "[Worker] Starting Database Query: " << query << "..." << std::endl;
    // 模拟高延迟 I/O
    std::this_thread::sleep_for(std::chrono::seconds(2)); 
    return "User Profile Data: {id: 1, name: 'Vanish'}";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "--- Asynchronous I/O Example ---" << std::endl;

    // 1. 发起异步调用 (模拟异步 I/O 请求)
    std::future<std::string> db_result = std::async(std::launch::async, 
                                                   async_read_from_database, 
                                                   "SELECT * FROM Users WHERE id=1");

    // 2. 主线程不会在此被阻塞，可以立即执行其他业务逻辑
    std::cout << "[Main] I/O started. I can do other CPU-bound work here..." << std::endl;
    for (int i = 0; i < 5; ++i) {
        std::cout << "[Main] Processing local UI logic... (" << i << ")" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    // 3. 当我们确实需要数据时，再进行同步（get() 会等待结果返回）
    std::cout << "[Main] Now I need the DB data. Waiting if not ready..." << std::endl;
    std::string data = db_result.get(); 

    std::cout << "[Main] Final Data: " << data << std::endl;
    std::cout << "[Main] Done." << std::endl;

    return 0;
}
