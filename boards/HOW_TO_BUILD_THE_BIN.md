# How to turn this into a flashable .bin

I couldn't produce the actual compiled `.bin` from this chat session — building
Bruce needs PlatformIO to download the ESP32 compiler toolchain (several hundred
MB from Espressif's servers), and this sandbox's network doesn't allow that kind
of package download. What I *did* do is the actual hard part: port Bruce to your
exact hardware (new board definition with a full pin map for the ESP32-C3
SuperMini + nRF24L01 + 1.8" ST7735 TFT + 3 buttons). Building it from here is a
copy-paste, ~5 minute job on your own PC. Steps:

1. Install PlatformIO Core (free):
   `pip install platformio` (or the PlatformIO IDE extension for VS Code).

2. Clone Bruce:
   ```sh
   git clone https://github.com/pr3y/Bruce.git
   cd Bruce
   ```

3. Copy this folder in as a new board:
   ```sh
   cp -r /path/to/esp32c3-supermini-nrf24-board boards/esp32c3-supermini-nrf24
   ```
   (the three files — `esp32c3-supermini-nrf24.ini`, `interface.cpp`,
   `connections.md` — just need to land inside `boards/esp32c3-supermini-nrf24/`)

4. Build:
   ```sh
   pio run -e ESP32-C3-Supermini-NRF24
   ```
   PlatformIO downloads the toolchain and libraries on first run (needs
   internet), then compiles. Output lands in:
   `.pio/build/ESP32-C3-Supermini-NRF24/firmware.bin`
   (plus `bootloader.bin` and `partitions.bin` in the same folder — you need
   all three to flash from scratch).

5. Flash it:
   ```sh
   pio run -e ESP32-C3-Supermini-NRF24 -t upload
   ```
   with the board in download mode if needed (hold BOOT, tap RST, release BOOT
   — standard ESP32-C3 procedure), or drag the three .bin files into
   https://web.esphome.io / the Espressif web flasher at the addresses noted in
   `connections.md`.

See `connections.md` in this folder for the full wiring table (which GPIO goes
where) and troubleshooting if the display comes up blank, mirrored, or wrong
color.

If you'd rather not install anything locally, you can also open a free GitHub
Codespace on a fork of Bruce, drop this folder in there, and run the same `pio
run` command in the browser — no local install needed either way.
