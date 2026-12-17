#include "mouse_xhid.h"

#include <assert.h>
#include <string.h>
#include <SDL2/SDL.h>

#include "hid/hid_mouse.h"
#include "input_events.h"
#include "screen.h"
#include "util/log.h"

/** Downcast mouse processor to mouse_xhid */
#define DOWNCAST(MP) container_of(MP, struct sc_mouse_xhid, mouse_processor)

static void
sc_mouse_xhid_send_input(struct sc_mouse_xhid *mouse,
                         const struct sc_hid_input *hid_input,
                         const char *name) {
    struct sc_control_msg msg;
    msg.type = SC_CONTROL_MSG_TYPE_UHID_INPUT;
    msg.uhid_input.id = hid_input->hid_id;

    assert(hid_input->size <= SC_HID_MAX_SIZE);
    memcpy(msg.uhid_input.data, hid_input->data, hid_input->size);
    msg.uhid_input.size = hid_input->size;

    if (!sc_controller_push_msg(mouse->controller, &msg)) {
        LOGE("Could not push UHID_INPUT message (%s)", name);
    }
}

static void
sc_mouse_processor_process_mouse_motion(struct sc_mouse_processor *mp,
                                    const struct sc_mouse_motion_event *event) {
    struct sc_mouse_xhid *mouse = DOWNCAST(mp);

    // Get current mouse position from SDL directly to get window coordinates
    int sdl_x, sdl_y;
    SDL_GetMouseState(&sdl_x, &sdl_y);

    // Get window size
    int window_width, window_height;
    SDL_GetWindowSize(mouse->screen->window, &window_width, &window_height);

    // Get device screen size
    struct sc_size device_size = mouse->screen->content_size;

    // Map window coordinates proportionally to device coordinates
    float x_ratio = (float)sdl_x / (float)window_width;
    float y_ratio = (float)sdl_y / (float)window_height;

    struct sc_point device_point = {
        .x = (int32_t)(x_ratio * device_size.width),
        .y = (int32_t)(y_ratio * device_size.height)
    };

    // Create motion event with window-based coordinates
    struct sc_mouse_motion_event window_event = {
        .position = {
            .point = device_point,
            .screen_size = device_size
        },
        .pointer_id = event->pointer_id,
        .xrel = event->xrel,
        .yrel = event->yrel,
        .buttons_state = event->buttons_state
    };

    struct sc_hid_input hid_input;
    sc_hid_mouse_generate_input_from_motion(&hid_input, &window_event);

    sc_mouse_xhid_send_input(mouse, &hid_input, "mouse motion");
}

static void
sc_mouse_processor_process_mouse_click(struct sc_mouse_processor *mp,
                                   const struct sc_mouse_click_event *event) {
    struct sc_mouse_xhid *mouse = DOWNCAST(mp);

    // Get current mouse position from SDL directly to get window coordinates
    int sdl_x, sdl_y;
    SDL_GetMouseState(&sdl_x, &sdl_y);

    // Get window size
    int window_width, window_height;
    SDL_GetWindowSize(mouse->screen->window, &window_width, &window_height);

    // Get device screen size
    struct sc_size device_size = mouse->screen->content_size;

    // Map window coordinates proportionally to device coordinates
    float x_ratio = (float)sdl_x / (float)window_width;
    float y_ratio = (float)sdl_y / (float)window_height;

    struct sc_point device_point = {
        .x = (int32_t)(x_ratio * device_size.width),
        .y = (int32_t)(y_ratio * device_size.height)
    };

    // Create click event with window-based coordinates
    struct sc_mouse_click_event window_event = {
        .position = {
            .point = device_point,
            .screen_size = device_size
        },
        .action = event->action,
        .button = event->button,
        .pointer_id = event->pointer_id,
        .buttons_state = event->buttons_state
    };

    struct sc_hid_input hid_input;
    sc_hid_mouse_generate_input_from_click(&hid_input, &window_event);

    sc_mouse_xhid_send_input(mouse, &hid_input, "mouse click");
}

static void
sc_mouse_processor_process_mouse_scroll(struct sc_mouse_processor *mp,
                                    const struct sc_mouse_scroll_event *event) {
    struct sc_mouse_xhid *mouse = DOWNCAST(mp);

    // For scroll events, we need to use the projection area to get the correct scroll position
    // but the scroll values themselves are relative
    struct sc_point frame_point = sc_screen_convert_window_to_frame_coords(
        mouse->screen, event->position.point.x, event->position.point.y);

    // Create scroll event with proper coordinates considering screen projection
    struct sc_mouse_scroll_event converted_event = *event;
    converted_event.position.point = frame_point;
    converted_event.position.screen_size = mouse->screen->content_size;

    struct sc_hid_input hid_input;
    if (!sc_hid_mouse_generate_input_from_scroll(&hid_input, &converted_event)) {
        return;
    }

    sc_mouse_xhid_send_input(mouse, &hid_input, "mouse scroll");
}

bool
sc_mouse_xhid_init(struct sc_mouse_xhid *mouse,
                   struct sc_controller *controller,
                   struct sc_screen *screen) {
    mouse->controller = controller;
    mouse->screen = screen;

    static const struct sc_mouse_processor_ops ops = {
        .process_mouse_motion = sc_mouse_processor_process_mouse_motion,
        .process_mouse_click = sc_mouse_processor_process_mouse_click,
        .process_mouse_scroll = sc_mouse_processor_process_mouse_scroll,
        // Touch events not supported (coordinates are not relative)
        .process_touch = NULL,
    };

    mouse->mouse_processor.ops = &ops;

    // No cursor capture - this is the key difference from UHID
    mouse->mouse_processor.relative_mode = false;

    struct sc_hid_open hid_open;
    sc_hid_mouse_generate_open(&hid_open);
    assert(hid_open.hid_id == SC_HID_ID_MOUSE);

    struct sc_control_msg msg;
    msg.type = SC_CONTROL_MSG_TYPE_UHID_CREATE;
    msg.uhid_create.id = SC_HID_ID_MOUSE;
    msg.uhid_create.vendor_id = 0;
    msg.uhid_create.product_id = 0;
    msg.uhid_create.name = NULL;
    msg.uhid_create.report_desc = hid_open.report_desc;
    msg.uhid_create.report_desc_size = hid_open.report_desc_size;
    if (!sc_controller_push_msg(controller, &msg)) {
        LOGE("Could not push UHID_CREATE message (mouse)");
        return false;
    }

    return true;
}

void
sc_mouse_xhid_set_screen(struct sc_mouse_xhid *mouse,
                         struct sc_screen *screen) {
    mouse->screen = screen;
}
