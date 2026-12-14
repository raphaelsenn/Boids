#ifndef BOIDS_H_
#define BOIDS_H_

#include "./types.h"
#include "./boid.h"

// Handle a bunch of boids
typedef struct {
    u32 num_boids;  
    Boid* boids;
} Boids;

Boids* init_boids(u32 num_boids, f32 radius);
void destroy_boids(Boids* boids);

void update_boids(Boids* boids);

#endif // BOIDS_H_