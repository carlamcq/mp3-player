# Arduino MP3 Player

A small MP3 player built with an Arduino Uno. It reads songs from a microSD card and shows the song name, a bunny, a play/pause icon and the track counter on an OLED screen.

## Controls

| Button | Action |
|--------|--------|
| Play | Play / pause |
| Next | Skip to the next song |

## Features

- Goes to the next song when the current one ends, and back to the first one after the last
- Long song names scroll across the screen
- Error messages on the screen for the SD card, the music chip and the MP3 file
- Song names and the bunny are stored in flash memory to save RAM

## Parts

- Arduino Uno
- VS1053 MP3 shield (Geeetech) with a microSD slot
- 128x64 I2C OLED screen (SSD1306, 4 pins)
- 2 push buttons
- microSD card
- Jumper wires
- Headphones or a speaker for the shield's SPK output

## Wiring

The MP3 shield goes on top of the Arduino.

| Part | Arduino pin |
|------|-------------|
| Play button | 3 and GND |
| Next button | 4 and GND |
| Screen SDA | A4 |
| Screen SCL | A5 |

The screen also needs power on VCC and GND. The buttons don't need resistors because the code uses the Arduino's internal ones (`INPUT_PULLUP`).

The shield already uses pins 2, 6, 7, 8, 9, 11, 12 and 13.

## How to run

1. Install the libraries:
   - [SFEMP3Shield](https://github.com/madsci1016/Sparkfun-MP3-Player-Shield-Arduino-Library)
   - [SdFat](https://github.com/greiman/SdFat), in a version that works with SFEMP3Shield and accepts long file names
   - [U8g2](https://github.com/olikraus/U8g2_Arduino), from the Arduino IDE Library Manager
2. Copy your MP3 files to the main folder of the microSD card. The songs are not included here.
3. In `arduino_mp3_player.ino`, change the two lists to match your songs: `arquivos` has the file names and `nomes` has the names shown on the screen. If the number of songs changes, update `TOTAL_MUSICAS` too.
4. Open `arduino_mp3_player/arduino_mp3_player.ino` in the Arduino IDE, choose **Arduino Uno** and upload.

The comments in the code are in Portuguese.


## Credits

- **Libraries:** SFEMP3Shield by Bill Porter and Michael Flaga, SdFat by Bill Greiman, U8g2 by Oliver Kraus
- **Bunny:** icon from the `u8g2_font_streamline_all_t` font in U8g2, enlarged 2x
- **Help:** a family member taught me the basics of soldering, and I used Claude to learn about and write the error handling and some of the features

## Author

Developed by **Carla Quintas** ([@carlamcq](https://github.com/carlamcq)).
