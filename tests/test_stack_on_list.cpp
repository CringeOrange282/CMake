// Copyright 2026 Lebedev Vladislav
#include <gtest/gtest.h>
#include "../lib_Stack_On_Linked_List/StackOnList.h"

TEST(StackOnListTest, IsEmpty) {
    StackOnList<int> stack(5);
    EXPECT_TRUE(stack.is_empty());
}

TEST(StackOnListTest, IsFull) {
    StackOnList<int> stack(2);
    stack.push(1);
    stack.push(2);
    EXPECT_TRUE(stack.is_full());
}

TEST(StackOnListTest, Top) {
    StackOnList<int> stack(5);
    stack.push(10);
    stack.push(20);
    EXPECT_EQ(stack.top(), 20);
}

TEST(StackOnListTest, Pop) {
    StackOnList<int> stack(5);
    stack.push(1);
    stack.push(2);
    stack.push(3);

    EXPECT_EQ(stack.pop(), 3);
    EXPECT_EQ(stack.pop(), 2);
    EXPECT_EQ(stack.pop(), 1);
}

TEST(StackOnListTest, TopEmptyThrows) {
    StackOnList<int> stack(5);
    EXPECT_THROW(stack.top(), std::out_of_range);
}

TEST(StackOnListTest, PopEmptyThrows) {
    StackOnList<int> stack(5);
    EXPECT_THROW(stack.pop(), std::out_of_range);
}

TEST(StackOnListTest, PushFullThrows) {
    StackOnList<int> stack(2);
    stack.push(1);
    stack.push(2);
    EXPECT_THROW(stack.push(3), std::out_of_range);
}

TEST(StackOnListTest, Copy) {
    StackOnList<int> original(5);
    original.push(10);
    original.push(20);

    StackOnList<int> copyed(original);
    copyed.push(30);

    EXPECT_EQ(original.top(), 20);
    EXPECT_EQ(copyed.pop(), 30);
    EXPECT_EQ(copyed.pop(), 20);
    EXPECT_EQ(copyed.pop(), 10);
}
