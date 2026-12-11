/**
 * @file salida_tira.h
 * @brief Envío de los colores a la tira WS2812B.
 *
 * Esconde la diferencia entre la placa real (FastLED.show() por PA10) y el
 * simulador Wokwi (SPI1 por PA7). El resto del programa solo llama a estas
 * funciones y no necesita saber en qué modo está.
 */
#pragma once

#include <FastLED.h>

/**
 * Prepara la salida de la tira. Se llama una vez en setup(), antes de
 * arrancar FreeRTOS.
 *
 * @return false si el pin de datos no coincide entre FastLED y STM32duino
 *         (solo en la placa real).
 */
bool iniciarTira(CRGB *leds, uint16_t n);

/** Envía a la tira los colores del arreglo leds[]. */
void mostrarTira(const CRGB *leds, uint16_t n);
