/**
 * @file efectos.h
 * @brief Catálogo de efectos de animación para la tira de LEDs.
 *
 * Cada efecto es una función que dibuja UN cuadro en el arreglo de LEDs.
 * No llama a FastLED.show() ni espera: de eso se encarga la tarea de
 * animación. Así los efectos son fáciles de probar y de agregar.
 */
#pragma once

#include <FastLED.h>

/** Lista de efectos disponibles. "Total" no es un efecto: indica cuántos hay. */
enum class Efecto : uint8_t {
  ArcoIris = 0,   ///< Arcoíris que avanza a lo largo de la tira
  Cometa,         ///< Punto de luz que rebota con estela (tipo "auto fantástico")
  Teatro,         ///< Luces de marquesina: uno de cada tres LEDs, desplazándose
  Respiracion,    ///< Toda la tira sube y baja de intensidad suavemente
  Confeti,        ///< Destellos de colores al azar que se desvanecen
  Total
};

/** Devuelve el nombre del efecto (para mostrarlo por el puerto serie). */
const char *nombreEfecto(Efecto efecto);

/**
 * Dibuja un cuadro del efecto indicado.
 *
 * @param efecto  Efecto a dibujar.
 * @param leds    Arreglo de LEDs a modificar.
 * @param n       Número de LEDs del arreglo.
 * @param cuadro  Número de cuadro desde que empezó el efecto (0, 1, 2...).
 *                Los efectos lo usan como reloj para calcular la posición
 *                y el color, así la animación no depende de millis().
 */
void dibujarEfecto(Efecto efecto, CRGB *leds, uint16_t n, uint32_t cuadro);
