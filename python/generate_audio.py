#!/usr/bin/env python3
"""
PECS Audio Generator
Converts phrases.txt to optimized audio files for ESP32 DAC playback
"""

import os
import sys
from pathlib import Path

try:
    from gtts import gTTS
    from pydub import AudioSegment
    import numpy as np
    import wave
except ImportError as e:
    print("Missing required libraries. Please install:")
    print("pip install gtts pydub numpy")
    print(f"Error: {e}")
    sys.exit(1)

class PECSAudioGenerator:
    def __init__(self, phrases_file="phrases.txt", output_dir="audio"):
        self.phrases_file = phrases_file
        self.output_dir = Path(output_dir)
        self.temp_dir = Path("temp_audio")
        
        # Audio settings optimized for ESP32 DAC
        self.sample_rate = 22050  # Good quality, manageable size
        self.channels = 1         # Mono
        self.bit_depth = 8        # 8-bit for direct DAC output
        
    def create_directories(self):
        """Create necessary directories"""
        self.output_dir.mkdir(exist_ok=True)
        self.temp_dir.mkdir(exist_ok=True)
        print(f"Created directories: {self.output_dir}, {self.temp_dir}")
        
    def load_phrases(self):
        """Load phrases from phrases.txt"""
        if not os.path.exists(self.phrases_file):
            print(f"Error: {self.phrases_file} not found!")
            return []
            
        phrases = []
        with open(self.phrases_file, 'r', encoding='utf-8') as f:
            for line_num, line in enumerate(f, 1):
                line = line.strip()
                if not line or line.startswith('#'):
                    continue
                    
                if '|' in line:
                    display_text, speech_text = line.split('|', 1)
                    phrases.append({
                        'index': len(phrases),
                        'display': display_text.strip(),
                        'speech': speech_text.strip(),
                        'line': line_num
                    })
                else:
                    print(f"Warning: Line {line_num} missing '|' separator: {line}")
                    
        print(f"Loaded {len(phrases)} phrases from {self.phrases_file}")
        return phrases
        
    def generate_tts(self, phrase):
        """Generate TTS audio for a phrase"""
        temp_file = self.temp_dir / f"temp_{phrase['index']:03d}.mp3"
        
        try:
            print(f"  Generating TTS: '{phrase['speech']}'")
            tts = gTTS(text=phrase['speech'], lang='en', slow=False)
            tts.save(str(temp_file))
            return temp_file
            
        except Exception as e:
            print(f"  Error generating TTS: {e}")
            return None
            
    def convert_to_raw(self, audio_file, phrase):
        """Convert audio to raw 8-bit format for ESP32"""
        try:
            # Load and convert audio
            audio = AudioSegment.from_file(str(audio_file))
            
            # Convert to target format
            audio = audio.set_frame_rate(self.sample_rate)
            audio = audio.set_channels(self.channels)
            audio = audio.set_sample_width(2)  # 16-bit for processing
            
            # Normalize volume (make louder)
            audio = audio + 6  # Increase volume by 6dB
            
            # Convert to numpy array
            samples = np.array(audio.get_array_of_samples(), dtype=np.int16)
            
            # Convert 16-bit signed to 8-bit unsigned for DAC
            samples_8bit = ((samples.astype(np.int32) + 32768) >> 8).astype(np.uint8)
            
            # Save as raw binary file
            raw_file = self.output_dir / f"phrase_{phrase['index']:03d}.raw"
            samples_8bit.tofile(str(raw_file))
            
            # Save metadata
            meta_file = self.output_dir / f"phrase_{phrase['index']:03d}.txt"
            with open(meta_file, 'w') as f:
                f.write(f"Display: {phrase['display']}\n")
                f.write(f"Speech: {phrase['speech']}\n")
                f.write(f"Sample Rate: {self.sample_rate}\n")
                f.write(f"Channels: {self.channels}\n")
                f.write(f"Samples: {len(samples_8bit)}\n")
                f.write(f"Duration: {len(samples_8bit) / self.sample_rate:.1f}s\n")
                f.write(f"Size: {len(samples_8bit)} bytes\n")
                
            print(f"  Saved: {raw_file} ({len(samples_8bit)} bytes, {len(samples_8bit) / self.sample_rate:.1f}s)")
            return raw_file
            
        except Exception as e:
            print(f"  Error converting audio: {e}")
            return None
            
    def cleanup_temp_files(self):
        """Remove temporary files"""
        for temp_file in self.temp_dir.glob("*"):
            temp_file.unlink()
        self.temp_dir.rmdir()
        print("Cleaned up temporary files")
        
    def generate_index_file(self, phrases):
        """Generate index file for ESP32"""
        index_file = self.output_dir / "audio_index.txt"
        with open(index_file, 'w') as f:
            f.write(f"# PECS Audio Index\n")
            f.write(f"# Generated from {self.phrases_file}\n")
            f.write(f"# Format: Index|Display|Speech|Filename|Duration\n")
            f.write(f"#\n")
            
            for phrase in phrases:
                raw_file = self.output_dir / f"phrase_{phrase['index']:03d}.raw"
                meta_file = self.output_dir / f"phrase_{phrase['index']:03d}.txt"
                
                duration = "0.0s"
                if meta_file.exists():
                    with open(meta_file, 'r') as mf:
                        for line in mf:
                            if line.startswith("Duration:"):
                                duration = line.split(":")[1].strip()
                                break
                
                f.write(f"{phrase['index']:03d}|{phrase['display']}|{phrase['speech']}|phrase_{phrase['index']:03d}.raw|{duration}\n")
                
        print(f"Generated index file: {index_file}")
        
    def generate_all(self):
        """Generate all audio files"""
        print("=== PECS Audio Generator ===")
        
        # Setup
        self.create_directories()
        phrases = self.load_phrases()
        
        if not phrases:
            print("No phrases found. Exiting.")
            return False
            
        print(f"\nGenerating audio for {len(phrases)} phrases...")
        print(f"Target format: {self.sample_rate}Hz, {self.channels} channel, {self.bit_depth}-bit")
        print()
        
        success_count = 0
        
        # Process each phrase
        for i, phrase in enumerate(phrases, 1):
            print(f"[{i}/{len(phrases)}] Processing: '{phrase['display']}'")
            
            # Generate TTS
            temp_file = self.generate_tts(phrase)
            if not temp_file:
                continue
                
            # Convert to raw format
            raw_file = self.convert_to_raw(temp_file, phrase)
            if raw_file:
                success_count += 1
                
        # Cleanup and finalize
        self.cleanup_temp_files()
        self.generate_index_file(phrases)
        
        print(f"\n=== Generation Complete ===")
        print(f"Successfully generated: {success_count}/{len(phrases)} files")
        print(f"Output directory: {self.output_dir.absolute()}")
        print(f"Total files: {len(list(self.output_dir.glob('*.raw')))} .raw files")
        
        # Show directory contents
        total_size = 0
        print(f"\nGenerated files:")
        for raw_file in sorted(self.output_dir.glob("*.raw")):
            size = raw_file.stat().st_size
            total_size += size
            print(f"  {raw_file.name}: {size:,} bytes")
            
        print(f"\nTotal size: {total_size:,} bytes ({total_size/1024:.1f} KB)")
        
        print(f"\n=== Next Steps ===")
        print(f"1. Copy the '{self.output_dir}' folder to your ESP32's SD card root")
        print(f"2. Update ESP32 code to use raw audio files")
        print(f"3. Upload and test!")
        
        return success_count > 0

def main():
    generator = PECSAudioGenerator()
    
    if len(sys.argv) > 1:
        generator.phrases_file = sys.argv[1]
        
    success = generator.generate_all()
    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()