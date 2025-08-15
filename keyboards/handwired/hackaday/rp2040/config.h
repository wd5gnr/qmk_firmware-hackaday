// Copyright 2022 Stefan Kerkmann
// SPDX-License-Identifier: GPL-2.0-or-later

// Pi Pico-Plus with Waveshare 1.3 LCD board
// Al Williams

#pragma once

//#define QMK_WAITING_TEST_BUSY_PIN GP8
//#define QMK_WAITING_TEST_YIELD_PIN GP9

#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_LED GP25
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U

#define BACKLIGHT_PWM_CHANNEL RP2040_PWM_CHANNEL_B


#define ADC_PIN GP26

/* LCD configs */
#define LCD_RST_PIN GP12
#define LCD_DC_PIN GP8
#define LCD_CS_PIN GP9
#define LCD_BLK_PIN GP13  // backlight control pin, or NO_PIN
#define LCD_WAIT_TIME 150
#define LCD_ROTATION QP_ROTATION_0
#define LCD_OFFSET_X 0
#define LCD_OFFSET_Y 0
#define LCD_WIDTH 240  
#define LCD_HEIGHT 240 
#define ST7789        
#define QUANTUM_PAINTER_SUPPORTS_NATIVE_COLORS TRUE
// Timeout configuration, default 30000 (30 sec). 0 = No timeout. Beware of image retention.
#define QUANTUM_PAINTER_DISPLAY_TIMEOUT 0

/* SPI pins */
#define SPI_DRIVER SPID1
#define SPI_MODE 3
#define LCD_SPI_DIVISOR 6
#define SPI_SCK_PIN GP10
#define SPI_MOSI_PIN GP11
#define SPI_MISO_PIN NO_PIN  // not used

#define MOUSEKEY_DELAY 0
#define MOUSEKEY_INTERVAL 16 // ~60 Hz
#define MOUSEKEY_MAX_SPEED 10
#define MOUSEKEY_TIME_TO_MAX 200
#define MOUSEKEY_WHEEL_MAX_SPEED 8
#define MOUSEKEY_WHEEL_TIME_TO_MAX 200

#define USER_LED GP25


