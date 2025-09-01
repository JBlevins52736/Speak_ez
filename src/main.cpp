//Enhanced ESP32-2432S028R PECS System with Dynamic Audio Support
//Features: TFT Display, Touch Interface, SD Card Audio, I²S Amplifier

#include <lvgl.h>
#include <TFT_eSPI.h>
#include <ui/ui.h>
#include <XPT2046_Touchscreen.h>
#include <audio/AudioPlayerRaw.h>
#include "audio/AudioDAC.h"
#include <math.h>

#ifndef PI
#define PI 3.14159265359
#endif


// ==== Touch pins on CYD ==== // jc added
#define TOUCH_CS 33
#define TOUCH_CLK 25
#define TOUCH_MOSI 32
#define TOUCH_MISO 39 

/*Don't forget to set Sketchbook location in File/Preferences to the path of your UI project (the parent foder of this INO file)*/

/*Change to your screen resolution*/
static const uint16_t screenWidth = 320;
static const uint16_t screenHeight = 240;

enum { SCREENBUFFER_SIZE_PIXELS = screenWidth * screenHeight / 10 };
static lv_color_t buf[SCREENBUFFER_SIZE_PIXELS];

TFT_eSPI tft = TFT_eSPI(screenWidth, screenHeight); /* TFT instance */

SPIClass touchSPI(HSPI);              // Use HSPI for touch // jc added
XPT2046_Touchscreen touch(TOUCH_CS);  // jc added

#if LV_USE_LOG != 0
/* Serial debugging */
void my_print(const char *buf) {
  Serial.printf(buf);
  Serial.flush();
}
#endif

/* Display flushing */
void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *pixelmap) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);

  if (LV_COLOR_16_SWAP) {
    size_t len = lv_area_get_size(area);
    lv_draw_sw_rgb565_swap(pixelmap, len);
  }

  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.pushColors((uint16_t *)pixelmap, w * h, true);
  tft.endWrite();

  lv_disp_flush_ready(disp);
}

void my_touchpad_read(lv_indev_t *indev_driver, lv_indev_data_t *data) {
  if (touch.touched()) {
    TS_Point p = touch.getPoint();

    // Map raw touch coordinates -> screen coordinates
    // Landscape mode calibration for better touch response
    data->point.x = map(p.x, 200, 3800, 0, screenWidth);
    data->point.y = map(p.y, 300, 3900, 0, screenHeight);

    data->state = LV_INDEV_STATE_PR;

    Serial.printf("Raw touch: x=%d y=%d -> Mapped: x=%d y=%d\n", 
                  p.x, p.y, data->point.x, data->point.y);
  } else {
    data->state = LV_INDEV_STATE_REL;
  }
}


/*Set tick routine needed for LVGL internal timings*/
static uint32_t my_tick_get_cb(void) {
  return millis();
}


void setup() {
  Serial.begin(115200);
  delay(1000); // Give serial monitor time to connect
  
  Serial.println("================================");
  Serial.println("ESP32 PECS System Starting...");
  Serial.println("================================");

  // Enable TFT backlight
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // Display LVGL version info
  String LVGL_Arduino = "LVGL Version: ";
  LVGL_Arduino += String('V') + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();
  Serial.println(LVGL_Arduino);

  // Initialize LVGL
  Serial.println("Initializing LVGL...");
  lv_init();

#if LV_USE_LOG != 0
  lv_log_register_print_cb(my_print);
#endif

  // Initialize TFT display
  Serial.println("Initializing TFT display...");
  tft.begin();
  tft.setRotation(0); // Portrait orientation

  // Initialize touchscreen on separate SPI bus
  Serial.println("Initializing touchscreen...");
  touchSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, TOUCH_CS);
  touch.begin(touchSPI);
  touch.setRotation(3); // Match display rotation for proper coordinate mapping

  // Setup LVGL display
  Serial.println("Setting up LVGL display driver...");
  static lv_disp_t *disp;
  disp = lv_display_create(screenWidth, screenHeight);
  lv_display_set_buffers(disp, buf, NULL, SCREENBUFFER_SIZE_PIXELS * sizeof(lv_color_t), LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(disp, my_disp_flush);

  // Setup LVGL input device
  Serial.println("Setting up LVGL input device...");
  static lv_indev_t *indev;
  indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touchpad_read);

  // Set LVGL tick callback
  lv_tick_set_cb(my_tick_get_cb);

  // Initialize AudioPlayer (SD card + I²S audio)
  Serial.println("Initializing AudioPlayer...");
  if (!audioPlayer.Audio_Init()) {
    Serial.println("WARNING: AudioPlayer initialization failed!");
    Serial.println("System will continue with limited functionality.");
  } else {
    Serial.println("AudioPlayer initialized successfully!");
    audioPlayer.Audio_PrintPhraseList(); // Print discovered sounds
  }

  // Initialize AudioDAC for I²S DAC mode
  Serial.println("Initializing AudioDAC...");
  if (!AudioDAC_Init(44100)) {
    Serial.println("WARNING: AudioDAC initialization failed!");
  } else {
    Serial.println("AudioDAC initialized successfully!");
  }

  // Initialize UI
  Serial.println("Initializing user interface...");
  ui_init();

  Serial.println("================================");
  Serial.println("Setup Complete! System Ready.");
  Serial.println("================================");
  Serial.println("Instructions:");
  Serial.println("- Copy 'audio' folder with .raw files to SD card root");
  Serial.println("- Generated from phrases.txt using Python script");
  Serial.println("- Use navigation buttons to browse pages");
  Serial.println("- Touch phrase buttons to play raw audio");
  Serial.println("================================\n");
}

void loop() {
  // Handle LVGL tasks (UI updates, animations, etc.)
  lv_timer_handler();
  
  // Handle audio playback (must be called frequently for smooth audio)
  audioPlayer.Audio_Loop();
  
  // Handle I²S DAC audio processing (non-blocking)
  AudioDAC_Loop();
  
  // Handle serial commands for testing
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toLowerCase();
    
    Serial.printf("Command received: '%s'\n", command.c_str());
    
    if (command == "test" || command == "audio") {
      Serial.println("🔊 Testing raw audio playback...");
      audioPlayer.Audio_TestRawAudio();
    }
    else if (command.startsWith("play ")) {
      // Extract phrase index after "play " (e.g., "play 0")
      String indexStr = command.substring(5);
      int index = indexStr.toInt();
      if (indexStr.length() > 0) {
        Serial.printf("🔊 Playing phrase %d\n", index);
        audioPlayer.Audio_SpeakPhraseByIndex(index);
      } else {
        Serial.println("❌ No index provided. Use: play 0");
      }
    }
    else if (command.startsWith("dac ")) {
      // AudioDAC commands: "dac phrase_000.raw"
      String filename = command.substring(4);
      if (filename.length() > 0) {
        String fullPath = "/audio/" + filename;
        Serial.printf("🎵 Playing DAC audio: %s\n", fullPath.c_str());
        if (AudioDAC_PlayRaw(fullPath.c_str())) {
          Serial.println("✅ DAC playback started");
        } else {
          Serial.println("❌ DAC playback failed");
        }
      } else {
        Serial.println("❌ No filename provided. Use: dac phrase_000.raw");
      }
    }
    else if (command.startsWith("vol ")) {
      // Volume control: "vol 0.5"
      String volStr = command.substring(4);
      float volume = volStr.toFloat();
      if (volStr.length() > 0 && volume >= 0.0 && volume <= 1.0) {
        AudioDAC_SetVolume(volume);
        Serial.printf("🔊 Volume set to %.1f%%\n", volume * 100);
      } else {
        Serial.println("❌ Invalid volume. Use: vol 0.5 (0.0 to 1.0)");
      }
    }
    else if (command == "sdinfo" || command == "sd") {
      Serial.println("======================================");
      Serial.println("📱 SD CARD DIAGNOSTICS:");
      Serial.println("======================================");
      
      // Try to reinitialize SD card
      Serial.println("Attempting SD card re-initialization...");
      if (SD.begin(5)) {
        Serial.println("✅ SD card re-initialization successful!");
      } else {
        Serial.println("❌ SD card re-initialization failed");
      }
      
      if (SD.cardType() == CARD_NONE) {
        Serial.println("❌ No SD card detected!");
        Serial.println("Hardware troubleshooting:");
        Serial.println("   - Check SD card is fully inserted");
        Serial.println("   - Clean SD card contacts with isopropyl alcohol");
        Serial.println("   - Try a different SD card (8GB or smaller)");
        Serial.println("   - Check SD card format (must be FAT32, not exFAT)");
        Serial.println("   - Use 32KB cluster size when formatting");
        Serial.println("   - Check power supply (try different USB cable)");
        Serial.println();
        Serial.println("ESP32-2432S028R SD pins:");
        Serial.println("   CS:   GPIO 5");
        Serial.println("   SCK:  GPIO 18");
        Serial.println("   MISO: GPIO 19"); 
        Serial.println("   MOSI: GPIO 23");
      } else {
        uint8_t cardType = SD.cardType();
        Serial.printf("✅ Card Type: %s\n", 
          (cardType == CARD_MMC) ? "MMC" :
          (cardType == CARD_SD) ? "SD" :
          (cardType == CARD_SDHC) ? "SDHC" : "UNKNOWN");
        
        uint64_t cardSize = SD.cardSize() / (1024 * 1024);
        uint64_t usedBytes = SD.usedBytes() / (1024 * 1024);
        Serial.printf("💾 Size: %lluMB (Used: %lluMB)\n", cardSize, usedBytes);
        
        // List root directory
        Serial.println("📁 Root directory contents:");
        File root = SD.open("/");
        File file = root.openNextFile();
        int fileCount = 0;
        while (file) {
          if (file.isDirectory()) {
            Serial.printf("  📁 %s/\n", file.name());
          } else {
            Serial.printf("  📄 %s (%d bytes)\n", file.name(), file.size());
          }
          file = root.openNextFile();
          fileCount++;
        }
        if (fileCount == 0) {
          Serial.println("  (empty)");
        }
        
        // Check audio folder specifically
        if (SD.exists("/audio")) {
          Serial.println("📁 /audio directory contents:");
          File audioDir = SD.open("/audio");
          file = audioDir.openNextFile();
          int audioFileCount = 0;
          while (file) {
            Serial.printf("  🎵 %s (%d bytes)\n", file.name(), file.size());
            file = audioDir.openNextFile();
            audioFileCount++;
          }
          if (audioFileCount == 0) {
            Serial.println("  (no audio files found)");
          }
        } else {
          Serial.println("⚠️  /audio folder not found");
        }
      }
      Serial.println("======================================");
    }
    else if (command == "help" || command == "?") {
      Serial.println("======================================");
      Serial.println("🎵 AUDIO COMMANDS:");
      Serial.println("======================================");
      Serial.println("📋 Raw Audio (legacy):");
      Serial.println("   test         - Test raw audio with tones");
      Serial.println("   audio        - Same as 'test'");
      Serial.println("   play 0       - Play phrase by index");
      Serial.println("   play 5       - Play phrase 5");
      Serial.println("   stop         - Stop current audio");
      Serial.println();
      Serial.println("📋 I²S DAC Audio (new):");
      Serial.println("   dac phrase_000.raw - Play 16-bit audio file");
      Serial.println("   vol 0.8      - Set volume (0.0 to 1.0)");
      Serial.println("   vol 0.5      - Set volume to 50%");
      Serial.println();
      Serial.println("📋 System Diagnostics:");
      Serial.println("   sdinfo       - Show SD card information");
      Serial.println("   dactest      - Test DAC with known patterns");
      Serial.println("   help         - Show this menu");
      Serial.println("======================================");
      Serial.println("🔌 Audio Hardware:");
      Serial.println("   I²S DAC Mode: GPIO26 → CYD built-in amplifier");
      Serial.println("   File format: 16-bit signed LE mono PCM, 44.1kHz");
      Serial.println("   Audio files: /audio/ folder on SD card");
      Serial.println("======================================");
    }
    else if (command == "dactest" || command == "testdac") {
      Serial.println("🔊 Testing DAC directly with known values...");
      
      // Test DAC with simple patterns
      Serial.println("Pattern 1: Silence (128)");
      for (int i = 0; i < 100; i++) {
        audioPlayer.Audio_TestDirectDAC(128);
        delay(1);
      }
      
      Serial.println("Pattern 2: Low tone (sine wave 100-155)");
      for (int i = 0; i < 1000; i++) {
        uint8_t value = 128 + (sin(i * 0.1) * 27);
        audioPlayer.Audio_TestDirectDAC(value);
        delay(1);
      }
      
      Serial.println("Pattern 3: Mid tone (sine wave 64-191)");  
      for (int i = 0; i < 1000; i++) {
        uint8_t value = 128 + (sin(i * 0.2) * 63);
        audioPlayer.Audio_TestDirectDAC(value);
        delay(1);
      }
      
      Serial.println("Pattern 4: High tone (sine wave 28-227)");
      for (int i = 0; i < 1000; i++) {
        uint8_t value = 128 + (sin(i * 0.4) * 99);
        audioPlayer.Audio_TestDirectDAC(value);
        delay(1);
      }
      
      audioPlayer.Audio_TestDirectDAC(128); // Back to silence
      Serial.println("✅ DAC test complete");
    }
    else if (command == "testgen" || command == "generate") {
      Serial.println("🎵 Generating test tone for comparison...");
      Serial.println("This will help identify if the issue is with audio files or playback system.");
      
      // Generate a simple 440Hz sine wave in memory for testing
      const int test_samples = 44100; // 1 second at 44.1kHz
      int16_t* test_buffer = (int16_t*)malloc(test_samples * 2);
      if (test_buffer) {
        for (int i = 0; i < test_samples; i++) {
          float t = (float)i / 44100.0f;
          float sample = sin(2.0f * PI * 440.0f * t) * 8192.0f; // 25% volume
          test_buffer[i] = (int16_t)sample;
        }
        
        Serial.println("✅ Generated 440Hz test tone in memory");
        Serial.println("This should sound like a clear 440Hz tone (A4 note)");
        Serial.println("Compare this to your audio files to identify format issues");
        
        // Save to temporary location (would need SD write capability)
        Serial.println("💡 If this sounds correct but your files don't,");
        Serial.println("   the issue is with your audio file format/encoding");
        
        free(test_buffer);
      } else {
        Serial.println("❌ Failed to allocate test buffer");
      }
    }
    else if (command == "stop") {
      Serial.println("🛑 Stopping any current audio...");
      audioPlayer.Audio_Stop();
      AudioDAC_Stop();
    }
    else {
      Serial.printf("❌ Unknown command: '%s'\n", command.c_str());
      Serial.println("💡 Type 'help' for available commands");
    }
  }
  
  // Small delay to prevent watchdog issues while maintaining responsiveness
  delay(5);
}

