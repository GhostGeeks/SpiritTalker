#include "UIManager.h"

void UIManager::begin() {
  showBootScreen();
}

void UIManager::showBootScreen() {
  bootScreen = lv_obj_create(NULL);
  lv_obj_clear_flag(bootScreen, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(bootScreen, lv_color_hex(COLOR_BG), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(bootScreen, LV_OPA_COVER, LV_PART_MAIN);

  makeLabel(bootScreen, "SPIRITTALKER", -70, &lv_font_montserrat_36, COLOR_TEXT);
  makeLabel(bootScreen, "Magnetic Word Instrument", -22, &lv_font_montserrat_18, COLOR_MUTED);
  makeLabel(bootScreen, SPIRITTALKER_VERSION, 18, &lv_font_montserrat_16, COLOR_WARNING);
  statusLabel = makeLabel(bootScreen, "Initializing...", 70, &lv_font_montserrat_18, COLOR_TEXT);

  lv_scr_load(bootScreen);
}

void UIManager::showHomeScreen() {
  homeScreen = lv_obj_create(NULL);
  lv_obj_clear_flag(homeScreen, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(homeScreen, lv_color_hex(COLOR_BG), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(homeScreen, LV_OPA_COVER, LV_PART_MAIN);

  // Header
  lv_obj_t* title = lv_label_create(homeScreen);
  lv_label_set_text(title, "SPIRITTALKER");
  lv_obj_set_style_text_color(title, lv_color_hex(COLOR_TEXT), LV_PART_MAIN);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_24, LV_PART_MAIN);
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 14);

  lv_obj_t* subtitle = lv_label_create(homeScreen);
  lv_label_set_text(subtitle, "Dictionary Mode");
  lv_obj_set_style_text_color(subtitle, lv_color_hex(COLOR_MUTED), LV_PART_MAIN);
  lv_obj_set_style_text_font(subtitle, &lv_font_montserrat_14, LV_PART_MAIN);
  lv_obj_align(subtitle, LV_ALIGN_TOP_MID, 0, 44);

  // Word panel
  lv_obj_t* panel = lv_obj_create(homeScreen);
  lv_obj_set_size(panel, 420, 130);
  lv_obj_align(panel, LV_ALIGN_CENTER, 0, -35);
  lv_obj_set_style_bg_color(panel, lv_color_hex(COLOR_PANEL), LV_PART_MAIN);
  lv_obj_set_style_border_color(panel, lv_color_hex(COLOR_ACCENT), LV_PART_MAIN);
  lv_obj_set_style_border_width(panel, 2, LV_PART_MAIN);
  lv_obj_set_style_radius(panel, 14, LV_PART_MAIN);
  lv_obj_clear_flag(panel, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t* wordTitle = lv_label_create(panel);
  lv_label_set_text(wordTitle, "CURRENT WORD");
  lv_obj_set_style_text_color(wordTitle, lv_color_hex(COLOR_MUTED), LV_PART_MAIN);
  lv_obj_set_style_text_font(wordTitle, &lv_font_montserrat_14, LV_PART_MAIN);
  lv_obj_align(wordTitle, LV_ALIGN_TOP_MID, 0, 16);

  currentWordLabel = lv_label_create(panel);
  lv_label_set_text(currentWordLabel, "READY");
  lv_obj_set_style_text_color(currentWordLabel, lv_color_hex(COLOR_TEXT), LV_PART_MAIN);
  lv_obj_set_style_text_font(currentWordLabel, &lv_font_montserrat_36, LV_PART_MAIN);
  lv_obj_align(currentWordLabel, LV_ALIGN_CENTER, 0, 18);

  // Energy bar placeholder
  lv_obj_t* energyLabel = lv_label_create(homeScreen);
  lv_label_set_text(energyLabel, "MAGNETIC ACTIVITY");
  lv_obj_set_style_text_color(energyLabel, lv_color_hex(COLOR_MUTED), LV_PART_MAIN);
  lv_obj_set_style_text_font(energyLabel, &lv_font_montserrat_14, LV_PART_MAIN);
  lv_obj_align(energyLabel, LV_ALIGN_BOTTOM_MID, 0, -95);

  energyBar = lv_bar_create(homeScreen);
  lv_obj_set_size(energyBar, 380, 18);
  lv_obj_align(energyBar, LV_ALIGN_BOTTOM_MID, 0, -68);
  lv_bar_set_range(energyBar, 0, 100);
  lv_bar_set_value(energyBar, 12, LV_ANIM_OFF);

  // Bottom buttons, placeholders only
  makeButton(homeScreen, "Dictionary", -150, 130, 130, 42);
  makeButton(homeScreen, "History", 0, 130, 110, 42);
  makeButton(homeScreen, "Settings", 140, 130, 120, 42);

  statusLabel = lv_label_create(homeScreen);
  lv_label_set_text(statusLabel, "System ready. Sensor not initialized yet.");
  lv_obj_set_style_text_color(statusLabel, lv_color_hex(COLOR_MUTED), LV_PART_MAIN);
  lv_obj_set_style_text_font(statusLabel, &lv_font_montserrat_12, LV_PART_MAIN);
  lv_obj_align(statusLabel, LV_ALIGN_BOTTOM_MID, 0, -8);

  lv_scr_load(homeScreen);
}

void UIManager::setStatus(const char* status) {
  if (statusLabel) lv_label_set_text(statusLabel, status);
}

void UIManager::setCurrentWord(const char* word) {
  if (currentWordLabel) lv_label_set_text(currentWordLabel, word);
}

lv_obj_t* UIManager::makeLabel(lv_obj_t* parent, const char* text, int y, const lv_font_t* font, uint32_t color) {
  lv_obj_t* label = lv_label_create(parent);
  lv_label_set_text(label, text);
  lv_obj_set_style_text_color(label, lv_color_hex(color), LV_PART_MAIN);
  lv_obj_set_style_text_font(label, font, LV_PART_MAIN);
  lv_obj_align(label, LV_ALIGN_CENTER, 0, y);
  return label;
}

lv_obj_t* UIManager::makeButton(lv_obj_t* parent, const char* text, int x, int y, int w, int h) {
  lv_obj_t* btn = lv_btn_create(parent);
  lv_obj_set_size(btn, w, h);
  lv_obj_align(btn, LV_ALIGN_CENTER, x, y);
  lv_obj_set_style_bg_color(btn, lv_color_hex(COLOR_ACCENT), LV_PART_MAIN);
  lv_obj_set_style_radius(btn, 10, LV_PART_MAIN);

  lv_obj_t* label = lv_label_create(btn);
  lv_label_set_text(label, text);
  lv_obj_set_style_text_color(label, lv_color_hex(COLOR_TEXT), LV_PART_MAIN);
  lv_obj_set_style_text_font(label, &lv_font_montserrat_14, LV_PART_MAIN);
  lv_obj_center(label);

  return btn;
}
