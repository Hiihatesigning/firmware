# ESP32-C3 SuperMini + nRF24L01 + 1.8" TFT (ST7735) + 3 buttons

Custom Bruce board port. The ESP32-C3 SuperMini only breaks out 13 usable GPIOs
(0,1,2,3,4,5,6,7,8,9,10,20,21 -- 18/19 are used internally by native USB), so this
pinout uses nearly all of them and shares the SPI clock/MOSI lines between the TFT
and the nRF24 module. GPIO3 is the only pin left free for later use (e.g. a battery
voltage divider, or a buzzer).

## Wiring table

| Function          | GPIO | Notes |
|--------------------|:---:|---|
| TFT SCLK           | 4   | shared SPI clock |
| TFT MOSI           | 6   | shared SPI data out |
| TFT CS             | 5   | |
| TFT DC (A0/RS)     | 10  | |
| TFT RST            | 20  | |
| TFT Backlight (BL) | 21  | PWM dimmable |
| nRF24 SCK          | 4   | shared with TFT SCLK |
| nRF24 MOSI         | 6   | shared with TFT MOSI |
| nRF24 MISO         | 7   | TFT has no MISO, so this pin is nRF24-only |
| nRF24 CSN/CS       | 0   | |
| nRF24 CE           | 1   | |
| Button: Prev       | 9   | strapping pin -- wire as a plain momentary button to GND, internal pull-up |
| Button: Next       | 8   | strapping pin -- same as above |
| Button: Sel        | 2   | strapping pin -- same as above |
| Free / spare       | 3   | not used by this port |

Power: VCC of both the TFT and the nRF24 module go to the board's 3V3 pin, **not** 5V.
The nRF24 module in particular is picky about a clean, adequately-decoupled 3.3V
supply -- a cheap bare nRF24L01 board browning out under TX current is the most
common cause of "it won't connect to the radio" on these builds. Add a 10-100uF
capacitor across the module's 3V3/GND pins if you see random resets.

## Why GPIO 2, 8 and 9 for the buttons

These three are the ESP32-C3's strapping pins (they set the boot mode while RST is
released). Wiring them as plain buttons to GND through the chip's internal pull-up
is the same trick used for the BOOT button on every ESP32 dev board: the pins read
HIGH (their required/safe boot state) whenever the button isn't being physically
held down during power-on, and normal GPIO input afterwards. Don't add any external
pull-down or pull-up resistor to these three pins, and don't hold a button down
while plugging in/resetting the board.

Two notes specific to the SuperMini board itself:
- GPIO9 is already wired to the onboard "BOOT" push-button on every C3 SuperMini —
  you can just use that existing button as "Prev" instead of soldering a new one.
- GPIO8 drives the onboard blue status LED on most SuperMini boards. It'll flicker
  faintly whenever "Next" is pressed; harmless, just cosmetic.

## Build

```sh
pio run -e ESP32-C3-Supermini-NRF24
```

The .bin files are written to `.pio/build/ESP32-C3-Supermini-NRF24/`. For a fresh
install (erase + write bootloader/partitions/app in one go):

```sh
pio run -e ESP32-C3-Supermini-NRF24 -t upload
```

or flash the three files it produces (`bootloader.bin` @ 0x0, `partitions.bin` @
0x8000, `firmware.bin` @ 0x10000) with `esptool.py` / the web flasher.

## If the display looks wrong

1. Mirrored/rotated image -> change `-DROTATION` (0/1/2/3) in the board's `.ini`.
2. Wrong colours or a shifted/cropped image -> this 1.8" module needs a TFT_eSPI
   "tab" variant. Uncomment one of the `-DST7735_GREENTAB...` / `-DST7735_REDTAB`
   lines in `esp32c3-supermini-nrf24.ini` (try GREENTAB first, it's the most common
   for 128x160 modules) and rebuild.
