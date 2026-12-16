#include "../include/terminal.h"
#include "../include/config.h"
#include <ncurses.h>
#include <math.h>

void init_terminal() {
  // Starting ncurses
  // Read more here:
  // https://openbookproject.net/thinkcs/cpp/resources/ncurses_cheatsheet.html
  initscr();
  curs_set(false);
  noecho();
  nodelay(stdscr, true);
  keypad(stdscr, true);
  
  // Initialize colors
  // Read more about colors here:
  // https://www.linuxjournal.com/content/about-ncurses-colors-0
  start_color();
  init_pair(1, COLOR_BLACK, COLOR_BLACK);
  init_pair(2, COLOR_WHITE, COLOR_BLACK);
  init_pair(3, COLOR_GREEN, COLOR_BLACK);

  // Set background
  bkgdset('.' | COLOR_PAIR(1));
}

void destroy_terminal() {
  // Closing ncurses
  endwin();
}

void terminal_draw_pixel(int row, int col, int color) {
  attron(COLOR_PAIR(color)); 
  mvprintw(row, 2 * col, "*");
  attroff(COLOR_PAIR(color)); 
}

void terminal_draw_text(int row, int col, int color, const char* text) {
  attron(COLOR_PAIR(color));
  mvprintw(row, col, "%s", text);
  attroff(COLOR_PAIR(color));
}

void terminal_draw_char(int row, int col, int color, char symbol) {
  attron(COLOR_PAIR(color));
  mvaddch(row, col, symbol);
  attroff(COLOR_PAIR(color));
}

void terminal_draw_game(Game* game) {
  erase();
  for (u64 i = 0; i < game->boids->num_boids; i++) {
    Boid* boid = &game->boids->boids[i];
    int row = boid->position.y * terminal_rows() / HEIGHT;
    int col = boid->position.x * terminal_cols() / WIDTH;

    char symbol;
    if (fabsf(boid->velocity.x) > fabsf(boid->velocity.y)) {
      symbol = boid->velocity.x > 0 ? '>' : '<';
    } else {
      symbol = boid->velocity.y > 0 ? 'v' : '^';
    }
    terminal_draw_char(row, 2 * col, 2, symbol); 
  }
  refresh();
}

Command terminal_read_command() {
  Command cmd;
  switch (getch()) {                            // ASCII mappings
    case 27: cmd = CMD_QUIT; break;             // 'ESC' 
    case 32: cmd = CMD_TOGGLE_PAUSE; break;     // 'SPACE'
    case 100: cmd = CMD_DECREASE_SPEED; break;  // 'd'
    case 105: cmd = CMD_INCREASE_SPEED; break;  // 'i'
    case 113: cmd = CMD_QUIT; break;            // 'q'
    default: cmd = CMD_NONE; break;
  }
  return cmd;
}

int terminal_rows() {
  return LINES;
}

int terminal_cols() {
  return COLS / 2;
}
