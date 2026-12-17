#ifndef SC_MOUSE_XHID_H
#define SC_MOUSE_XHID_H

#include <stdbool.h>

#include "controller.h"
#include "trait/mouse_processor.h"

// Forward declaration
struct sc_screen;

struct sc_mouse_xhid {
    struct sc_mouse_processor mouse_processor; // mouse processor trait

    struct sc_controller *controller;
    struct sc_screen *screen;
};

bool
sc_mouse_xhid_init(struct sc_mouse_xhid *mouse,
                   struct sc_controller *controller,
                   struct sc_screen *screen);

void
sc_mouse_xhid_set_screen(struct sc_mouse_xhid *mouse,
                         struct sc_screen *screen);

#endif
