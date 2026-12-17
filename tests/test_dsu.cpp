// Copyright 2026 Lebedev Vladislav

#include <gtest/gtest.h>
#include "../lib_dsu/dsu.h"

TEST(DSUTest, InitElements) {
    DSU dsu(3);
    EXPECT_EQ(dsu.find(1), 1);
    EXPECT_EQ(dsu.find(2), 2);
    EXPECT_EQ(dsu.find(3), 3);
}

TEST(DSUTest, ZeroSizeCreate) {
    DSU dsu(0);
    EXPECT_THROW(dsu.find(1), std::out_of_range);
}

TEST(DSUTest, FindZeroThrows) {
    DSU dsu(3);
    EXPECT_THROW(dsu.find(0), std::out_of_range);
}

TEST(DSUTest, FindTooBigThrows) {
    DSU dsu(3);
    EXPECT_THROW(dsu.find(4), std::out_of_range);
}

TEST(DSUTest, UniteZeroFirstThrows) {
    DSU dsu(3);
    EXPECT_THROW(dsu.unite(0, 2), std::out_of_range);
}

TEST(DSUTest, UniteZeroSecondThrows) {
    DSU dsu(3);
    EXPECT_THROW(dsu.unite(1, 0), std::out_of_range);
}

TEST(DSUTest, UniteTooBigFirstThrows) {
    DSU dsu(3);
    EXPECT_THROW(dsu.unite(4, 2), std::out_of_range);
}

TEST(DSUTest, UniteTooBigSecondThrows) {
    DSU dsu(3);
    EXPECT_THROW(dsu.unite(1, 4), std::out_of_range);
}

TEST(DSUTest, UniteTwoElements) {
    DSU dsu(3);
    dsu.unite(1, 2);
    EXPECT_EQ(dsu.find(1), dsu.find(2));
}

TEST(DSUTest, UniteDoesNotTouchOthers) {
    DSU dsu(3);
    dsu.unite(1, 2);
    EXPECT_NE(dsu.find(1), dsu.find(3));
}

TEST(DSUTest, UniteSameElement) {
    DSU dsu(3);
    dsu.unite(2, 2);
    EXPECT_EQ(dsu.find(2), 2);
}

TEST(DSUTest, UniteAlreadyUnited) {
    DSU dsu(3);
    dsu.unite(1, 2);
    size_t root_before = dsu.find(1);
    dsu.unite(1, 2);
    EXPECT_EQ(dsu.find(1), root_before);
}

TEST(DSUTest, UniteChain) {
    DSU dsu(4);
    dsu.unite(1, 2);
    dsu.unite(2, 3);
    dsu.unite(3, 4);
    EXPECT_EQ(dsu.find(1), dsu.find(4));
}

TEST(DSUTest, UniteTwoGroups) {
    DSU dsu(4);
    dsu.unite(1, 2);
    dsu.unite(3, 4);
    dsu.unite(2, 4);
    EXPECT_EQ(dsu.find(1), dsu.find(3));
}

TEST(DSUTest, UniteDifferentRanks) {
    DSU dsu(4);
    dsu.unite(1, 2);
    dsu.unite(3, 1);
    EXPECT_EQ(dsu.find(3), dsu.find(1));
}
