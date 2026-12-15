#ifndef CONFIG_H_
#define CONFIG_H_

// Boid simulation settings

// This implementation is based on the implemention from this post:
// https://vanhunteradams.com/Pico/Animal_Movement/Boids-algorithm.html

#define WIDTH 512
#define HEIGHT 512

#define NUM_BOIDS 1000          // Number of boids in simulation

#define V_MAX 6.0f              // Maximum velocity of a boid
#define V_MIN 3.0f              // Minimum velocity of a boid

#define SPWAN_OFFSET 100.0f     // Spawn offset around center

#define VISUAL_RANGE 20.0f      // Neighbor detection radius (alignment and cohesion)
#define PROTECTED_RANGE 4.0f    // Short range radius (avoid collision)

// Boid behavior factors

#define AVOID_FACTOR 0.10f      // Strength of separation
#define MATCHING_FACTOR 0.10f   // Strength of alignment    
#define CENTERING_FACTOR 0.0010f// Strength of cohesion
#define TURN_FACTOR 0.2f        // Strength of turning

// Screen boundary margins for boids
// Read more about screen boundary here:
// https://vanhunteradams.com/Pico/Animal_Movement/Boids-algorithm.html#Screen-edges

#define LEFT_MARGIN 80.0f
#define RIGHT_MARGIN 80.0f
#define TOP_MARGIN 80.0f
#define BOTTOM_MARGIN 80.0f

#endif // CONFIG_H_