#ifndef GAME_H_
#define GAME_H_

#include "./boids.h"
#include <stdbool.h>

typedef enum {
  CMD_NONE = 0,
  CMD_QUIT,
  CMD_TOGGLE_PAUSE,
  CMD_RANDOMIZE,
  CMD_CLEAR,
  CMD_RESET,
  CMD_INCREASE_SPEED,
  CMD_DECREASE_SPEED,
} Command;

typedef struct {
  Boids* boids;
  bool is_paused;
  bool is_running;
} Game;

Game* init_game();
void destroy_game(Game* game);
void reset_game(Game* game);

void game_apply_command(Game* game, Command cmd);
void game_update(Game* game);

#endif // GAME_H_