#include "tsl/styles.h"
#include <stdlib.h>
#include <string.h>

tsl_color_t tsl_color_from_rgb(char r, char g, char b) {
  tsl_color_t color;
  color.r = r;
  color.g = g;
  color.b = b;

  return color;
}
tsl_color_t tsl_color_from_hex(char *hex_string) {
  tsl_color_t color = {0, 0, 0};

  if (hex_string[0] == '#')
    hex_string++;

  if (strlen(hex_string) != 6)
    return color;

  char r_str[3] = {hex_string[0], hex_string[1], '\0'};
  char g_str[3] = {hex_string[2], hex_string[3], '\0'};
  char b_str[3] = {hex_string[4], hex_string[5], '\0'};

  color.r = (char)strtol(r_str, NULL, 16);
  color.g = (char)strtol(g_str, NULL, 16);
  color.b = (char)strtol(b_str, NULL, 16);

  return color;
}

tsl_style_t *tsl_create_style(tsl_color_t bg_color, tsl_color_t fg_color,
                              uint32_t text_flags, tsl_color_t bd_color,
                              uint32_t bd_flags, horizontal_alignment_t h_align,
                              vertical_alignment_t v_align) {
  tsl_style_t *style = (tsl_style_t *)malloc(sizeof(tsl_style_t));
  if (!style)
    return NULL;

  *style = (tsl_style_t){
      .refcount = 1,
      .bg_color = bg_color,
      .fg_color = fg_color,
      .text_flags = text_flags,
      .bd_color = bd_color,
      .bd_flags = bd_flags,
      .h_align = h_align,
      .v_align = v_align,
  };

  return style;
}
