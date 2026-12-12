# ESP32-C3 SuperMini + nRF24L01 + 1.8" TFT (ST7735) + 3 buttons

Custom Bruce board port. TFT pins below are as actually wired on this build. The
button and nRF24 pins are reserved/assigned but not yet physically wired -- wire
to these exact GPIOs (or tell me your real wiring and I'll update the firmware).

The ESP32-C3 SuperMini only breaks out 13 usable GPIOs (0,1,2,3,4,5,6,7,8,9,10,20,21
-- 18/19 are used internally by native USB). The display alone uses 5 of them
(0,1,2,3,4), leaving 8 for 3 buttons + the nRF24's 5 SPI lines -- which fits exactly
with the nRF24 sharing SCK/MOSI with the display. GPIO 20 and 21 are left spare.

## Wiring table

| Function          | GPIO | Notes |
|--------------------|:---:|---|
| TFT CS             | 0   | as wired |
| TFT RST            | 1   | as wired |
| TFT DC (A0)        | 2   | as wired |
| TFT MOSI (SDA)     | 3   | as wired |
| TFT SCLK (SCK)     | 4   | as wired |
| TFT VCC            | 3V3 | as wired |
| TFT LED (backlight)| 3V3 | as wired -- always on, no dimming (see note below) |
| nRF24 SCK          | 4   | shared with TFT SCLK -- **not yet wired** |
| nRF24 MOSI         | 3   | shared with TFT MOSI -- **not yet wired** |
| nRF24 MISO         | 5   | **not yet wired** |
| nRF24 CSN/CS       | 6   | **not yet wired** |
| nRF24 CE           | 7   | **not yet wired** |
| Button: Prev       | 9   | **not yet wired** -- strapping pin, same one as the onboard BOOT button |
| Button: Next       | 8   | **not yet wired** -- strapping pin |
| Button: Sel        | 10  | **not yet wired** |
| Free / spare       | 20, 21 | not used by this port |

Power for the nRF24 (once wired) must come from the board's 3V3 pin, **not** 5V.
Bare nRF24L01 modules are picky about a clean, adequately-decoupled 3.3V supply --
a module browning out under TX current is the most common cause of "it won't
connect to the radio." Add a 10-100uF capacitor across the module's 3V3/GND pins
if you see random resets once it's wired in.

## Backlight is always on

Your TFT's LED (backlight) pin goes straight to 3V3 instead of to a GPIO, so there
is no software brightness control -- the screen is simply on at fixed brightness
whenever the board has power. The "Brightness" setting in Bruce's menu will have
no effect on this build. If you want adjustable brightness later, rewire LED to a
spare GPIO (20 or 21 are free) through a current-limiting resistor and tell me
which pin -- I'll wire PWM backlight control back into the firmware.

## Why GPIO 8, 9 and 10 for the buttons

GPIO 8 and 9 are two of the ESP32-C3's strapping pins (they set the boot mode
while RST is released). Wiring them as plain buttons to GND through the chip's
internal pull-up is the same trick used for the BOOT button on every ESP32 dev
board: the pins read HIGH (their required/safe boot state) whenever the button
isn't physically held down during power-on, and act as normal GPIO input the rest
of the time. Don't add any external pull-down/pull-up resistor to GPIO 8 or 9, and
don't hold a button down while plugging in/resetting the board. GPIO 10 is not a
strapping pin, so "Sel" is unrestricted.

Two SuperMini-specific notes:
- GPIO9 is already wired to the onboard "BOOT" push-button on every C3 SuperMini --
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
