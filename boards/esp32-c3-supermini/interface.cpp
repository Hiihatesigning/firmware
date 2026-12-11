#include "hal/inputs/buttons.h"
#include <interface.h>

static DeviceButtons buttonsCfg() { return DeviceButtons{UP_BTN, DW_BTN, SEL_BTN}; }

void _setup_gpio() {
    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)9};
    bruceConfigPins.rfTx = 10;
    bruceConfigPins.rfRx = 9;
    bruceConfigPins.irTx = 10;
    bruceConfigPins.irRx = 9;
    bruceConfigPins.rotation = ROTATION;
    bruceConfigPins.uart_bus = {(gpio_num_t)9, (gpio_num_t)8};
    bruceConfigPins.gps_bus = {(gpio_num_t)9, (gpio_num_t)8};
    bruceConfigPins.badusb_bus = {(gpio_num_t)9, (gpio_num_t)8};
    bruceConfigPins.outer_bus = {(gpio_num_t)SPI_SCK_PIN, (gpio_num_t)SPI_MISO_PIN,
                                 (gpio_num_t)SPI_MOSI_PIN, (gpio_num_t)NRF24_CSN_PIN};
    bruceConfigPins.PN532_bus = bruceConfigPins.outer_bus;
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)SPI_SCK_PIN, (gpio_num_t)SPI_MISO_PIN, (gpio_num_t)SPI_MOSI_PIN,
        (gpio_num_t)NRF24_CSN_PIN, (gpio_num_t)NRF24_CE_PIN, GPIO_NUM_NC
    };
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)SPI_SCK_PIN, (gpio_num_t)SPI_MISO_PIN, (gpio_num_t)SPI_MOSI_PIN,
        (gpio_num_t)NRF24_CSN_PIN, (gpio_num_t)NRF24_CE_PIN
    };

    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);
    pinMode(TFT_MOSI, OUTPUT);
    digitalWrite(TFT_MOSI, HIGH);
    pinMode(TFT_SCLK, OUTPUT);
    pinMode(TFT_RST, OUTPUT);
    pinMode(TFT_DC, OUTPUT);
    digitalWrite(TFT_DC, HIGH);

    hal_buttons_init(buttonsCfg(), 3);
}

void _post_setup_gpio() {}

void _setBrightness(uint8_t brightval) {}

void InputHandler(void) { hal_buttons_poll_3(buttonsCfg()); }

void powerOff() {}

void checkReboot() {}
