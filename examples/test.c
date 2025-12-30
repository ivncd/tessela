#include "tsl/tessela.h"

int main() {
  tsl_init();

  // Create styles
  tsl_style_t *style = tsl_create_style(
      tsl_color_from_hex("#000099"), tsl_color_from_hex("#FFFFFF"),
      TEXT_BOLD | TEXT_UNDERLINE, tsl_color_from_hex("#FF0000"), BORDER_ALL,
      CENTER_ALIGN, MIDDLE_ALIGN);

  tsl_style_t *style2 = tsl_create_style(
      tsl_color_from_hex("#009900"), tsl_color_from_hex("#000000"), TEXT_NONE,
      tsl_color_from_hex("#00FF00"), BORDER_TOP | BORDER_BOTTOM, CENTER_ALIGN,
      TOP_ALIGN);

  tsl_style_t *style3 = tsl_create_style(
      tsl_color_from_hex("#999900"), tsl_color_from_hex("#000000"), TEXT_NONE,
      tsl_color_from_hex("#FFFF00"), BORDER_NONE, RIGHT_ALIGN, BOTTOM_ALIGN);

  // Create boxes
  tsl_box_t *window = tsl_create_window(10, 2, 64, 24, style);
  tsl_box_t *child_box = tsl_add_box(window, 1, 1, window->width - 2,
                                     (window->height - 3) / 2, style2);

  tsl_set_box_text(child_box, "Hello, Tessela!");
  tsl_add_box(window, 1, window->height / 2, window->width - 2,
              (window->height - 2) / 2, style3);

  tsl_draw_box(window); // Temporary draw once (no event loop yet)
  tsl_loop();
}
