// Copyright 2026 Lebedev Vladislav

#include <gtest/gtest.h>
#include "../lib_double_linked_list/double_linked_list.h"

TEST(DListTest, DefaultEmpty) {
    DList<int> list;
    EXPECT_TRUE(list.is_empty());
    EXPECT_EQ(list.size(), 0);
    EXPECT_EQ(list.front(), nullptr);
    EXPECT_EQ(list.back(), nullptr);
}

TEST(DListTest, PushFront) {
    DList<int> list;
    list.push_front(20);
    list.push_front(10);

    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.front()->data_, 10);
    EXPECT_EQ(list.front()->prev_, nullptr);
    EXPECT_EQ(list.front()->next_->data_, 20);
    EXPECT_EQ(list.back()->prev_->data_, 10);
}

TEST(DListTest, PushBack) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.back()->data_, 20);
    EXPECT_EQ(list.back()->next_, nullptr);
    EXPECT_EQ(list.back()->prev_->data_, 10);
    EXPECT_EQ(list.front()->next_->data_, 20);
}

TEST(DListTest, PopFront) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    DNode<int> popped = list.pop_front();
    EXPECT_EQ(popped.data_, 10);
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.front()->data_, 20);
    EXPECT_EQ(list.front()->prev_, nullptr);
}

TEST(DListTest, PopFrontEmpty) {
    DList<int> list;
    EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(DListTest, PopBack) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    DNode<int> popped = list.pop_back();
    EXPECT_EQ(popped.data_, 20);
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.back()->data_, 10);
    EXPECT_EQ(list.back()->next_, nullptr);
}

TEST(DListTest, PopBackEmpty) {
    DList<int> list;
    EXPECT_THROW(list.pop_back(), std::out_of_range);
}

TEST(DListTest, InsertPos) {
    DList<int> list;
    list.push_back(10);
    list.push_back(30);

    DNode<int>* inserted = list.insert(20, 1);
    EXPECT_EQ(inserted->data_, 20);
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(inserted->prev_->data_, 10);
    EXPECT_EQ(inserted->next_->data_, 30);
    EXPECT_EQ(list.front()->next_, inserted);
    EXPECT_EQ(list.back()->prev_, inserted);
}

TEST(DListTest, InsertPosOutOfRange) {
    DList<int> list;
    EXPECT_THROW(list.insert(10, 1), std::out_of_range);
}

TEST(DListTest, InsertAfterNode) {
    DList<int> list;
    list.push_back(10);
    list.push_back(30);

    list.insert(20, list.front());
    DNode<int>* mid = list.front()->next_;
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(mid->data_, 20);
    EXPECT_EQ(mid->prev_, list.front());
    EXPECT_EQ(mid->next_, list.back());
    EXPECT_EQ(list.back()->prev_, mid);
}

TEST(DListTest, Erase) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    DNode<int> erased = list.erase(1);
    EXPECT_EQ(erased.data_, 20);
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.front()->next_, list.back());
    EXPECT_EQ(list.back()->prev_, list.front());
}

TEST(DListTest, EraseOutOfRange) {
    DList<int> list;
    EXPECT_THROW(list.erase(0), std::out_of_range);
}

TEST(DListTest, Find) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    DNode<int>* found = list.find(20);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->data_, 20);
    EXPECT_EQ(list.find(99), nullptr);
}

TEST(DListIterTest, Deref) {
    DList<int> list;
    list.push_back(10);

    auto it = list.begin();
    EXPECT_EQ(*it, 10);
    *it = 50;
    EXPECT_EQ(list.front()->data_, 50);
}

TEST(DListIterTest, PrefixInc) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it = list.begin();
    auto& ref = ++it;
    EXPECT_EQ(*it, 20);
    EXPECT_EQ(&ref, &it);
}

TEST(DListIterTest, PostfixInc) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it = list.begin();
    auto old = it++;
    EXPECT_EQ(*old, 10);
    EXPECT_EQ(*it, 20);
}

TEST(DListIterTest, PrefixDec) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    DList<int>::Iterator it(list.back());
    auto& ref = --it;
    EXPECT_EQ(*it, 10);
    EXPECT_EQ(&ref, &it);
}

TEST(DListIterTest, PostfixDec) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    DList<int>::Iterator it(list.back());
    auto old = it--;
    EXPECT_EQ(*old, 20);
    EXPECT_EQ(*it, 10);
}

TEST(DListIterTest, Plus) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    auto it = list.begin();
    EXPECT_EQ(*(it + 2), 30);
    it += 2;
    EXPECT_EQ(*it, 30);
}

TEST(DListIterTest, Minus) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    DList<int>::Iterator it(list.back());
    EXPECT_EQ(*(it - 2), 10);
    it -= 2;
    EXPECT_EQ(*it, 10);
}

TEST(DListIterTest, CompareAndAssign) {
    DList<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it1 = list.begin();
    auto it2 = list.begin() + 1;
    EXPECT_NE(it1, it2);

    it2 = it1;
    EXPECT_EQ(it1, it2);
    EXPECT_EQ(list.end(), DList<int>::Iterator(nullptr));
}
