# Hardware Setup Guide

## Required Components

### ESP32-2432S028R (Cheap Yellow Display)
- **MCU**: ESP32-WROOM-32 (240 MHz dual-core)
- **Display**: 2.8" TFT, 320×240, ILI9341 controller
- **Touch**: Resistive touch, XPT2046 controller
- **Storage**: microSD card slot (built-in)
- **Audio**: Built-in amplifier and speaker connections
- **Cost**: ~$15-20

### MicroSD Card
- **Format**: FAT32 (required)
- **Size**: 8GB-32GB recommended
- **Speed**: Class 10 or higher for best performance

### Speaker (Optional)
- **Impedance**: 4-8 ohms
- **Power**: 3-5 watts
- **Connection**: Built-in amplifier on CYD board

## Pin Assignments

### Audio Output
```
GPIO26 - DAC Output (built-in DAC channel 2)
SPK+/SPK- - Speaker connections on CYD board
```

### Touch Interface
```
GPIO33 - Touch CS (Chip Select)
GPIO25 - Touch CLK (Clock)  
GPIO32 - Touch MOSI (Master Out)
GPIO39 - Touch MISO (Master In)
```

### SD Card Interface
```
GPIO5  - SD CS (Chip Select)
GPIO18 - SD SCK (Clock)
GPIO19 - SD MISO (Master In)
GPIO23 - SD MOSI (Master Out)
```

### Display Interface
```
Built-in connections on ESP32-2432S028R:
- SPI communication to ILI9341
- Backlight control
- Reset control
```

## Assembly Instructions

### 1. Basic Setup
1. **Insert microSD card** into the slot on the ESP32-2432S028R
2. **Connect USB cable** for programming and power
3. **Optional**: Connect external speaker to SPK+/SPK- terminals

### 2. SD Card Preparation
1. Format microSD card as FAT32 
2. Create `/audio/` folder in root directory
3. Copy generated audio files to `/audio/` folder

### 3. Power Requirements
- **USB Power**: 5V via USB-C connector
- **Current Draw**: 180-310mA active, ~6mA sleep
- **Power Supply**: Any standard USB charger (1A minimum)

## Hardware Validation

### Display Test
- Screen should show clear 320×240 display
- Backlight should be bright and even
- No dead pixels or artifacts

### Touch Test
- Touch should be responsive across entire screen
- Calibration may need adjustment in software
- Serial monitor shows touch coordinates

### Audio Test
- Built-in speaker should produce clear audio
- External speaker connection optional
- Volume should be adjustable

### SD Card Test
- Card should mount on boot
- Files should be readable
- Serial monitor shows card detection

## Troubleshooting

### Display Issues
- **Black screen**: Check power connections
- **Distorted display**: Verify TFT_eSPI configuration
- **Touch not working**: Check touch pin connections

### Audio Issues
- **No sound**: Verify GPIO26 connection and DAC initialization
- **Distorted audio**: Check file format and sample rate
- **Volume too low**: Connect external speaker or adjust volume

### SD Card Issues
- **Card not detected**: Reformat as FAT32, check connections
- **Files not found**: Verify `/audio/` folder exists
- **Slow performance**: Use faster SD card (Class 10+)

## Hardware Specifications

### ESP32-2432S028R Specifications
- **Processor**: Dual-core Tensilica LX6, 240MHz
- **Memory**: 520KB SRAM, 4MB Flash
- **Wireless**: Wi-Fi 802.11 b/g/n, Bluetooth 4.2
- **GPIO**: Multiple digital I/O pins
- **ADC**: 12-bit, multiple channels
- **DAC**: 8-bit, 2 channels (we use channel 2)

### Power Consumption
- **Active Mode**: 180-310mA (display on, audio playing)
- **Idle Mode**: 50-100mA (display on, no audio)
- **Sleep Mode**: ~6mA (deep sleep mode)
- **Peak Current**: Up to 500mA during Wi-Fi transmission

## Safety Notes

- Use appropriate USB power supply (5V, 1A minimum)
- Avoid short circuits on GPIO pins
- Handle SD card carefully to avoid damage
- Keep away from liquids and excessive moisture
- Ensure proper ventilation during extended use

## Optional Enhancements

### External Speaker
- Connect 4-8Ω speaker to SPK+/SPK- terminals
- Higher quality audio than built-in speaker
- Adjustable volume via software

### Battery Operation
- ESP32-2432S028R can be modified for battery power
- Requires external battery management circuit
- Deep sleep mode extends battery life significantly

### Enclosure
- 3D printable cases available online
- Protects hardware from damage
- Provides professional appearance
- Access holes for USB, SD card, and speaker