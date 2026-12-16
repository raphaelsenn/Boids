#include "../include/terminal.h"
#include "../include/game.h"
#include <time.h>
#include <unistd.h>

#define MAX_FPS 60.0
#define ONE_SECOND_MS 1000.0

// Returns a monotonic timestamp in milliseconds
double get_current_time_ms() {
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  return now.tv_sec * ONE_SECOND_MS + now.tv_nsec / 1e6;
}

int main() {
  // Initalize the terminal using ncurses 
  init_terminal();
  
  // Initalize the game
  Game* game = init_game();

  // Game loop control following this nice blog post:
  // https://gameprogrammingpatterns.com/game-loop.html
  double previous = get_current_time_ms();
  double lag = 0.0; 
  while (game->is_running) {
    double current = get_current_time_ms();
    double elapsed = current - previous; 
    previous = current;
    lag += elapsed; 
    
    // Handle user input decoupled from simulation speed
    Command user_input = terminal_read_command();
    game_apply_command(game, user_input);    

    double ms_per_update = ONE_SECOND_MS / MAX_FPS;
    while ((lag >= ms_per_update) && (!game->is_paused)) {
      game_update(game);
      lag -= ms_per_update;
    } 
    terminal_draw_game(game);
  }

  // Clean up
  destroy_terminal();
  destroy_game(game);
  return 0;
}
