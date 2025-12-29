#ifndef TSL_EVENTS
#define TSL_EVENTS

struct tsl_box_t; // Forward declaration

/* --- Typedefs --- */
typedef void (*tsl_event_input_t)(struct tsl_box_t *box, char c);
typedef void (*tsl_event_mouse_t)(struct tsl_box_t *box, int x, int y);
/* ---------------- */

/* --- Structs & Enums --- */
typedef struct {
  tsl_event_input_t on_input;
  tsl_event_mouse_t on_click;
  tsl_event_mouse_t on_hover;
  tsl_event_mouse_t on_leave;
} tsl_events_t;

typedef enum {
  EVENT_CLICK,
  EVENT_HOVER_ENTER,
  EVENT_HOVER_LEAVE,
} tsl_mouse_event_type_t;
/* ---------------------- */

#endif // !TSL_EVENTS
