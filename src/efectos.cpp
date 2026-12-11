/**
 * @file efectos.cpp
 * @brief Implementación de los efectos de animación.
 *
 * Todos los efectos siguen la misma regla: reciben el número de cuadro y
 * dibujan en el arreglo leds[]. No usan delay() ni millis(), así que el
 * ritmo lo marca la tarea de FreeRTOS que los llama.
 */
#include "efectos.h"

const char *nombreEfecto(Efecto efecto) {
  switch (efecto) {
    case Efecto::ArcoIris:    return "Arcoiris";
    case Efecto::Cometa:      return "Cometa";
    case Efecto::Teatro:      return "Teatro";
    case Efecto::Respiracion: return "Respiracion";
    case Efecto::Confeti:     return "Confeti";
    default:                  return "Desconocido";
  }
}

// ---------------------------------------------------------------------------
// Efectos individuales (static = solo se usan dentro de este archivo)
// ---------------------------------------------------------------------------

/** Arcoíris completo repartido en la tira, que se desplaza 2 tonos por cuadro. */
static void arcoIris(CRGB *leds, uint16_t n, uint32_t cuadro) {
  const uint8_t tonoInicial = static_cast<uint8_t>(cuadro * 2);
  // Los 256 tonos del círculo de color se reparten entre los n LEDs.
  const uint8_t pasoTono = (n >= 256) ? 1 : static_cast<uint8_t>(256 / n);
  fill_rainbow(leds, n, tonoInicial, pasoTono);
}

/** Un punto brillante que va y viene, dejando una estela que se apaga. */
static void cometa(CRGB *leds, uint16_t n, uint32_t cuadro) {
  // Oscurece todos los LEDs un 25 % (64/256): eso crea la estela.
  fadeToBlackBy(leds, n, 64);

  if (n < 2) {
    leds[0] = CHSV(static_cast<uint8_t>(cuadro), 255, 255);
    return;
  }

  // Un viaje de ida y vuelta mide 2*(n-1) pasos.
  const uint32_t recorrido = 2u * (n - 1u);
  const uint32_t paso = cuadro % recorrido;
  // Primera mitad: avanza (0 -> n-1). Segunda mitad: regresa (n-2 -> 1).
  const uint16_t posicion = (paso < n) ? paso : (recorrido - paso);

  // La cabeza del cometa cambia de color poco a poco.
  leds[posicion] = CHSV(static_cast<uint8_t>(cuadro), 255, 255);
}

/** Luces de marquesina de teatro: se enciende 1 de cada 3 LEDs y el patrón avanza. */
static void teatro(CRGB *leds, uint16_t n, uint32_t cuadro) {
  const uint8_t desplazamiento = (cuadro / 5) % 3;  // avanza un lugar cada 5 cuadros
  const CRGB color = CHSV(static_cast<uint8_t>(cuadro / 2), 255, 255);

  for (uint16_t i = 0; i < n; i++) {
    leds[i] = ((i % 3) == desplazamiento) ? color : CRGB(CRGB::Black);
  }
}

/** Toda la tira "respira": sube y baja de intensidad con una curva suave. */
static void respiracion(CRGB *leds, uint16_t n, uint32_t cuadro) {
  // cubicwave8 convierte una rampa 0..255 en una onda suave 0..255..0.
  // Con 2 unidades por cuadro, un ciclo dura 128 cuadros (unos 2.5 s a 50 fps).
  const uint8_t onda = cubicwave8(static_cast<uint8_t>(cuadro * 2));
  const uint8_t nivel = 8 + scale8(onda, 247);           // nunca se apaga del todo
  const uint8_t tono = static_cast<uint8_t>(160 + (cuadro / 128) * 32);  // cambia de color en cada ciclo
  fill_solid(leds, n, CHSV(tono, 255, nivel));
}

/** Destellos de colores en posiciones al azar que se desvanecen poco a poco. */
static void confeti(CRGB *leds, uint16_t n, uint32_t cuadro) {
  fadeToBlackBy(leds, n, 10);
  if ((cuadro % 2) == 0) {  // un destello nuevo cada 2 cuadros
    const uint16_t posicion = random16(n);
    leds[posicion] += CHSV(static_cast<uint8_t>(cuadro + random8(64)), 200, 255);
  }
}

// ---------------------------------------------------------------------------
// Punto de entrada único
// ---------------------------------------------------------------------------

void dibujarEfecto(Efecto efecto, CRGB *leds, uint16_t n, uint32_t cuadro) {
  if (n == 0) {
    return;
  }
  switch (efecto) {
    case Efecto::ArcoIris:    arcoIris(leds, n, cuadro);    break;
    case Efecto::Cometa:      cometa(leds, n, cuadro);      break;
    case Efecto::Teatro:      teatro(leds, n, cuadro);      break;
    case Efecto::Respiracion: respiracion(leds, n, cuadro); break;
    case Efecto::Confeti:     confeti(leds, n, cuadro);     break;
    default:                  fill_solid(leds, n, CRGB::Black); break;
  }
}
