// Copyright 2025 Al Williams
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include <qp.h>
#include <qp_comms.h>
#include "qp_st77xx_opcodes.h"
#include <color.h>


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

static painter_device_t lcd;

void keyboard_post_init_user(void) {
// code that runs after the keyboard has been initialized
    gpio_set_pin_output(USER_LED);
    gpio_write_pin_high(USER_LED);
    lcd = qp_st7789_make_spi_device(LCD_HEIGHT, LCD_WIDTH,    // width, height
                                LCD_CS_PIN,  // Chip select pin
                                LCD_DC_PIN,  // Data/command pin
                                LCD_RST_PIN, // Reset pin
                                LCD_SPI_DIVISOR, 
                                SPI_MODE            
);
    if (lcd) {
        qp_set_viewport_offsets(lcd, 0, 0);
        qp_init(lcd, LCD_ROTATION);
        qp_power(lcd, true);
        // qp_clear(lcd);  // suspicious this doesn't work
        qp_rect(lcd, 0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1, HSV_BLACK, true);
        qp_flush(lcd);}
}

#if 0  // in case you want to turn off that $*$*# blinking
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

#else 
void housekeeping_task_user(void) {
    static unsigned ct = 0;

    int             *h, h0[] = {0, 85, 170}, h1[] = { 85, 170, 0},  h2[] = {170, 0, 85};
    static uint32_t  last;
    uint32_t         now = timer_read32();
    if (TIMER_DIFF_32(now, last) > 500) {  // 500ms}
        last = now;
        if (lcd) {
            switch (ct) {
                case 0:
                    h = h0;
                    break;
                case 1:
                    h = h1;
                    break;
                case 2:
                    h = h2;
                    break;
                default:
                    h = h0;  // never happens
                    break;
            }
            ct++;
            ct %= 3; // clip at 2
            qp_circle(lcd, 120, 120, 90, h[0], 255, 255, true);
            qp_circle(lcd, 120, 120, 70, h[1], 255, 255, true);
            qp_circle(lcd, 120, 120, 50, h[2], 255, 255, true);
            qp_flush(lcd);
        } else {
            uprint("lcd init failed\n");
        }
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