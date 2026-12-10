// Copyright 2026 Lebedev Vladislav
#include <gtest/gtest.h>

#include "../lib_stack_on_linked_list/StackOnList.h"

TEST(StackOnListTest, IsEmpty) {
    StackOnList<int> stack;
    EXPECT_TRUE(stack.is_empty());
    EXPECT_EQ(stack.get_size(), 0);
}

TEST(StackOnListTest, Top) {
    StackOnList<int> stack;
    stack.push(10);
    stack.push(20);
    EXPECT_EQ(stack.top(), 20);
    EXPECT_EQ(stack.get_size(), 2);
}

TEST(StackOnListTest, Pop) {
    StackOnList<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);

    EXPECT_EQ(stack.pop(), 3);
    EXPECT_EQ(stack.pop(), 2);
    EXPECT_EQ(stack.pop(), 1);
    EXPECT_TRUE(stack.is_empty());
}

TEST(StackOnListTest, TopEmptyThrows) {
    StackOnList<int> stack;
    EXPECT_THROW(stack.top(), std::out_of_range);
}

TEST(StackOnListTest, PopEmptyThrows) {
    StackOnList<int> stack;
    EXPECT_THROW(stack.pop(), std::out_of_range);
}

TEST(StackOnListTest, Copy) {
    StackOnList<int> original;
    original.push(10);
    original.push(20);

    StackOnList<int> copied(original);
    copied.push(30);

    EXPECT_EQ(original.top(), 20);
    EXPECT_EQ(original.get_size(), 2);
    EXPECT_EQ(copied.pop(), 30);
    EXPECT_EQ(copied.pop(), 20);
    EXPECT_EQ(copied.pop(), 10);
    EXPECT_TRUE(copied.is_empty());
}
