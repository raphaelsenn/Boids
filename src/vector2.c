#include <math.h>
#include "../include/vector2.h"

Vector2 vector2_add(Vector2 v1, Vector2 v2) {
  return (Vector2){v1.x + v2.x, v1.y + v2.y};
}

Vector2 vector2_sub(Vector2 v1, Vector2 v2) {
  return (Vector2){v1.x - v2.x, v1.y - v2.y};
}

Vector2 vector2_scale(Vector2 v, f32 scaler) {
  return (Vector2){scaler * v.x, scaler * v.y};
}

f32 vector2_length(Vector2 v) {
  return sqrtf(v.x * v.x + v.y * v.y);
}