# Serial Debugging Guide

Complete reference for all serial debugging functions and commands in the ESP32 TTS Communication Device.

## Connection Setup

**Baud Rate**: 115200  
**Port**: Check Device Manager (Windows) or `ls /dev/tty*` (Linux/Mac)

### PlatformIO Monitor
```bash
platformio device monitor --baud 115200
```

### Alternative Tools
- Arduino IDE Serial Monitor
- PuTTY, minicom, screen
- VS Code Serial Monitor extension

## Boot Sequence Messages

### Normal Boot (Expected Output)
```
================================
ESP32 PECS System Starting...
================================
LVGL Version: V9.1.0
Initializing LVGL...
Initializing TFT display...
Initializing touchscreen...
Setting up LVGL display driver...
Setting up LVGL input device...
Initializing AudioPlayer...
=== Raw Audio Player Initialization ===
Initializing SD card filesystem...
Using SD card CS pin: GPIO 5
SD init attempt 1/4 (simple)... SUCCESS!
Verifying SD card filesystem...
✅ SD Card Type: SDHC
✅ SD Card Size: 32000MB
✅ Found /audio folder on SD card
Initializing built-in DAC... OK (Built-in DAC GPIO 26)
Loading phrases and audio files...
Looking for audio index file...
Loaded 24 phrases from audio index
Added phrase: 'Hello' -> phrase_000.raw (42156 bytes, 1.9s)
Added phrase: 'Help' -> phrase_001.raw (38267 bytes, 1.7s)
...
=== Raw Audio Player Initialized Successfully ===

Initializing AudioDAC...
Initializing AudioDAC at 44100 Hz...
AudioDAC: Free heap before allocation: 245632 bytes
AudioDAC: Requesting buffer size: 441000 bytes
AudioDAC: Successfully allocated 441000 bytes, remaining heap: 195432 bytes
AudioDAC: Initialization successful
Initializing user interface...
================================
Setup Complete! System Ready.
================================
Instructions:
- Copy 'audio' folder with .raw files to SD card root
- Generated from phrases.txt using Python script
- Use navigation buttons to browse pages
- Touch phrase buttons to play raw audio
================================
```

## Interactive Serial Commands

### Audio Testing Commands

#### `test` or `audio`
Test the legacy raw audio system with generated tones.
```
🔊 Testing raw audio playback...
=== Raw Audio Test ===
Generating test tone...
Test complete
```

#### `play <index>`
Play a specific phrase by index number.
```
🔊 Playing phrase 0
🔊 Playing phrase 0: 'Hello' (phrase_000.raw)
Opening audio file: /audio/phrase_000.raw
Started playback: 42156 bytes, ~1.9s
Sample 0: 128 (0x80)
Sample 1: 134 (0x86)
...
Audio Stats: 1000 samples, min=98, max=158, avg=128, non-zero=856 (85.6%)
✅ Raw audio playback complete
```

#### `dac <filename>`
Play 16-bit audio file using advanced I²S system.
```
🎵 Playing DAC audio: /audio/phrase_000.raw
AudioDAC: Loading /audio/phrase_000.raw
AudioDAC: First 16 bytes: 80 00 86 00 8C 00 92 00 98 00 9E 00 A4 00 AA 00
AudioDAC: Sample range (first 100): -12456 to 11234
AudioDAC: Loaded 21078 samples (42156 bytes), starting playbook
✅ DAC playback started
```

### Volume Control

#### `vol <0.0-1.0>`
Set audio volume (software scaling).
```
🔊 Volume set to 80.0%
AudioDAC: Volume set to 80.0%
```

### System Diagnostics

#### `sdinfo` or `sd`
Complete SD card diagnostic information.
```
======================================
📱 SD CARD DIAGNOSTICS:
======================================
Attempting SD card re-initialization...
✅ SD card re-initialization successful!
✅ Card Type: SDHC
💾 Size: 32000MB (Used: 2048MB)
📁 Root directory contents:
  📁 audio/
  📄 phrases.txt (1024 bytes)
📁 /audio directory contents:
  🎵 phrase_000.raw (42156 bytes)
  🎵 phrase_001.raw (38267 bytes)
  🎵 phrase_002.raw (45123 bytes)
  ...
======================================
```

#### SD Card Error States
```
❌ No SD card detected!
Hardware troubleshooting:
   - Check SD card is fully inserted
   - Clean SD card contacts with isopropyl alcohol
   - Try a different SD card (8GB or smaller)
   - Check SD card format (must be FAT32, not exFAT)
   - Use 32KB cluster size when formatting
   - Check power supply (try different USB cable)

ESP32-2432S028R SD pins:
   CS:   GPIO 5
   SCK:  GPIO 18
   MISO: GPIO 19
   MOSI: GPIO 23
```

### Advanced Testing

#### `dactest` or `testdac`
Test DAC with known waveform patterns.
```
🔊 Testing DAC directly with known values...
Pattern 1: Silence (128)
Pattern 2: Low tone (sine wave 100-155)
Pattern 3: Mid tone (sine wave 64-191)
Pattern 4: High tone (sine wave 28-227)
✅ DAC test complete
```

#### `testgen` or `generate`
Generate test tone in memory for comparison.
```
🎵 Generating test tone for comparison...
This will help identify if the issue is with audio files or playback system.
✅ Generated 440Hz test tone in memory
This should sound like a clear 440Hz tone (A4 note)
Compare this to your audio files to identify format issues
💡 If this sounds correct but your files don't,
   the issue is with your audio file format/encoding
```

### Control Commands

#### `stop`
Stop any currently playing audio.
```
🛑 Stopping any current audio...
Raw audio playback stopped
AudioDAC: Stopping playback
```

#### `help` or `?`
Display complete command reference.
```
======================================
🎵 AUDIO COMMANDS:
======================================
📋 Raw Audio (legacy):
   test         - Test raw audio with tones
   audio        - Same as 'test'
   play 0       - Play phrase by index
   play 5       - Play phrase 5
   stop         - Stop current audio

📋 I²S DAC Audio (new):
   dac phrase_000.raw - Play 16-bit audio file
   vol 0.8      - Set volume (0.0 to 1.0)
   vol 0.5      - Set volume to 50%

📋 System Diagnostics:
   sdinfo       - Show SD card information
   dactest      - Test DAC with known patterns
   help         - Show this menu
======================================
🔌 Audio Hardware:
   I²S DAC Mode: GPIO26 → CYD built-in amplifier
   File format: 16-bit signed LE mono PCM, 44.1kHz
   Audio files: /audio/ folder on SD card
======================================
```

## Touch Interface Debug Messages

### Button Press Events
```
=== SOUND BUTTON CLICKED ===
→ Button Index: 0
→ Current Page: 1
→ Global Index: 0
→ Display Text: Hello
→ Speech Text: Hello there
→ Speech Started: YES
🔊 Playing phrase 0: 'Hello' (phrase_000.raw)
============================
```

### Touch Coordinate Mapping
```
Raw touch: x=1250 y=2100 -> Mapped: x=120 y=180
```

### Navigation Events
```
=== NEXT PAGE ===
→ Current Page: 1 of 4
→ Navigated to Page: 2
=== REFRESHING SOUND INTERFACE ===
Updated button content for page 2 (6 sounds)
================

=== PREVIOUS PAGE ===
→ Current Page: 2 of 4
→ Already at first page
===================
```

## Audio System Debug Messages

### AudioPlayerRaw (Legacy System)

#### Initialization Sequence
```
=== Raw Audio Player Initialization ===
Initializing SD card filesystem...
Using SD card CS pin: GPIO 5
SD init attempt 1/4 (simple)... SUCCESS!
✅ SD Card Type: SDHC
✅ SD Card Size: 32000MB
✅ Found /audio folder on SD card
Initializing built-in DAC... OK (Built-in DAC GPIO 26)
```

#### Phrase Loading
```
Loading phrases and audio files...
Looking for audio index file...
Loaded 24 phrases from audio index
Added phrase: 'Hello' -> phrase_000.raw (42156 bytes, 1.9s)
Warning: Audio file not found: /audio/phrase_099.raw
=== Raw Audio Player Initialized Successfully ===
```

#### Playback Statistics
```
🔊 Playing phrase 0: 'Hello' (phrase_000.raw)
Opening audio file: /audio/phrase_000.raw
Started playback: 42156 bytes, ~1.9s
Sample 0: 128 (0x80)
Audio Stats: 1000 samples, min=98, max=158, avg=128, non-zero=856 (85.6%)
✅ Raw audio playbook complete
```

### AudioDAC (Advanced I²S System)

#### Initialization
```
Initializing AudioDAC at 44100 Hz...
AudioDAC: Free heap before allocation: 245632 bytes
AudioDAC: Requesting buffer size: 441000 bytes
AudioDAC: Successfully allocated 441000 bytes, remaining heap: 195432 bytes
AudioDAC: Initialization successful
```

#### File Processing
```
AudioDAC: Loading /audio/phrase_000.raw
AudioDAC: WAV header detected and skipped
AudioDAC: First 16 bytes: 80 00 86 00 8C 00 92 00 98 00 9E 00 A4 00 AA 00
AudioDAC: Sample range (first 100): -12456 to 11234
AudioDAC: Loaded 21078 samples (42156 bytes), starting playback
```

## Error Messages and Troubleshooting

### SD Card Errors
```
❌ SD card initialization FAILED after 4 attempts!
   Possible causes:
   - SD card not inserted
   - SD card corrupted or incompatible
   - Wiring issue (check GPIO 5, 18, 19, 23)
   - SD card not formatted as FAT32
   System will continue with limited functionality.
```

### Audio File Errors
```
AudioDAC: Failed to open /audio/phrase_000.raw
AudioDAC: File too large (1048576 bytes, max 441000)
AudioDAC: Read error (1024/42156 bytes)
Warning: Audio file not found: /audio/missing_file.raw
```

### Memory Allocation Errors
```
AudioDAC: Failed to allocate 441000 bytes for audio buffer
AudioDAC: Available heap: 123456 bytes
❌ Failed to allocate test buffer
```

### Touch Interface Errors
```
[ERROR] sound_button_clicked: Button pointer is NULL.
[ERROR] Invalid button index 7 for page 1 (max: 6)
[ERROR] Invalid phrase: (null)
```

## Performance Monitoring

### Memory Usage Tracking
```
AudioDAC: Free heap before allocation: 245632 bytes
AudioDAC: Successfully allocated 441000 bytes, remaining heap: 195432 bytes
```

### Audio Statistics
```
Audio Stats: 22050 samples, min=45, max=210, avg=128, non-zero=19456 (88.2%)
AudioDAC: Sample range (first 100): -8192 to 7234
```

### Timing Information
```
Started playback: 42156 bytes, ~1.9s
Volume set to: 85.0%
✅ Raw audio playback complete
```

## Debug Message Categories

### ✅ Success Messages (Green)
- Successful initialization
- Completed operations
- Valid file operations

### ⚠️ Warning Messages (Yellow)
- Missing optional files
- Fallback operations
- Non-critical issues

### ❌ Error Messages (Red)
- Failed initialization
- Missing required files
- System failures

### 🔊 Audio Operation Messages (Blue)
- Playback status
- Volume changes
- Audio file operations

### 📱 System Information Messages (Cyan)
- Hardware status
- Configuration details
- Diagnostic information

## Custom Debug Functions

### AudioPlayer Debug Functions
```cpp
// Print all loaded phrases
audioPlayer.Audio_PrintPhraseList();

// Test direct DAC output
audioPlayer.Audio_TestDirectDAC(128);

// Test raw audio generation
audioPlayer.Audio_TestRawAudio();
```

### AudioDAC Debug Functions
```cpp
// Check if system is playing
bool isPlaying = AudioDAC_IsPlaying();

// Set volume with feedback
AudioDAC_SetVolume(0.8f);  // Prints: "AudioDAC: Volume set to 80.0%"

// Memory and initialization status printed automatically
```

### UI Debug Functions
```cpp
// Touch events automatically logged
// Button press events automatically logged
// Navigation events automatically logged
```

## Filtering Debug Output

### Common Filter Patterns

#### Audio Only
```bash
platformio device monitor --filter log2file --filter colorize | grep "🔊\|AudioDAC\|AudioPlayer"
```

#### Errors Only
```bash
platformio device monitor --filter log2file --filter colorize | grep "❌\|ERROR\|FAILED"
```

#### Initialization Only
```bash
platformio device monitor --filter log2file --filter colorize | grep "Initializing\|Setup\|SUCCESS"
```

## Debug Best Practices

1. **Always check boot sequence** - Verify all systems initialize properly
2. **Monitor SD card status** - Most issues are storage-related
3. **Check memory allocation** - Watch for heap exhaustion
4. **Validate audio files** - Use serial commands to test individual files
5. **Monitor touch calibration** - Verify coordinate mapping accuracy
6. **Track performance** - Watch for timing and memory issues

This comprehensive debugging system provides full visibility into all system operations, making troubleshooting and development highly efficient.