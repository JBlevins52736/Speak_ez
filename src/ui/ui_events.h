// Enhanced UI Events for Dynamic PECS System
// Handles dynamic button grid, audio playback, and pagination

#ifndef _UI_EVENTS_H
#define _UI_EVENTS_H

#include "lvgl.h"

// Core event handlers
void sound_button_clicked(lv_event_t * e);
void ui_event_BtnPrev(lv_event_t * e);
void ui_event_BtnNext(lv_event_t * e);

// UI management functions
void ui_refresh_sound_interface();

#endif
