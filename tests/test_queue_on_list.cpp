// Copyright 2026 Lebedev Vladislav
#include <gtest/gtest.h>

#include "../lib_queue_on_linked_list/QueueOnList.h"

TEST(QueueOnListTest, IsEmpty) {
    Queue<int> queue;
    EXPECT_TRUE(queue.is_empty());
    EXPECT_EQ(queue.size(), 0);
}

TEST(QueueOnListTest, Front) {
    Queue<int> queue;
    queue.push(10);
    queue.push(20);
    EXPECT_EQ(queue.front(), 10);
    EXPECT_EQ(queue.size(), 2);
}

TEST(QueueOnListTest, Pop) {
    Queue<int> queue;
    queue.push(1);
    queue.push(2);
    queue.push(3);

    EXPECT_EQ(queue.pop(), 1);
    EXPECT_EQ(queue.pop(), 2);
    EXPECT_EQ(queue.pop(), 3);
    EXPECT_TRUE(queue.is_empty());
}

TEST(QueueOnListTest, FrontEmptyThrows) {
    Queue<int> queue;
    EXPECT_THROW(queue.front(), std::out_of_range);
}

TEST(QueueOnListTest, PopEmptyThrows) {
    Queue<int> queue;
    EXPECT_THROW(queue.pop(), std::out_of_range);
}

TEST(QueueOnListTest, Copy) {
    Queue<int> original;
    original.push(10);
    original.push(20);

    Queue<int> copied(original);
    EXPECT_EQ(original, copied);

    copied.push(30);
    EXPECT_NE(original, copied);

    EXPECT_EQ(original.front(), 10);
    EXPECT_EQ(original.size(), 2);
    EXPECT_EQ(copied.pop(), 10);
    EXPECT_EQ(copied.pop(), 20);
    EXPECT_EQ(copied.pop(), 30);
    EXPECT_TRUE(copied.is_empty());
}

TEST(QueueOnListTest, AssignmentOperator) {
    Queue<int> q1;
    q1.push(1);
    q1.push(2);

    Queue<int> q2;
    q2.push(99);
    q2 = q1;

    EXPECT_EQ(q1, q2);
    q2.pop();
    EXPECT_NE(q1, q2);
    EXPECT_EQ(q1.front(), 1);
    EXPECT_EQ(q2.front(), 2);
}
