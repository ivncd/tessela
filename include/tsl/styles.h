#ifndef TSL_STYLES
#define TSL_STYLES

#include <stdint.h>

/* --- Structs & Enums --- */
typedef struct {
  char r, g, b;
} tsl_color_t;

typedef enum { LEFT_ALIGN, CENTER_ALIGN, RIGHT_ALIGN } horizontal_alignment_t;
typedef enum { TOP_ALIGN, MIDDLE_ALIGN, BOTTOM_ALIGN } vertical_alignment_t;

// Flags
typedef enum {
  TEXT_NONE = 0,
  TEXT_BOLD = 1 << 0,
  TEXT_ITALIC = 1 << 1,
  TEXT_UNDERLINE = 1 << 2,
  TEXT_INVERSE = 1 << 3,
  TEXT_STRIKETHROUGH = 1 << 4
} text_flags_t;

typedef enum {
  BORDER_NONE = 0,
  BORDER_TOP = 1 << 0,
  BORDER_RIGHT = 1 << 1,
  BORDER_BOTTOM = 1 << 2,
  BORDER_LEFT = 1 << 3,
  BORDER_ALL = BORDER_TOP | BORDER_RIGHT | BORDER_BOTTOM | BORDER_LEFT
} border_flags_t;
// ---

typedef struct {
  int refcount;
  tsl_color_t bg_color;
  tsl_color_t fg_color;
  uint32_t text_flags;
  tsl_color_t bd_color;
  uint32_t bd_flags;
  horizontal_alignment_t h_align;
  vertical_alignment_t v_align;
} tsl_style_t;

/* ---------------------- */

/* --- Functions --- */
// Color functions
tsl_color_t tsl_color_from_rgb(char r, char g, char b);
tsl_color_t tsl_color_from_hex(char *hex_string);

// Manage styles
tsl_style_t *tsl_create_style(tsl_color_t bg_color, tsl_color_t fg_color,
                              uint32_t text_flags, tsl_color_t bd_color,
                              uint32_t bd_flags, horizontal_alignment_t h_align,
                              vertical_alignment_t v_align);

int tsl_destroy_style(tsl_style_t *style);

#endif // !TSL_STYLES
