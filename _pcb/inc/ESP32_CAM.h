//--------------------------------[ESP-IDF]
// Board: ESP32-CAM (AI-Thinker)
// MCU: ESP32-S (WROVER module with PSRAM)

// ========================================
// 1. system.h - Frecuencia del clock
// ========================================
EMIC:setOutput(TARGET:main/inc/system.h)
#ifndef SYSTEM_H
#define SYSTEM_H

#include "esp_system.h"
#include "driver/gpio.h"

#define FOSC 240000000      // 240 MHz (ESP32 max)
#define FCY  FOSC           // CPU frequency

#endif
EMIC:restoreOutput

// ========================================
// 2. pins.h - Mapeo de pines
// ========================================
EMIC:setOutput(TARGET:main/inc/pins.h)
#ifndef PINS_H
#define PINS_H

#include "driver/gpio.h"

// MCU: ESP32
EMIC:define(system.ucName,ESP32)

// ---- Onboard LED (active low) ----
#define PIN_Flash_LED GPIO_NUM_4

// ---- Onboard status LED (active low) ----
#define PIN_Led1 GPIO_NUM_33

// ---- Available GPIOs for user ----
// GPIO0  - also BOOT button (active low, pull-up)
#define PIN_Boot GPIO_NUM_0
// GPIO2  - directly exposed on header
#define PIN_GPIO2 GPIO_NUM_2
// GPIO12 - exposed (caution: strapping pin, must be LOW at boot)
#define PIN_GPIO12 GPIO_NUM_12
// GPIO13 - exposed
#define PIN_GPIO13 GPIO_NUM_13
// GPIO14 - exposed
#define PIN_GPIO14 GPIO_NUM_14
// GPIO15 - exposed (strapping pin)
#define PIN_GPIO15 GPIO_NUM_15
// GPIO16 - exposed (used by PSRAM on some modules, verify before using)
#define PIN_GPIO16 GPIO_NUM_16

// ---- UART0 (default serial) ----
#define PIN_UART0_TX GPIO_NUM_1
#define PIN_UART0_RX GPIO_NUM_3

// ---- Camera OV2640 (reserved - do not use if camera is active) ----
// SIOD (I2C data)  = GPIO26
// SIOC (I2C clock) = GPIO27
// VSYNC            = GPIO25
// HREF             = GPIO23
// PCLK             = GPIO22
// XCLK             = GPIO0 (shared with BOOT)
// PWDN             = GPIO32
// RESET            = -1 (not connected)
// D0               = GPIO5
// D1               = GPIO18
// D2               = GPIO19
// D3               = GPIO21
// D4               = GPIO36
// D5               = GPIO39
// D6               = GPIO34
// D7               = GPIO35

// ---- MicroSD card (HS2 interface, reserved when SD is active) ----
// SD_CLK  = GPIO14
// SD_CMD  = GPIO15
// SD_DATA = GPIO2
// SD_LED  = GPIO4 (shared with flash LED)

// Board name
EMIC:define(system.boardName,ESP32_CAM)

#endif
EMIC:restoreOutput
