//Enhanced ESP32-2432S028R PECS System with Dynamic Audio Support
//Features: TFT Display, Touch Interface, SD Card Audio, I²S Amplifier

#include <lvgl.h>
#include <TFT_eSPI.h>
#include <ui/ui.h>
#include <XPT2046_Touchscreen.h>
#include <AudioPlayer.h>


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

/*Read the touchpad*/
// void my_touchpad_read(lv_indev_t *indev_driver, lv_indev_data_t *data) {
//   uint16_t touchX = 0, touchY = 0;

//   bool touched = false;  //tft.getTouch( &touchX, &touchY, 600 );

//   if (!touched) {
//     data->state = LV_INDEV_STATE_REL;
//   } else {
//     data->state = LV_INDEV_STATE_PR;

//     /*Set the coordinates*/
//     data->point.x = touchX;
//     data->point.y = touchY;

//     Serial.print("Data x ");
//     Serial.println(touchX);

//     Serial.print("Data y ");
//     Serial.println(touchY);
//   }
// }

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
    audioPlayer.Audio_PrintPhraseList(); // Print discovered phrases
  }

  // Initialize UI
  Serial.println("Initializing user interface...");
  ui_init();

  Serial.println("================================");
  Serial.println("Setup Complete! System Ready.");
  Serial.println("================================");
  Serial.println("Instructions:");
  Serial.println("- Create 'phrases.txt' file with your text phrases");
  Serial.println("- Use format: 'Display Text|Text to speak' per line");
  Serial.println("- Use navigation buttons to browse pages");
  Serial.println("- Touch phrase buttons to hear TTS speech");
  Serial.println("================================\n");
}

void loop() {
  // Handle LVGL tasks (UI updates, animations, etc.)
  lv_timer_handler();
  
  // Handle audio playback (must be called frequently for smooth audio)
  audioPlayer.Audio_Loop();
  
  // Handle serial commands for testing
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toLowerCase();
    
    Serial.printf("Command received: '%s'\n", command.c_str());
    
    if (command == "test" || command == "tts") {
      Serial.println("🔊 Testing TTS with sample text...");
      audioPlayer.Audio_TestTTS("Hello, this is a test of text to speech");
    }
    else if (command.startsWith("say ")) {
      // Extract text after "say " (e.g., "say Hello world")
      String textToSpeak = command.substring(4);
      if (textToSpeak.length() > 0) {
        Serial.printf("🔊 Speaking: '%s'\n", textToSpeak.c_str());
        audioPlayer.Audio_SpeakText(textToSpeak.c_str());
      } else {
        Serial.println("❌ No text provided. Use: say Hello world");
      }
    }
    else if (command == "help" || command == "?") {
      Serial.println("======================================");
      Serial.println("🎵 TTS AUDIO COMMANDS:");
      Serial.println("======================================");
      Serial.println("📋 Available commands:");
      Serial.println("   test         - Test TTS with sample text");
      Serial.println("   tts          - Same as 'test'");
      Serial.println("   say Hello    - Speak any text after 'say'");
      Serial.println("   say I need help - Speak longer phrases");
      Serial.println("   stop         - Stop current speech");
      Serial.println("   help         - Show this menu");
      Serial.println("======================================");
      Serial.println("🔌 TTS Audio Output:");
      Serial.println("   Using ESP32 built-in DAC (GPIO 26 only)");
      Serial.println("   Connect speaker between GPIO 26 and GND");
      Serial.println("   Or use headphones for testing");
      Serial.println("======================================");
    }
    else if (command == "stop") {
      Serial.println("🛑 Stopping any current audio...");
      audioPlayer.Audio_Stop();
    }
    else {
      Serial.printf("❌ Unknown command: '%s'\n", command.c_str());
      Serial.println("💡 Type 'help' for available commands");
    }
  }
  
  // Small delay to prevent watchdog issues while maintaining responsiveness
  delay(5);
}

// void loop() {
//   lv_timer_handler(); /* let the GUI do its work */

//   if (touch.touched()) {
//     TS_Point p = touch.getPoint();
//     Serial.printf("Touch at: x=%d y=%d\n", p.x, p.y);

//     // Draw a small circle at the touch location
//     tft.fillCircle(p.x, p.y, 3, TFT_RED);
//   }

//   delay(5);
// }