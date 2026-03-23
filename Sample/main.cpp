#include <iostream>
#include <list>
#include <iterator>
#include <string>
#include "QuickSortParalle.hpp"

// Windows 平台下用于设置控制台编码
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    // 修复 Windows 控制台中文乱码：将控制台输入输出设置为 UTF-8
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::list<long long> data;
    
    std::cout << "请输入一组整数（空格分隔）。输入非数字字符（如 'q'）并回车结束输入：" << std::endl;

    std::string input;
    while (std::cin >> input) {
        try {
            // 使用 stoll 支持更大的数字
            long long val = std::stoll(input);
            data.push_back(val);
        } catch (...) {
            break;
        }
    }

    if (data.empty()) {
        std::cout << "未读取到有效数据。" << std::endl;
        return 0;
    }

    std::cout << "读取完成，共 " << data.size() << " 个元素。正在排序..." << std::endl;

    auto sorted = Vanish::ParallelQuickSort(data);

    std::cout << "排序结果: ";
    for (auto x : sorted) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    return 0;
}
