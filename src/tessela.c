#include "tsl/tessela.h"
#include "tsl/terminal.h"
#include <stdio.h>

void tsl_init() { tsl_start_tui_mode(); }

void tsl_loop() {
  int running = 1;
  char in;
  while (running) {
    in = getchar();
    if (in == 'q') {
      running = 0;
      tsl_quit();
    }
  }
}

void tsl_quit() { tsl_end_tui_mode(); }
