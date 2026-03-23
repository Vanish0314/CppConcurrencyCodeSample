#include <gtest/gtest.h>
#include "LockFreeQueue.hpp"

TEST(LockFreeQueueTest, PushAndPop) {
    LF::LockFreeQueue<int> queue;
    queue.push(42);
    auto res = queue.pop();
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(*res, 42);
}

TEST(LockFreeQueueTest, EmptyPop) {
    LF::LockFreeQueue<int> queue;
    auto res = queue.pop();
    EXPECT_EQ(res, nullptr);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
