# Software Architecture Documentation

## System Overview

The ESP32 TTS Communication Device uses a modular architecture combining C++ audio processing with C-compatible LVGL graphics, designed for real-time communication assistance.

## Architecture Layers

```
┌─────────────────────────────────────┐
│           Application Layer         │
│     (Serial Commands, Main Loop)    │
├─────────────────────────────────────┤
│            UI Framework             │
│        (LVGL + Touch Input)         │
├─────────────────────────────────────┤
│           Audio System              │
│   (Dual: Legacy DAC + I²S Audio)    │
├─────────────────────────────────────┤
│        Hardware Abstraction         │
│  (TFT_eSPI, XPT2046, ESP32 APIs)    │
├─────────────────────────────────────┤
│          Hardware Platform          │
│        (ESP32-2432S028R)            │
└─────────────────────────────────────┘
```

## Core Components

### 1. Main Application (`src/main.cpp`)
```cpp
// Primary responsibilities:
- Hardware initialization (display, touch, SD card)
- LVGL display and input driver setup
- Audio system initialization
- Main event loop coordination
- Serial command interface for debugging/testing
```

### 2. Audio System (Dual Architecture)

#### Legacy Audio (`src/audio/AudioPlayerRaw.h/cpp`)
```cpp
class AudioPlayerRaw {
    // 8-bit DAC audio system
    // 22kHz sample rate
    // Simple streaming from SD card
    // Phrase management and pagination
    // Compatible with older ESP32 audio workflows
};
```

#### Advanced Audio (`src/audio/AudioDAC.h/cpp`)
```cpp
// I²S DAC Mode Functions
bool AudioDAC_Init(uint32_t sample_rate_hz);
bool AudioDAC_PlayRaw(const char* path);
void AudioDAC_Loop();  // Non-blocking DMA buffer management

// Features:
// - 16-bit audio processing
// - 44.1kHz sample rate  
// - DMA-based streaming
// - Fade in/out transitions
// - WAV header detection
```

### 3. User Interface System (`src/ui/`)

#### Configuration (`ui_config.h`)
```cpp
#define GRID_COLS 3
#define GRID_ROWS 2
#define BUTTONS_PER_PAGE (GRID_COLS * GRID_ROWS)  // 6 buttons

// Dynamic button sizing calculations
// Layout dimensions and spacing
// Pagination constants
```

#### Screen Management (`ui_Screen1.h/cpp`)
```cpp
// Dynamic button grid implementation
// Real-time content updates based on SD card
// Pagination logic for multiple pages
// Button state management
```

#### Event Handling (`ui_events.h/cpp`)  
```cpp
// Touch event callbacks
// Navigation between pages
// Audio playback triggers
// Button press handling
```

## Data Flow

### 1. Boot Sequence
```
Power On
    ↓
Hardware Init (Display, Touch, SD)
    ↓
Audio System Init (DAC + I²S)
    ↓
SD Card Scan (Load phrases)
    ↓
UI Creation (Dynamic buttons)
    ↓
Main Loop (Event handling)
```

### 2. Audio Playback Flow
```
Button Press
    ↓
Event Handler (ui_events.cpp)
    ↓
Audio System (AudioDAC_PlayRaw)
    ↓
File Loading (SD card)
    ↓
DMA Streaming (AudioDAC_Loop)
    ↓
DAC Output (GPIO26)
    ↓
Speaker Output
```

### 3. Content Management Flow
```
SD Card (/audio/ folder)
    ↓
File Discovery (AudioPlayerRaw::loadAudioIndex)
    ↓
Phrase List Creation
    ↓
Pagination Calculation
    ↓
Dynamic Button Generation
    ↓
UI Update (Current page content)
```

## Memory Management

### Static Allocations
```cpp
// LVGL display buffer
static lv_color_t buf[SCREENBUFFER_SIZE_PIXELS];

// Audio buffer for I²S system
static int16_t* g_audio_buffer = malloc(MAX_PHRASE_SIZE);

// Phrase management
std::vector<PhraseItem> phraseList;  // Up to 100 phrases
```

### Dynamic Allocations
- Audio file buffers (allocated per playback)
- LVGL objects (buttons, labels) created/destroyed per page
- Temporary buffers for audio processing

## Threading Model

### Single-Threaded Design
- Main loop handles all tasks sequentially
- Non-blocking I/O operations
- LVGL timer-based updates
- Audio streaming via polling (AudioDAC_Loop)

### Critical Timing Requirements
- LVGL timer handler: Called every 5ms minimum
- Audio loop: Called continuously for smooth playback
- Touch processing: <100ms response time target
- SD card operations: Async where possible

## File System Integration

### SD Card Structure
```
/audio/                    # Audio files directory
├── phrase_000.raw         # 16-bit PCM audio files
├── phrase_001.raw         # Generated from Python TTS
├── ...
├── audio_index.txt        # Metadata (optional)
└── [up to 100 files]

/phrases.txt               # Legacy text definitions (optional)
```

### File Format Support
- **Primary**: RAW PCM (16-bit signed LE, mono, 44.1kHz)
- **Legacy**: RAW PCM (8-bit unsigned, mono, 22kHz)
- **Auto-detection**: WAV header detection and skipping

## Error Handling Strategy

### Graceful Degradation
1. **SD Card Failure**: Continue with default phrases
2. **Audio File Missing**: Skip to next valid file
3. **Memory Allocation Failure**: Reduce buffer sizes
4. **Touch Calibration Issues**: Fall back to default mapping

### Diagnostic Features
- Comprehensive serial logging (115200 baud)
- Real-time system status reporting
- Audio file validation and statistics
- Memory usage monitoring

## Performance Optimizations

### Audio Processing
- DMA-based I²S streaming (reduces CPU load)
- Pre-loading audio files into RAM
- Fade processing in real-time
- Non-blocking file operations

### UI Rendering
- Partial screen updates via LVGL
- Efficient button state management
- Lazy loading of page content
- Optimized touch coordinate mapping

### Memory Usage
- Fixed-size buffers where possible
- STL containers with capacity limits
- Careful object lifecycle management
- Heap fragmentation avoidance

## Configuration Management

### Build-Time Configuration
```ini
# platformio.ini
build_flags = 
    -DLV_CONF_INCLUDE_SIMPLE    # LVGL configuration
    -Iinclude                   # Include paths
    -Ilib/ui                    # UI library path
```

### Runtime Configuration
- Button grid layout (ui_config.h)
- Audio quality settings (AudioDAC.h)
- Memory limits and buffer sizes
- Touch calibration values

## Testing and Validation

### Serial Interface Commands
```
test        - Audio system test
play 0      - Play specific phrase
dac file.raw - Test I²S audio
vol 0.8     - Volume control
sdinfo      - SD card diagnostics
help        - Command reference
```

### Automated Validation
- Boot sequence verification
- Audio file format validation
- Touch calibration checking  
- Memory leak detection

## Future Extensibility

### Modular Design Benefits
- Easy addition of new audio formats
- Expandable UI layouts (modify GRID_COLS/GRID_ROWS)
- Additional input methods (buttons, encoders)
- Wireless connectivity (Wi-Fi, Bluetooth)

### API Stability
- Clean separation between audio and UI systems
- Stable interfaces for external integration
- Backward compatibility with existing audio files
- Extensible configuration system

This architecture provides a robust, maintainable foundation for assistive communication technology while maintaining real-time performance requirements.