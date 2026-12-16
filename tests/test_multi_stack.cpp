// Copyright 2026 Lebedev Vladislav
#include <gtest/gtest.h>

#include "../lib_multistack/Multistack.h"

TEST(Multistack, Create) {
    Multistack<int> ms(3, 14);
    EXPECT_EQ(ms.get_count(), 0);
    EXPECT_TRUE(ms.isEmpty());
}

TEST(Multistack, CreateError) {
    EXPECT_THROW(Multistack<int>(0, 10), std::invalid_argument);
    EXPECT_THROW(Multistack<int>(5, 0), std::invalid_argument);
    EXPECT_THROW(Multistack<int>(5, 3), std::invalid_argument);
}

TEST(Multistack, Push) {
    Multistack<int> ms(3, 10);
    ms.push(0, 42);
    EXPECT_EQ(ms.top(0), 42);
    EXPECT_EQ(ms.get_count(), 1);
}

TEST(Multistack, PushBadIndex) {
    Multistack<int> ms(3, 10);
    EXPECT_THROW(ms.push(3, 10), std::out_of_range);
}

TEST(Multistack, PushFull) {
    Multistack<int> ms(2, 2);
    ms.push(0, 1);
    ms.push(1, 2);
    EXPECT_THROW(ms.push(0, 3), std::overflow_error);
}

TEST(Multistack, Pop) {
    Multistack<int> ms(3, 10);
    ms.push(1, 10);
    ms.push(1, 20);
    ms.pop(1);
    EXPECT_EQ(ms.top(1), 10);
    EXPECT_EQ(ms.get_count(), 1);
}

TEST(Multistack, PopEmpty) {
    Multistack<int> ms(3, 10);
    EXPECT_THROW(ms.pop(0), std::underflow_error);
}

TEST(Multistack, PopBadIndex) {
    Multistack<int> ms(3, 10);
    EXPECT_THROW(ms.pop(5), std::out_of_range);
}

TEST(Multistack, Top) {
    Multistack<int> ms(3, 10);
    ms.push(2, 99);
    EXPECT_EQ(ms.top(2), 99);
}

TEST(Multistack, TopEmpty) {
    Multistack<int> ms(3, 10);
    EXPECT_THROW(ms.top(2), std::underflow_error);
}

TEST(Multistack, TopBadIndex) {
    Multistack<int> ms(3, 10);
    EXPECT_THROW(ms.top(3), std::out_of_range);
}

TEST(Multistack, IsEmpty) {
    Multistack<int> ms(2, 6);
    EXPECT_TRUE(ms.isEmpty());
    ms.push(1, 5);
    EXPECT_FALSE(ms.isEmpty());
    ms.pop(1);
    EXPECT_TRUE(ms.isEmpty());
}

TEST(Multistack, IsEmptyStack) {
    Multistack<int> ms(2, 6);
    EXPECT_TRUE(ms.isEmpty(0));
    EXPECT_TRUE(ms.isEmpty(1));
    ms.push(0, 7);
    EXPECT_FALSE(ms.isEmpty(0));
    EXPECT_TRUE(ms.isEmpty(1));
}

TEST(Multistack, IsEmptyBadIndex) {
    Multistack<int> ms(2, 6);
    EXPECT_THROW(ms.isEmpty(2), std::out_of_range);
}

TEST(Multistack, RepackLeft) {
    Multistack<int> ms(3, 14);
    ms.push(0, 3);
    ms.push(0, 4);
    ms.push(2, 4);
    ms.push(2, 9);
    ms.push(2, 8);
    ms.push(2, 4);
    ms.push(2, 5);

    EXPECT_EQ(ms.top(0), 4);
    EXPECT_EQ(ms.top(2), 5);
    EXPECT_EQ(ms.get_count(), 7);
}

TEST(Multistack, RepackRight) {
    Multistack<int> ms(3, 9);
    ms.push(0, 1);
    ms.push(0, 2);
    ms.push(0, 3);
    ms.push(1, 10);
    ms.push(0, 4);

    EXPECT_EQ(ms.top(0), 4);
    EXPECT_EQ(ms.top(1), 10);
    EXPECT_EQ(ms.get_count(), 5);
}

TEST(Multistack, RepackOneSlot) {
    Multistack<int> ms(3, 6);
    ms.push(0, 1);
    ms.push(0, 2);
    ms.push(1, 3);
    ms.push(2, 4);
    ms.push(0, 5);

    EXPECT_EQ(ms.top(0), 5);
    EXPECT_EQ(ms.top(1), 3);
    EXPECT_EQ(ms.top(2), 4);
    EXPECT_EQ(ms.get_count(), 5);
}
