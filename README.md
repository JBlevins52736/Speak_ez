# ESP32 TTS Communication Device

A touchscreen-based Text-to-Speech (TTS) communication device inspired by PECS (Picture Exchange Communication System) for individuals with speech impediments or nonverbal communication needs.

## Features

- **Dual Audio System**: 8-bit legacy DAC + 16-bit I²S audio processing
- **Dynamic UI**: 3×2 button grid with automatic pagination
- **SD Card Integration**: Hot-reload audio content from SD card
- **Touch Interface**: Calibrated resistive touch with LVGL
- **Serial Commands**: Comprehensive testing and debugging interface
- **Professional Audio**: 44.1kHz 16-bit audio with fade transitions

## Hardware Requirements

- **ESP32-2432S028R** (Cheap Yellow Display) - $15
- **MicroSD Card** (FAT32 formatted, 8-32GB)
- **Speaker** (built-in amplifier on CYD board)

## Quick Start

### 1. Hardware Setup
1. Insert formatted microSD card into ESP32-2432S028R slot
2. Connect speaker to built-in amplifier (optional - has built-in speaker)

### 2. Software Setup
1. Install PlatformIO in VS Code
2. Clone this repository
3. Build and upload: `platformio run --target upload`

### 3. Content Creation
1. Edit `data/phrases.txt` with your phrases
2. Install Python requirements: `pip install -r python/requirements.txt`
3. Generate audio files: `python python/generate_audio.py`
4. Copy generated `audio/` folder to SD card root

### 4. Usage
- Touch phrase buttons to play audio
- Use navigation buttons for multiple pages
- Monitor serial output (115200 baud) for debugging

## File Structure

```
├── src/
│   ├── main.cpp              # Hardware initialization & main loop
│   ├── audio/                # Audio processing system
│   │   ├── AudioPlayerRaw.cpp # Legacy 22kHz audio system
│   │   ├── AudioPlayerRaw.h   # Legacy audio header
│   │   ├── AudioDAC.cpp       # Advanced 44.1kHz I²S audio
│   │   └── AudioDAC.h         # Advanced audio header
│   └── ui/                   # LVGL user interface
├── python/                   # Audio generation tools
│   ├── generate_audio.py     # Python TTS audio generator
│   ├── requirements.txt      # Python dependencies
│   └── README.md            # Audio generation guide
├── docs/                     # Documentation
│   ├── GETTING_STARTED.md    # Quick setup guide
│   ├── HARDWARE_SETUP.md     # Hardware assembly guide
│   └── SOFTWARE_ARCHITECTURE.md # Technical architecture
├── data/
│   └── phrases.txt           # Source phrases for TTS generation
└── TECHNICAL_DOCUMENTATION.md # Comprehensive technical documentation
```

## Serial Commands

Connect at 115200 baud for testing:
- `test` - Test audio system
- `play 0` - Play phrase by index
- `dac phrase_000.raw` - Play I²S audio file
- `vol 0.8` - Set volume (0.0-1.0)
- `sdinfo` - SD card diagnostics
- `help` - Show all commands

## Audio Formats

- **Legacy System**: 8-bit RAW, 22kHz mono (simple DAC)
- **Advanced System**: 16-bit RAW, 44.1kHz mono (I²S with DMA)
- **Generated Files**: High-quality TTS via Google Text-to-Speech

## Configuration

- **Grid Layout**: `src/ui/ui_config.h` (3×2 default, 6 buttons per page)
- **Audio Settings**: `src/audio/AudioPlayerRaw.h` (up to 100 phrases)
- **Hardware Pins**: `src/main.cpp` (touch pins, audio output GPIO26)

## Development Status

✅ **PRODUCTION READY** - Complete hardware/software integration with:
- Dual audio architecture (legacy + advanced)
- Dynamic content management from SD card
- Comprehensive error handling and diagnostics
- Serial interface for testing and validation
- Professional audio quality with fade processing

## Technical Documentation

See [TECHNICAL_DOCUMENTATION.md](TECHNICAL_DOCUMENTATION.md) for comprehensive technical details including:
- Complete architecture documentation
- Hardware specifications and pin mappings
- Software development workflow
- Audio processing implementation
- Troubleshooting and debugging guides

## License

Open source - feel free to modify and distribute for communication assistance applications.