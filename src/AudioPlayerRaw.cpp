#include "AudioPlayerRaw.h"

// Global instance
AudioPlayerRaw audioPlayer;

AudioPlayerRaw::AudioPlayerRaw() {
    currentPhraseIndex = -1;
    isInitialized = false;
    isCurrentlyPlaying = false;
    currentVolume = 1.0f; // Full volume
    dacInitialized = false;
    bytesRemaining = 0;
    playbackTimer = 0;
}

AudioPlayerRaw::~AudioPlayerRaw() {
    Audio_Stop();
}

bool AudioPlayerRaw::Audio_Init() {
    Serial.println("=== Raw Audio Player Initialization ===");
    
    // Initialize SD card for file system
    Serial.print("Initializing SD card filesystem...");
    if (!SD.begin(5)) { // SD CS pin is GPIO 5 on ESP32-2432S028R
        Serial.println(" FAILED!");
        Serial.println("SD card initialization failed. Continuing without file support.");
    } else {
        Serial.println(" OK");
    }
    
    // Initialize built-in DAC for ESP32-2432S028R
    Serial.print("Initializing built-in DAC...");
    esp_err_t err = dac_output_enable(DAC_CHANNEL_2);
    if (err == ESP_OK) {
        dacInitialized = true;
        Serial.println(" OK (Built-in DAC GPIO 26)");
    } else {
        dacInitialized = false;
        Serial.printf(" FAILED (Error: %s)\n", esp_err_to_name(err));
    }
    
    // Load phrases and audio files
    if (!Audio_LoadPhrases()) {
        Serial.println("Warning: No phrases loaded. Using default phrases.");
        // Add some default phrases
        addPhraseItem("Hello", "Hello there", "phrase_000.raw");
        addPhraseItem("Help", "I need help", "phrase_001.raw");
        addPhraseItem("Thank You", "Thank you", "phrase_002.raw");
    }
    
    isInitialized = true;
    Serial.println("=== Raw Audio Player Initialized Successfully ===\n");
    return true;
}

void AudioPlayerRaw::Audio_Loop() {
    if (!isInitialized || !isCurrentlyPlaying) {
        return;
    }
    
    // Stream audio data from file to DAC
    if (currentAudioFile && bytesRemaining > 0) {
        // Calculate how many samples to play based on timing
        uint32_t currentTime = millis();
        uint32_t expectedSamples = ((currentTime - playbackTimer) * AUDIO_SAMPLE_RATE) / 1000;
        uint32_t samplesToPlay = min(expectedSamples, min(bytesRemaining, (uint32_t)AUDIO_BUFFER_SIZE));
        
        if (samplesToPlay > 0) {
            for (uint32_t i = 0; i < samplesToPlay && bytesRemaining > 0; i++) {
                uint8_t sample = currentAudioFile.read();
                if (sample != 0) { // Only write non-zero samples for debugging
                    // Apply volume control
                    uint16_t adjustedSample = (uint16_t)sample * currentVolume;
                    if (adjustedSample > 255) adjustedSample = 255;
                    
                    dac_output_voltage(DAC_CHANNEL_2, (uint8_t)adjustedSample);
                }
                bytesRemaining--;
            }
        }
        
        // Check if playback is complete
        if (bytesRemaining == 0) {
            Serial.println("✅ Raw audio playback complete");
            Audio_Stop();
        }
    } else if (isCurrentlyPlaying) {
        // File ended or error occurred
        Serial.println("⚠️ Audio file ended unexpectedly");
        Audio_Stop();
    }
}

void AudioPlayerRaw::Audio_Stop() {
    if (isCurrentlyPlaying) {
        if (currentAudioFile) {
            currentAudioFile.close();
        }
        
        // Set DAC to silence (mid-level)
        if (dacInitialized) {
            dac_output_voltage(DAC_CHANNEL_2, 128);
        }
        
        isCurrentlyPlaying = false;
        currentPhraseIndex = -1;
        bytesRemaining = 0;
        
        Serial.println("Raw audio playback stopped");
    }
}

bool AudioPlayerRaw::Audio_LoadPhrases() {
    Serial.println("Loading phrases and audio files...");
    
    phraseList.clear();
    
    // First try to load from audio index file
    if (loadAudioIndex()) {
        return true;
    }
    
    // Fallback: load from original phrases.txt
    return loadPhrasesFromFile();
}

bool AudioPlayerRaw::loadAudioIndex() {
    Serial.println("Looking for audio index file...");
    
    File indexFile = SD.open("/audio/audio_index.txt", "r");
    if (!indexFile) {
        Serial.println("No audio_index.txt found in /audio/ folder");
        return false;
    }
    
    int lineCount = 0;
    while (indexFile.available()) {
        String line = indexFile.readStringUntil('\n');
        line.trim();
        
        // Skip empty lines and comments
        if (line.length() == 0 || line.startsWith("#")) {
            continue;
        }
        
        // Parse format: Index|Display|Speech|Filename|Duration
        int separators[4];
        separators[0] = line.indexOf('|');
        separators[1] = line.indexOf('|', separators[0] + 1);
        separators[2] = line.indexOf('|', separators[1] + 1);
        separators[3] = line.indexOf('|', separators[2] + 1);
        
        if (separators[0] > 0 && separators[1] > 0 && separators[2] > 0 && separators[3] > 0) {
            String displayText = line.substring(separators[0] + 1, separators[1]);
            String speechText = line.substring(separators[1] + 1, separators[2]);
            String filename = line.substring(separators[2] + 1, separators[3]);
            
            displayText.trim();
            speechText.trim();
            filename.trim();
            
            addPhraseItem(displayText.c_str(), speechText.c_str(), filename.c_str());
            lineCount++;
        }
        
        if (phraseList.size() >= MAX_PHRASES) {
            break;
        }
    }
    
    indexFile.close();
    
    Serial.printf("Loaded %d phrases from audio index\n", (int)phraseList.size());
    return phraseList.size() > 0;
}

bool AudioPlayerRaw::loadPhrasesFromFile() {
    Serial.println("Loading from phrases.txt...");
    
    File file = SD.open("/phrases.txt", "r");
    if (!file) {
        Serial.println("ERROR: phrases.txt not found on SD card");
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
        
        if (line.indexOf('|') > 0) {
            // Generate filename based on index
            char filename[32];
            snprintf(filename, sizeof(filename), "phrase_%03d.raw", lineCount);
            
            int separatorIndex = line.indexOf('|');
            String displayText = line.substring(0, separatorIndex);
            String speechText = line.substring(separatorIndex + 1);
            
            displayText.trim();
            speechText.trim();
            
            addPhraseItem(displayText.c_str(), speechText.c_str(), filename);
            lineCount++;
        }
        
        if (phraseList.size() >= MAX_PHRASES) {
            break;
        }
    }
    
    file.close();
    
    Serial.printf("Loaded %d phrases from phrases.txt\n", (int)phraseList.size());
    return phraseList.size() > 0;
}

void AudioPlayerRaw::addPhraseItem(const char* displayText, const char* speechText, const char* filename) {
    PhraseItem phrase;
    
    strncpy(phrase.displayName, displayText, MAX_PHRASE_LENGTH - 1);
    phrase.displayName[MAX_PHRASE_LENGTH - 1] = '\0';
    
    strncpy(phrase.text, speechText, MAX_PHRASE_LENGTH - 1);
    phrase.text[MAX_PHRASE_LENGTH - 1] = '\0';
    
    strncpy(phrase.filename, filename, sizeof(phrase.filename) - 1);
    phrase.filename[sizeof(phrase.filename) - 1] = '\0';
    
    // Check if audio file exists and get size
    String audioPath = "/audio/" + String(filename);
    File audioFile = SD.open(audioPath.c_str(), "r");
    if (audioFile) {
        phrase.fileSize = audioFile.size();
        phrase.duration = (float)phrase.fileSize / AUDIO_SAMPLE_RATE;
        phrase.isValid = true;
        audioFile.close();
        Serial.printf("Added phrase: '%s' -> %s (%d bytes, %.1fs)\n", 
                     phrase.displayName, phrase.filename, phrase.fileSize, phrase.duration);
    } else {
        phrase.fileSize = 0;
        phrase.duration = 0;
        phrase.isValid = false;
        Serial.printf("Warning: Audio file not found: %s\n", audioPath.c_str());
    }
    
    phraseList.push_back(phrase);
}

bool AudioPlayerRaw::Audio_SpeakPhraseByIndex(int index) {
    if (index < 0 || index >= phraseList.size()) {
        Serial.printf("Invalid phrase index: %d (max: %d)\n", index, phraseList.size() - 1);
        return false;
    }
    
    PhraseItem* phrase = &phraseList[index];
    if (!phrase->isValid) {
        Serial.printf("Invalid phrase at index %d\n", index);
        return false;
    }
    
    Serial.printf("🔊 Playing phrase %d: '%s' (%s)\n", index, phrase->displayName, phrase->filename);
    
    return Audio_PlayAudioFile(phrase->filename);
}

bool AudioPlayerRaw::Audio_SpeakText(const char* text) {
    Serial.printf("🔊 Audio_SpeakText: '%s'\n", text ? text : "NULL");
    
    // For now, find phrase by display text
    for (int i = 0; i < phraseList.size(); i++) {
        if (strcmp(phraseList[i].text, text) == 0) {
            return Audio_SpeakPhraseByIndex(i);
        }
    }
    
    Serial.printf("No audio file found for text: '%s'\n", text);
    return false;
}

bool AudioPlayerRaw::Audio_PlayAudioFile(const char* filename) {
    if (!isInitialized || !dacInitialized || !filename) {
        return false;
    }
    
    Audio_Stop();
    
    String audioPath = "/audio/" + String(filename);
    Serial.printf("Opening audio file: %s\n", audioPath.c_str());
    
    currentAudioFile = SD.open(audioPath.c_str(), "r");
    if (!currentAudioFile) {
        Serial.printf("Failed to open audio file: %s\n", audioPath.c_str());
        return false;
    }
    
    bytesRemaining = currentAudioFile.size();
    playbackTimer = millis();
    isCurrentlyPlaying = true;
    
    Serial.printf("Started playback: %d bytes, ~%.1fs\n", bytesRemaining, (float)bytesRemaining / AUDIO_SAMPLE_RATE);
    return true;
}

bool AudioPlayerRaw::Audio_IsPlaying() {
    return isCurrentlyPlaying;
}

void AudioPlayerRaw::Audio_SetVolume(float volume) {
    currentVolume = constrain(volume, 0.0f, 1.0f);
    Serial.printf("Volume set to: %.1f%%\n", currentVolume * 100);
}

float AudioPlayerRaw::Audio_GetVolume() {
    return currentVolume;
}

// Helper functions for pagination and UI
int AudioPlayerRaw::Audio_GetTotalPhrases() {
    return phraseList.size();
}

std::vector<PhraseItem> AudioPlayerRaw::Audio_GetPhrasesForPage(int pageNum, int buttonsPerPage) {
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

PhraseItem* AudioPlayerRaw::Audio_GetPhraseByIndex(int index) {
    if (index >= 0 && index < phraseList.size()) {
        return &phraseList[index];
    }
    return nullptr;
}

int AudioPlayerRaw::Audio_GetTotalPages(int buttonsPerPage) {
    if (buttonsPerPage <= 0 || phraseList.size() == 0) {
        return 1;
    }
    return (phraseList.size() + buttonsPerPage - 1) / buttonsPerPage;
}

bool AudioPlayerRaw::Audio_IsValidPage(int pageNum, int buttonsPerPage) {
    return (pageNum >= 1 && pageNum <= Audio_GetTotalPages(buttonsPerPage));
}

void AudioPlayerRaw::Audio_PrintPhraseList() {
    Serial.println("=== Raw Audio Phrase List ===");
    Serial.printf("Total phrases: %d\n", (int)phraseList.size());
    
    for (int i = 0; i < phraseList.size(); i++) {
        Serial.printf("%d: '%s' -> %s (%s, %d bytes, %.1fs)\n", 
                     i, phraseList[i].displayName, phraseList[i].filename,
                     phraseList[i].isValid ? "OK" : "MISSING",
                     phraseList[i].fileSize, phraseList[i].duration);
    }
    Serial.println("=============================\n");
}

const char* AudioPlayerRaw::Audio_GetCurrentlyPlaying() {
    if (isCurrentlyPlaying && currentPhraseIndex >= 0 && currentPhraseIndex < phraseList.size()) {
        return phraseList[currentPhraseIndex].displayName;
    }
    return nullptr;
}

void AudioPlayerRaw::Audio_TestRawAudio() {
    Serial.println("=== Raw Audio Test ===");
    
    // Generate simple test tone
    Serial.println("Generating test tone...");
    for (int freq = 0; freq < 3; freq++) {
        for (int i = 0; i < 4000; i++) {
            uint8_t value = (uint8_t)(128 + 50 * sin(i * 0.1 * (freq + 1)));
            dac_output_voltage(DAC_CHANNEL_2, value);
            delayMicroseconds(100);
        }
        delay(200);
    }
    
    Serial.println("Test complete");
}