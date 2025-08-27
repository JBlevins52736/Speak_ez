#ifndef AUDIOPLAYERRAW_H
#define AUDIOPLAYERRAW_H

#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include <SPI.h>
#include <driver/dac.h>
#include <esp_err.h>
#include <vector>

// Audio hardware pins for ESP32-2432S028R built-in DAC
#define DAC_OUTPUT_PIN 26     // Built-in DAC channel 2 (GPIO 26) - only available pin
#define AUDIO_SAMPLE_RATE 22050  // 22kHz sample rate
#define AUDIO_BUFFER_SIZE 1024   // Buffer size for streaming

// Configuration
#define MAX_PHRASES 100
#define MAX_PHRASE_LENGTH 128

struct PhraseItem {
    char text[MAX_PHRASE_LENGTH];           // Speech text (for display)
    char displayName[MAX_PHRASE_LENGTH];    // Display text
    char filename[32];                      // Audio filename (phrase_001.raw)
    uint32_t fileSize;                      // Size in bytes
    float duration;                         // Duration in seconds
    bool isValid;
};

class AudioPlayerRaw {
private:
    std::vector<PhraseItem> phraseList;
    int currentPhraseIndex;
    bool isInitialized;
    bool isCurrentlyPlaying;
    float currentVolume;
    bool dacInitialized;
    
    // Audio playback state
    File currentAudioFile;
    uint32_t bytesRemaining;
    uint32_t playbackTimer;
    
    // Private helper methods
    bool loadPhrasesFromFile();
    bool loadAudioIndex();
    void addPhraseItem(const char* displayText, const char* speechText, const char* filename);
    void parsePhraseLine(const char* line);
    bool playRawAudioFile(const char* filename);
    
public:
    AudioPlayerRaw();
    ~AudioPlayerRaw();
    
    // Core initialization and management
    bool Audio_Init();
    void Audio_Loop();
    void Audio_Stop();
    
    // Playback control
    bool Audio_SpeakText(const char* text);
    bool Audio_SpeakPhraseByIndex(int index);
    bool Audio_PlayAudioFile(const char* filename);
    bool Audio_IsPlaying();
    void Audio_SetVolume(float volume); // 0.0 to 1.0
    float Audio_GetVolume();
    
    // Phrase management
    bool Audio_LoadPhrases();
    int Audio_GetTotalPhrases();
    std::vector<PhraseItem> Audio_GetPhrasesForPage(int pageNum, int buttonsPerPage);
    PhraseItem* Audio_GetPhraseByIndex(int index);
    
    // Pagination helpers
    int Audio_GetTotalPages(int buttonsPerPage);
    bool Audio_IsValidPage(int pageNum, int buttonsPerPage);
    
    // Status and debugging
    void Audio_PrintPhraseList();
    const char* Audio_GetCurrentlyPlaying();
    bool Audio_IsInitialized() { return isInitialized; }
    
    // Raw audio testing
    void Audio_TestRawAudio();
};

// Global instance
extern AudioPlayerRaw audioPlayer;

#endif