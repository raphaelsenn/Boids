#include "../include/game.h"
#include "../include/boids.h"
#include "../include/config.h"
#include <unistd.h>

Game* init_game(int rows, int cols) {
  Game* game = (Game*)malloc(sizeof(Game));
  game->boids = init_boids(NUM_BOIDS, 1.0f);
  game->is_paused=true;
  game->is_running=true; 
  return game;
}

void destroy_game(Game* game)  {
  destroy_boids(game->boids);
  free(game);
}

void reset_game(Game* game) {
  game->is_paused=true;
  game->is_running=true; 
}

void game_apply_command(Game* game, Command cmd) {
  switch(cmd) {
    case CMD_QUIT:
      game->is_running=false;
      break;
    case CMD_TOGGLE_PAUSE:
      game->is_paused = !(game->is_paused); 
      break;
    case CMD_INCREASE_SPEED: 
      break;
    case CMD_DECREASE_SPEED: 
      break;
    default:
      break;
  }
}

void game_update(Game* game) {
  update_boids(game->boids);
  float sleep_time = 100000.0f;
  usleep(sleep_time);
}
