# System Testing Checklist

## Pre-Installation Testing

### Hardware Assembly Verification
- [ ] ESP32-2432S028R board connected properly
- [ ] MAX98357A I²S amplifier wired correctly:
  - [ ] BCLK → GPIO 22
  - [ ] LRCLK → GPIO 27
  - [ ] DOUT → GPIO 35
  - [ ] VIN → 5V, GND → GND
- [ ] Speaker connected to amplifier (4-8Ω, 3-5W)
- [ ] MicroSD card inserted and formatted (FAT32)

### SD Card Preparation
- [ ] SD card formatted as FAT32
- [ ] `/sounds/` folder created in root
- [ ] Test audio files placed in `/sounds/` folder
- [ ] File naming follows convention (no spaces, use underscores)

## Installation Testing

### Build and Upload
- [ ] PlatformIO project builds without errors
- [ ] Firmware uploads successfully to ESP32
- [ ] Serial monitor connects at 115200 baud

### Boot Sequence Verification
Monitor serial output for successful initialization:
- [ ] "ESP32 PECS System Starting..." appears
- [ ] LVGL initialization successful
- [ ] TFT display initialization successful  
- [ ] Touchscreen initialization successful
- [ ] AudioPlayer initialization successful
- [ ] SD card detected and mounted
- [ ] Audio files discovered and listed
- [ ] UI initialization complete
- [ ] "System Ready" message appears

## Functional Testing

### Display and UI
- [ ] Screen displays properly (320x240 resolution)
- [ ] Header label shows "Select a Sound"
- [ ] Button grid displays correctly (3x2 layout)
- [ ] Button labels show audio file display names
- [ ] Page navigation buttons visible
- [ ] Page counter shows correct format "Page 01 of XX"

### Touch Interface
- [ ] Touch calibration is accurate
- [ ] Sound buttons respond to touch
- [ ] Navigation buttons respond to touch
- [ ] Touch events logged to serial monitor
- [ ] No false touches or missed touches

### Audio System
- [ ] Audio files are detected on boot
- [ ] Button presses trigger audio playback
- [ ] Audio quality is clear and distortion-free
- [ ] Volume level is appropriate
- [ ] Multiple audio formats work (WAV, MP3)
- [ ] Audio stops when new button is pressed

### Pagination System
- [ ] Previous button disabled on page 1
- [ ] Next button disabled on last page
- [ ] Page navigation updates button content
- [ ] Page counter updates correctly
- [ ] Empty buttons are disabled appropriately

## Edge Case Testing

### SD Card Issues
- [ ] System handles missing SD card gracefully
- [ ] System handles empty `/sounds/` folder
- [ ] System handles corrupted audio files
- [ ] System handles unsupported file formats
- [ ] System handles very long filenames
- [ ] System handles special characters in filenames

### Audio Playback Issues
- [ ] System handles missing audio files
- [ ] System handles corrupted audio files
- [ ] System handles very large audio files
- [ ] System handles rapid button presses
- [ ] System handles audio format conversion issues

### Memory and Performance
- [ ] System remains responsive during audio playback
- [ ] No memory leaks during extended use
- [ ] Page navigation is smooth and quick
- [ ] Touch response remains consistent
- [ ] Serial output remains clear and informative

## Stress Testing

### Extended Operation
- [ ] System runs continuously for 1+ hours
- [ ] Audio playback quality remains consistent
- [ ] Touch interface remains responsive
- [ ] No system crashes or reboots
- [ ] Memory usage remains stable

### Rapid Interaction
- [ ] Rapid button presses handled correctly
- [ ] Fast page navigation works properly
- [ ] Multiple audio file format switches
- [ ] System recovers from audio errors

## Serial Monitor Verification

Expected serial output patterns:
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
SD Card Type: SDHC
SD Card Size: XXXX MB
Found X audio files
Audio files found:
  0: Hello -> hello.wav
  1: Thank You -> thank_you.wav
  ...
Initializing user interface...
Created 6 dynamic sound buttons
Pagination: X sounds, Y pages, current page 1
Updated button content for page 1 (X sounds)
Screen1 initialization complete
================================
Setup Complete! System Ready.
================================
```

## Troubleshooting Quick Checks

### No Audio Output
1. Check MAX98357A connections
2. Verify speaker wiring
3. Test with different audio file
4. Check I²S pin definitions

### Touch Not Working
1. Verify touch pin connections
2. Check touch calibration values
3. Monitor serial for touch events
4. Test with known good touch points

### SD Card Problems
1. Reformat SD card as FAT32
2. Check `/sounds/` folder exists
3. Verify file extensions
4. Test with smaller files

### Display Issues
1. Check TFT connections
2. Verify LVGL configuration
3. Test basic display functionality
4. Check screen resolution settings

## Performance Benchmarks

### Expected Performance Metrics
- Boot time: < 10 seconds
- Touch response: < 100ms
- Audio start time: < 500ms
- Page navigation: < 200ms
- Memory usage: < 200KB heap free

### File Size Recommendations
- Individual audio files: < 10MB
- Total audio collection: < 1GB
- Filename length: < 60 characters
- Maximum files: < 100 files

## Final System Validation

- [ ] All core features working
- [ ] Error handling robust
- [ ] Performance meets expectations  
- [ ] Documentation accurate
- [ ] User interface intuitive
- [ ] System ready for deployment

## Sign-off
- Tester: ________________
- Date: __________________
- Version: _______________
- Status: ________________