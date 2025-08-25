#ifndef AUDIOPLAYER_H
#define AUDIOPLAYER_H

#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include <SPI.h>
#include <driver/dac.h>
#include <esp_err.h>
#include <vector>
#include <math.h>
#include <ESP8266SAM.h>
#include <AudioOutputI2SDAC.h>

// Audio hardware pins for ESP32-2432S028R built-in DAC
#define DAC_OUTPUT_PIN 26     // Built-in DAC channel 2 (GPIO 26) - only available pin

// Configuration
#define MAX_PHRASES 100
#define MAX_PHRASE_LENGTH 128

struct PhraseItem {
    char text[MAX_PHRASE_LENGTH];
    char displayName[MAX_PHRASE_LENGTH];
    bool isValid;
};

class AudioPlayer {
private:
    std::vector<PhraseItem> phraseList;
    int currentPhraseIndex;
    bool isInitialized;
    bool isCurrentlyPlaying;
    float currentVolume;
    bool dacInitialized;
    AudioOutputI2SDAC *audioOut; // SAM audio output
    
    // Private helper methods
    bool loadPhrasesFromFile();
    void addPhraseItem(const char* text, const char* displayName);
    void parsePhraseLine(const char* line);

public:
    AudioPlayer();
    ~AudioPlayer();
    
    // Core initialization and management
    bool Audio_Init();
    void Audio_Loop();
    void Audio_Stop();
    
    // Playback control
    bool Audio_SpeakText(const char* text);
    bool Audio_SpeakPhraseByIndex(int index);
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
    
    // TTS Testing
    void Audio_TestTTS(const char* testText);
};

// Global instance
extern AudioPlayer audioPlayer;

#endif