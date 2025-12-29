#include "tsl/widgets.h"
#include "tsl/terminal.h"
#include <stdio.h>
#include <stdlib.h>

tsl_box_list_t windows = {NULL, NULL};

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

  for (int row = 0; row < box->height; row++) {
    tsl_set_cursor_position(box->absy + row, box->absx);
    for (int col = 0; col < box->width; col++) {
      putchar(' ');
    }
  }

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

/* ---------------------------- */
