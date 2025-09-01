# PECS Audio Generation Guide

This guide explains how to generate high-quality audio files for your PECS system using the provided Python script.

## Quick Start

### 1. Install Python Requirements
```bash
pip install -r requirements.txt
```

### 2. Generate Audio Files
```bash
python generate_audio.py
```

This will:
- Read your `phrases.txt` file
- Generate TTS audio for each phrase using Google Text-to-Speech
- Convert to optimized 8-bit raw audio files for ESP32
- Create an `audio/` folder with all files

### 3. Copy to SD Card
Copy the entire `audio/` folder to the root of your ESP32's SD card:
```
SD Card Root/
├── phrases.txt
└── audio/
    ├── phrase_000.raw
    ├── phrase_001.raw
    ├── phrase_002.raw
    ├── ...
    ├── phrase_000.txt (metadata)
    ├── phrase_001.txt (metadata)
    └── audio_index.txt
```

### 4. Upload New ESP32 Code
The ESP32 code now uses `AudioPlayerRaw` instead of TTS synthesis.

## Generated Files

### Raw Audio Files
- **Format**: 8-bit unsigned, mono, 22kHz
- **Naming**: `phrase_000.raw`, `phrase_001.raw`, etc.
- **Size**: ~22KB per second of audio
- **Quality**: Much clearer than synthetic TTS

### Metadata Files
- **phrase_XXX.txt**: Contains phrase info, duration, file size
- **audio_index.txt**: Master index for ESP32 to read

## Customization

### Change Voice/Language
Edit `generate_audio.py`:
```python
# Different languages
tts = gTTS(text=speech_text, lang='en')  # English
tts = gTTS(text=speech_text, lang='es')  # Spanish
tts = gTTS(text=speech_text, lang='fr')  # French

# Slow speech for clarity
tts = gTTS(text=speech_text, lang='en', slow=True)
```

### Adjust Audio Quality
```python
# Higher quality (larger files)
self.sample_rate = 44100  # CD quality
self.bit_depth = 16       # 16-bit depth

# Lower quality (smaller files)
self.sample_rate = 11025  # Phone quality
```

### Volume Control
```python
# Increase volume in conversion
audio = audio + 12  # +12dB louder
```

## File Size Estimates

| Duration | File Size (8-bit, 22kHz) |
|----------|--------------------------|
| 1 second | ~22 KB |
| 2 seconds | ~44 KB |
| 3 seconds | ~66 KB |
| 5 seconds | ~110 KB |

**Total for 36 phrases** (~2s each): ~1.6 MB

## Troubleshooting

### "pip install failed"
```bash
# Try upgrading pip first
python -m pip install --upgrade pip
pip install -r requirements.txt
```

### "No module named 'gtts'"
```bash
pip install gtts pydub numpy
```

### "Audio files not found on ESP32"
1. Check SD card has `/audio/` folder in root
2. Verify files copied correctly
3. Check ESP32 serial output for file detection

### "Poor audio quality"
1. Increase sample rate in script
2. Adjust volume amplification
3. Use slower TTS speech
4. Try different TTS voices

### "Files too large"
1. Reduce sample rate to 11kHz
2. Keep phrases under 3 seconds
3. Use 8-bit depth (current setting)

## Advanced Usage

### Batch Processing
```bash
# Process different phrase files
python generate_audio.py custom_phrases.txt
```

### Custom Audio Files
Place your own WAV files in the script's temp directory and they'll be converted to the right format.

## Performance

**ESP32 Performance:**
- Playback: Smooth streaming from SD card
- Memory usage: ~2KB buffer + file overhead
- CPU usage: Minimal (simple DAC output)
- Quality: Much better than synthetic TTS

**Generation Time:**
- ~2-3 seconds per phrase (internet dependent)
- 36 phrases: ~2 minutes total
- Conversion: Nearly instant

The raw audio system provides significantly better speech quality and more reliable playback than the previous TTS synthesis approach.