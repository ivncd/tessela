#ifndef TSL_TERMINAL_H
#define TSL_TERMINAL_H

#include "tsl/styles.h"

void tsl_start_tui_mode();
void tsl_end_tui_mode();
void tsl_clear_screen();
void tsl_set_cursor_position(int row, int col);

void tsl_set_text_color(tsl_color_t color);
void tsl_set_background_color(tsl_color_t color);
void tsl_reset_colors();

#endif // !TSL_TERMINAL_H
