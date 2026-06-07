#include <gtest/gtest.h>

#include "dijkstras.h"
#include "ladder.h"

// LADDER

TEST(Ladder, EditDistanceWithin) {
    EXPECT_TRUE(edit_distance_within("apple", "apple", 1));
    EXPECT_TRUE(edit_distance_within("apple", "appl", 1));
    EXPECT_FALSE(edit_distance_within("apple", "app", 1));
    EXPECT_FALSE(edit_distance_within("apple", "zoom", 1));
}

TEST(Ladder, IsAdjacent) {
    EXPECT_TRUE(is_adjacent("apple", "apple"));
    EXPECT_TRUE(is_adjacent("apple", "appl"));
    EXPECT_FALSE(is_adjacent("apple", "app"));
}

// DIJKSTRAS