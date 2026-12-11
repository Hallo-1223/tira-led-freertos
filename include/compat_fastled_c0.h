/**
 * @file compat_fastled_c0.h
 * @brief Permite compilar FastLED 3.10.3 para el STM32C0 (simulador Wokwi).
 *
 * platformio.ini incluye este archivo antes que cualquier otro, solo en el
 * entorno wokwi_c031c6 (opción "-include").
 *
 * FastLED 3.10.3 no conoce el STM32C0. Con -D STM32F1 usa su código para
 * STM32, pero ese código menciona el contador de ciclos DWT, que el
 * Cortex-M0+ no tiene. Aquí se definen nombres de reemplazo solo para que
 * compile. Ese código ("clockless", usado por FastLED.addLeds()) no se usa
 * en el simulador: la tira se maneja con SPI (ver salida_tira.cpp).
 */
#ifndef COMPAT_FASTLED_C0_H
#define COMPAT_FASTLED_C0_H

#if defined(STM32C0) && !defined(__ASSEMBLER__)

#include <stdint.h>

typedef struct {
  volatile uint32_t CTRL;
  volatile uint32_t CYCCNT;
} CompatDWT_Type;

typedef struct {
  volatile uint32_t DEMCR;
} CompatCoreDebug_Type;

/* Direcciones sin uso real: el código que las menciona nunca se ejecuta. */
#define DWT                         ((CompatDWT_Type *)0xE0001000UL)
#define CoreDebug                   ((CompatCoreDebug_Type *)0xE000EDFCUL)
#define DWT_CTRL_CYCCNTENA_Msk      (1UL)
#define CoreDebug_DEMCR_TRCENA_Msk  (1UL << 24)

#endif

#endif /* COMPAT_FASTLED_C0_H */
