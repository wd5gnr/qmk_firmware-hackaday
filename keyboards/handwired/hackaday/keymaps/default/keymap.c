// Copyright 2025 Al Williams
// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        // 4 buttons
        KC_KB_VOLUME_UP, KC_KB_MUTE, KC_KB_VOLUME_DOWN, KC_MEDIA_PLAY_PAUSE,
        // Mouse
        QK_MOUSE_CURSOR_UP, QK_MOUSE_CURSOR_DOWN, 
        QK_MOUSE_CURSOR_LEFT, QK_MOUSE_CURSOR_RIGHT,
        QK_MOUSE_BUTTON_1 
    ),
};


void keyboard_pre_init_user(void) {
// code that runs very early in the keyboard initialization

}

void keyboard_post_init_user(void) {
// code that runs after the keyboard has been initialized
}

