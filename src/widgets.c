#include "tsl/widgets.h"
#include "tsl/terminal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

tsl_box_list_t windows = {NULL, NULL};
const char *tsl_border_chars[6] = {"─", "│", "┌", "┐", "┘", "└"};

/* --- Internal Functions --- */
int _tsl_add_box(tsl_box_t *box, tsl_box_list_t *list) {
  if (!list->head) {
    list->head = box;
    list->tail = box;
  } else {
    list->tail->next = box;
    box->prev = list->tail;
    list->tail = box;
  }

  return 0;
}

int _tsl_get_border_char(tsl_box_t *box, int row, int col, int borders[4],
                         int corners[4]) {
  // Top border
  if (row == 0 && borders[0]) {
    if (col == 0 && corners[0]) {
      return 2;
    } else if (col == box->width - 1 && corners[1]) {
      return 3;
    }

    return 0;
  }

  // Bottom border
  if (row == box->height - 1 && borders[2]) {
    if (col == 0 && corners[3]) {
      return 5;
    } else if (col == box->width - 1 && corners[2]) {
      return 4;
    }

    return 0;
  }

  //  Left and Right borders
  if ((col == 0 && borders[3]) || (col == box->width - 1 && borders[1])) {
    return 1;
  }

  return -1;
}
/* ---------------------------- */

/* --- External Functions --- */
tsl_box_t *tsl_create_window(int x, int y, int width, int height,
                             tsl_style_t *style) {
  tsl_box_t *window = (tsl_box_t *)malloc(sizeof(tsl_box_t));
  if (!window)
    return NULL;

  *window = (tsl_box_t){
      .x = x,
      .y = y,
      .absx = x,
      .absy = y,
      .width = width,
      .height = height,
      .text = NULL,
      .style = style,
      .events = {0},

      .parent = NULL,
      .prev = windows.tail,
      .next = NULL,

      .children = {NULL, NULL},
  };

  _tsl_add_box(window, &windows);

  return window;
}

tsl_box_t *tsl_add_box(tsl_box_t *parent, int x, int y, int width, int height,
                       tsl_style_t *style) {

  tsl_box_t *box = (tsl_box_t *)malloc(sizeof(tsl_box_t));
  if (!box)
    return NULL;

  *box = (tsl_box_t){
      .x = x,
      .y = y,
      .absx = parent->absx + x,
      .absy = parent->absy + y,
      .width = width,
      .height = height,
      .text = NULL,
      .style = style,
      .events = {0},
      .parent = parent,
      .prev = parent->children.tail,
      .next = NULL,
      .children = {NULL, NULL},
  };

  _tsl_add_box(box, &parent->children);

  return box;
}

int tsl_draw_one(tsl_box_t *box) {
  tsl_set_background_color(box->style->bg_color);
  tsl_set_text_color(box->style->fg_color);

  // Border flags
  int borders[4] = {
      (box->style->bd_flags & BORDER_TOP) ? 1 : 0,    // Top
      (box->style->bd_flags & BORDER_RIGHT) ? 1 : 0,  // Right
      (box->style->bd_flags & BORDER_BOTTOM) ? 1 : 0, // Bottom
      (box->style->bd_flags & BORDER_LEFT) ? 1 : 0,   // Left
  };

  // Corners
  int corners[4] = {
      borders[0] && borders[3], // Top left
      borders[0] && borders[1], // Top right
      borders[2] && borders[1], // Bottom right
      borders[2] && borders[3], // Bottom left
  };

  // Draw background and borders
  int bd_char_index;
  for (int row = 0; row < box->height; row++) {
    tsl_set_cursor_position(box->absy + row, box->absx);
    for (int col = 0; col < box->width; col++) {
      bd_char_index = _tsl_get_border_char(box, row, col, borders, corners);
      if (bd_char_index >= 0) {
        printf("%s", tsl_border_chars[bd_char_index]);
        continue;
      }

      printf(" ");
    }
  }

  // TODO: Text rendering

  tsl_reset_colors();
  return 0;
}

int tsl_draw_box(tsl_box_t *box) {
  tsl_draw_one(box);

  // Recursive child draw
  tsl_box_t *child = box->children.head;
  while (child) {
    tsl_draw_box(child);
    child = child->next;
  }

  return 0;
}

// Setters
int tsl_set_box_text(tsl_box_t *box, const char *text) {
  if (box->text)
    free(box->text);

  box->text = malloc(strlen(text) + 1);
  if (!box->text)
    return -1;

  strcpy(box->text, text);

  return 0;
}
int tsl_set_box_style(tsl_box_t *box, tsl_style_t *style) {
  box->style = style;
  return 0;
}
/* ---------------------------- */
