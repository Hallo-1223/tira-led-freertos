/**
 * @file config.h
 * @brief Parámetros de hardware y de la animación.
 *
 * Todo lo que normalmente se ajusta (pines, número de LEDs, brillo,
 * velocidad) está aquí, para no tener que buscar en el resto del código.
 */
#pragma once

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Modo: simulador Wokwi o placa real
// ---------------------------------------------------------------------------

/**
 * MODO_SIMULACION se define en modo.h (y en cada entorno de platformio.ini):
 *
 * 1 = simulador Wokwi con una Nucleo C031C6. La señal de la tira sale por
 *     SPI1 (MOSI = PA7), porque el simulador no reproduce la señal que
 *     FastLED genera a mano ("bit-banging").
 * 0 = placa real Blue Pill. La señal sale por PA10 con FastLED.show().
 *
 * En los dos modos los efectos se calculan con FastLED; solo cambia la forma
 * de enviar los colores a la tira (ver salida_tira.cpp).
 */
#include "modo.h"

/** Nombre de la placa, para el mensaje de inicio. */
#if MODO_SIMULACION
#define NOMBRE_PLACA         "Nucleo C031C6 en simulador Wokwi"
#else
#define NOMBRE_PLACA         "Blue Pill STM32F103C8"
#endif

// ---------------------------------------------------------------------------
// Tira de LEDs
// ---------------------------------------------------------------------------

/**
 * Pin de datos de la tira (DIN).
 *
 * Se usa PA10 porque funciona con cualquier versión de FastLED. Con la 3.10.3
 * (la de este proyecto) sirve cualquier pin digital. Desde la 3.10.5, FastLED
 * numera los pines de la Blue Pill distinto que STM32duino y PA10 es el único
 * que coincide: con otro pin configuraría un pin y escribiría en otro.
 * La función verificarPinDatos() de salida_tira.cpp lo comprueba al arrancar.
 */
#define PIN_DATOS            PA10

/** Pin de datos en el simulador: MOSI de SPI1 (D11 en la Nucleo). */
#define PIN_DATOS_SIMULACION PA7

/**
 * Reloj de SPI1 en el simulador. No se conecta a nada, pero el SPI lo
 * necesita. Se usa PB3 (D3) en lugar del pin normal PA5, porque PA5 es el
 * LED verde de la Nucleo.
 */
#define PIN_SCK_SIMULACION   PB3

/** Número de LEDs de la tira. */
#define NUM_LEDS             30

/** Chip de la tira: WS2812B. Otras opciones de FastLED: WS2811, WS2813, WS2815, SK6812... */
#define TIPO_LED             WS2812B

/** Orden de los colores dentro de cada LED. La WS2812B usa verde-rojo-azul. */
#define ORDEN_COLOR          GRB

/** Brillo global de 0 a 255. 64 (25 %) basta para interiores y reduce la corriente. */
#define BRILLO               64

/** Corriente máxima que puede dar la fuente de 5 V, en miliamperes. */
#define LIMITE_MILIAMPERES   1500

// ---------------------------------------------------------------------------
// Otros pines de la placa
// ---------------------------------------------------------------------------

#if MODO_SIMULACION
/** LED verde de la Nucleo (LD4, PA5). Se enciende con nivel ALTO. */
#define PIN_LED_PLACA        PA5
#define LED_ENCENDIDO        HIGH
#define LED_APAGADO          LOW

/** Botón entre PB13 y GND para cambiar de efecto (usa pull-up interno). */
#define PIN_BOTON            PB13
#else
/** LED integrado de la Blue Pill (PC13). Se enciende con nivel BAJO. */
#define PIN_LED_PLACA        PC13
#define LED_ENCENDIDO        LOW
#define LED_APAGADO          HIGH

/** Botón opcional entre PB12 y GND para cambiar de efecto (usa pull-up interno). */
#define PIN_BOTON            PB12
#endif

/**
 * Velocidad del puerto serie de depuración. En las dos placas "Serial" es
 * USART2 (TX = PA2, RX = PA3). En la Nucleo es el valor de fábrica; en la
 * Blue Pill se movió ahí en platformio.ini para dejar libre PA10, que es la
 * recepción de USART1.
 */
#define VELOCIDAD_SERIE      115200

// ---------------------------------------------------------------------------
// Tiempos
// ---------------------------------------------------------------------------

/** Cuadros por segundo de la animación. */
#define CUADROS_POR_SEGUNDO  50

/** Segundos que dura cada efecto antes de pasar al siguiente automáticamente. */
#define SEGUNDOS_POR_EFECTO  10

// ---------------------------------------------------------------------------
// FreeRTOS: tamaño de pila (en palabras de 4 bytes) y prioridad de cada tarea
// ---------------------------------------------------------------------------

#define PILA_ANIMACION       384   // 1536 bytes
#define PILA_SELECTOR        256   // 1024 bytes
#define PILA_LATIDO          128   //  512 bytes

#define PRIORIDAD_ANIMACION  (tskIDLE_PRIORITY + 3)  // la más alta: la animación no debe trabarse
#define PRIORIDAD_SELECTOR   (tskIDLE_PRIORITY + 2)
#define PRIORIDAD_LATIDO     (tskIDLE_PRIORITY + 1)
