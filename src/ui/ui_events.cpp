// Enhanced UI Events for Dynamic PECS System
// Handles dynamic button grid, audio playback, and pagination

#include "ui.h"
#include "ui_config.h"
#include "../audio/AudioPlayerRaw.h"

void sound_button_clicked(lv_event_t * e)
{
    lv_obj_t* btn = (lv_obj_t*)lv_event_get_target(e);
    if (!btn) {
        Serial.println("[ERROR] sound_button_clicked: Button pointer is NULL.");
        return;
    }

    // Get button index from user data
    int buttonIndex = (int)(intptr_t)lv_event_get_user_data(e);
    
    Serial.println("=== SOUND BUTTON CLICKED ===");
    Serial.printf("→ Button Index: %d\n", buttonIndex);
    Serial.printf("→ Current Page: %d\n", currentPage);

    // Check if audio player is initialized
    if (!audioPlayer.Audio_IsInitialized()) {
        Serial.println("[INFO] AudioPlayer not initialized - testing touch functionality");
        char testMsg[32];
        snprintf(testMsg, sizeof(testMsg), "Button %d Pressed!", buttonIndex + 1);
        lv_label_set_text(uic_lblCurrentSound_, testMsg);
        Serial.printf("TEST: Button %d pressed successfully!\n", buttonIndex + 1);
        return;
    }

    // Get phrases for current page
    std::vector<PhraseItem> pagePhrases = audioPlayer.Audio_GetPhrasesForPage(currentPage, BUTTONS_PER_PAGE);
    
    // Check if button index is valid for this page
    if (buttonIndex < 0 || buttonIndex >= pagePhrases.size()) {
        Serial.printf("[ERROR] Invalid button index %d for page %d (max: %d)\n", 
                     buttonIndex, currentPage, (int)pagePhrases.size() - 1);
        return;
    }

    PhraseItem& selectedPhrase = pagePhrases[buttonIndex];
    if (!selectedPhrase.isValid) {
        Serial.printf("[ERROR] Invalid phrase: %s\n", selectedPhrase.displayName);
        lv_label_set_text(uic_lblCurrentSound_, "Invalid Phrase");
        return;
    }

    // Stop current playback if any
    audioPlayer.Audio_Stop();
    
    // Update display label to show the speech text (what's actually being spoken)
    lv_label_set_text(uic_lblCurrentSound_, selectedPhrase.text);
    
    // Speak the selected phrase
    bool speechStarted = audioPlayer.Audio_SpeakText(selectedPhrase.text);
    
    Serial.printf("→ Display Text: %s\n", selectedPhrase.displayName);
    Serial.printf("→ Speech Text: %s\n", selectedPhrase.text);
    Serial.printf("→ Speech Started: %s\n", speechStarted ? "YES" : "NO");
    
    if (!speechStarted) {
        lv_label_set_text(uic_lblCurrentSound_, "Speech Failed");
    }
    
    Serial.println("============================\n");
}

void ui_event_BtnPrev(lv_event_t * e)
{
    Serial.println("=== PREVIOUS PAGE ===");
    Serial.printf("→ Current Page: %d of %d\n", currentPage, totalPages);

    if (currentPage > 1) {
        currentPage--;
        
        // Update UI
        ui_update_page_display();
        ui_update_button_content();
        
        Serial.printf("→ Navigated to Page: %d\n", currentPage);
        
        // Stop any current audio playback
        audioPlayer.Audio_Stop();
        lv_label_set_text(uic_lblCurrentSound_, "Select a Sound");
        
    } else {
        Serial.println("→ Already at first page");
    }
    
    Serial.println("===================\n");
}

void ui_event_BtnNext(lv_event_t * e)
{
    Serial.println("=== NEXT PAGE ===");
    Serial.printf("→ Current Page: %d of %d\n", currentPage, totalPages);

    if (currentPage < totalPages) {
        currentPage++;
        
        // Update UI
        ui_update_page_display();
        ui_update_button_content();
        
        Serial.printf("→ Navigated to Page: %d\n", currentPage);
        
        // Stop any current audio playback
        audioPlayer.Audio_Stop();
        lv_label_set_text(uic_lblCurrentSound_, "Select a Sound");
        
    } else {
        Serial.println("→ Already at last page");
    }
    
    Serial.println("================\n");
}

// Additional helper function to refresh the entire UI when sounds are reloaded
void ui_refresh_sound_interface()
{
    Serial.println("=== REFRESHING SOUND INTERFACE ===");
    
    // Recalculate pagination
    ui_calculate_pagination();
    
    // Update page display
    ui_update_page_display();
    
    // Update button content
    ui_update_button_content();
    
    // Reset current sound display
    lv_label_set_text(uic_lblCurrentSound_, "Select a Sound");
    
    Serial.println("=== REFRESH COMPLETE ===\n");
}
