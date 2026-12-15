#include <gtest/gtest.h>

// Flollowing this blog post: 
// Unit testing C code with gtest
// https://notes.eatonphil.com/unit-testing-c-code-with-gtest.html

extern "C" {
#include "boid.h"
}

TEST(BoidTest, InitializesPositionAndRadius) {
    Boid* boid = init_boid(1, -1, 2);
    ASSERT_NE(nullptr, boid);
    EXPECT_FLOAT_EQ(1, boid->position.x);
    EXPECT_FLOAT_EQ(-1, boid->position.y);
    EXPECT_FLOAT_EQ(2, boid->radius);
    EXPECT_FLOAT_EQ(0, boid->neighbours);
    destroy_boid(boid);
}

TEST(BoidTest, UpdatesPositionByVelocity) {
    Boid boid{};
    boid.velocity = {0.5f, -0.5f};
    update_position_boid(&boid);
    EXPECT_FLOAT_EQ(0.5f, boid.position.x);
    EXPECT_FLOAT_EQ(-0.5f, boid.position.y);

    boid.velocity = {-2.5f, 2.5f};
    update_position_boid(&boid);
    EXPECT_FLOAT_EQ(-2, boid.position.x);
    EXPECT_FLOAT_EQ(2, boid.position.y);
}

TEST(BoidTest, CountsNeighbours) {
    Boid boid{};
    for (int i = 1; i <= 3; ++i) {
        update_neighbours_boid(&boid);
        EXPECT_FLOAT_EQ(i, boid.neighbours);
    }
}

TEST(BoidTest, ResetsAveragesAndCount) {
    Boid boid{};
    boid.neighbours = 3;
    boid.pos_avg = {1, 2};
    boid.vel_avg = {3, 4};
    boid.neighbour_avg = {5, 6};
    boid.close_to_others = {7, 8};

    reset_avgs_boid(&boid);

    EXPECT_FLOAT_EQ(0, boid.neighbours);
    for (Vector2 v : {boid.pos_avg, boid.vel_avg, boid.neighbour_avg, boid.close_to_others}) {
        EXPECT_FLOAT_EQ(0, v.x);
        EXPECT_FLOAT_EQ(0, v.y);
    }
}

TEST(BoidTest, AccumulatesSeparation) {
    Boid boid{}, other{};
    other.position = {1, 2};
    compute_separation_boid(&boid, &other);
    EXPECT_FLOAT_EQ(-1, boid.close_to_others.x);
    EXPECT_FLOAT_EQ(-2, boid.close_to_others.y);

    other.position = {-1.5f, -2.5f};
    compute_separation_boid(&boid, &other);
    EXPECT_FLOAT_EQ(0.5f, boid.close_to_others.x);
    EXPECT_FLOAT_EQ(0.5f, boid.close_to_others.y);
}

TEST(BoidTest, AlignmentAveragesVelocities) {
    Boid boid{}, other{};
    for (float i = 1; i <= 5; ++i) {
        other.velocity = {i, i + 1};
        update_neighbours_boid(&boid);
        compute_alignment_boid(&boid, &other);
        EXPECT_FLOAT_EQ((1 + i) / 2, boid.vel_avg.x);
        EXPECT_FLOAT_EQ((3 + i) / 2, boid.vel_avg.y);
    }
}

TEST(BoidTest, CohesionAveragesPositions) {
    Boid boid{}, other{};
    for (float i = 1; i <= 5; ++i) {
        other.position = {i, i + 1};
        update_neighbours_boid(&boid);
        compute_cohesion_boid(&boid, &other);
        EXPECT_FLOAT_EQ((1 + i) / 2, boid.pos_avg.x);
        EXPECT_FLOAT_EQ((3 + i) / 2, boid.pos_avg.y);
    }
}
