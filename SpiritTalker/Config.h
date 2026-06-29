#pragma once

#define SPIRITTALKER_VERSION "0.1 Alpha"
#define LCD_BACKLIGHT_PIN 38

// Display resolution from Elecrow example
#define SCREEN_WIDTH  480
#define SCREEN_HEIGHT 320

// LVGL draw buffer height. 40 rows is enough for smooth UI without wasting PSRAM.
#define LVGL_BUFFER_ROWS 40

// SpiritTalker UI colors
#define COLOR_BG        0x050706
#define COLOR_PANEL     0x101816
#define COLOR_TEXT      0xF2E9D8
#define COLOR_MUTED     0x9EADAA
#define COLOR_ACCENT    0x1F6F68
#define COLOR_WARNING   0xB89145
