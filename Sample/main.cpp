/*
 * --------------------------------------------------------------------------------
 * Copyright (c) 2025 Vanishing Games. All Rights Reserved.
 * @Author: VanishXiao
 * @Date: 2026-03-23 10:38:41
 * @LastEditTime: 2026-03-23 10:42:56
 * --------------------------------------------------------------------------------
 */
#include <iostream>
#include <list>
#include "QuickSortParalle.hpp"

int main() {
    std::list<int> data = {10, 5, 2, 7, 3, 9, 1, 4, 8, 6};
    std::cout << "Original: ";
    for (int x : data) std::cout << x << " ";
    std::cout << std::endl;

    auto sorted = Vanish::ParallelQuickSort(data);

    std::cout << "Sorted:   ";
    for (int x : sorted) std::cout << x << " ";
    std::cout << std::endl;

    return 0;
}
