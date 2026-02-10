Plan: Crear SystemTimer Driver y compatibilizar getSystemMilis()

 Problema

 La función LEDs_.{name}._poll() en led.c usa directamente esp_timer_get_time() / 1000 en lugar de getSystemMilis(), lo que rompe la compatibilidad con el SDK de PIC. Falta toda la cadena del driver
 SystemTimer.

 Análisis del SDK PIC (referencia)

 Arquitectura de timing en PIC:
 _hard/pic24FJ64GA002/Timer/ → Timer4 ISR (1ms interrupt) → callback()
          ↑
 _hal/Timer/timer.emic → delegación
          ↑
 _drivers/SystemTimer/ → getSystemMilis() (contador uint32_t incrementado por callback)
          ↑
 _api/Indicators/LEDs/led.c → usa getSystemMilis() para timing no-bloqueante

 Decisión de diseño para ESP32: ESP-IDF provee esp_timer_get_time() (microsegundos desde boot, siempre disponible). No necesitamos un interrupt de timer + callback como PIC. Usaremos #define para mapear
 getSystemMilis() a esp_timer_get_time() / 1000, manteniendo la misma estructura de capas para compatibilidad arquitectónica.

 ---
 Archivos a CREAR (6 archivos nuevos)

 Paso 1: Hardware Timer - _hard/ESP32/Timer/

 1.1 _hard/ESP32/Timer/timer.emic
 EMIC:ifndef _ESP32_TIMER_EMIC_
 EMIC:define(_ESP32_TIMER_EMIC_,true)

 EMIC:copy(inc/timer.h > TARGET:main/inc/timer.h)

 EMIC:endif
 - Patrón: igual que _hard/ESP32/GPIO/gpio.emic
 - Include guard obligatorio (es driver/hard)
 - Solo copia el header (no hay .c, todo se resuelve con #define)

 1.2 _hard/ESP32/Timer/inc/timer.h
 #ifndef ESP32_TIMER_H_
 #define ESP32_TIMER_H_

 #include "esp_timer.h"

 // ESP32 compatibility: esp_timer_get_time() returns microseconds since boot
 // Map to PIC-compatible millisecond interface via #define
 #define getSystemMilis() ((uint32_t)(esp_timer_get_time() / 1000))

 // PIC compatibility types (Timer4 callback pattern)
 typedef void (*Timer4_Callbak_t)(void);

 // On ESP32, system timer is always running - init is no-op
 static inline void timer4_init(Timer4_Callbak_t callback) {
     (void)callback;
 }

 #endif
 - #define getSystemMilis(): Mapea directamente a esp_timer_get_time() / 1000
 - Timer4_Callbak_t: Tipo mantenido para compatibilidad con PIC
 - timer4_init(): No-op en ESP32 (timer siempre está corriendo)

 Paso 2: HAL Timer - _hal/Timer/

 2.1 _hal/Timer/timer.emic
 EMIC:setInput(DEV:_hard/.{system.ucName}./Timer/timer.emic)
 - Patrón: igual que _hal/GPIO/gpio.emic y _hal/System/system.emic
 - Delegación estándar al hardware específico del MCU

 Paso 3: Driver SystemTimer - _drivers/SystemTimer/

 3.1 _drivers/SystemTimer/systemTimer.emic
 EMIC:ifndef _SYSTEM_TIMER_EMIC_
 EMIC:define(_SYSTEM_TIMER_EMIC_,true)

 EMIC:setInput(DEV:_hal/Timer/timer.emic)

 EMIC:copy(inc/systemTimer.h > TARGET:main/inc/systemTimer.h)
 EMIC:copy(src/systemTimer.c > TARGET:main/systemTimer.c)

 EMIC:define(main_includes.systemTimer,systemTimer)
 EMIC:define(c_modules.systemTimer,systemTimer)

 EMIC:endif
 - Include guard obligatorio (es driver)
 - Depende de _hal/Timer/timer.emic
 - Registra header y módulo de compilación
 - Patrón idéntico al SDK PIC

 3.2 _drivers/SystemTimer/inc/systemTimer.h
 #ifndef SYSTEM_TIMER_H_
 #define SYSTEM_TIMER_H_

 #include <stdint.h>
 #include "inc/timer.h"

 // getSystemMilis() is defined as #define in timer.h for ESP32
 // On PIC, it's a real function backed by Timer4 interrupt

 void systemTimeInit(void);
 EMIC:define(inits.systemTimeInit,systemTimeInit)

 #endif
 - Incluye timer.h que trae el #define getSystemMilis()
 - Registra systemTimeInit como función init
 - Compatible con PIC (misma interfaz pública)

 3.3 _drivers/SystemTimer/src/systemTimer.c
 #include "inc/systemTimer.h"

 void systemTimeInit(void)
 {
     // On ESP32, esp_timer is always running since boot
     // getSystemMilis() is mapped via #define to esp_timer_get_time() / 1000
     // No hardware timer initialization needed
 }
 - Init vacío para ESP32 (esp_timer siempre corre)
 - En PIC, aquí se llama timer4_init(callback) para registrar el ISR

 ---
 Archivos a MODIFICAR (2 archivos)

 Paso 4: Modificar LED API

 4.1 _api/Indicators/LEDs/led.emic (línea 23)
 - Agregar antes de EMIC:setInput(DEV:_hal/GPIO/gpio.emic):
 EMIC:setInput(DEV:_drivers/SystemTimer/systemTimer.emic)
 - Esto trae getSystemMilis() como dependencia del LED API
 - Idéntico al led.emic del SDK PIC

 4.2 _api/Indicators/LEDs/src/led.c
 - Agregar include: #include "inc/systemTimer.h"
 - Reemplazar esp_timer_get_time() / 1000 por getSystemMilis() (3 ocurrencias)
   - Línea 29: blkLed_tStamp = esp_timer_get_time() / 1000; → blkLed_tStamp = getSystemMilis();
   - Línea 37: uint32_t currentTime = esp_timer_get_time() / 1000; → uint32_t currentTime = getSystemMilis();
   - (líneas 39 y 45 ya usan currentTime, no necesitan cambio)

 ---
 Resumen de cambios
 ┌─────┬───────────┬────────────────────────────────────────┬──────────┐
 │  #  │  Acción   │                Archivo                 │   Capa   │
 ├─────┼───────────┼────────────────────────────────────────┼──────────┤
 │ 1   │ CREAR     │ _hard/ESP32/Timer/timer.emic           │ Hardware │
 ├─────┼───────────┼────────────────────────────────────────┼──────────┤
 │ 2   │ CREAR     │ _hard/ESP32/Timer/inc/timer.h          │ Hardware │
 ├─────┼───────────┼────────────────────────────────────────┼──────────┤
 │ 3   │ CREAR     │ _hal/Timer/timer.emic                  │ HAL      │
 ├─────┼───────────┼────────────────────────────────────────┼──────────┤
 │ 4   │ CREAR     │ _drivers/SystemTimer/systemTimer.emic  │ Driver   │
 ├─────┼───────────┼────────────────────────────────────────┼──────────┤
 │ 5   │ CREAR     │ _drivers/SystemTimer/inc/systemTimer.h │ Driver   │
 ├─────┼───────────┼────────────────────────────────────────┼──────────┤
 │ 6   │ CREAR     │ _drivers/SystemTimer/src/systemTimer.c │ Driver   │
 ├─────┼───────────┼────────────────────────────────────────┼──────────┤
 │ 7   │ MODIFICAR │ _api/Indicators/LEDs/led.emic          │ API      │
 ├─────┼───────────┼────────────────────────────────────────┼──────────┤
 │ 8   │ MODIFICAR │ _api/Indicators/LEDs/src/led.c         │ API      │
 └─────┴───────────┴────────────────────────────────────────┴──────────┘
 Flujo de dependencias resultante

 led.emic
   → EMIC:setInput(DEV:_drivers/SystemTimer/systemTimer.emic)
     → EMIC:setInput(DEV:_hal/Timer/timer.emic)
       → EMIC:setInput(DEV:_hard/ESP32/Timer/timer.emic)
         → copia timer.h (contiene #define getSystemMilis())
     → copia systemTimer.h (incluye timer.h, registra systemTimeInit como init)
     → copia systemTimer.c (implementa systemTimeInit vacío)
   → EMIC:setInput(DEV:_hal/GPIO/gpio.emic)
     → ...
   → copia led.h, led.c (usa getSystemMilis() vía #define de timer.h)

 Compatibilidad PIC
 ┌──────────────────┬──────────────────────────────┬─────────────────────────────────────┐
 │     Elemento     │           PIC SDK            │              ESP32 SDK              │
 ├──────────────────┼──────────────────────────────┼─────────────────────────────────────┤
 │ getSystemMilis() │ Función real (lee counter)   │ #define → esp_timer_get_time()/1000 │
 ├──────────────────┼──────────────────────────────┼─────────────────────────────────────┤
 │ systemTimeInit() │ Registra callback con Timer4 │ No-op (timer siempre corre)         │
 ├──────────────────┼──────────────────────────────┼─────────────────────────────────────┤
 │ timer4_init()    │ Configura Timer4 + prescaler │ static inline no-op                 │
 ├──────────────────┼──────────────────────────────┼─────────────────────────────────────┤
 │ Timer4_Callbak_t │ Tipo de callback ISR         │ Typedef mantenido (sin uso)         │
 ├──────────────────┼──────────────────────────────┼─────────────────────────────────────┤
 │ systemTimer.emic │ Idéntico patrón              │ Idéntico patrón                     │
 ├──────────────────┼──────────────────────────────┼─────────────────────────────────────┤
 │ led.c timing     │ getSystemMilis()             │ getSystemMilis() (macro)            │
 └──────────────────┴──────────────────────────────┴─────────────────────────────────────┘
 Verificación

 1. Tras crear los archivos, el flujo EMIC-Generate debería:
   - generate.emic → led.emic → systemTimer.emic → timer.emic → copia timer.h con #define
   - led.c compilará usando getSystemMilis() que se resuelve a esp_timer_get_time() / 1000
 2. systemTimeInit() se registra como init y se llama en el startup
 3. No se necesitan cambios en generate.emic (el driver se arrastra automáticamente desde led.emic)