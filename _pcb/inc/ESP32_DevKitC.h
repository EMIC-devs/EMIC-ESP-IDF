//--------------------------------[ESP-IDF]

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

// Onboard LED (GPIO2)
#define PIN_Led1 GPIO_NUM_2

// General purpose GPIOs
#define PIN_GPIO4 GPIO_NUM_4
#define PIN_GPIO5 GPIO_NUM_5
#define PIN_GPIO12 GPIO_NUM_12
#define PIN_GPIO13 GPIO_NUM_13
#define PIN_GPIO14 GPIO_NUM_14
#define PIN_GPIO15 GPIO_NUM_15
#define PIN_GPIO16 GPIO_NUM_16
#define PIN_GPIO17 GPIO_NUM_17
#define PIN_GPIO18 GPIO_NUM_18
#define PIN_GPIO19 GPIO_NUM_19
#define PIN_GPIO21 GPIO_NUM_21
#define PIN_GPIO22 GPIO_NUM_22
#define PIN_GPIO23 GPIO_NUM_23
#define PIN_GPIO25 GPIO_NUM_25
#define PIN_GPIO26 GPIO_NUM_26
#define PIN_GPIO27 GPIO_NUM_27
#define PIN_GPIO32 GPIO_NUM_32
#define PIN_GPIO33 GPIO_NUM_33

// Board name
EMIC:define(system.boardName,ESP32_DevKitC)

#endif
EMIC:restoreOutput
