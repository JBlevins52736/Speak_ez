#ifndef UI_SCREEN1_H
#define UI_SCREEN1_H

#include "lvgl.h"
#include "ui_config.h"

// Screen Lifecycle
void ui_Screen1_screen_init(void);
void ui_Screen1_screen_destroy(void);

// Core UI elements
extern lv_obj_t * ui_Screen1;

// Event handlers
void ui_event_btnSound(lv_event_t * e);
void ui_event_btnPrevPage(lv_event_t * e);
void ui_event_btnNextPage(lv_event_t * e);

// Dynamic button arrays
extern lv_obj_t * soundButtons[MAX_BUTTONS];
extern lv_obj_t * soundLabels[MAX_BUTTONS];

// Fixed UI Elements
extern lv_obj_t * uic_lblCurrentSound_;
extern lv_obj_t * uic_btnPrevPage;
extern lv_obj_t * uic_PrevPage;
extern lv_obj_t * uic_btnNextPage;
extern lv_obj_t * uic_NextPageLbl;
extern lv_obj_t * uic_lblPageNumber__;

// Page management variables
extern int currentPage;
extern int totalPages;

#endif // UI_SCREEN1_H
