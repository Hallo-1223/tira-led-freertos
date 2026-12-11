/**
 * @file salida_tira.cpp
 * @brief Envío de los colores a la tira: placa real o simulador Wokwi.
 *
 * MODO_SIMULACION (config.h) elige cuál de las dos versiones se compila.
 */
#include "salida_tira.h"

#include "config.h"

#if MODO_SIMULACION

// ===========================================================================
// Simulador Wokwi: la señal WS2812B se genera con SPI1 (MOSI = PA7)
// ===========================================================================
//
// La WS2812B distingue un 0 de un 1 por cuánto tiempo dura el pulso en alto.
// Con el SPI a 3 MHz cada bit de SPI dura 333 ns, así que cada bit de la
// WS2812B se arma con 3 bits de SPI:
//
//   bit 0 -> 100  (333 ns en alto, 667 ns en bajo)
//   bit 1 -> 110  (667 ns en alto, 333 ns en bajo)
//
// Cada LED recibe 24 bits de color, es decir 72 bits de SPI = 9 bytes.
// El hardware SPI marca los tiempos, así que no hace falta apagar las
// interrupciones ni contar ciclos de reloj.

#include <SPI.h>
#include <string.h>

static const uint32_t FRECUENCIA_SPI = 3000000;  // 48 MHz / 16
static const size_t BYTES_POR_LED = 9;
static const size_t BYTES_RESET = 120;  // 320 us en bajo: fin de la trama

static uint8_t bufferSpi[NUM_LEDS * BYTES_POR_LED + BYTES_RESET];

/** Convierte un byte de color (8 bits) en 3 bytes de SPI (24 bits). */
static uint8_t *codificarByte(uint8_t valor, uint8_t *destino) {
  uint32_t codigo = 0;
  for (int8_t bit = 7; bit >= 0; bit--) {
    const bool uno = (valor >> bit) & 0x01;
    codigo = (codigo << 3) | (uno ? 0b110 : 0b100);
  }
  *destino++ = static_cast<uint8_t>(codigo >> 16);
  *destino++ = static_cast<uint8_t>(codigo >> 8);
  *destino++ = static_cast<uint8_t>(codigo);
  return destino;
}

bool iniciarTira(CRGB *leds, uint16_t n) {
  (void)leds;
  (void)n;
  // SPI1: MOSI = PA7 (a la tira), SCK = PB3 (sin conectar), MISO = PA6.
  SPI.setMOSI(PIN_DATOS_SIMULACION);
  SPI.setSCLK(PIN_SCK_SIMULACION);
  SPI.begin();
  return true;
}

void mostrarTira(const CRGB *leds, uint16_t n) {
  if (n > NUM_LEDS) {
    n = NUM_LEDS;
  }

  uint8_t *p = bufferSpi;
  for (uint16_t i = 0; i < n; i++) {
    // La WS2812B recibe los colores en orden verde, rojo, azul.
    // En el simulador se usa el brillo completo: no hay fuente que cuidar.
    p = codificarByte(leds[i].g, p);
    p = codificarByte(leds[i].r, p);
    p = codificarByte(leds[i].b, p);
  }
  memset(p, 0, BYTES_RESET);
  p += BYTES_RESET;

  SPI.beginTransaction(SPISettings(FRECUENCIA_SPI, MSBFIRST, SPI_MODE0));
  SPI.transfer(bufferSpi, nullptr, static_cast<size_t>(p - bufferSpi));
  SPI.endTransaction();
}

#else

// ===========================================================================
// Placa real: FastLED genera la señal en PA10
// ===========================================================================

/**
 * Comprueba que FastLED y el núcleo STM32duino apuntan al mismo pin físico
 * para PIN_DATOS (mismo puerto GPIO y mismo bit). Ver nota en config.h.
 */
static bool verificarPinDatos() {
  const PinName nombre = digitalPinToPinName(PIN_DATOS);
  if (nombre == NC) {
    return false;
  }
  GPIO_TypeDef *puerto = get_GPIO_Port(STM_PORT(nombre));
  const bool mismoPuerto = (FastPin<PIN_DATOS>::port() == &puerto->ODR);
  const bool mismoBit = (FastPin<PIN_DATOS>::mask() == STM_GPIO_PIN(nombre));
  return mismoPuerto && mismoBit;
}

bool iniciarTira(CRGB *leds, uint16_t n) {
  if (!verificarPinDatos()) {
    return false;
  }
  // Tipo de chip, pin, orden de color y número de LEDs.
  FastLED.addLeds<TIPO_LED, PIN_DATOS, ORDEN_COLOR>(leds, n)
      .setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(BRILLO);
  // FastLED baja el brillo automáticamente si el cuadro pediría más corriente.
  FastLED.setMaxPowerInVoltsAndMilliamps(5, LIMITE_MILIAMPERES);
  return true;
}

void mostrarTira(const CRGB *leds, uint16_t n) {
  (void)leds;
  (void)n;
  // FastLED desactiva las interrupciones mientras transmite
  // (unos 30 us por LED: 0.9 ms para 30 LEDs).
  FastLED.show();
}

#endif
