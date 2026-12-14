#ifndef VECTOR2_H_
#define VECTOR2_H_

#include "./types.h"

typedef struct {
  f32 x, y;
} Vector2;

Vector2 vector2_add(Vector2 v1, Vector2 v2);
Vector2 vector2_sub(Vector2 v1, Vector2 v2);
Vector2 vector2_scale(Vector2 v, f32 scaler);

f32 vector2_length(Vector2 v);

#endif // VECTOR2_H_