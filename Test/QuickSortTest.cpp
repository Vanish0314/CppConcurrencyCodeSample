#include <gtest/gtest.h>
#include "QuickSortParalle.hpp"
#include "ThreadSafeStack.hpp"
#include <list>
#include <random>

// 测试线程安全栈
TEST(ThreadSafeStackTest, BasicOperations) {
    LF::ThreadSafeStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);

    int val;
    EXPECT_TRUE(stack.try_pop(val));
    EXPECT_EQ(val, 3);
    EXPECT_TRUE(stack.try_pop(val));
    EXPECT_EQ(val, 2);
    EXPECT_TRUE(stack.try_pop(val));
    EXPECT_EQ(val, 1);
    EXPECT_FALSE(stack.try_pop(val));
}

// 测试并行快排
TEST(ParallelQuickSortTest, SortList) {
    std::list<int> input = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    std::list<int> expected = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    
    // 修正函数名大小写
    auto result = Vanish::ParallelQuickSort(input);
    EXPECT_EQ(result, expected);
}

TEST(ParallelQuickSortTest, EmptyList) {
    std::list<int> input = {};
    auto result = Vanish::ParallelQuickSort(input);
    EXPECT_TRUE(result.empty());
}

TEST(ParallelQuickSortTest, LargeList) {
    const int size = 1000;
    std::list<int> input;
    std::vector<int> sorted_vec;
    
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 10000);
    
    for(int i=0; i<size; ++i) {
        int val = dist(rng);
        input.push_back(val);
        sorted_vec.push_back(val);
    }
    
    std::sort(sorted_vec.begin(), sorted_vec.end());
    std::list<int> expected(sorted_vec.begin(), sorted_vec.end());
    
    auto result = Vanish::ParallelQuickSort(input);
    EXPECT_EQ(result, expected);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
