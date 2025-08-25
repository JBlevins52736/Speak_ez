# Audio Files Setup Guide

## SD Card Preparation

### 1. Format SD Card
- Use FAT32 file system
- Recommended: 8GB - 32GB microSD card
- Ensure proper formatting for ESP32 compatibility

### 2. Create Sounds Directory
Create a folder named `sounds` in the root of your SD card:
```
SD Card Root/
└── sounds/
    ├── hello.wav
    ├── thank_you.mp3
    ├── please.wav
    ├── more.mp3
    ├── help.wav
    └── finished.mp3
```

## Audio File Requirements

### Supported Formats
- **WAV**: 16-bit, 8kHz-48kHz (recommended: 22kHz-44.1kHz)
- **MP3**: Most standard MP3 files, bitrates 32kbps-320kbps
- **M4A**: AAC encoded files

### File Naming Best Practices
- Use descriptive names: `hello_world.wav` becomes "Hello World"
- Underscores `_` convert to spaces in button labels
- Hyphens `-` also convert to spaces
- Keep names under 60 characters for best display
- Avoid special characters and spaces in filenames

### Quality Recommendations
- **Sample Rate**: 22kHz or 44.1kHz for good quality
- **Bit Depth**: 16-bit minimum
- **Mono/Stereo**: Both supported, mono saves space
- **File Size**: Keep individual files under 10MB for best performance

## Example File Names and Display Labels

| Filename | Button Display |
|----------|----------------|
| `hello.wav` | "Hello" |
| `thank_you.mp3` | "Thank You" |
| `i_want_more.wav` | "I Want More" |
| `all_done.mp3` | "All Done" |
| `help_please.wav` | "Help Please" |
| `good_morning.mp3` | "Good Morning" |

## Common PECS Categories

### Basic Needs
```
- water.wav
- food.mp3
- help.wav
- more.wav
- finished.wav
- toilet.wav
```

### Social Interactions
```
- hello.wav
- goodbye.mp3
- thank_you.wav
- please.wav
- sorry.mp3
- excuse_me.wav
```

### Activities
```
- play.wav
- read_book.mp3
- music.wav
- outside.wav
- computer.mp3
- tv.wav
```

### Emotions
```
- happy.wav
- sad.mp3
- angry.wav
- excited.mp3
- tired.wav
- scared.mp3
```

## Testing Your Audio Files

1. Insert SD card with audio files into ESP32
2. Power on the device
3. Check serial monitor (115200 baud) for:
   ```
   Found X audio files
   Audio files found:
     0: Hello -> hello.wav
     1: Thank You -> thank_you.mp3
     ...
   ```
4. Navigate through pages using Prev/Next buttons
5. Test each audio button for proper playback

## Troubleshooting Audio Issues

### Files Not Detected
- Verify `/sounds/` folder exists in SD card root
- Check file extensions (.wav, .mp3, .m4a)
- Ensure files are not corrupted
- Try reformatting SD card as FAT32

### Audio Not Playing
- Check MAX98357A connections
- Verify speaker wiring
- Test with different audio formats
- Monitor serial output for error messages

### Poor Audio Quality
- Use higher sample rates (44.1kHz recommended)
- Check for corrupted audio files
- Ensure proper file encoding
- Verify amplifier and speaker specifications

## Converting Audio Files

### Using Free Tools
1. **Audacity** (Free, cross-platform)
   - Import your audio
   - Set sample rate to 44.1kHz
   - Export as WAV or MP3

2. **Online Converters**
   - Convert to supported formats
   - Adjust sample rates if needed

3. **Command Line (FFmpeg)**
   ```bash
   # Convert to WAV
   ffmpeg -i input.mp4 -ar 44100 -ac 2 output.wav
   
   # Convert to MP3
   ffmpeg -i input.wav -b:a 128k output.mp3
   ```

## Performance Tips

- **File Size**: Smaller files load faster
- **Organization**: Use logical naming for easy browsing
- **Quality vs Size**: Balance audio quality with file size
- **Testing**: Always test new files before deployment

## Maximum Limits

- **Files**: Up to 100 audio files (configurable)
- **Filename**: 64 characters maximum
- **File Size**: Limited by SD card space and available RAM
- **Pages**: Automatically calculated based on grid size (6 buttons per page)