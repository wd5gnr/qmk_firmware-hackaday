// Copyright 2025 Al Williams
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum custom_keycodes {
    SS_STRING = SAFE_RANGE
};


    const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
        [0] = LAYOUT(
            // 4 buttons
            KC_KB_VOLUME_UP, KC_KB_MUTE, KC_KB_VOLUME_DOWN, SS_STRING,
            // Mouse
            QK_MOUSE_CURSOR_UP, QK_MOUSE_CURSOR_DOWN, QK_MOUSE_CURSOR_LEFT, QK_MOUSE_CURSOR_RIGHT, QK_MOUSE_BUTTON_1),
};


void keyboard_pre_init_user(void) {
// code that runs very early in the keyboard initialization

}

void keyboard_post_init_user(void) {
// code that runs after the keyboard has been initialized
gpio_set_pin_output(USER_LED);
gpio_write_pin_high(USER_LED);
uprint("init\n");
}

#if 1  // in case you want to turn off that $*$*# blinking
void housekeeping_task_user(void) {
    static uint32_t last;
    static bool     on;
    uint32_t        now = timer_read32();
    uprintf("scan tick %lu\n",now);
    if (TIMER_DIFF_32(now, last) > 500) { // toggle every 500 ms
        last = now;
        on   = !on;
        if (on)
            gpio_write_pin_high(USER_LED);
        else
            gpio_write_pin_low(USER_LED);
    }
}
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SS_STRING:
            if (record->event.pressed) {
                SEND_STRING("http://www.hackaday.com\n");
            }
            return false;
    }

    return true;
}