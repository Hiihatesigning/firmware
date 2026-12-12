#include "core/powerSave.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include <interface.h>

/***************************************************************************************
** Pin map -- ESP32-C3 SuperMini + nRF24L01 + 1.8" ST7735 TFT + 3 buttons
** See connections.md in this folder for the full wiring table and notes on why
** GPIO 2/8/9 (the C3's strapping pins) were chosen for the buttons.
***************************************************************************************/

// ---- Buttons (strapping pins; idle HIGH via internal pull-up = safe at boot) ----
#define PREV_BTN 9
#define NEXT_BTN 8
#define SEL_BTN  2

// ---- nRF24L01 (shares SCK/MOSI with the TFT bus; MISO is NRF24-only) ----
#define NRF24_SCK  4 // = TFT_SCLK
#define NRF24_MISO 7
#define NRF24_MOSI 6 // = TFT_MOSI
#define NRF24_CS   0
#define NRF24_CE   1

static DeviceButtons buttonsCfg() { return DeviceButtons{PREV_BTN, NEXT_BTN, SEL_BTN}; }

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    bruceConfigPins.rotation = 1;

    // nRF24 SPI bus: sck, miso, mosi, cs(ss), ce
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)NRF24_SCK,
        (gpio_num_t)NRF24_MISO,
        (gpio_num_t)NRF24_MOSI,
        (gpio_num_t)NRF24_CS,
        (gpio_num_t)NRF24_CE
    };

    // Park the SPI chip-selects HIGH (idle/deselected) before anything talks on the bus
    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);
    pinMode(TFT_MOSI, OUTPUT);
    digitalWrite(TFT_MOSI, HIGH);
    pinMode(TFT_SCLK, OUTPUT);

    pinMode(TFT_RST, OUTPUT);
    pinMode(TFT_DC, OUTPUT);
    digitalWrite(TFT_DC, HIGH);

    pinMode(bruceConfigPins.NRF24_bus.cs, OUTPUT);
    digitalWrite(bruceConfigPins.NRF24_bus.cs, HIGH);

    hal_buttons_init(buttonsCfg(), 3);
}

/***************************************************************************************
** Function name: _post_setup_gpio()
** Description:   second stage gpio setup after TFT is initialized
***************************************************************************************/
void _post_setup_gpio() {
    // Backlight control via PWM (must be after TFT init)
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100); // Full brightness initially
}

/*********************************************************************
** Function: setBrightness
** location: settings.cpp
** set brightness value
**********************************************************************/
void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

/*********************************************************************
** Function: InputHandler
** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
**********************************************************************/
void InputHandler(void) { hal_buttons_poll_3(buttonsCfg()); }

/*********************************************************************
** Function: powerOff
** location: mykeyboard.cpp
** Turns off the device (or try to). The C3 SuperMini has no PMIC and no
** dedicated power-latch pin, so there is nothing board-specific to do here;
** the generic deep-sleep path (if DEEPSLEEP_WAKEUP_PIN is set) is used instead.
**********************************************************************/
void powerOff() {}

/*********************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
** Btn logic to turn off the device (name is odd btw)
**********************************************************************/
void checkReboot() {}
