# Getting Started Guide

## Quick Start (5 Minutes)

1. **Flash the device**: Upload firmware to ESP32-2432S028R
2. **Prepare SD card**: Format as FAT32, create `/audio/` folder  
3. **Generate audio**: Run `python python/generate_audio.py`
4. **Copy files**: Move generated `/audio/` folder to SD card
5. **Power on**: Device is ready for use!

## Detailed Setup Process

### Prerequisites

#### Hardware
- ESP32-2432S028R development board ($15-20)
- MicroSD card (8-32GB, FAT32 formatted)
- USB-C cable for programming
- Computer with PlatformIO IDE

#### Software  
- [PlatformIO IDE](https://platformio.org/install/ide?install=vscode) (VS Code extension)
- Python 3.7+ (for audio generation)
- Git (for cloning repository)

### Step 1: Development Environment Setup

#### Install PlatformIO
```bash
# Install VS Code first, then add PlatformIO extension
# Or install PlatformIO Core directly:
pip install platformio
```

#### Clone Repository
```bash
git clone <repository-url>
cd "TFT touchscreen For PECS"
```

#### Install Python Dependencies
```bash
cd python
pip install -r requirements.txt
```

### Step 2: Hardware Preparation

#### SD Card Setup
1. Format microSD card as FAT32 (not exFAT)
2. Insert into ESP32-2432S028R SD slot
3. We'll add content in Step 4

#### Connect Hardware
1. Connect ESP32-2432S028R to computer via USB-C
2. Verify device is recognized by computer
3. Note the COM port (Windows) or device path (Linux/Mac)

### Step 3: Firmware Build and Upload

#### Build Project
```bash
# In project root directory
platformio run
```

#### Upload Firmware
```bash
# Upload to connected ESP32
platformio run --target upload

# Or specify port manually
platformio run --target upload --upload-port COM3
```

#### Verify Upload
```bash
# Monitor serial output
platformio device monitor --baud 115200
```

Expected boot sequence:
```
================================
ESP32 PECS System Starting...
================================
LVGL Version: V9.1.0
Initializing LVGL...
Initializing TFT display...
Initializing touchscreen...
AudioPlayer initialized successfully!
Setup Complete! System Ready.
================================
```

### Step 4: Content Creation

#### Edit Phrases
Edit `data/phrases.txt` with your desired phrases:
```
Hello|Hello there
Help|I need help
Thank You|Thank you very much
Water|I want water
Food|I'm hungry
More|I want more
```

Format: `Display Text|Speech Text`

#### Generate Audio Files
```bash
cd python
python generate_audio.py
```

This creates:
- `/audio/` folder with RAW audio files
- `audio_index.txt` with metadata
- Individual `.txt` files with phrase info

#### Copy to SD Card
1. Copy entire `/audio/` folder to SD card root
2. Optional: Copy `phrases.txt` to SD card root
3. Safely eject SD card and insert into ESP32

### Step 5: First Run

#### Power On Device
1. Insert SD card into ESP32
2. Connect power via USB
3. Device should boot and show button grid

#### Test Functionality
1. **Touch test**: Touch buttons to play audio
2. **Navigation test**: Use Prev/Next buttons
3. **Serial monitor**: Check for any error messages

#### Expected Behavior
- Display shows 3×2 grid of buttons (6 per page)
- Button labels match your phrase display text
- Touching buttons plays corresponding audio
- Navigation works between pages if >6 phrases

### Step 6: Customization

#### Modify Grid Layout
Edit `src/ui/ui_config.h`:
```cpp
#define GRID_COLS 4  // Change to 4 columns
#define GRID_ROWS 3  // Change to 3 rows
// Results in 12 buttons per page
```

#### Adjust Audio Settings
Edit `src/audio/AudioDAC.h`:
```cpp
#define DMA_BUFFER_SIZE  1024    // Larger buffer for smoother audio
#define MAX_PHRASE_SIZE (44100 * 10 * 2)  // Support 10-second phrases
```

#### Modify Touch Calibration
Edit `src/main.cpp` around line 69:
```cpp
data->point.x = map(p.x, 200, 3800, 0, screenWidth);
data->point.y = map(p.y, 300, 3900, 0, screenHeight);
```

Adjust the mapping values (200, 3800, 300, 3900) based on your touch response.

## Troubleshooting

### Build Issues

#### "Platform not found"
```bash
platformio platform install espressif32
```

#### "Library not found"
```bash
platformio lib install
# Or manually install missing libraries
```

### Hardware Issues

#### Device not detected
- Check USB cable (data cable, not charge-only)
- Try different USB port
- Install ESP32 drivers if needed

#### Upload failed
- Hold BOOT button while uploading
- Check correct board selection in platformio.ini
- Verify COM port is correct

### Runtime Issues

#### SD card not detected
- Reformat as FAT32 (not exFAT)
- Check SD card size (32GB maximum recommended)
- Verify card is fully inserted

#### No audio output
- Check serial monitor for error messages
- Verify `/audio/` folder exists on SD card
- Test with `dac phrase_000.raw` serial command

#### Touch not working
- Check serial monitor for touch coordinates
- Adjust touch calibration values in main.cpp
- Test with known good touch points

### Audio Generation Issues

#### Python script fails
```bash
# Upgrade pip and reinstall requirements
python -m pip install --upgrade pip
pip install -r requirements.txt
```

#### "No module named 'gtts'"
```bash
pip install gtts pydub numpy
```

#### Poor audio quality
- Edit `python/generate_audio.py`
- Increase sample rate to 44100
- Add volume boost: `audio = audio + 6`  # +6dB

## Serial Commands Reference

Connect to serial monitor at 115200 baud for testing:

```
help          - Show all commands
test          - Test audio system
play 0        - Play phrase by index
dac file.raw  - Test I²S audio playback  
vol 0.8       - Set volume (0.0-1.0)
stop          - Stop current audio
sdinfo        - SD card diagnostics
```

## Next Steps

### Basic Usage
- Create more phrases in `data/phrases.txt`
- Regenerate audio files as needed
- Test with target users for feedback

### Advanced Customization
- Modify UI layout for different screen sizes
- Add new audio formats support
- Implement wireless connectivity
- Create custom enclosure

### Development
- See `docs/SOFTWARE_ARCHITECTURE.md` for code details
- See `docs/HARDWARE_SETUP.md` for hardware information
- Check `TECHNICAL_DOCUMENTATION.md` for comprehensive technical documentation

## Support

### Documentation
- `docs/` folder contains detailed guides
- `python/README.md` for audio generation help
- Serial monitor provides real-time diagnostics

### Common Solutions
- Most issues are SD card related (format, files, connections)
- Audio problems usually involve file format or hardware connections  
- Touch issues typically require calibration adjustment
- Build problems often need library reinstallation

The system is designed to be robust and provide clear error messages through the serial interface. When in doubt, check the serial monitor output at 115200 baud for detailed diagnostic information.