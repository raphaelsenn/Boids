#include "../include/terminal.h"
#include "../include/game.h"

int main() {
  // Initalize the terminal using ncurses 
  init_terminal();
  
  // Initalize the game
  Game* game = init_game();

  // Main game loop
  while (game->is_running) {
    game_apply_command(game, terminal_read_command()); 
    if (!game->is_paused) {
      game_update(game);
    }
    terminal_draw_game(game);
  }

  // Clean up
  destroy_terminal();
  destroy_game(game);
  return 0;
}
