# EMIC SDK - Context for AI Assistants

> This file provides structured context about the EMIC framework for AI code assistants.
> It enables understanding of the architecture, conventions, and procedures needed to
> create modules, APIs, drivers, and hardware definitions within this SDK.

## IDENTITY

- **EMIC** = Electrónica Modular Inteligente Colaborativa (framework low-code para sistemas embebidos IoT/IIoT)
- **This SDK** = EMIC-ESP-IDF (adapted for ESP32 microcontrollers compiled with ESP-IDF)
- **Language** = EMIC-Codify (scripting language for code generation) + C (implementation)

---

## ARCHITECTURE OVERVIEW

```
INTEGRATOR (EMIC-Editor visual) --> Script (XML/JSON)
    |
    v
EMIC Generate (processes generate.emic) --> merges Script + SDK code
    |
    v
Compilable C Project --> Compiler (GCC/XC) --> Firmware (.hex/.bin)
```

### Abstraction Layers (top to bottom)

| Layer | Folder | Purpose | Depends On |
|-------|--------|---------|------------|
| Modules | `_modules/` | Complete HW+FW solutions | APIs, Drivers, HAL |
| APIs | `_api/` | High-level portable abstractions | Drivers, HAL, _util |
| Drivers | `_drivers/` | Specific external chip control | HAL, _util |
| HAL | `_hal/` | MCU peripheral abstraction | _hard |
| Hardware | `_hard/` | MCU-specific register code | nothing |
| Utilities | `_util/` | Pure C utilities (no HW) | nothing |
| System | `_system/` | Core engine (streams, conversions) | HAL |

**Dependency rule:** Dependencies ALWAYS flow downward. Never reference upper layers.

### Supporting Folders

| Folder | Purpose |
|--------|---------|
| `_main/` | Entry point template (main.c with macro expansion) |
| `_pcb/` | PCB pin mapping (logical pin names -> physical pins) |
| `_templates/` | IDE project templates (MPLAB X, ESP-IDF) |
| `.emic/` | SDK metadata (`repository.json` - REQUIRED for SDK recognition) |

---

## SDK FOLDER STRUCTURE

```
EMIC-ESP-IDF/                    <-- SDK Root
├── .emic/
│   └── repository.json          <-- SDK identity (REQUIRED)
├── _api/{Category}/{APIName}/
│   ├── {api}.emic               <-- Tags + dependencies + copy commands
│   ├── inc/{api}.h              <-- Public declarations
│   └── src/{api}.c              <-- Implementation
├── _drivers/{Category}/{DriverName}/
│   ├── {driver}.emic
│   ├── inc/{driver}.h
│   └── src/{driver}.c
├── _hal/{Peripheral}/
│   └── {peripheral}.emic        <-- Delegates to _hard/{MCU}/
├── _hard/{MCUName}/
│   ├── {Peripheral}/            <-- GPIO, UART, SPI, I2C, Timer, ADC, System, pins
│   └── pins/setPinXN.h          <-- One file per physical pin
├── _main/baremetal/
│   ├── main.c                   <-- Template with .{inits.*}. and .{polls.*}. macros
│   └── main.emic
├── _modules/{Category}/{ModuleName}/
│   ├── m_description.json       <-- Hardware metadata
│   └── System/
│       ├── generate.emic        <-- Master generation script
│       ├── deploy.emic          <-- Instantiation script
│       ├── config.json          <-- User-configurable parameters
│       └── module.json          <-- Module metadata
├── _pcb/
│   ├── pcb.emic                 <-- Orchestrator
│   └── inc/{BoardName}.h        <-- Pin mappings per PCB
├── _system/
│   ├── Stream/                  <-- I/O abstraction (streamIn_t, streamOut_t)
│   └── inc/conversionFunctions.h
├── _templates/projects/
│   ├── esp-idf/                 <-- ESP-IDF project template
│   └── mplabx/                  <-- MPLAB X project template
└── _util/                       <-- Comparers, Operators, Selectors, Strings
```

---

## EMIC-CODIFY LANGUAGE REFERENCE

### Logical Volumes

| Volume | Purpose | Example |
|--------|---------|---------|
| `DEV:` | SDK root (read-only source) | `DEV:_api/Indicators/LEDs/led.emic` |
| `TARGET:` | Generated output folder | `TARGET:inc/led_status.h` |
| `SYS:` | Module System folder | `SYS:usedFunction.emic` |
| `USER:` | User/integrator files | `USER:custom.c` |

### Commands

#### File Management

```
EMIC:setInput([vol:][path/]file[, key=value, ...])
```
Process a file. Parameters become local macros inside that file.

```
EMIC:setOutput([vol:][path/]file)
```
Redirect output to file (pushes onto output stack).

```
EMIC:restoreOutput
```
Pop output stack, restore previous output destination.

```
EMIC:copy(source > destination[, key=value, ...])
```
Copy+process file. Shorthand for setOutput + setInput + restoreOutput.

#### Macro Definition

```
EMIC:define(key, value)              -- Global macro
EMIC:define(group.key, value)        -- Grouped macro
EMIC:unDefine([group.]key)           -- Remove macro
```

#### Macro Substitution Syntax

```
.{key}.                  -- Search: local -> global -> ERROR
.{group.key}.            -- Search specific group
.{group.*}.              -- Expand ALL keys in group (one line per key)
.{defaultValue|group.key}.  -- Use defaultValue if not found
```

**CRITICAL: Double-dot for file extensions:**
```
led_.{name}..c    -->  led_status.c   (CORRECT: first dot closes macro, second is extension)
led_.{name}.c     -->  led_statusc    (WRONG: no dot before extension)
```

#### Conditionals

```
EMIC:ifdef macro_name       -- If macro is defined
EMIC:ifndef macro_name      -- If macro is NOT defined
EMIC:if(condition)           -- If condition is true (== and != operators)
EMIC:elif(condition)         -- Else-if
EMIC:else                    -- Else
EMIC:endif                   -- Close conditional (REQUIRED)
```

Examples:
```
EMIC:if(.{config.protocol}.==EMIC_message)
EMIC:if(.{system.ucName}.==ESP32)
EMIC:ifdef usedFunction.LEDs_led1_state
```

#### Iteration

```
EMIC:foreach(group)
  // .{group.key}. and .{group.value}. available
EMIC:endfor
```

#### Tagging (for EMIC Discovery)

```
EMIC:tag(driverName = GroupName)     -- Group resources under this name
EMIC:json(type = Configurator)       -- Define user-configurable options
{ "name":"opt", "legend":"Select", "options":[{"legend":"A","value":"val_a"}] }
```

### Registration Groups (CRITICAL)

These groups connect APIs/Drivers to the main.c template:

| Group | Purpose | How expanded in main.c |
|-------|---------|----------------------|
| `main_includes.{id}` | Register header for #include | `#include "inc/.{main_includes.*}..h"` |
| `c_modules.{id}` | Register .c file for compilation | Used in project template |
| `inits.{id}` | Register init function | `.{inits.*}.()` called at startup |
| `polls.{id}` | Register poll function | `.{polls.*}.()` called in main loop |

---

## HOW TO: CREATE AN API

### 1. Create folder structure
```
_api/{Category}/{APIName}/
    {api}.emic
    inc/{api}.h
    src/{api}.c
```

### 2. Write the .emic file

```c
EMIC:tag(driverName = MyAPI)

/**
* @fn void MyAPI_.{name}._doSomething(uint8_t param);
* @alias .{name}..doSomething
* @brief Short description of what this does
* @param param Description of parameter
* @return Nothing
*/

/**
* @fn extern void MyAPI_.{name}._onEvent(void);
* @alias .{name}..onEvent
* @brief Fires when something happens
* @return Nothing
*/

// Dependencies
EMIC:setInput(DEV:_hal/GPIO/gpio.emic)
EMIC:setInput(DEV:_drivers/SystemTimer/systemTimer.emic)

// Copy files to target (note double-dot before extension!)
EMIC:copy(inc/myapi.h > TARGET:inc/myapi_.{name}..h, name=.{name}., pin=.{pin}.)
EMIC:copy(src/myapi.c > TARGET:myapi_.{name}..c, name=.{name}., pin=.{pin}.)

// Register for compilation
EMIC:define(main_includes.myapi_.{name}., myapi_.{name}.)
EMIC:define(c_modules.myapi_.{name}., myapi_.{name}.)
```

### 3. Write the header (inc/myapi.h)

```c
#ifndef MYAPI_.{name}._H
#define MYAPI_.{name}._H

#include <stdint.h>

// Register init function (called at startup)
void MyAPI_.{name}._init(void);
EMIC:define(inits.MyAPI_.{name}., MyAPI_.{name}._init)

// Register poll function (called every loop iteration - MUST be non-blocking)
void MyAPI_.{name}._poll(void);
EMIC:define(polls.MyAPI_.{name}., MyAPI_.{name}._poll)

// Public functions (only included if actually used by integrator)
EMIC:ifdef usedFunction.MyAPI_.{name}._doSomething
void MyAPI_.{name}._doSomething(uint8_t param);
EMIC:endif

#endif
```

### 4. Write the implementation (src/myapi.c)

```c
#include "myapi_.{name}..h"

// Internal state
static uint8_t myState = 0;

void MyAPI_.{name}._init(void) {
    HAL_GPIO_PinCfg(.{pin}., 0);  // Configure as output
    myState = 0;
}

void MyAPI_.{name}._poll(void) {
    // Non-blocking polling logic
}

EMIC:ifdef usedFunction.MyAPI_.{name}._doSomething
void MyAPI_.{name}._doSomething(uint8_t param) {
    HAL_GPIO_PinSet(.{pin}., param);
    myState = param;
}
EMIC:endif
```

### 5. Use from generate.emic

```
EMIC:setInput(DEV:_api/{Category}/{APIName}/myapi.emic, name=instance1, pin=Led1)
EMIC:setInput(DEV:_api/{Category}/{APIName}/myapi.emic, name=instance2, pin=Led2)
```

### DOXYGEN Tag Reference for Discovery

| Tag | Required | Purpose | Example |
|-----|----------|---------|---------|
| `@fn` | YES | C function signature | `@fn void LED_on(void);` |
| `@alias` | YES | Name in EMIC-Editor | `@alias led1.on` |
| `@brief` | Recommended | Description | `@brief Turn on the LED` |
| `@param` | If params | Document parameter | `@param state 1=on, 0=off` |
| `@return` | Recommended | Return description | `@return Nothing` |
| `@var` | For variables | Published variable | `@var float temp = 0;` |

**Events vs Functions:**
- `@fn void func()` = callable function (user calls it)
- `@fn extern void event()` = event/callback (system calls it, user implements handler)

**Special modifiers:**
- `variadic` = variable arguments: `@fn variadic pSend(char* fmt,...);`
- `concat` = concatenated params: `@alias Send(concat tag, concat msg)`

---

## HOW TO: CREATE A DRIVER

Drivers are like APIs but: NO DOXYGEN tags, NO `EMIC:tag()`, NOT visible in Editor, MUST use include guards.

### Structure
```
_drivers/{Category}/{DriverName}/
    {driver}.emic
    inc/{driver}.h
    src/{driver}.c
```

### .emic boilerplate

```c
EMIC:ifndef _MY_DRIVER_EMIC_
EMIC:define(_MY_DRIVER_EMIC_, true)

// Dependencies (HAL only, never APIs)
EMIC:setInput(DEV:_hal/SPI/SPI.emic, port=.{port}.)

// Copy files
EMIC:copy(inc/mydriver.h > TARGET:inc/mydriver.h, port=.{port}.)
EMIC:copy(src/mydriver.c > TARGET:mydriver.c, port=.{port}.)

// Register for compilation
EMIC:define(c_modules.mydriver, mydriver)

EMIC:endif
```

### Key Differences from API

| Aspect | API | Driver |
|--------|-----|--------|
| DOXYGEN tags | YES | NO |
| `EMIC:tag()` | YES | NO |
| Visible in Editor | YES | NO |
| Include guard | Optional | REQUIRED |
| Depends on | Drivers, HAL | HAL only |
| Naming | `APIName_.{name}._func()` | `DriverName_func()` |

---

## HOW TO: CREATE A MODULE

### 1. Create folder structure
```
_modules/{Category}/{ModuleName}/
    m_description.json
    System/
        generate.emic
        deploy.emic        (optional)
        config.json        (optional)
```

### 2. Write m_description.json

```json
{
    "type": "gcc",
    "toolTip": "Short Name",
    "description": "Full description of the module",
    "Sizes": "7x2cm",
    "Table": [
        {"Name": "VccMax", "Value": "3.3V"},
        {"Name": "VccMin", "Value": "2.7V"}
    ],
    "HardwareDescription": [
        {"PinName": "LED", "PinType": "Led", "PinDescription": "Status LED"},
        {"PinName": "SDA", "PinType": "I2C", "PinDescription": "I2C Data"}
    ],
    "features": ["WiFi connectivity", "Low power"],
    "applications": ["IoT sensor node", "Data logger"],
    "keyWord": ["esp32", "wifi", "sensor"]
}
```

### 3. Write generate.emic (MANDATORY ORDER)

```c
EMIC:setOutput(TARGET:generate.txt)

    // 1. Hardware configuration (FIRST)
    EMIC:setInput(DEV:_pcb/pcb.emic, pcb=MyBoardName)

    // 2. System files (used functions/events from integrator)
    EMIC:setInput(SYS:usedFunction.emic)
    EMIC:setInput(SYS:usedEvent.emic)

    // 3. APIs (each setInput instantiates with parameters)
    EMIC:setInput(DEV:_api/Indicators/LEDs/led.emic, name=statusLed, pin=Led1)
    EMIC:setInput(DEV:_api/Timers/timer_api.emic, name=1)
    EMIC:setInput(DEV:_api/Timers/timer_api.emic, name=2)

    // 4. System includes
    EMIC:setInput(DEV:_system/system.c)
    EMIC:setInput(DEV:_system/system.h)

    // 5. Main entry point
    EMIC:setInput(DEV:_main/baremetal/main.emic)

    // 6. User code
    EMIC:copy(SYS:inc/userFncFile.h > TARGET:inc/userFncFile.h)
    EMIC:copy(SYS:userFncFile.c > TARGET:userFncFile.c)
    EMIC:define(c_modules.userFncFile, userFncFile)

    // 7. Project template (LAST)
    EMIC:copy(DEV:_templates/projects/esp-idf > TARGET:)

EMIC:restoreOutput
```

---

## HOW TO: DEFINE HARDWARE (PCB)

### PCB header file (_pcb/inc/MyBoard.h)

The PCB header generates 3 output files using `EMIC:setOutput`:

```c
// === Section 1: MCU Configuration Fuses ===
EMIC:setOutput(TARGET:inc/systemConfig.h)
// #pragma config directives or ESP-IDF menuconfig equivalents
EMIC:restoreOutput

// === Section 2: System Clock ===
EMIC:setOutput(TARGET:inc/system.h)
#define FOSC 240000000UL
#define FCY  (FOSC/2)
EMIC:restoreOutput

// === Section 3: Pin Mapping ===
EMIC:setOutput(TARGET:inc/pins.h)

// Select MCU (determines which _hard/ folder is used)
EMIC:define(system.ucName, ESP32)

// Map logical names to physical pins
EMIC:setInput(DEV:_hal/pins/setPin.emic, pin=GPIO2, name=Led1)
EMIC:setInput(DEV:_hal/pins/setPin.emic, pin=GPIO4, name=Button1)
EMIC:setInput(DEV:_hal/pins/setPin.emic, pin=GPIO21, name=SDA)
EMIC:setInput(DEV:_hal/pins/setPin.emic, pin=GPIO22, name=SCL)

EMIC:define(system.boardName, MyBoard_V1.0)
EMIC:restoreOutput
```

### Reference from generate.emic
```
EMIC:setInput(DEV:_pcb/pcb.emic, pcb=MyBoard_V1.0)
```

---

## HOW TO: CREATE A NEW SDK

A valid EMIC SDK requires `.emic/repository.json` at root:

```json
{
    "name": "EMIC-ESP-IDF",
    "description": "EMIC SDK for ESP32 with ESP-IDF",
    "type": "SDK",
    "tags": ["esp32", "esp-idf", "iot", "wifi", "bluetooth"],
    "created": "2026-02-02T00:00:00.0000000Z",
    "author": "Author Name",
    "email": "author@example.com",
    "company": "Company Name",
    "license": "Proprietary"
}
```

Valid `type` values: `"SDK"`, `"Library"`, `"Module"`, `"Template"`, `"Extension"`

---

## NAMING CONVENTIONS

| Element | Convention | Example |
|---------|-----------|---------|
| SDK folders | Prefix `_` | `_api/`, `_drivers/` |
| Categories | PascalCase or Snake_Case | `Wireless_Communication` |
| API functions | `APIName_.{name}._functionName()` | `LEDs_led1_state()` |
| Driver functions | `DriverName_functionName()` | `MCP2200_write()` |
| .emic files | lowercase | `led.emic`, `timer_api.emic` |
| Include guards | `_UPPERCASE_EMIC_` | `_RS232_API_EMIC` |
| Pin names | Descriptive | `Led_Status`, `Button_Start` |
| PCB versions | Board_VX.Y | `HRD_USB_V1.1` |
| Macros | `.{name}.` syntax | `.{pin}.`, `.{port}.` |

---

## EXECUTION MODEL (RUNTIME)

```
Power On
  -> initSystem()                    (MCU initialization)
  -> SystemConfig()                  (optional: pre-init config)
  -> .{inits.*}.()                   (all registered init functions)
  -> onReset()                       (optional: post-init startup)
  -> LOOP:
       .{polls.*}.()                 (all registered poll functions - MUST be non-blocking)
```

**Event flow:** Hardware Interrupt -> ISR in _hard -> Driver processes -> EMIC Event -> User callback

---

## COMMON PATTERNS

### Include Guard (for drivers and shared .emic files)
```
EMIC:ifndef _MY_COMPONENT_EMIC_
EMIC:define(_MY_COMPONENT_EMIC_, true)
// ... content ...
EMIC:endif
```

### Parameterized Include Guard (for multi-instance)
```
EMIC:ifndef _UART.{port}._EMIC
EMIC:define(_UART.{port}._EMIC, true)
// ... content ...
EMIC:endif
```

### Conditional Compilation (only include if function is used)
```
EMIC:ifdef usedFunction.LEDs_.{name}._blink
void LEDs_.{name}._blink(uint16_t timeOn, uint16_t period, uint16_t times);
EMIC:endif
```

### HAL Delegation (in _hal/*.emic)
```
EMIC:setInput(DEV:_hard/.{system.ucName}./{Peripheral}/{peripheral}.emic, port=.{port}.)
```

### JSON Configurator (user-selectable options in Editor)
```
EMIC:json(type = Configurator)
{
    "name": "protocol",
    "legend": "Select protocol",
    "brief": "Communication protocol",
    "options": [
        {"legend": "EMIC Message", "value": "EMIC_msg", "brief": "Standard EMIC protocol"},
        {"legend": "Text Line", "value": "TEXT_line", "brief": "Line-terminated text"}
    ]
}
```
Access: `EMIC:if(.{config.protocol}.==EMIC_msg)`

---

## STREAMS (I/O ABSTRACTION)

```c
typedef struct {
    void (*put)(char);
    uint16_t (*getAvailable)(void);
} streamOut_t;

typedef struct {
    char (*get)(void);
    uint16_t (*count)(void);
} streamIn_t;
```

Used for portable I/O - swap UART/USB/WiFi by changing stream pointer.

---

## TROUBLESHOOTING CHECKLIST

| Symptom | Likely Cause | Fix |
|---------|-------------|-----|
| Function not in Editor | Missing `@fn` or `@alias` tag | Add DOXYGEN tags in .emic |
| "Macro not found" error | Missing parameter in `setInput` | Pass required key=value params |
| File `led_statusc` (no dot) | Single dot instead of double | Use `.{name}..c` (double dot) |
| Module won't compile | Missing `c_modules` registration | Add `EMIC:define(c_modules.x, x)` |
| Header not found | Missing `main_includes` registration | Add `EMIC:define(main_includes.x, x)` |
| Init not called | Missing `inits` registration | Add `EMIC:define(inits.x, x_init)` |
| Poll not called | Missing `polls` registration | Add `EMIC:define(polls.x, x_poll)` |
| Circular dependency | Upper layer depending on lower | Restructure: deps flow downward only |
| SDK not recognized | Missing `.emic/repository.json` | Create the file with required fields |
| Target/ code stale | Not regenerated | Run EMIC Generate (Target/ is always fully regenerated) |

---

## DETAILED MANUAL REFERENCE

For deeper information, consult the full development manual at:
`CLAUDE/Manual_Desarrollo_EMIC_V2/`

| Topic | Chapter |
|-------|---------|
| Architecture | Seccion_1_Introduccion/02_Arquitectura.md |
| Glossary | Seccion_1_Introduccion/03_Glosario.md |
| SDK Structure | Seccion_2_Estructura_SDK/05_Vision_General_SDK.md |
| Modules detail | Seccion_2_Estructura_SDK/06_Carpeta_Modules.md |
| API detail | Seccion_2_Estructura_SDK/07_Carpeta_API.md |
| Drivers detail | Seccion_2_Estructura_SDK/08_Carpeta_Drivers.md |
| EMIC-Codify | Seccion_3_EMIC_Codify/16_Fundamentos_Codify_Desarrollo.md |
| Macros system | Seccion_3_EMIC_Codify/18_Sistema_Macros_Sustitucion.md |
| Tags reference | Seccion_3_EMIC_Codify/20_Etiquetado_Recursos_Tags.md |
| API step-by-step | Seccion_4_Desarrollo/21_Desarrollo_API_Paso_a_Paso.md |
| Driver step-by-step | Seccion_4_Desarrollo/22_Desarrollo_Driver.md |
| Generate process | Seccion_4_Desarrollo/23_Proceso_Generacion_Generate.md |
| Module development | Seccion_4_Desarrollo/25_Desarrollo_Modulo_Completo.md |
