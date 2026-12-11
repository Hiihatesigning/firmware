#ifndef __ESP32_C3_SUPERMINI_H__
#define __ESP32_C3_SUPERMINI_H__

#ifndef DEVICE_NAME
#define DEVICE_NAME "ESP32-C3 SuperMini"
#endif

// 3-Button Navigation (Right side rows 15, 16, 17)
#define HAS_3_BUTTONS
#define UP_BTN 10
#define DW_BTN 20
#define SEL_BTN 21

// Display Settings (1.8" ST7735 128x160)
#define TFT_WIDTH 128
#define TFT_HEIGHT 160
#define ROTATION 1

// Shared SPI & NRF24L01 (Right side rows 10, 11, 12)
#define SPI_SCK_PIN 4
#define SPI_MOSI_PIN 3
#define SPI_MISO_PIN 5
#define NRF24_CE_PIN 6
#define NRF24_CSN_PIN 7

#endif
