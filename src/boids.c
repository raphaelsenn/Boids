#include "../include/boids.h"
#include "../include/boid.h"
#include "../include/config.h"
#include <stdio.h>


Boids* init_boids(u32 num_boids, f32 radius) {
    Boids* boids = (Boids*)malloc(sizeof(Boids));
    boids->boids = (Boid*)malloc(num_boids * sizeof(Boid));
    boids->num_boids = num_boids;

    for (u32 b = 0; b < boids->num_boids; b++) {
        f32 x = (f32)((WIDTH / 2)) + UNIFORM_AB(-SPWAN_OFFSET, SPWAN_OFFSET);
        f32 y = (f32)((HEIGHT / 2)) + UNIFORM_AB(-SPWAN_OFFSET, SPWAN_OFFSET);
        init_existing_boid(&boids->boids[b], x, y, radius);
    }
    
    return boids;
}

void destroy_boids(Boids* boids) {
    if (!boids) return; 
    free(boids->boids); 
    free(boids);
}

void update_boids(Boids* boids) {
    if (!boids) return;

    // Reset neighbor stats in O(n)
    for (u32 i = 0; i < boids->num_boids; i++) {
        reset_avgs_boid(&boids->boids[i]);
    }

    // Naive O(n^2) solution :D
    for (u32 i = 0; i < boids->num_boids; i++) {
        Boid* boid = &boids->boids[i];

        for (u32 j = 0; j < boids->num_boids; j++) {
            if (j == i) { continue; }

            Boid* other = &boids->boids[j];

            f32 dx = other->position.x - boid->position.x;
            f32 dy = other->position.y - boid->position.y;
            f32 dist2 = dx * dx + dy * dy;

            if (dist2 <= VISUAL_RANGE * VISUAL_RANGE) {
                handle_boid_logic(boid, other);
            }
        }
    }

    // Update boid
    for (u32 i = 0; i < boids->num_boids; i++) {
        update_boid(&boids->boids[i]);
    }
}
