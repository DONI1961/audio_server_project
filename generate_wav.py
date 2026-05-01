import wave
import struct
import math

# Specs: WAV (PCM), 16-bit, Mono, 22050 Hz
sample_rate = 22050
duration = 3.0 # seconds
freq = 440.0 # Hz (A4 note)

with wave.open('0001.wav', 'w') as wav_file:
    wav_file.setnchannels(1) # Mono
    wav_file.setsampwidth(2) # 16-bit (2 bytes)
    wav_file.setframerate(sample_rate)
    
    for i in range(int(sample_rate * duration)):
        value = int(32767.0 * math.sin(2.0 * math.pi * freq * i / sample_rate))
        data = struct.pack('<h', value)
        wav_file.writeframesraw(data)
