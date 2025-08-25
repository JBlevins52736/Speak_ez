# ESP32 PECS (Picture Exchange Communication System)

Enhanced touchscreen communication system for ESP32-2432S028R with dynamic audio playback, expandable grid layout, and SD card integration.

## Hardware Requirements

- **ESP32-2432S028R Development Board** (Cheap Yellow Display)
- **MAX98357A I²S Amplifier Module**
- **MicroSD Card** (FAT32 formatted, up to 32GB recommended)
- **Speaker** (4-8 ohm, 3-5W recommended)

## Wiring Connections

### MAX98357A I²S Amplifier
- **BCLK** → GPIO 22
- **LRCLK** → GPIO 27  
- **DOUT** → GPIO 35
- **VIN** → 5V (or 3.3V)
- **GND** → GND

### Built-in Components (ESP32-2432S028R)
- **TFT Display**: 320x240 pixels (built-in)
- **Touch Controller**: XPT2046 (built-in)
- **SD Card Slot**: Built-in microSD slot
- **Touch Pins**:
  - CS: GPIO 33
  - CLK: GPIO 25
  - MOSI: GPIO 32
  - MISO: GPIO 39

## Software Features

### 🎵 Dynamic Audio System
- **Format Support**: WAV, MP3, M4A files
- **Auto-Discovery**: Automatically scans SD card for audio files
- **I²S Audio**: High-quality digital audio output via MAX98357A
- **Volume Control**: Adjustable volume levels

### 🔘 Expandable Button Grid
- **Layout**: 3x2 grid (6 buttons per page)
- **Dynamic Sizing**: Automatically calculated button dimensions
- **Flexible Content**: Displays actual sound file names as button labels
- **Smart Labeling**: Converts filenames to user-friendly display names

### 📄 Intelligent Pagination
- **Automatic Calculation**: Pages calculated based on available sounds
- **Navigation Controls**: Previous/Next buttons with state management
- **Page Display**: Shows current page and total pages
- **Edge Case Handling**: Proper handling of first/last page navigation

### 🎮 Enhanced User Interface
- **Touch Response**: Immediate visual and audio feedback
- **Error Handling**: Graceful handling of missing files or SD card issues
- **Status Display**: Real-time display of currently playing sound
- **Serial Debugging**: Comprehensive logging for troubleshooting

## Setup Instructions

### 1. Hardware Assembly
1. Connect MAX98357A amplifier according to wiring diagram
2. Connect speaker to amplifier output
3. Insert formatted microSD card into ESP32-2432S028R slot

### 2. Software Installation
1. Install PlatformIO in VS Code
2. Clone or download this project
3. Open project in PlatformIO
4. Build and upload to ESP32

### 3. Audio File Preparation
1. Create folder named `sounds` on SD card root
2. Copy audio files (.wav, .mp3, .m4a) to `/sounds/` folder
3. Use descriptive filenames (e.g., `hello_world.wav`, `thank_you.mp3`)
4. Files will appear as button labels with underscores converted to spaces

### 4. Usage
1. Power on the device
2. System will automatically scan SD card for audio files
3. Use Previous/Next buttons to navigate between pages
4. Touch sound buttons to play audio
5. Monitor serial output (115200 baud) for debugging information

## File Structure

```
src/
├── main.cpp              # Main application with hardware initialization
├── AudioPlayer.h/cpp     # Audio management and SD card interface
└── ui/                   # User interface components
    ├── ui_config.h       # Grid layout and UI configuration
    ├── ui_Screen1.h/cpp  # Main screen implementation
    ├── ui_events.h/cpp   # Event handlers and pagination logic
    ├── ui.h/cpp         # LVGL UI initialization
    └── ui_helpers.h/cpp  # LVGL utility functions

include/
└── lv_conf.h            # LVGL configuration

platformio.ini           # PlatformIO project configuration
```

## Configuration Options

### Grid Layout (ui_config.h)
- `GRID_COLS`: Number of button columns (default: 3)
- `GRID_ROWS`: Number of button rows (default: 2)
- `BUTTONS_PER_PAGE`: Automatically calculated (COLS × ROWS)

### Audio Settings (AudioPlayer.h)
- `MAX_SOUNDS`: Maximum number of audio files (default: 100)
- `MAX_FILENAME_LENGTH`: Maximum filename length (default: 64)
- Supported formats: WAV, MP3, M4A

### Hardware Pins (main.cpp & AudioPlayer.h)
- I²S pins can be modified in AudioPlayer.h
- Touch pins can be modified in main.cpp
- SD card CS pin: GPIO 5 (built-in)

## Troubleshooting

### SD Card Issues
- Ensure SD card is formatted as FAT32
- Check that `/sounds/` folder exists
- Verify file extensions (.wav, .mp3, .m4a)
- Monitor serial output for SD card initialization status

### Audio Problems
- Check MAX98357A wiring connections
- Verify speaker connection and impedance
- Ensure I²S pins are correctly defined
- Test with different audio file formats

### Touch Issues
- Calibrate touch coordinates if necessary
- Check touch pins configuration
- Monitor serial output for touch events

### Display Problems
- Verify TFT_eSPI library configuration
- Check display resolution settings
- Ensure LVGL configuration matches display

## Serial Monitor Commands

The system provides extensive serial debugging at 115200 baud:
- SD card initialization status
- Audio file discovery results
- Touch event logging
- Page navigation feedback
- Audio playback status

## Extending the System

### Adding More Buttons
1. Modify `GRID_COLS` and `GRID_ROWS` in ui_config.h
2. Adjust button dimensions if needed
3. Rebuild and upload

### Adding New Audio Formats
1. Update `supportedExtensions` array in AudioPlayer.cpp
2. Increase `SUPPORTED_EXTENSIONS` count in AudioPlayer.h
3. Ensure ESP32-audioI2S library supports the format

### Custom Button Labels
- Create custom display names by modifying `extractDisplayName()` function
- Implement custom label mapping if needed

## Libraries Used

- **LVGL 9.1.0**: Advanced graphics library
- **TFT_eSPI 2.5.0**: TFT display driver
- **XPT2046_Touchscreen**: Touch controller driver  
- **ESP32-audioI2S**: I²S audio playback library

## License

Open source project - feel free to modify and distribute.

## Support

For issues and questions, check the serial monitor output for debugging information. Most problems are related to SD card setup or hardware connections.