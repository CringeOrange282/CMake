// Copyright 2026 Lebedev Vladislav

#include <gtest/gtest.h>
#include "../lib_linked_list/linked_list.h"

TEST(ListTest, InitialState) {
    List<int> list;
    EXPECT_TRUE(list.is_empty());
    EXPECT_EQ(list.size(), 0);
    EXPECT_EQ(list.front(), nullptr);
    EXPECT_EQ(list.back(), nullptr);
}

TEST(ListTest, PushFrontAndBack) {
    List<int> list;
    list.push_front(10);
    EXPECT_FALSE(list.is_empty());
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.front()->data_, 10);
    EXPECT_EQ(list.back()->data_, 10);

    list.push_back(20);
    list.push_front(5);
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front()->data_, 5);
    EXPECT_EQ(list.back()->data_, 20);
}

TEST(ListTest, InsertByPosition) {
    List<int> list;
    list.insert(10, size_t(0));
    list.insert(30, 1);
    list.insert(20, 1);

    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front()->data_, 10);
    EXPECT_EQ(list.front()->next_->data_, 20);
    EXPECT_EQ(list.back()->data_, 30);

    EXPECT_THROW(list.insert(99, 5), std::out_of_range);
}

TEST(ListTest, InsertAfterNode) {
    List<int> list;
    list.push_back(10);
    list.push_back(30);

    Node<int>* first = list.front();
    list.insert(20, first);
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(first->next_->data_, 20);

    Node<int>* last = list.back();
    list.insert(40, last);
    EXPECT_EQ(list.size(), 4);
    EXPECT_EQ(list.back()->data_, 40);
}

TEST(ListTest, EraseAndPop) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    Node<int> mid = list.erase(1);
    EXPECT_EQ(mid.data_, 20);
    EXPECT_EQ(list.size(), 2);

    Node<int> first = list.erase(0);
    EXPECT_EQ(first.data_, 10);
    EXPECT_EQ(list.front()->data_, 30);

    Node<int> last = list.erase(0);
    EXPECT_EQ(last.data_, 30);
    EXPECT_TRUE(list.is_empty());

    EXPECT_THROW(list.erase(0), std::out_of_range);
}

TEST(ListTest, Find) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    Node<int>* found = list.find(20);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->data_, 20);

    EXPECT_EQ(list.find(999), nullptr);
}

TEST(ListIterTest, Deref) {
    List<int> list;
    list.push_back(10);

    auto it = list.begin();
    EXPECT_EQ(*it, 10);
    *it = 50;
    EXPECT_EQ(list.front()->data_, 50);
}

TEST(ListIterTest, PrefixInc) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it = list.begin();
    auto& ref = ++it;
    EXPECT_EQ(*it, 20);
    EXPECT_EQ(&ref, &it);
}

TEST(ListIterTest, PostfixInc) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it = list.begin();
    auto old = it++;
    EXPECT_EQ(*old, 10);
    EXPECT_EQ(*it, 20);
}

TEST(ListIterTest, Plus) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    auto it = list.begin();
    EXPECT_EQ(*(it + 2), 30);
    it += 2;
    EXPECT_EQ(*it, 30);
}

TEST(ListIterTest, CompareAndAssign) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it1 = list.begin();
    auto it2 = list.begin() + 1;
    EXPECT_NE(it1, it2);

    it2 = it1;
    EXPECT_EQ(it1, it2);
    EXPECT_EQ(list.end(), List<int>::Iterator(nullptr));
}

