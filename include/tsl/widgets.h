#ifndef TSL_WIDGETS
#define TSL_WIDGETS

#include "tsl/events.h"
#include "tsl/styles.h"

/* --- Forward Declarations --- */
typedef struct tsl_box_t tsl_box_t;
typedef struct tsl_box_list_t tsl_box_list_t;
/* ---------------------------- */

/* --- Structs --- */
struct tsl_box_list_t {
  tsl_box_t *head;
  tsl_box_t *tail;
};

struct tsl_box_t {
  // Position
  int x, y;
  int absx, absy;
  int width, height;

  // Data
  char *text;
  tsl_style_t *style;
  tsl_events_t events;
  // Navigation and children
  tsl_box_t *parent;
  tsl_box_t *prev;
  tsl_box_t *next;
  tsl_box_list_t children;
};

/* --------------- */

/* --- Functions --- */
// Create and remove boxes
/// Create a new top level box
tsl_box_t *tsl_create_window(int x, int y, int width, int height,
                             tsl_style_t *style);

/// Add a box as a child of another
tsl_box_t *tsl_add_box(tsl_box_t *parent, int x, int y, int width, int height,
                       tsl_style_t *style);

/// Destroy a box and all its children
int tsl_box_destroy(tsl_box_t *box);

// Box interaction
int tsl_resize(tsl_box_t *box, int new_width, int new_height);
int tsl_move(tsl_box_t *box, int new_x, int new_y);
int tsl_box_clear(tsl_box_t *box);

// Drawing function
int tsl_draw_box(tsl_box_t *box);

// Setters
int tsl_set_box_text(tsl_box_t *box, const char *text);
int tsl_set_box_style(tsl_box_t *box, tsl_style_t *style);

/// Events
//// Setters
int tsl_add_mouse_event(tsl_box_t *box, tsl_mouse_event_type_t event_type,
                        tsl_event_mouse_t handler);
int tsl_add_input_event(tsl_box_t *box, tsl_event_input_t handler);
//// Remove
int tsl_remove_mouse_event(tsl_box_t *box, tsl_mouse_event_type_t event_type);
int tsl_remove_input_event(tsl_box_t *box);
/* ------------------ */

#endif // !TSL_WIDGETS
