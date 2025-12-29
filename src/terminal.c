#include "tsl/terminal.h"
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

static struct termios original_termios;

void tsl_start_tui_mode() {
  // Enable Raw Mode
  tcgetattr(STDIN_FILENO, &original_termios);
  struct termios raw = original_termios;
  raw.c_lflag &= ~(ECHO | ICANON);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

  printf("\033[?1049h"); // Enable alternate screen buffer
  printf("\033[?25l");   // Hide cursor
  printf("\033[H");      // Home cursor
  fflush(stdout);
}

void tsl_end_tui_mode() {
  printf("\033[?25h");   // Show cursor
  printf("\033[?1049l"); // Disable alternate screen buffer
  fflush(stdout);

  // Restore original terminal settings
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
}

void tsl_clear_screen() {
  printf("\033[2J"); // Clear screen
  printf("\033[H");  // Home cursor
}

void tsl_set_cursor_position(int row, int col) {
  printf("\033[%d;%dH", row + 1, col + 1); // ANSI uses 1-based indexing
}

void tsl_set_text_color(tsl_color_t color) {
  printf("\033[38;2;%d;%d;%dm", (unsigned char)color.r, (unsigned char)color.g,
         (unsigned char)color.b);
}

void tsl_set_background_color(tsl_color_t color) {
  printf("\033[48;2;%d;%d;%dm", (unsigned char)color.r, (unsigned char)color.g,
         (unsigned char)color.b);
}

void tsl_reset_colors() { printf("\033[0m"); }
