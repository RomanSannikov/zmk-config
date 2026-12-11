#include "bongo_cat.h"

#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>

#include "../assets/bongo_cat_frames.h"

#define BONGO_CAT_STRIKE_MS 100
#define BONGO_CAT_FAST_INTERVAL_MS 150
#define BONGO_CAT_FAST_PHASE_MS 50

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

struct bongo_cat_state {
    uint32_t press_count;
    bool fast;
};

static struct bongo_cat_state bongo_cat_get_state(const zmk_event_t *event) {
    static struct bongo_cat_state state;
    static int64_t last_press_at = -1;
    const struct zmk_position_state_changed *position_event =
        event == NULL ? NULL : as_zmk_position_state_changed(event);

    if (position_event != NULL && position_event->state) {
        int64_t interval = position_event->timestamp - last_press_at;
        state.fast = last_press_at >= 0 && interval >= 0 && interval <= BONGO_CAT_FAST_INTERVAL_MS;
        state.press_count++;
        last_press_at = position_event->timestamp;
    }

    return state;
}

static void return_to_idle(lv_timer_t *timer) {
    struct zmk_widget_bongo_cat *widget = timer->user_data;

    lv_img_set_src(widget->obj, &nibble_bongo_cat_idle);
    lv_timer_pause(timer);
}

static void bongo_cat_update_cb(struct bongo_cat_state state) {
    struct zmk_widget_bongo_cat *widget;

    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        if (state.press_count == widget->handled_press_count) {
            continue;
        }

        widget->handled_press_count = state.press_count;
        const lv_img_dsc_t *frame;
        uint32_t duration;
        if (state.fast) {
            int64_t now = k_uptime_get();
            if (now < widget->next_fast_strike_at) {
                continue;
            }
            // Give both the strike and the lift time on screen during a sustained burst.
            widget->next_fast_strike_at = now + 2 * BONGO_CAT_FAST_PHASE_MS;
            frame = &nibble_bongo_cat_both;
            duration = BONGO_CAT_FAST_PHASE_MS;
        } else {
            frame = state.press_count % 2 == 0 ? &nibble_bongo_cat_right : &nibble_bongo_cat_left;
            duration = BONGO_CAT_STRIKE_MS;
        }
        lv_img_set_src(widget->obj, frame);
        lv_timer_set_period(widget->idle_timer, duration);
        lv_timer_reset(widget->idle_timer);
        lv_timer_resume(widget->idle_timer);
    }
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_bongo_cat, struct bongo_cat_state, bongo_cat_update_cb,
                            bongo_cat_get_state)
ZMK_SUBSCRIPTION(widget_bongo_cat, zmk_position_state_changed);

int zmk_widget_bongo_cat_init(struct zmk_widget_bongo_cat *widget, lv_obj_t *parent) {
    widget->obj = lv_img_create(parent);
    widget->handled_press_count = 0;
    widget->next_fast_strike_at = 0;
    lv_img_set_src(widget->obj, &nibble_bongo_cat_idle);

    widget->idle_timer = lv_timer_create(return_to_idle, BONGO_CAT_STRIKE_MS, widget);
    lv_timer_pause(widget->idle_timer);

    sys_slist_append(&widgets, &widget->node);
    widget_bongo_cat_init();

    return 0;
}

lv_obj_t *zmk_widget_bongo_cat_obj(struct zmk_widget_bongo_cat *widget) { return widget->obj; }
