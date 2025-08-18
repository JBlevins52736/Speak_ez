// =======================================================================
// User_Setup.h for ESP32-2432S028R "Cheap Yellow Display" (CYD)
// TFT_eSPI configuration
// =======================================================================

// -----------------------------------------------------------------------
// Display driver
// -----------------------------------------------------------------------
#define ILI9341_DRIVER        // CYD uses an ILI9341 TFT controller

// -----------------------------------------------------------------------
// Display size (physical pixel dimensions of the panel)
// -----------------------------------------------------------------------
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// -----------------------------------------------------------------------
// Pin mapping for the CYD (ESP32-2432S028)
// -----------------------------------------------------------------------
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1    // Not connected on CYD (use software reset)
#define TFT_BL   21    // Backlight control pin
#define TOUCH_CS  33   
// -----------------------------------------------------------------------
// SPI settings
// -----------------------------------------------------------------------
#define SPI_FREQUENCY   40000000     // 40MHz for ILI9341
#define SPI_READ_FREQUENCY 20000000  // Read speed (touch or read pixel data)
#define SPI_TOUCH_FREQUENCY 2500000  // Only if using touch

// -----------------------------------------------------------------------
// Fonts to include (uncomment those you need)
// -----------------------------------------------------------------------
#define LOAD_GLCD       // Font 1. Original Adafruit 8 pixel font
#define LOAD_FONT2      // Small 16 pixel high font
#define LOAD_FONT4      // Medium 26 pixel high font
#define LOAD_FONT6      // Large 48 pixel font
#define LOAD_FONT7      // 7 segment 48 pixel font
#define LOAD_FONT8      // Large 75 pixel font
#define LOAD_GFXFF      // FreeFonts from Adafruit_GFX

// -----------------------------------------------------------------------
// Smooth fonts (optional, uses more flash/RAM)
// -----------------------------------------------------------------------
#define SMOOTH_FONT

// -----------------------------------------------------------------------
// Optional: Invert display colors (uncomment if colors look wrong)
// -----------------------------------------------------------------------
// #define TFT_INVERSION_ON
// -----------------------------------------------------------------------

// End of User_Setup.h
// =======================================================================
