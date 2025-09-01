#include "ui.h"
#include "ui_config.h"
#include "../audio/AudioPlayerRaw.h"

// Dynamic button arrays
lv_obj_t * soundButtons[MAX_BUTTONS];
lv_obj_t * soundLabels[MAX_BUTTONS];

// Fixed UI Elements
lv_obj_t * uic_lblCurrentSound_;
lv_obj_t * uic_btnPrevPage;
lv_obj_t * uic_PrevPage;
lv_obj_t * uic_btnNextPage;
lv_obj_t * uic_NextPageLbl;
lv_obj_t * uic_lblPageNumber__;

// Core screen object
lv_obj_t * ui_Screen1 = NULL;

// Page management variables
int currentPage = 1;
int totalPages = 1;

// Event handlers
void ui_event_btnSound(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        sound_button_clicked(e);
    }
}

void ui_event_btnPrevPage(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        ui_event_BtnPrev(e);
    }
}

void ui_event_btnNextPage(lv_event_t * e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        ui_event_BtnNext(e);
    }
}

// Calculate pagination based on available sounds
void ui_calculate_pagination() {
    extern AudioPlayerRaw audioPlayer; // Access global audio player
    
    if (audioPlayer.Audio_IsInitialized()) {
        int totalPhrases = audioPlayer.Audio_GetTotalPhrases();
        totalPages = audioPlayer.Audio_GetTotalPages(BUTTONS_PER_PAGE);
        
        // Ensure current page is valid
        if (currentPage > totalPages) {
            currentPage = totalPages;
        }
        if (currentPage < 1) {
            currentPage = 1;
        }
        
        Serial.printf("Pagination: %d phrases, %d pages, current page %d\n", 
                     totalPhrases, totalPages, currentPage);
    }
}

// Update page number display and navigation button states
void ui_update_page_display() {
    if (uic_lblPageNumber__) {
        char pageText[32];
        snprintf(pageText, sizeof(pageText), "Page %02d of %02d", currentPage, totalPages);
        lv_label_set_text(uic_lblPageNumber__, pageText);
    }
    
    // Update navigation button states
    if (uic_btnPrevPage) {
        if (currentPage <= 1) {
            lv_obj_add_state(uic_btnPrevPage, LV_STATE_DISABLED);
        } else {
            lv_obj_remove_state(uic_btnPrevPage, LV_STATE_DISABLED);
        }
    }
    
    if (uic_btnNextPage) {
        if (currentPage >= totalPages) {
            lv_obj_add_state(uic_btnNextPage, LV_STATE_DISABLED);
        } else {
            lv_obj_remove_state(uic_btnNextPage, LV_STATE_DISABLED);
        }
    }
}

// Create dynamic sound buttons in grid layout
void ui_create_dynamic_buttons() {
    // Initialize all button pointers to NULL
    for (int i = 0; i < MAX_BUTTONS; i++) {
        soundButtons[i] = NULL;
        soundLabels[i] = NULL;
    }
    
    // Create buttons in grid layout
    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            int index = row * GRID_COLS + col;
            if (index >= MAX_BUTTONS) break;
            
            // Calculate button position
            int x = BUTTON_START_X + col * (BUTTON_WIDTH + BUTTON_SPACING);
            int y = BUTTON_START_Y + row * (BUTTON_HEIGHT + BUTTON_SPACING);
            
            // Create button
            soundButtons[index] = lv_button_create(ui_Screen1);
            lv_obj_set_size(soundButtons[index], BUTTON_WIDTH, BUTTON_HEIGHT);
            lv_obj_set_pos(soundButtons[index], x, y);
            
            // Add event callback with button index as user data
            lv_obj_add_event_cb(soundButtons[index], ui_event_btnSound, LV_EVENT_ALL, (void*)(intptr_t)index);
            
            // Create label for button
            soundLabels[index] = lv_label_create(soundButtons[index]);
            lv_label_set_text(soundLabels[index], "");
            lv_obj_center(soundLabels[index]);
            lv_obj_set_style_text_align(soundLabels[index], LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
            
            // Enable text wrapping for longer labels
            lv_label_set_long_mode(soundLabels[index], LV_LABEL_LONG_WRAP);
            lv_obj_set_width(soundLabels[index], BUTTON_WIDTH - 8);
        }
    }
    
    Serial.printf("Created %d dynamic sound buttons\n", MAX_BUTTONS);
}

// Destroy dynamic buttons
void ui_destroy_dynamic_buttons() {
    for (int i = 0; i < MAX_BUTTONS; i++) {
        if (soundButtons[i]) {
            lv_obj_del(soundButtons[i]);
            soundButtons[i] = NULL;
            soundLabels[i] = NULL; // Labels are deleted with their parent buttons
        }
    }
    Serial.println("Destroyed dynamic sound buttons");
}

// Update button content based on current page
void ui_update_button_content() {
    extern AudioPlayerRaw audioPlayer; // Access global audio player
    
    Serial.printf("UI: Updating button content. AudioPlayer initialized: %s\n", 
                  audioPlayer.Audio_IsInitialized() ? "YES" : "NO");
    Serial.printf("UI: Total phrases available: %d\n", audioPlayer.Audio_GetTotalPhrases());
    
    if (!audioPlayer.Audio_IsInitialized()) {
        Serial.println("UI: AudioPlayer not initialized, showing test buttons");
        // If audio not initialized, show test buttons to verify touch functionality
        for (int i = 0; i < MAX_BUTTONS; i++) {
            if (soundLabels[i]) {
                char buttonText[16];
                snprintf(buttonText, sizeof(buttonText), "Test %d", i + 1);
                lv_label_set_text(soundLabels[i], buttonText);
                lv_obj_remove_state(soundButtons[i], LV_STATE_DISABLED); // Enable for testing
            }
        }
        return;
    }
    
    // Get phrases for current page
    std::vector<PhraseItem> pagePhrases = audioPlayer.Audio_GetPhrasesForPage(currentPage, BUTTONS_PER_PAGE);
    
    // Update button content
    for (int i = 0; i < MAX_BUTTONS; i++) {
        if (soundLabels[i]) {
            if (i < pagePhrases.size() && pagePhrases[i].isValid) {
                // Button has a valid phrase
                lv_label_set_text(soundLabels[i], pagePhrases[i].displayName);
                lv_obj_remove_state(soundButtons[i], LV_STATE_DISABLED);
            } else {
                // No phrase for this button
                lv_label_set_text(soundLabels[i], "");
                lv_obj_add_state(soundButtons[i], LV_STATE_DISABLED);
            }
        }
    }
    
    Serial.printf("Updated button content for page %d (%d phrases)\n", currentPage, (int)pagePhrases.size());
}

void ui_Screen1_screen_init(void) {
    Serial.println("Initializing Screen1 with dynamic layout...");
    
    // Create main screen
    ui_Screen1 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen1, LV_OBJ_FLAG_SCROLLABLE);

    // "Current Sound" header label
    uic_lblCurrentSound_ = lv_label_create(ui_Screen1);
    lv_label_set_text(uic_lblCurrentSound_, "Select a Sound");
    lv_obj_align(uic_lblCurrentSound_, LV_ALIGN_TOP_MID, 0, 8);
    lv_obj_set_style_text_align(uic_lblCurrentSound_, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

    // Create dynamic sound buttons
    ui_create_dynamic_buttons();

    // Previous Page Button
    uic_btnPrevPage = lv_button_create(ui_Screen1);
    lv_obj_set_size(uic_btnPrevPage, NAV_BUTTON_WIDTH, NAV_BUTTON_HEIGHT);
    lv_obj_align(uic_btnPrevPage, LV_ALIGN_BOTTOM_LEFT, 10, -8);
    lv_obj_add_event_cb(uic_btnPrevPage, ui_event_btnPrevPage, LV_EVENT_ALL, NULL);
    uic_PrevPage = lv_label_create(uic_btnPrevPage);
    lv_label_set_text(uic_PrevPage, "< Prev");
    lv_obj_center(uic_PrevPage);

    // Next Page Button
    uic_btnNextPage = lv_button_create(ui_Screen1);
    lv_obj_set_size(uic_btnNextPage, NAV_BUTTON_WIDTH, NAV_BUTTON_HEIGHT);
    lv_obj_align(uic_btnNextPage, LV_ALIGN_BOTTOM_RIGHT, -10, -8);
    lv_obj_add_event_cb(uic_btnNextPage, ui_event_btnNextPage, LV_EVENT_ALL, NULL);
    uic_NextPageLbl = lv_label_create(uic_btnNextPage);
    lv_label_set_text(uic_NextPageLbl, "Next >");
    lv_obj_center(uic_NextPageLbl);

    // Page number display
    uic_lblPageNumber__ = lv_label_create(ui_Screen1);
    lv_label_set_text(uic_lblPageNumber__, "Page 01 of 01");
    lv_obj_align(uic_lblPageNumber__, LV_ALIGN_BOTTOM_MID, 0, -PAGE_LABEL_Y_OFFSET);
    lv_obj_set_style_text_align(uic_lblPageNumber__, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    
    // Initialize pagination
    ui_calculate_pagination();
    ui_update_page_display();
    ui_update_button_content();
    
    Serial.println("Screen1 initialization complete");
}

void ui_Screen1_screen_destroy(void) {
    Serial.println("Destroying Screen1...");
    
    // Destroy dynamic buttons first
    ui_destroy_dynamic_buttons();
    
    // Destroy main screen (this will destroy all child objects)
    if (ui_Screen1) {
        lv_obj_del(ui_Screen1);
        ui_Screen1 = NULL;
    }

    // Clear pointers
    uic_lblCurrentSound_ = NULL;
    uic_btnPrevPage = NULL;
    uic_PrevPage = NULL;
    uic_btnNextPage = NULL;
    uic_NextPageLbl = NULL;
    uic_lblPageNumber__ = NULL;
    
    Serial.println("Screen1 destruction complete");
}
