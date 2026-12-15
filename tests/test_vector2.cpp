#include <gtest/gtest.h>

// Flollowing this blog post: 
// Unit testing C code with gtest
// https://notes.eatonphil.com/unit-testing-c-code-with-gtest.html

extern "C" {
#include "vector2.h"
}

TEST(Vector2Test, AddsComponents) {
    Vector2 result = vector2_add({1, -2}, {3, 5});
    EXPECT_FLOAT_EQ(4, result.x);
    EXPECT_FLOAT_EQ(3, result.y);
}

TEST(Vector2Test, SubtractsComponents) {
    Vector2 result = vector2_sub({1, -2}, {3, 5});
    EXPECT_FLOAT_EQ(-2, result.x);
    EXPECT_FLOAT_EQ(-7, result.y);
}

TEST(Vector2Test, ScalesBothComponents) {
    Vector2 result = vector2_scale({4, -6}, -0.5f);
    EXPECT_FLOAT_EQ(-2, result.x);
    EXPECT_FLOAT_EQ(3, result.y);
}

TEST(Vector2Test, ComputesLength) {
    EXPECT_FLOAT_EQ(5, vector2_length({-3, 4}));
    EXPECT_FLOAT_EQ(0, vector2_length({0, 0}));
}
