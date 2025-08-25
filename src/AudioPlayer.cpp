#include "AudioPlayer.h"

// Global instance
AudioPlayer audioPlayer;

AudioPlayer::AudioPlayer() {
    currentPhraseIndex = -1;
    isInitialized = false;
    isCurrentlyPlaying = false;
    currentVolume = 0.8f; // Default volume 80%
    dacInitialized = false;
    audioOut = nullptr;
}

AudioPlayer::~AudioPlayer() {
    Audio_Stop();
    if (audioOut) {
        delete audioOut;
        audioOut = nullptr;
    }
}

bool AudioPlayer::Audio_Init() {
    Serial.println("=== TTS AudioPlayer Initialization ===");
    
    // Initialize SD card for file system
    Serial.print("Initializing SD card filesystem...");
    if (!SD.begin(5)) { // SD CS pin is GPIO 5 on ESP32-2432S028R
        Serial.println(" FAILED!");
        Serial.println("SD card initialization failed. Continuing without file support.");
    } else {
        Serial.println(" OK");
    }
    
    // Initialize SAM TTS engine with I2S DAC output
    Serial.print("Initializing SAM TTS engine...");
    try {
        audioOut = new AudioOutputI2SDAC();
        if (audioOut && audioOut->begin()) {
            dacInitialized = true;
            Serial.println(" OK (I2S DAC - SAM TTS)");
        } else {
            dacInitialized = false;
            Serial.println(" FAILED");
        }
    } catch (...) {
        dacInitialized = false;
        Serial.println(" FAILED (Exception)");
    }
    
    // Load phrases from file
    if (!Audio_LoadPhrases()) {
        Serial.println("Warning: No phrases loaded. Using default phrases.");
        // Add some default phrases
        addPhraseItem("Hello", "Hello there");
        addPhraseItem("Help", "I need help");
        addPhraseItem("Thank You", "Thank you");
    }
    
    isInitialized = true;
    Serial.println("=== TTS AudioPlayer Initialized Successfully ===\n");
    return true;
}

void AudioPlayer::Audio_Loop() {
    if (isInitialized && isCurrentlyPlaying) {
        // For built-in DAC, we don't need continuous loop processing
        // TTS playback will be handled differently
    }
}

void AudioPlayer::Audio_Stop() {
    if (isInitialized && isCurrentlyPlaying) {
        if (audioOut) {
            audioOut->stop();
        }
        isCurrentlyPlaying = false;
        currentPhraseIndex = -1;
        Serial.println("SAM TTS playback stopped");
    }
}

bool AudioPlayer::Audio_LoadPhrases() {
    Serial.println("Loading phrases from SD card...");
    
    phraseList.clear();
    
    // List files in SD card root for debugging
    Serial.println("SD card file listing:");
    File root = SD.open("/");
    File file = root.openNextFile();
    while(file){
        Serial.printf("Found file: %s (size: %d bytes)\n", file.name(), file.size());
        file = root.openNextFile();
    }
    
    // Try to open phrases.txt from SD card
    file = SD.open("/phrases.txt", "r");
    if (!file) {
        Serial.println("ERROR: phrases.txt not found on SD card");
        Serial.println("Please copy phrases.txt to the root of your SD card");
        return false;
    }
    
    int lineCount = 0;
    while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        
        // Skip empty lines and comments
        if (line.length() == 0 || line.startsWith("#")) {
            continue;
        }
        
        parsePhraseLine(line.c_str());
        lineCount++;
        
        if (phraseList.size() >= MAX_PHRASES) {
            break;
        }
    }
    
    file.close();
    
    Serial.printf("Loaded %d phrases from file\n", (int)phraseList.size());
    return phraseList.size() > 0;
}

void AudioPlayer::parsePhraseLine(const char* line) {
    String lineStr = String(line);
    int separatorIndex = lineStr.indexOf('|');
    
    Serial.printf("Parsing line: '%s'\n", line);
    Serial.printf("Separator index: %d\n", separatorIndex);
    
    if (separatorIndex > 0) {
        String displayText = lineStr.substring(0, separatorIndex);
        String speechText = lineStr.substring(separatorIndex + 1);
        
        displayText.trim();
        speechText.trim();
        
        Serial.printf("Display: '%s' | Speech: '%s'\n", displayText.c_str(), speechText.c_str());
        
        if (displayText.length() > 0 && speechText.length() > 0) {
            addPhraseItem(displayText.c_str(), speechText.c_str());
            Serial.printf("Added phrase %d\n", phraseList.size());
        } else {
            Serial.println("ERROR: Empty display or speech text");
        }
    } else {
        Serial.println("ERROR: No separator '|' found in line");
    }
}

void AudioPlayer::addPhraseItem(const char* displayText, const char* speechText) {
    PhraseItem phrase;
    
    strncpy(phrase.displayName, displayText, MAX_PHRASE_LENGTH - 1);
    phrase.displayName[MAX_PHRASE_LENGTH - 1] = '\0';
    
    strncpy(phrase.text, speechText, MAX_PHRASE_LENGTH - 1);
    phrase.text[MAX_PHRASE_LENGTH - 1] = '\0';
    
    phrase.isValid = true;
    
    phraseList.push_back(phrase);
    Serial.printf("Added phrase: Display='%s' Speech='%s'\n", phrase.displayName, phrase.text);
}

bool AudioPlayer::Audio_SpeakText(const char* text) {
    if (!isInitialized || !dacInitialized || !text || strlen(text) == 0) {
        return false;
    }
    
    Audio_Stop();
    
    Serial.printf("🔊 Speaking: '%s'\n", text);
    
    if (audioOut) {
        isCurrentlyPlaying = true;
        
        // Use SAM (Software Automatic Mouth) for real TTS
        ESP8266SAM *sam = new ESP8266SAM;
        sam->Say(audioOut, text);
        delete sam;
        
        isCurrentlyPlaying = false;
        Serial.println("✅ SAM TTS playback complete");
        
        return true;
    } else {
        Serial.println("❌ Audio output not available for TTS");
        return false;
    }
}

bool AudioPlayer::Audio_SpeakPhraseByIndex(int index) {
    if (index < 0 || index >= phraseList.size()) {
        return false;
    }
    
    return Audio_SpeakText(phraseList[index].text);
}

void AudioPlayer::Audio_TestTTS(const char* testText) {
    Serial.println("=== TTS TEST ===");
    Serial.printf("Test Text: '%s'\n", testText);
    Audio_SpeakText(testText);
    Serial.println("================");
}

// Helper functions for pagination and UI
int AudioPlayer::Audio_GetTotalPhrases() {
    return phraseList.size();
}

std::vector<PhraseItem> AudioPlayer::Audio_GetPhrasesForPage(int pageNum, int buttonsPerPage) {
    std::vector<PhraseItem> pagePhrases;
    
    if (pageNum < 1 || buttonsPerPage <= 0) {
        return pagePhrases;
    }
    
    int startIndex = (pageNum - 1) * buttonsPerPage;
    int endIndex = min(startIndex + buttonsPerPage, (int)phraseList.size());
    
    for (int i = startIndex; i < endIndex; i++) {
        pagePhrases.push_back(phraseList[i]);
    }
    
    return pagePhrases;
}

PhraseItem* AudioPlayer::Audio_GetPhraseByIndex(int index) {
    if (index >= 0 && index < phraseList.size()) {
        return &phraseList[index];
    }
    return nullptr;
}

int AudioPlayer::Audio_GetTotalPages(int buttonsPerPage) {
    if (buttonsPerPage <= 0 || phraseList.size() == 0) {
        return 1;
    }
    return (phraseList.size() + buttonsPerPage - 1) / buttonsPerPage;
}

bool AudioPlayer::Audio_IsValidPage(int pageNum, int buttonsPerPage) {
    return (pageNum >= 1 && pageNum <= Audio_GetTotalPages(buttonsPerPage));
}

void AudioPlayer::Audio_PrintPhraseList() {
    Serial.println("=== Current Phrase List ===");
    Serial.printf("Total phrases: %d\n", (int)phraseList.size());
    
    for (int i = 0; i < phraseList.size(); i++) {
        Serial.printf("%d: Display='%s' Speech='%s' Valid=%s\n", 
                     i, phraseList[i].displayName, phraseList[i].text, 
                     phraseList[i].isValid ? "YES" : "NO");
    }
    Serial.println("==========================\n");
}

const char* AudioPlayer::Audio_GetCurrentlyPlaying() {
    if (isCurrentlyPlaying && currentPhraseIndex >= 0 && currentPhraseIndex < phraseList.size()) {
        return phraseList[currentPhraseIndex].displayName;
    }
    return nullptr;
}

bool AudioPlayer::Audio_IsPlaying() {
    return isInitialized && isCurrentlyPlaying;
}

void AudioPlayer::Audio_SetVolume(float volume) {
    currentVolume = constrain(volume, 0.0f, 1.0f);
    if (isInitialized && dacInitialized) {
        // For DAC, volume control would be implemented in the audio generation
        Serial.printf("Volume set to: %.1f%% (DAC mode)\n", currentVolume * 100);
    }
}

float AudioPlayer::Audio_GetVolume() {
    return currentVolume;
}
