#ifndef UI_SCREEN1_H
#define UI_SCREEN1_H

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

// Screen Lifecycle
void ui_Screen1_screen_init(void);
void ui_Screen1_screen_destroy(void);

// Core UI elements
extern lv_obj_t * ui_Screen1;
extern lv_obj_t * ui_Container2;

// Event handlers
void ui_event_btnSound1(lv_event_t * e);
void ui_event_btnSound2(lv_event_t * e);
void ui_event_btnSound3(lv_event_t * e);
void ui_event_btnPrevPage(lv_event_t * e);
void ui_event_btnNextPage(lv_event_t * e);

// Public UI Elements (Accessed in other code)
extern lv_obj_t * uic_btnSound1;
extern lv_obj_t * uic_Sound1;
extern lv_obj_t * uic_btnSound2;
extern lv_obj_t * uic_Sound2;
extern lv_obj_t * uic_btnSound3;
extern lv_obj_t * uic_Sound3;

extern lv_obj_t * uic_lblCurrentSound_;
extern lv_obj_t * uic_btnPrevPage;
extern lv_obj_t * uic_PrevPage;
extern lv_obj_t * uic_btnNextPage;
extern lv_obj_t * uic_NextPageLbl;
extern lv_obj_t * uic_lblPageNumber__;

#ifdef __cplusplus
} // extern "C"
#endif

#endif // UI_SCREEN1_H
