#include <iostream>
#include <list>
#include <iterator>
#include "QuickSortParalle.hpp"

/**
 * @file main.cpp
 * @brief 交互式快排示例程序
 */

int main() {
    std::list<int> data;
    
    std::cout << "请输入一组整数（空格分隔，按 Ctrl+Z 然后回车结束输入）：" << std::endl;

    int val;
    while (std::cin >> val) {
        data.push_back(val);
    }

    if (data.empty()) {
        std::cout << "未读取到有效数据。" << std::endl;
        return 0;
    }

    std::cout << "读取完成，共 " << data.size() << " 个元素。正在排序..." << std::endl;

    // 修正函数名大小写：Vanish::ParallelQuickSort
    auto sorted = Vanish::ParallelQuickSort(data);

    std::cout << "排序结果: ";
    for (int x : sorted) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    return 0;
}
