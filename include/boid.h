#ifndef BOID_H_
#define BOID_H_

#include "./vector2.h"
#include "./types.h"

#include <stdlib.h>
#include <stdbool.h>

// Samples of a uniform distribution over x ~ U[0, 1]
// https://en.wikipedia.org/wiki/Continuous_uniform_distribution
#define UNIFORM() (f32)rand() / (f32)RAND_MAX

// Samples of a uniform distribution over x ~ U[a, b], where a < b
// https://en.wikipedia.org/wiki/Continuous_uniform_distribution
#define UNIFORM_AB(a, b) UNIFORM() * (f32)(b - a) + (f32)a

// Simple struct describing a single boid.
typedef struct {
    Vector2 position;
    Vector2 velocity;
    f32 neighbours;

    Vector2 close_to_others;
    Vector2 pos_avg, vel_avg, neighbour_avg;
} Boid;

// "Constructor" and "destructor"
Boid init_boid(f32 x, f32 y);
void destroy_boid(Boid* boid);

// The entire boid update logic is based on this blog post:
// https://vanhunteradams.com/Pico/Animal_Movement/Boids-algorithm.html
void update_boid(Boid* boid);
void update_position_boid(Boid* boid);
void update_neighbours_boid(Boid* boid);
void update_separation_boid(Boid* boid, f32 avoid_factor);
void update_alignment_boid(Boid* boid, f32 matching_factor);
void update_cohesion_boid(Boid* boid, f32 centering_factor);

void reset_avgs_boid(Boid* boid);
void handle_wall_boid(Boid* boid, f32 turn_factor);
void handle_minmax_speed(Boid* boid);
void handle_boid_logic(Boid* boid, Boid* other);

void compute_separation_boid(Boid* boid, Boid* other);
void compute_alignment_boid(Boid* boid, Boid* other);
void compute_cohesion_boid(Boid* boid, Boid* other);

typedef struct {
    bool is_visual_length;
    bool is_visual_length_squarred;
    bool is_protected_length;
} BoolStruct;

BoolStruct check_lengths(Boid* boid, Boid* other);

#endif // BOID_H_