#include "DisplayManager.h"
#include <Wire.h>
#include <esp_heap_caps.h>

LGFX DisplayManager::gfx;
lv_disp_draw_buf_t DisplayManager::drawBuffer;
lv_color_t* DisplayManager::buf1 = nullptr;
lv_color_t* DisplayManager::buf2 = nullptr;

bool DisplayManager::begin() {
  Serial.println("[Display] Starting display manager...");

  Wire.begin(15, 16);
  delay(50);

  pinMode(LCD_BACKLIGHT_PIN, OUTPUT);
  digitalWrite(LCD_BACKLIGHT_PIN, HIGH);

  gfx.init();
  gfx.initDMA();
  gfx.startWrite();
  gfx.fillScreen(TFT_BLACK);

  lv_init();
  lv_tick_set_cb(tickCallback);

  const size_t bufferPixels = SCREEN_WIDTH * LVGL_BUFFER_ROWS;
  buf1 = (lv_color_t*)heap_caps_malloc(sizeof(lv_color_t) * bufferPixels, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  buf2 = (lv_color_t*)heap_caps_malloc(sizeof(lv_color_t) * bufferPixels, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);

  if (!buf1 || !buf2) {
    Serial.println("[Display] ERROR: Failed to allocate LVGL buffers in PSRAM.");
    return false;
  }

  lv_disp_draw_buf_init(&drawBuffer, buf1, buf2, bufferPixels);

  static lv_disp_drv_t dispDrv;
  lv_disp_drv_init(&dispDrv);
  dispDrv.hor_res = SCREEN_WIDTH;
  dispDrv.ver_res = SCREEN_HEIGHT;
  dispDrv.flush_cb = flushCallback;
  dispDrv.draw_buf = &drawBuffer;
  lv_disp_drv_register(&dispDrv);

  static lv_indev_drv_t indevDrv;
  lv_indev_drv_init(&indevDrv);
  indevDrv.type = LV_INDEV_TYPE_POINTER;
  indevDrv.read_cb = touchReadCallback;
  lv_indev_drv_register(&indevDrv);

  Serial.println("[Display] Display manager ready.");
  return true;
}

void DisplayManager::loop() {
  lv_timer_handler();
  delay(5);
}

LGFX& DisplayManager::display() {
  return gfx;
}

void DisplayManager::flushCallback(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
  if (gfx.getStartCount() > 0) {
    gfx.endWrite();
  }

  const int32_t width = area->x2 - area->x1 + 1;
  const int32_t height = area->y2 - area->y1 + 1;

  gfx.pushImageDMA(area->x1, area->y1, width, height, (lgfx::rgb565_t *)&color_p->full);
  lv_disp_flush_ready(disp);
}

void DisplayManager::touchReadCallback(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
  uint16_t x = 0;
  uint16_t y = 0;

  if (gfx.getTouch(&x, &y)) {
    data->state = LV_INDEV_STATE_PR;
    data->point.x = x;
    data->point.y = y;
  } else {
    data->state = LV_INDEV_STATE_REL;
  }
}

uint32_t DisplayManager::tickCallback() {
  return millis();
}
