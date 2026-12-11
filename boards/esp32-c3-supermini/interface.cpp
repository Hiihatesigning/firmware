#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include <interface.h>

static DeviceButtons buttonsCfg() { return DeviceButtons{UP_BTN, DW_BTN, SEL_BTN}; }

void _setup_gpio() { hal_buttons_init(buttonsCfg(), 3); }

void _setBrightness(uint8_t brightval) { (void)brightval; }

void InputHandler(void) { hal_buttons_poll_3(buttonsCfg()); }

void powerOff() {}

void checkReboot() {}
