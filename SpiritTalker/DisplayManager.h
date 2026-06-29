#pragma once

#include <Arduino.h>
#include <lvgl.h>
#include "LovyanGFX_Driver.h"
#include "Config.h"

class DisplayManager {
public:
  bool begin();
  void loop();

  LGFX& display();

private:
  static void flushCallback(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p);
  static void touchReadCallback(lv_indev_drv_t *indev_driver, lv_indev_data_t *data);
  static uint32_t tickCallback();

  static LGFX gfx;
  static lv_disp_draw_buf_t drawBuffer;
  static lv_color_t *buf1;
  static lv_color_t *buf2;
};
