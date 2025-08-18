#include "ui.h"

// Shared pointers
lv_obj_t * uic_btnSound1;
lv_obj_t * uic_Sound1;
lv_obj_t * uic_btnSound2;
lv_obj_t * uic_Sound2;
lv_obj_t * uic_btnSound3;
lv_obj_t * uic_Sound3;
lv_obj_t * uic_lblCurrentSound_;
lv_obj_t * uic_btnPrevPage;
lv_obj_t * uic_PrevPage;
lv_obj_t * uic_btnNextPage;
lv_obj_t * uic_NextPageLbl;
lv_obj_t * uic_lblPageNumber__;

// Local-only elements
lv_obj_t * ui_Screen1 = NULL;
//lv_obj_t * ui_Container2 = NULL;
static lv_obj_t * ui_PrevPageLbl = NULL;
static lv_obj_t * ui_NextPageLbl = NULL;

void ui_event_btnSound1(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
        sound_button_clicked(e);
}

void ui_event_btnSound2(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
        sound_button_clicked(e);
}

void ui_event_btnSound3(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
        sound_button_clicked(e);
}

void ui_event_btnPrevPage(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
        ui_event_BtnPrev(e);
}

void ui_event_btnNextPage(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
        ui_event_BtnNext(e);
}

void ui_Screen1_screen_init(void) {
    ui_Screen1 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen1, LV_OBJ_FLAG_SCROLLABLE);

    // ui_Container2 = lv_obj_create(ui_Screen1);
    // lv_obj_remove_style_all(ui_Container2);
    // lv_obj_set_size(ui_Container2, 320, 240);
    // lv_obj_center(ui_Container2);
    // lv_obj_clear_flag(ui_Container2, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

    // "Current Sound"
    uic_lblCurrentSound_ = lv_label_create(ui_Screen1);
    lv_label_set_text(uic_lblCurrentSound_, "Current Sound");
    lv_obj_align(uic_lblCurrentSound_, LV_ALIGN_TOP_MID, 0, 10);
    lv_obj_set_style_text_align(uic_lblCurrentSound_, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

    // Button 1
    uic_btnSound1 = lv_button_create(ui_Screen1);
    lv_obj_set_size(uic_btnSound1, 80, 50);
    lv_obj_align(uic_btnSound1, LV_ALIGN_CENTER, -100, -20);
    lv_obj_add_event_cb(uic_btnSound1, ui_event_btnSound1, LV_EVENT_ALL, NULL);
    uic_Sound1 = lv_label_create(uic_btnSound1);
    lv_label_set_text(uic_Sound1, "Sound 1");

    // Button 2
    uic_btnSound2 = lv_button_create(ui_Screen1);
    lv_obj_set_size(uic_btnSound2, 80, 50);
    lv_obj_align(uic_btnSound2, LV_ALIGN_CENTER, 0, -20);
    lv_obj_add_event_cb(uic_btnSound2, ui_event_btnSound2, LV_EVENT_ALL, NULL);
    uic_Sound2 = lv_label_create(uic_btnSound2);
    lv_label_set_text(uic_Sound2, "Sound 2");

    // Button 3
    uic_btnSound3 = lv_button_create(ui_Screen1);
    lv_obj_set_size(uic_btnSound3, 80, 50);
    lv_obj_align(uic_btnSound3, LV_ALIGN_CENTER, 100, -20);
    lv_obj_add_event_cb(uic_btnSound3, ui_event_btnSound3, LV_EVENT_ALL, NULL);
    uic_Sound3 = lv_label_create(uic_btnSound3);
    lv_label_set_text(uic_Sound3, "Sound 3");

    // Prev Page Button
    uic_btnPrevPage = lv_button_create(ui_Screen1);
    lv_obj_set_size(uic_btnPrevPage, 80, 40);
    lv_obj_align(uic_btnPrevPage, LV_ALIGN_BOTTOM_LEFT, 10, -10);
    lv_obj_add_event_cb(uic_btnPrevPage, ui_event_btnPrevPage, LV_EVENT_ALL, NULL);
    uic_PrevPage = lv_label_create(uic_btnPrevPage);
    lv_label_set_text(uic_PrevPage, "<");

    // Next Page Button
    uic_btnNextPage = lv_button_create(ui_Screen1);
    lv_obj_set_size(uic_btnNextPage, 80, 40);
    lv_obj_align(uic_btnNextPage, LV_ALIGN_BOTTOM_RIGHT, -10, -10);
    lv_obj_add_event_cb(uic_btnNextPage, ui_event_btnNextPage, LV_EVENT_ALL, NULL);
    uic_NextPageLbl = lv_label_create(uic_btnNextPage);
    lv_label_set_text(uic_NextPageLbl, ">");

    // Page number
    uic_lblPageNumber__ = lv_label_create(ui_Screen1);
    lv_label_set_text(uic_lblPageNumber__, "Page 01");
    lv_obj_align(uic_lblPageNumber__, LV_ALIGN_BOTTOM_MID, 0, -10);
}

void ui_Screen1_screen_destroy(void) {
    if (ui_Screen1) lv_obj_del(ui_Screen1);
    ui_Screen1 = NULL;
    //ui_Container2 = NULL;

    uic_btnSound1 = NULL;
    uic_Sound1 = NULL;
    uic_btnSound2 = NULL;
    uic_Sound2 = NULL;
    uic_btnSound3 = NULL;
    uic_Sound3 = NULL;
    uic_lblCurrentSound_ = NULL;
    uic_btnPrevPage = NULL;
    uic_PrevPage = NULL;
    uic_btnNextPage = NULL;
    uic_NextPageLbl = NULL;
    uic_lblPageNumber__ = NULL;
}
