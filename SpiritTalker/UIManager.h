#pragma once

#include <Arduino.h>
#include <lvgl.h>
#include "Config.h"

class UIManager {
public:
  void begin();
  void showBootScreen();
  void showHomeScreen();
  void setStatus(const char* status);
  void setCurrentWord(const char* word);

private:
  lv_obj_t* bootScreen = nullptr;
  lv_obj_t* homeScreen = nullptr;
  lv_obj_t* statusLabel = nullptr;
  lv_obj_t* currentWordLabel = nullptr;
  lv_obj_t* energyBar = nullptr;

  lv_obj_t* makeLabel(lv_obj_t* parent, const char* text, int y, const lv_font_t* font, uint32_t color);
  lv_obj_t* makeButton(lv_obj_t* parent, const char* text, int x, int y, int w, int h);
};
