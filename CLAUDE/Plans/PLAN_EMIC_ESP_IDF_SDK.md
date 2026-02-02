# Plan de Desarrollo: EMIC-SDK para ESP-IDF

## Objetivo
Crear un EMIC-SDK adaptado para la familia de microcontroladores ESP32 que se compilarán con ESP-IDF (Espressif IoT Development Framework).

---

## Referencias Utilizadas

### Manual de Desarrollo EMIC V2
- **Seccion_2/05_Vision_General_SDK.md**: Estructura completa del SDK y capas de abstracción
- **Seccion_2/05b_Carpeta_EMIC_Repository.md**: Carpeta .emic y archivo repository.json
- **Seccion_2/06_Carpeta_Modules.md**: Estructura de módulos
- **Seccion_2/07_Carpeta_API.md**: Estructura de APIs con tags DOXYGEN
- **Seccion_2/10_Carpeta_Hard.md**: Código específico de MCU (capa más baja)
- **Seccion_2/11_Carpeta_Main.md**: Punto de entrada con sistema de inits/polls
- **Seccion_2/12_Carpeta_PCB.md**: Configuración de hardware
- **Seccion_2/13_Carpeta_Templates.md**: Plantillas de proyectos
- **Seccion_4/23_Proceso_Generacion_Generate.md**: Proceso EMIC-Generate
- **Seccion_4/24_Proceso_Deploy_Instanciacion_Modulo.md**: Proceso Deploy

### SDK de PIC (Referencia)
- **Ruta**: `C:\Users\RFI1\Desktop\DROPBOX_NUEVO\Dropbox (Personal)\EMIC\DevCommunity\mariano.hunkeler@rfindustrial.com\DEV\EMIC_IA_M`
- **.emic/repository.json**: Archivo descriptor del SDK (modelo para Tarea 0)
- **_hal/GPIO/gpio.emic**: Ejemplo de HAL que delega a _hard
- **_hal/System/system.emic**: Ejemplo de sistema HAL

---

## Tareas del Plan

### Tarea 0: Crear carpeta .emic y archivo repository.json

**Descripción**: Crear la carpeta de metadatos obligatoria `.emic` con el archivo `repository.json` que identifica el SDK para el sistema EMIC.

**Referencias**:
- Manual: `Seccion_2/05b_Carpeta_EMIC_Repository.md` - Documentación completa de repository.json
- Manual: `Seccion_2/05_Vision_General_SDK.md` - Sección 3.0 "Carpeta .emic"
- SDK PIC: `.emic/repository.json`

**Estructura a crear**:
```
EMIC-ESP-IDF/
└── .emic/
    └── repository.json
```

**Archivo a crear**:

**`.emic/repository.json`**:
```json
{
  "name": "EMIC-ESP-IDF",
  "description": "Repositorio EMIC adaptado para microcontroladores ESP32 de Espressif compilado con ESP-IDF. Incluye módulos, drivers, APIs y HAL para aplicaciones IoT, WiFi, Bluetooth, automatización y sistemas embebidos.",
  "type": "SDK",
  "tags": [
    "esp32",
    "esp-idf",
    "espressif",
    "iot",
    "wifi",
    "bluetooth",
    "ble",
    "freertos",
    "automatizacion",
    "sensores",
    "actuadores",
    "gpio",
    "comunicacion",
    "embedded",
    "industrial",
    "home-automation",
    "wearables",
    "wireless"
  ],
  "created": "2026-02-02T00:00:00.0000000Z",
  "author": "Mariano Hunkeler",
  "email": "mariano.hunkeler@rfindustrial.com",
  "company": "RF Industrial",
  "license": "Proprietary"
}
```

**Campos obligatorios**:
| Campo | Valor | Propósito |
|-------|-------|-----------|
| `name` | EMIC-ESP-IDF | Identificador único del SDK |
| `description` | (ver arriba) | Descripción para catálogo |
| `type` | SDK | Tipo de repositorio |
| `tags` | (array) | Palabras clave para búsqueda |
| `created` | ISO 8601 | Fecha de creación |
| `author` | Nombre | Autor principal |
| `email` | Email | Contacto |
| `company` | Empresa | Organización |
| `license` | Proprietary | Tipo de licencia |

**Validación**:
- El archivo debe ser JSON válido
- Todos los campos obligatorios presentes
- Sin este archivo, el sistema EMIC no reconocerá el directorio como SDK válido

---

### Tarea 1: Crear estructura de carpetas y subcarpetas vacías

**Descripción**: Crear toda la estructura de directorios del EMIC-SDK para ESP-IDF siguiendo la convención de nombres con prefijo underscore (_).

**Referencias**:
- Manual: `Seccion_2/05_Vision_General_SDK.md` - Sección 2.1 "Árbol de Directorios del SDK"
- SDK PIC: Estructura general de carpetas

**Estructura a crear**:
```
EMIC-ESP-IDF/
├── .emic/                     # Metadatos del SDK (creado en Tarea 0)
│   └── repository.json
├── _api/                      # APIs de alto nivel
│   └── Indicators/
│       └── LEDs/
│           ├── inc/
│           └── src/
├── _drivers/                  # Drivers de hardware externo
├── _hal/                      # Hardware Abstraction Layer
│   ├── GPIO/
│   └── System/
├── _hard/                     # Código específico de MCU
│   └── ESP32/
│       ├── GPIO/
│       │   └── inc/
│       └── System/
│           ├── inc/
│           └── src/
├── _main/                     # Punto de entrada
│   └── baremetal/
├── _modules/                  # Módulos Hardware + Firmware
│   └── Development_Board/
│       └── ESP32_DevKit/
│           ├── System/
│           │   └── inc/
│           └── Target/
├── _pcb/                      # Configuración de PCBs
│   └── inc/
├── _system/                   # Sistema Core EMIC
├── _templates/                # Templates de proyectos
│   └── projects/
│       └── esp-idf/
├── _util/                     # Utilidades generales
└── CLAUDE/                    # Documentación (ya existe)
```

**Archivos de verificación en SDK PIC**: N/A (solo estructura conceptual del manual)

---

### Tarea 2: Crear código básico para manejar GPIO en _hard

**Descripción**: Implementar la capa más baja de abstracción GPIO para ESP32 usando las APIs de ESP-IDF.

**Referencias**:
- Manual: `Seccion_2/10_Carpeta_Hard.md` - Secciones 3.1, 4.1, 4.2
- SDK PIC: `_hard/pic24FJ64GA002/GPIO/gpio.emic` y `_hard/pic24FJ64GA002/GPIO/inc/gpio.h`

**Archivos a crear**:

1. **`_hard/ESP32/GPIO/gpio.emic`**:
```emic
EMIC:ifndef _ESP32_GPIO_EMIC_
EMIC:define(_ESP32_GPIO_EMIC_,true)

EMIC:copy(inc/gpio.h > TARGET:/inc/gpio.h)

EMIC:endif
```

2. **`_hard/ESP32/GPIO/inc/gpio.h`**:
```c
#ifndef ESP32_GPIO_H_
#define ESP32_GPIO_H_

#include "driver/gpio.h"

typedef enum {
    GPIO_OUTPUT,
    GPIO_INPUT,
} gpio_pinConfig_t;

typedef enum {
    GPIO_LOW,
    GPIO_HIGH,
    GPIO_TOGGLE
} gpio_state_t;

// Macros HAL - Implementación para ESP32
#define HAL_GPIO_PinCfg(name, cfg_value) \
    do { \
        gpio_config_t io_conf = { \
            .pin_bit_mask = (1ULL << PIN_##name), \
            .mode = (cfg_value == GPIO_OUTPUT) ? GPIO_MODE_OUTPUT : GPIO_MODE_INPUT, \
            .pull_up_en = GPIO_PULLUP_DISABLE, \
            .pull_down_en = GPIO_PULLDOWN_DISABLE, \
            .intr_type = GPIO_INTR_DISABLE \
        }; \
        gpio_config(&io_conf); \
    } while(0)

#define HAL_GPIO_PinSet(name, value) \
    do { \
        if (value == GPIO_HIGH) { \
            gpio_set_level(PIN_##name, 1); \
        } else if (value == GPIO_LOW) { \
            gpio_set_level(PIN_##name, 0); \
        } else if (value == GPIO_TOGGLE) { \
            gpio_set_level(PIN_##name, !gpio_get_level(PIN_##name)); \
        } \
    } while(0)

#define HAL_GPIO_PinGet(name) gpio_get_level(PIN_##name)

#endif
```

**Validación**: Comparar con `_hard/pic24FJ64GA002/GPIO/inc/gpio.h` del SDK PIC - debe tener las mismas macros HAL (`HAL_GPIO_PinCfg`, `HAL_GPIO_PinSet`, `HAL_GPIO_PinGet`) pero con implementación ESP-IDF.

---

### Tarea 3: Crear función para encender y apagar LED en _api

**Descripción**: Crear la API de LEDs de alto nivel que usa la HAL de GPIO.

**Referencias**:
- Manual: `Seccion_2/07_Carpeta_API.md` - Secciones 3, 5.1
- SDK PIC: API de LEDs descrita en el manual (led.emic)

**Archivos a crear**:

1. **`_api/Indicators/LEDs/led.emic`**:
```emic
EMIC:tag(driverName = LEDs)

/**
* @fn void LEDs_.{name}._state(uint8_t state);
* @alias .{name}..state
* @brief Change the state of the led, 1-on, 0-off, 2-toggle.
* @param state 1-on 0-off 2-toggle
* @return Nothing
*/

/**
* @fn void LEDs_.{name}._blink(uint16_t timeOn, uint16_t period, uint16_t times);
* @alias .{name}..blink
* @brief blink the .{name}..
* @param timeOn time that the LED lasts on in each cycle.
* @param period length of time each cycle lasts.
* @param times number of cycles.
* @return Nothing
*/

EMIC:setInput(DEV:_hal/GPIO/gpio.emic)

EMIC:copy(inc/led.h > TARGET:inc/led_.{name}..h,name=.{name}.,pin=.{pin}.)
EMIC:copy(src/led.c > TARGET:led_.{name}..c,name=.{name}.,pin=.{pin}.)

EMIC:define(main_includes.led_.{name}.,led_.{name}.)
EMIC:define(c_modules.led_.{name}.,led_.{name}.)
```

2. **`_api/Indicators/LEDs/inc/led.h`**:
```c
#ifndef LED_.{name}._H
#define LED_.{name}._H

#include <stdint.h>

void LEDs_.{name}._init(void);
EMIC:define(inits.LEDs_.{name}.,LEDs_.{name}._init)

EMIC:ifdef usedFunction.LEDs_.{name}._blink
void LEDs_.{name}._poll(void);
EMIC:define(polls.LEDs_.{name}.,LEDs_.{name}._poll)
EMIC:endif

EMIC:ifdef usedFunction.LEDs_.{name}._state
void LEDs_.{name}._state(uint8_t);
EMIC:endif

EMIC:ifdef usedFunction.LEDs_.{name}._blink
void LEDs_.{name}._blink(uint16_t, uint16_t, uint16_t);
EMIC:endif

#endif
```

3. **`_api/Indicators/LEDs/src/led.c`**:
```c
#include "inc/led_.{name}..h"
#include "inc/gpio.h"
#include "inc/pins.h"

static uint16_t blkLed_timerOn = 0;
static uint16_t blkLed_period = 0;
static uint16_t blkLed_times = 0;
static uint32_t blkLed_tStamp;

void LEDs_.{name}._init(void)
{
    HAL_GPIO_PinCfg(.{pin}., GPIO_OUTPUT);
    HAL_GPIO_PinSet(.{pin}., GPIO_LOW);
}

EMIC:ifdef usedFunction.LEDs_.{name}._state
void LEDs_.{name}._state(uint8_t state)
{
    HAL_GPIO_PinSet(.{pin}., state);
}
EMIC:endif

EMIC:ifdef usedFunction.LEDs_.{name}._blink
void LEDs_.{name}._blink(uint16_t timeOn, uint16_t period, uint16_t times)
{
    blkLed_timerOn = timeOn;
    blkLed_period = period;
    blkLed_times = times;
    blkLed_tStamp = esp_timer_get_time() / 1000; // ms
    HAL_GPIO_PinSet(.{pin}., GPIO_HIGH);
}

void LEDs_.{name}._poll(void)
{
    if (blkLed_times > 0)
    {
        uint32_t currentTime = esp_timer_get_time() / 1000;

        if ((currentTime - blkLed_tStamp) >= blkLed_period)
        {
            blkLed_tStamp = currentTime;
            blkLed_times--;
            HAL_GPIO_PinSet(.{pin}., GPIO_HIGH);
        }
        else if ((currentTime - blkLed_tStamp) >= blkLed_timerOn)
        {
            HAL_GPIO_PinSet(.{pin}., GPIO_LOW);
        }
    }
}
EMIC:endif
```

**Validación**: Comparar estructura con ejemplos en `Seccion_2/07_Carpeta_API.md` del manual.

---

### Tarea 4: Crear estructura principal común (_main)

**Descripción**: Crear el punto de entrada del firmware con el sistema de inits y polls.

**Referencias**:
- Manual: `Seccion_2/11_Carpeta_Main.md` - Secciones 2, 4, 5, 6

**Archivos a crear**:

1. **`_main/baremetal/main.emic`**:
```emic
EMIC:tag(driverName = SYSTEM)

/**
* @fn extern void onReset();
* @alias onReset
* @brief When the module and all its functions are ready.
* @return Nothing
*/

/**
* @fn extern void SystemConfig();
* @alias SystemConfig
* @brief before initializing the drivers, recommended for initializing system variables.
* @return Nothing
*/

EMIC:setInput(DEV:_hal/System/system.emic)
EMIC:copy(DEV:_main/baremetal/main.c > TARGET:main.c)

EMIC:define(c_modules.main,main)
```

2. **`_main/baremetal/main.c`**:
```c
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"

#include "inc/system.h"
#include "inc/.{main_includes.*}..h"
#include "inc/.{includes_head.*}..h"
#include "inc/userFncFile.h"

void app_main(void)
{
    initSystem();
    EMIC:ifdef usedEvent.SystemConfig
    SystemConfig();
    EMIC:endif
    .{inits.*}.();
    EMIC:ifdef usedEvent.onReset
    onReset();
    EMIC:endif

    while(1)
    {
        .{polls.*}.();
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}
```

**Validación**: Comparar con `_main/baremetal/main.c` del manual (Sección 2.1).

---

### Tarea 5: Crear pcb.emic en _pcb

**Descripción**: Crear el orquestador de configuración PCB.

**Referencias**:
- Manual: `Seccion_2/12_Carpeta_PCB.md` - Sección 2.2
- Indicación del usuario: contenido específico

**Archivo a crear**:

**`_pcb/pcb.emic`**:
```emic
EMIC:copy(inc/.{pcb}..h > TARGET:inc/.{pcb}..h)
```

**Validación**: Coincide exactamente con la especificación del usuario y el ejemplo del manual.

---

### Tarea 6: Crear template del entorno de desarrollo para ESP-IDF

**Descripción**: Crear la plantilla de proyecto para ESP-IDF.

**Referencias**:
- Manual: `Seccion_2/13_Carpeta_Templates.md` - Secciones 2, 3, 7

**Archivos a crear**:

1. **`_templates/projects/esp-idf/CMakeLists.txt`** (proyecto principal):
```cmake
cmake_minimum_required(VERSION 3.16)

set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_SOURCE_DIR}")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(.{project.name}.-.{module.name}.)
```

2. **`_templates/projects/esp-idf/main/CMakeLists.txt`**:
```cmake
idf_component_register(
    SRCS ".{c_modules.*}..c"
    INCLUDE_DIRS "." "inc"
)
```

3. **`_templates/projects/esp-idf/main/idf_component.yml`**:
```yaml
dependencies:
  idf:
    version: ">=5.0.0"
```

4. **`_templates/projects/esp-idf/sdkconfig.defaults`**:
```
# EMIC ESP-IDF SDK Default Configuration
CONFIG_FREERTOS_HZ=1000
CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU0=n
CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU1=n
```

**Validación**: Basado en estructura estándar de proyectos ESP-IDF y comparar organización con template MPLAB X del manual.

---

### Tarea 7: Crear carpeta Development_Board dentro de _modules

**Descripción**: Crear la estructura del módulo de desarrollo.

**Referencias**:
- Manual: `Seccion_2/06_Carpeta_Modules.md` - Secciones 2.1, 4

**Estructura a crear**:
```
_modules/Development_Board/ESP32_DevKit/
├── m_description.json
├── System/
│   ├── generate.emic
│   ├── deploy.emic
│   ├── config.json
│   ├── module.json
│   └── inc/
│       └── userFncFile.h
└── Target/
```

---

### Tarea 8: Crear archivos para definir módulo ESP32-DevKitC

**Descripción**: Crear todos los archivos necesarios para el módulo de desarrollo ESP32-DevKitC (el más común de la línea ESP32).

**Referencias**:
- Manual: `Seccion_2/06_Carpeta_Modules.md` - Sección 4
- Manual: `Seccion_2/12_Carpeta_PCB.md` - Secciones 3, 5
- SDK PIC: `_modules/Development_Board/Development_Board/`

**Archivos a crear**:

1. **`_modules/Development_Board/ESP32_DevKit/m_description.json`**:
```json
{
  "type": "esp-idf",
  "toolTip": "ESP32 DevKitC Development Board",
  "description": "Development board based on ESP32-WROOM-32 module for IoT applications",
  "Sizes": "5.5x2.7cm",
  "ImageFile": "esp32_devkit.png",
  "IconFile": "esp32_icon.png",
  "Mounting": "Breadboard compatible",
  "Table": [
    {"Name": "VccMax", "Value": "5V (USB) / 3.3V (VCC)"},
    {"Name": "VccMin", "Value": "3.0V"},
    {"Name": "IccMax", "Value": "500mA"},
    {"Name": "WiFi", "Value": "802.11 b/g/n"},
    {"Name": "Bluetooth", "Value": "BLE 4.2"}
  ],
  "HardwareDescription": [
    {"PinName": "GPIO2", "PinType": "LED", "PinDescription": "Onboard LED"},
    {"PinName": "EN", "PinType": "Reset", "PinDescription": "Reset button"},
    {"PinName": "BOOT", "PinType": "Button", "PinDescription": "Boot/GPIO0 button"},
    {"PinName": "USB", "PinType": "USB", "PinDescription": "Micro USB for power and programming"}
  ],
  "features": [
    "ESP32-WROOM-32 module",
    "Dual-core Xtensa LX6 @ 240MHz",
    "520KB SRAM, 4MB Flash",
    "WiFi 802.11 b/g/n",
    "Bluetooth 4.2 BLE",
    "34 GPIO pins",
    "USB-UART bridge CP2102"
  ],
  "applications": [
    "IoT prototyping",
    "WiFi/BLE projects",
    "Home automation",
    "Wearable electronics"
  ],
  "keyWord": ["esp32", "wifi", "bluetooth", "iot", "devkit"]
}
```

2. **`_pcb/inc/ESP32_DevKitC.h`**:
```c
//--------------------------------[ESP-IDF]

// ========================================
// 1. system.h - Frecuencia del clock
// ========================================
EMIC:setOutput(TARGET:inc/system.h)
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
EMIC:setOutput(TARGET:inc/pins.h)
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
```

3. **`_modules/Development_Board/ESP32_DevKit/System/module.json`**:
```json
{
  "name": "ESP32_DevKit",
  "version": "1.0.0",
  "author": "EMIC Electronics",
  "category": "Development_Board",
  "mcu": "ESP32-WROOM-32",
  "compiler": "esp-idf",
  "dependencies": [
    "_api/Indicators/LEDs/led"
  ],
  "compatiblePCBs": [
    "ESP32_DevKitC"
  ]
}
```

4. **`_modules/Development_Board/ESP32_DevKit/System/config.json`**:
```json
{
  "mcuFamily": "ESP32",
  "clockFrequency": "240000000",
  "wifi": {
    "enabled": false
  },
  "bluetooth": {
    "enabled": false
  }
}
```

**Validación**: Comparar estructura con `_modules/Development_Board/Development_Board/` del SDK PIC.

---

### Tarea 9: Crear archivos deploy.emic y generate.emic

**Descripción**: Crear los scripts de despliegue y generación para el módulo ESP32-DevKit.

**Referencias**:
- Manual: `Seccion_4/23_Proceso_Generacion_Generate.md` - Sección 23.3
- Manual: `Seccion_4/24_Proceso_Deploy_Instanciacion_Modulo.md` - Sección 24.8
- SDK PIC: `_modules/Development_Board/Development_Board/System/generate.emic`

**Archivos a crear**:

1. **`_modules/Development_Board/ESP32_DevKit/System/deploy.emic`**:
```emic
EMIC:setOutput(SYS:deploy.txt)

    //------------------- Crear archivos de usuario vacíos ----------------
    EMIC:setOutput(SYS:inc/userFncFile.h)
    // file: userFncFile.h
    // Module: .{global.module}.
    // Instance: .{module.name}.
    #ifndef USER_FNC_FILE_H
    #define USER_FNC_FILE_H

    #include <stdint.h>

    #endif
    EMIC:restoreOutput

    EMIC:setOutput(SYS:userFncFile.c)
    // file: userFncFile.c
    // Generated by deploy of .{global.module}.
    #include "inc/userFncFile.h"

    EMIC:restoreOutput

    //------------------- Copiar templates de pestañas ----------------
    EMIC:copy(DEV:_templates/plugins/sidebar-tabs > SYS:EMIC-TABS)

EMIC:restoreOutput
```

2. **`_modules/Development_Board/ESP32_DevKit/System/generate.emic`**:
```emic
EMIC:setOutput(TARGET:generate.txt)

    //-------------- Hardware Config ---------------------
    EMIC:setInput(DEV:_pcb/pcb.emic,pcb=ESP32_DevKitC)

    //------------------- Process EMIC-Generate files result ----------------
    EMIC:setInput(SYS:usedFunction.emic)
    EMIC:setInput(SYS:usedEvent.emic)

    //------------------- APIs -----------------------

    // LED (GPIO2 - onboard LED)
    EMIC:setInput(DEV:_api/Indicators/LEDs/led.emic,name=led1,pin=Led1)

    //-------------------- main  -----------------------
    EMIC:setInput(DEV:_main/baremetal/main.emic)

    //------------------- Copy EMIC-Generate files result ----------------
    EMIC:copy(SYS:inc/userFncFile.h > TARGET:inc/userFncFile.h)
    EMIC:copy(SYS:userFncFile.c > TARGET:userFncFile.c)

    //------------------- Set userFncFile.c as compiler module ----------------
    EMIC:define(c_modules.userFncFile,userFncFile)

    //------------------- Add all compiler modules to the project ----------------
    EMIC:copy(DEV:_templates/projects/esp-idf > TARGET:)

EMIC:restoreOutput
```

**Validación**: Comparar estructura con `generate.emic` del SDK PIC y ejemplos del manual.

---

## Archivos HAL Adicionales Necesarios

### _hal/GPIO/gpio.emic
```emic
EMIC:setInput(DEV:_hard/.{system.ucName}./GPIO/gpio.emic)
```

### _hal/System/system.emic
```emic
EMIC:setInput(DEV:_hard/.{system.ucName}./System/system.emic)
```

### _hard/ESP32/System/system.emic
```emic
EMIC:ifndef _ESP32_SYSTEM_EMIC_
EMIC:define(_ESP32_SYSTEM_EMIC_,true)

EMIC:copy(inc/system_init.h > TARGET:inc/system_init.h)
EMIC:copy(src/system_init.c > TARGET:system_init.c)

EMIC:define(c_modules.system_init,system_init)
EMIC:define(includes_head.system_init,system_init)

EMIC:endif
```

### _hard/ESP32/System/inc/system_init.h
```c
#ifndef SYSTEM_INIT_H
#define SYSTEM_INIT_H

void initSystem(void);

#endif
```

### _hard/ESP32/System/src/system_init.c
```c
#include "inc/system_init.h"
#include "esp_system.h"
#include "nvs_flash.h"

void initSystem(void)
{
    // Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }
}
```

---

## Resumen de Tareas

| # | Tarea | Referencias Manual | Referencias SDK PIC |
|---|-------|-------------------|---------------------|
| 0 | Crear .emic/repository.json | 05b_Carpeta_EMIC_Repository.md | .emic/repository.json |
| 1 | Crear estructura de carpetas | 05_Vision_General_SDK.md | Estructura general |
| 2 | Código GPIO en _hard | 10_Carpeta_Hard.md | _hard/pic24FJ64GA002/GPIO/ |
| 3 | API LED en _api | 07_Carpeta_API.md | led.emic (ejemplos manual) |
| 4 | Estructura _main | 11_Carpeta_Main.md | main.c template |
| 5 | pcb.emic | 12_Carpeta_PCB.md | _pcb/pcb.emic |
| 6 | Template ESP-IDF | 13_Carpeta_Templates.md | _templates/projects/mplabx/ |
| 7 | Carpeta Development_Board | 06_Carpeta_Modules.md | _modules/Development_Board/ |
| 8 | Módulo ESP32-DevKitC | 06_Carpeta_Modules.md, 12_Carpeta_PCB.md | Múltiples archivos |
| 9 | deploy.emic y generate.emic | 23, 24 (Seccion_4) | System/generate.emic |

---

## Orden de Ejecución Recomendado

1. **Tarea 0**: Crear .emic/repository.json (identificación del SDK)
2. **Tarea 1**: Crear estructura de carpetas (base)
3. **Tarea 2**: Código GPIO _hard (capa más baja)
4. **Tarea 5**: pcb.emic (configuración hardware)
5. **HAL adicionales**: gpio.emic y system.emic en _hal
6. **Tarea 4**: Estructura _main
7. **Tarea 3**: API LED en _api
8. **Tarea 6**: Template ESP-IDF
9. **Tarea 7**: Carpeta Development_Board
10. **Tarea 8**: Archivos módulo ESP32-DevKitC
11. **Tarea 9**: deploy.emic y generate.emic

---

## Notas Importantes

1. **ESP-IDF vs XC Compilers**: ESP-IDF usa CMake como sistema de build en lugar de Makefiles tradicionales de MPLAB X.

2. **FreeRTOS**: ESP-IDF incluye FreeRTOS, por lo que el main.c debe usar `app_main()` en lugar de `main()` tradicional.

3. **GPIO ESP32**: Los pines GPIO de ESP32 se acceden mediante la API `driver/gpio.h` de ESP-IDF, no mediante registros directos como en PIC.

4. **Timing**: ESP32 usa `esp_timer_get_time()` para obtener timestamps en microsegundos.

5. **Validación continua**: Cada archivo creado debe compararse con su equivalente en el SDK de PIC para mantener consistencia en la arquitectura EMIC.

6. **Archivo repository.json OBLIGATORIO**: Sin el archivo `.emic/repository.json`, el sistema EMIC no reconocerá el directorio como un SDK válido. Este archivo debe crearse ANTES de cualquier otra tarea (Tarea 0).
