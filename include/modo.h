/**
 * @file modo.h
 * @brief Interruptor entre el simulador Wokwi y la placa real.
 *
 * Está en un archivo aparte porque lo leen tanto el programa (config.h) como
 * la configuración de FreeRTOS (STM32FreeRTOSConfig.h).
 *
 *   1 = simulador Wokwi (entorno wokwi_c031c6, placa Nucleo C031C6)
 *   0 = placa real      (entorno bluepill_f103c8, placa Blue Pill)
 *
 * Cada entorno de platformio.ini lo define con -D MODO_SIMULACION=...
 * Si no se define, se deduce de la placa.
 */
#ifndef MODO_H
#define MODO_H

#ifndef MODO_SIMULACION
#if defined(STM32C0)
#define MODO_SIMULACION 1
#else
#define MODO_SIMULACION 0
#endif
#endif

#endif /* MODO_H */
