# Technical Documentation

This file provides comprehensive technical documentation for the ESP32 TTS Communication Device project.

## Project Overview

ESP32-based Picture Exchange Communication System (PECS) with touchscreen interface, SD card audio storage, and I²S digital audio output. The system uses a 320x240 TFT display with touch interface for communication assistance.

## Build and Development Commands

### Core PlatformIO Commands
```bash
# Build project
platformio run

# Upload to ESP32
platformio run --target upload

# Monitor serial output (115200 baud)
platformio device monitor

# Clean build
platformio run --target clean

# Update libraries
platformio lib update
```

### Serial Testing Commands
When connected via serial monitor, these commands are available:
- `test` or `tts` - Test TTS with sample text
- `say [text]` - Speak any text via TTS (e.g., "say Hello world")
- `stop` - Stop current audio playback
- `help` - Show available commands

## Architecture Overview

### Hardware Platform
- **Board**: ESP32-2432S028R (Cheap Yellow Display)
- **Display**: 320x240 TFT with XPT2046 touch controller
- **Audio**: I²S digital audio via MAX98357A amplifier
- **Storage**: SD card for audio files and configuration

### Core Components

**main.cpp**: Hardware initialization and main loop
- LVGL display driver setup
- XPT2046 touch interface configuration
- AudioPlayer initialization and loop handling
- Serial command interface for testing

**AudioPlayer Class** (`AudioPlayer.h/cpp`):
- Text-to-Speech (TTS) using ESP8266SAM library
- SD card audio file management and discovery
- I²S audio output through built-in DAC (GPIO 26)
- Phrase loading from `/phrases.txt` file
- Support for display text | TTS text format

**UI System** (`src/ui/`):
- **ui_config.h**: Grid layout configuration (3x2 button layout, 6 buttons per page)
- **ui_Screen1.h/cpp**: Dynamic button grid implementation
- **ui_events.h/cpp**: Touch event handling and pagination logic
- **ui_helpers.h/cpp**: LVGL utility functions
- **ui.h/cpp**: LVGL initialization and display setup

### Key Architecture Decisions

**Mixed C/C++ Architecture**: 
- AudioPlayer uses C++ classes and STL for complex audio management
- UI system uses C-compatible LVGL API for graphics
- Headers cleaned of `extern "C"` blocks to avoid template compilation conflicts

**Dynamic Content System**:
- Buttons created/destroyed dynamically based on available phrases
- Automatic pagination calculation: `pages = ceil(totalPhrases / BUTTONS_PER_PAGE)`
- Real-time content updates when navigating between pages

**Audio Architecture**:
- TTS system using ESP32 built-in DAC (GPIO 26 only available pin)
- `phrases.txt` format: `Display Text|Text to speak` per line
- Automatic file discovery and phrase parsing on boot

### Critical Configuration

**Touch Calibration** (`main.cpp:63-64`):
```cpp
data->point.x = map(p.x, 200, 3800, 0, screenWidth);
data->point.y = map(p.y, 300, 3900, 0, screenHeight);
```

**Grid Layout** (`ui_config.h`):
- `GRID_COLS = 3`, `GRID_ROWS = 2` (6 buttons per page)
- Button dimensions auto-calculated based on screen size and margins
- Pagination system handles any number of phrases

**Audio Hardware Pins**:
- DAC Output: GPIO 26 (built-in DAC channel 2)
- Touch pins: CS=33, CLK=25, MOSI=32, MISO=39

## File Structure and Dependencies

### Source Organization
```
src/
├── main.cpp              # Hardware init, main loop, serial interface
├── audio/                # Audio processing systems
│   ├── AudioPlayerRaw.h/cpp  # Legacy 8-bit audio system (22kHz DAC)
│   └── AudioDAC.h/cpp        # Advanced I²S 16-bit audio system (44.1kHz)
└── ui/                   # LVGL-based user interface
    ├── ui_config.h       # Layout constants and configuration
    ├── ui.h/cpp         # LVGL initialization 
    ├── ui_Screen1.h/cpp  # Main screen with dynamic buttons
    ├── ui_events.h/cpp   # Event handlers and pagination
    └── ui_helpers.h/cpp  # LVGL utilities
```

### Key Library Dependencies (platformio.ini)
- `lvgl/lvgl@^9.1.0` - Graphics library
- `bodmer/TFT_eSPI@^2.5.0` - Display driver  
- `XPT2046_Touchscreen` - Touch controller (GitHub direct)
- Built-in ESP32 I²S/DAC - Audio output (no external libs required)

### SD Card Structure
```
SD Card Root/
├── audio/                # Audio files directory (REQUIRED)
│   ├── phrase_000.raw    # Generated 16-bit PCM audio files
│   ├── phrase_001.raw    # From Python TTS generation script
│   ├── ...               # Up to 100 phrases supported
│   └── audio_index.txt   # Master index (optional, auto-generated)
└── phrases.txt           # Text definitions (optional, legacy format)
```

## Common Development Tasks

### Adding New Phrases
1. Edit `data/phrases.txt` locally using format: `Button Text|Text to Speak`
2. Run `python python/generate_audio.py` to create audio files
3. Copy generated `/audio/` folder to SD card root
4. System auto-detects new files on reboot

### Modifying Grid Layout
1. Edit `GRID_COLS` and `GRID_ROWS` in `ui_config.h`
2. Button dimensions recalculate automatically
3. Pagination adjusts to new layout

### Touch Calibration
1. Monitor serial output for touch coordinates
2. Adjust mapping values in `my_touchpad_read()` function in `main.cpp`
3. Test with known screen positions

### Audio System Changes
1. TTS modifications: Edit `AudioPlayer.cpp`
2. Hardware pins: Modify `AudioPlayer.h` definitions
3. Audio format support: Update `supportedExtensions` array

## Build Requirements and Known Issues

### Compilation Notes
- LVGL 9.1.0 requires explicit type casting for flags
- Mixed C/C++ headers require careful include ordering
- `extern "C"` blocks removed from UI headers to avoid template conflicts

### Hardware Requirements
- ESP32 board with sufficient flash memory
- SD card formatted as FAT32
- MAX98357A I²S amplifier for audio output
- Speaker: 4-8 ohm, 3-5W recommended

### Testing Approach
1. Serial monitor verification at 115200 baud
2. Hardware component testing (display, touch, audio, SD card)
3. UI functionality testing (buttons, pagination, touch response)
4. Audio playback testing (TTS quality, volume, formats)

## Memory and Performance Considerations

- **Phrase Limit**: 100 phrases maximum (`MAX_PHRASES` in `AudioPlayer.h`)
- **Filename Length**: 128 characters max (`MAX_PHRASE_LENGTH`)
- **Button Layout**: 6 buttons per page (3x2 grid)
- **Audio Buffer**: Optimized for ESP32 memory constraints
- **Touch Response**: < 100ms target for button press feedback

## Debugging and Serial Output

System provides comprehensive serial logging:
- Boot sequence and component initialization
- SD card detection and phrase loading
- Touch event coordinates and mapping
- Audio playback status and errors
- Page navigation and button updates

Monitor at 115200 baud for full diagnostic information.