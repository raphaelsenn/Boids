#include "../include/boid.h"
#include "../include/vector2.h"
#include "../include/config.h"
#include <math.h>

Boid* init_boid(f32 x, f32 y, f32 radius) {
  Boid* boid = (Boid*)malloc(sizeof(Boid));
  init_existing_boid(boid, x, y, radius);
  return boid;
}

void init_existing_boid(Boid* boid, f32 x, f32 y, f32 radius) {
  if (!boid) return;

  f32 angle = UNIFORM_AB(0, 2 * (f32)M_PI);
  f32 speed = UNIFORM_AB(V_MIN, V_MAX);
  boid->position = (Vector2){x, y};
  boid->velocity = (Vector2){cosf(angle) * speed, sinf(angle) * speed};
  boid->radius = radius;
  reset_avgs_boid(boid);
}

void destroy_boid(Boid* boid) {
    if (!boid) return; 
    free(boid);
}

void update_boid(Boid* boid) {
    if (!boid) return; 
    update_separation_boid(boid, AVOID_FACTOR);
    update_alignment_boid(boid, MATCHING_FACTOR);
    update_cohesion_boid(boid, CENTERING_FACTOR);
    handle_wall_boid(boid, TURN_FACTOR);
    handle_minmax_speed(boid);
    update_position_boid(boid);    
}

void update_position_boid(Boid* boid) {
    boid->position = vector2_add(boid->position, boid->velocity); 
}

void update_neighbours_boid(Boid* boid) {
    boid->neighbours += 1.0f;
}

void update_separation_boid(Boid* boid, f32 avoid_factor) {
    // Based on this implementation:
    // https://vanhunteradams.com/Pico/Animal_Movement/Boids-algorithm.html#Separation 
    if (boid->neighbours <= 0.0f) return;
    Vector2 dV = vector2_scale(boid->close_to_others, avoid_factor); 
    boid->velocity = vector2_add(boid->velocity, dV);
}

void update_alignment_boid(Boid* boid, f32 matching_factor) {
    // Based on this implementation:
    // https://vanhunteradams.com/Pico/Animal_Movement/Boids-algorithm.html#Alignment
    if (boid->neighbours <= 0.0f) return; 
    Vector2 dV = vector2_sub(boid->vel_avg, boid->velocity);
    dV = vector2_scale(dV, matching_factor);
    boid->velocity = vector2_add(boid->velocity, dV);
}

void update_cohesion_boid(Boid* boid, f32 centering_factor) {
    // Based on this implementation:
    // https://vanhunteradams.com/Pico/Animal_Movement/Boids-algorithm.html#Cohesion
    if (boid->neighbours <= 0.0f) return; 
    Vector2 dP = vector2_sub(boid->pos_avg, boid->position);
    dP = vector2_scale(dP, centering_factor);
    boid->velocity = vector2_add(boid->velocity, dP);
}

void reset_avgs_boid(Boid* boid) {
    boid->neighbours = 0.0f; 
    boid->pos_avg = (Vector2){0.0f, 0.0f};
    boid->vel_avg = (Vector2){0.0f, 0.0f};
    boid->neighbour_avg = (Vector2){0.0f, 0.0f};
    boid->close_to_others = (Vector2){0.0f, 0.0f};
}

void handle_wall_boid(Boid* boid, f32 turn_factor) {
    f32 x = boid->position.x;    
    f32 y = boid->position.y;    

    if (x > WIDTH - LEFT_MARGIN) {
        boid->velocity.x -= turn_factor;
    } 
    if (x < RIGHT_MARGIN) {
        boid->velocity.x += turn_factor;
    } 
    if (y > HEIGHT - BOTTOM_MARGIN) {
        boid->velocity.y -= turn_factor;
    } 
    if (y < TOP_MARGIN) {
        boid->velocity.y += turn_factor;
    } 
}

void handle_minmax_speed(Boid* boid) {
    f32 speed = vector2_length(boid->velocity);

    if (speed > V_MAX) {
        boid->velocity.x = (boid->velocity.x / speed) * V_MAX;
        boid->velocity.y = (boid->velocity.y / speed) * V_MAX;
    } else if (speed < V_MIN) {
        boid->velocity.x = (boid->velocity.x / speed) * V_MIN;
        boid->velocity.y = (boid->velocity.y / speed) * V_MIN;
    }
}

void compute_separation_boid(Boid* boid, Boid* other) {
    Vector2 dP = vector2_sub(boid->position, other->position);
    boid->close_to_others = vector2_add(boid->close_to_others, dP);
}

void compute_alignment_boid(Boid* boid, Boid* other) {
    // Compute velAvg using running mean
    Vector2 diff = vector2_sub(other->velocity, boid->vel_avg);
    diff = vector2_scale(diff, 1.0f / boid->neighbours);
    boid->vel_avg = vector2_add(boid->vel_avg, diff); 
}

void compute_cohesion_boid(Boid* boid, Boid* other) {
    // Compute posAvg using running mean
    Vector2 diff = vector2_sub(other->position, boid->pos_avg);
    diff = vector2_scale(diff, 1.0f / boid->neighbours);
    boid->pos_avg = vector2_add(boid->pos_avg, diff); 
}

BoolStruct check_lengths(Boid* boid, Boid* other) {
    f32 dx = boid->position.x - other->position.x;
    f32 dy = boid->position.y - other->position.y;
    f32 squarred = dx*dx + dy*dy; 
 
    BoolStruct bs = {
        fabs(dx) < VISUAL_RANGE && fabs(dy) < VISUAL_RANGE,
        squarred < VISUAL_RANGE * VISUAL_RANGE,
        squarred < PROTECTED_RANGE * PROTECTED_RANGE
    };
    return bs;    
}

void handle_boid_logic(Boid* boid, Boid* other) {
    BoolStruct bs = check_lengths(boid, other); 
    if (bs.is_visual_length) {
        if (bs.is_protected_length) { 
            compute_separation_boid(boid, other);
        } else if (bs.is_visual_length_squarred) {
            update_neighbours_boid(boid);
            compute_alignment_boid(boid, other);
            compute_cohesion_boid(boid, other);
        }
    }
}