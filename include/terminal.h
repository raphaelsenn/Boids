#ifndef TERMINAL_H_
#define TERMINAL_H_

#include "./game.h"

// This terminal manager is based on my game of life terminal manager:
// https://github.com/raphaelsenn/GameOfLife

// Start ncurses and initalizes some colors.
void init_terminal();

// Closes ncurses.
void destroy_terminal();

// Drawing onto the terminal.
void terminal_draw_pixel(int row, int col, int color);
void terminal_draw_text(int row, int col, int color, const char* text);
void terminal_draw_game_stats(Game* game);
void terminal_draw_game(Game* game);

// Reading keyboard input.
Command terminal_read_command();

// Some getters
int terminal_rows();
int terminal_cols();

#endif // TERMINAL_H_