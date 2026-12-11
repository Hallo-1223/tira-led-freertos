/**
 * @file main.cpp
 * @brief Animación de una tira WS2812B con FreeRTOS en STM32 (STM32duino).
 *
 * Placa real: Blue Pill (STM32F103C8). Simulador Wokwi: Nucleo C031C6.
 *
 * Arquitectura (3 tareas + 1 cola):
 *
 *   tareaSelector ──(colaEfectos)──> tareaAnimacion ──> mostrarTira() ──> tira WS2812B
 *   (botón / temporizador)            (50 cuadros/s)
 *
 *   tareaLatido: hace parpadear el LED de la placa para mostrar que el sistema vive.
 *
 * Solo tareaAnimacion toca el arreglo leds[] y la tira, por eso no se necesita
 * ningún mutex: las demás tareas se comunican con ella por la cola.
 *
 * MODO_SIMULACION (config.h) elige si la tira se maneja como en la placa real
 * o como en el simulador Wokwi (ver salida_tira.cpp).
 */
#include <Arduino.h>
#include <STM32FreeRTOS.h>  // Debe ir antes de cualquier otra cabecera de FreeRTOS
#include <FastLED.h>

#include "config.h"
#include "efectos.h"
#include "salida_tira.h"

// ---------------------------------------------------------------------------
// Variables globales
// ---------------------------------------------------------------------------

/** Memoria de la tira: un color RGB por LED. Solo la usa tareaAnimacion. */
static CRGB leds[NUM_LEDS];

/** Cola por la que tareaSelector le indica a tareaAnimacion qué efecto mostrar. */
static QueueHandle_t colaEfectos = nullptr;

// ---------------------------------------------------------------------------
// Tarea 1: animación
// ---------------------------------------------------------------------------

/**
 * Dibuja un cuadro y lo envía a la tira a ritmo fijo (CUADROS_POR_SEGUNDO).
 * vTaskDelayUntil() mantiene el periodo exacto aunque dibujar tarde más o menos.
 */
static void tareaAnimacion(void *parametros) {
  (void)parametros;

  Efecto efecto = Efecto::ArcoIris;
  uint32_t cuadro = 0;

  const TickType_t periodo = pdMS_TO_TICKS(1000 / CUADROS_POR_SEGUNDO);
  TickType_t ultimoDespertar = xTaskGetTickCount();

  Serial.println("Tarea de animacion iniciada");

  for (;;) {
    // ¿Llegó un efecto nuevo? Se revisa sin esperar (tiempo de espera = 0).
    Efecto nuevo;
    if (xQueueReceive(colaEfectos, &nuevo, 0) == pdPASS) {
      efecto = nuevo;
      cuadro = 0;
      fill_solid(leds, NUM_LEDS, CRGB::Black);  // el nuevo efecto empieza limpio
    }

    dibujarEfecto(efecto, leds, NUM_LEDS, cuadro);
    cuadro++;

    // Envía los colores a la tira (ver salida_tira.cpp).
    mostrarTira(leds, NUM_LEDS);

    // Duerme hasta el siguiente cuadro y deja el procesador a otras tareas.
    // Si el cuadro tardó más que el periodo, vTaskDelayUntil() no dormiría
    // nada y esta tarea (la de mayor prioridad) no dejaría correr a las
    // demás. En ese caso se reinicia la cuenta y se duerme 1 tick.
    if ((xTaskGetTickCount() - ultimoDespertar) >= periodo) {
      ultimoDespertar = xTaskGetTickCount();
      vTaskDelay(1);
    } else {
      vTaskDelayUntil(&ultimoDespertar, periodo);
    }
  }
}

// ---------------------------------------------------------------------------
// Tarea 2: selector de efecto
// ---------------------------------------------------------------------------

/**
 * Pasa al siguiente efecto cuando se presiona el botón o cuando se cumple
 * SEGUNDOS_POR_EFECTO. Lee el botón cada 20 ms, lo que también elimina los
 * rebotes mecánicos.
 */
static void tareaSelector(void *parametros) {
  (void)parametros;

  const uint8_t totalEfectos = static_cast<uint8_t>(Efecto::Total);
  const TickType_t duracionEfecto = pdMS_TO_TICKS(SEGUNDOS_POR_EFECTO * 1000UL);

  uint8_t indice = 0;
  int estadoAnterior = HIGH;  // con pull-up, el botón suelto se lee en ALTO
  TickType_t ultimoCambio = xTaskGetTickCount();

  Serial.print("Efecto: ");
  Serial.println(nombreEfecto(static_cast<Efecto>(indice)));

  for (;;) {
    const int estado = digitalRead(PIN_BOTON);
    const bool botonPresionado = (estadoAnterior == HIGH) && (estado == LOW);
    estadoAnterior = estado;

    const bool tiempoCumplido = (xTaskGetTickCount() - ultimoCambio) >= duracionEfecto;

    if (botonPresionado || tiempoCumplido) {
      indice = (indice + 1) % totalEfectos;
      const Efecto siguiente = static_cast<Efecto>(indice);

      // Si la cola está llena se espera como máximo 10 ms.
      if (xQueueSend(colaEfectos, &siguiente, pdMS_TO_TICKS(10)) == pdPASS) {
        Serial.print(botonPresionado ? "[boton] " : "[tiempo] ");
        Serial.print("Efecto: ");
        Serial.println(nombreEfecto(siguiente));
      }
      ultimoCambio = xTaskGetTickCount();
    }

    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// ---------------------------------------------------------------------------
// Tarea 3: latido
// ---------------------------------------------------------------------------

/** Destello corto del LED de la placa cada segundo: indica que FreeRTOS está corriendo. */
static void tareaLatido(void *parametros) {
  (void)parametros;

  for (;;) {
    digitalWrite(PIN_LED_PLACA, LED_ENCENDIDO);
    vTaskDelay(pdMS_TO_TICKS(100));
    digitalWrite(PIN_LED_PLACA, LED_APAGADO);
    vTaskDelay(pdMS_TO_TICKS(900));
  }
}

// ---------------------------------------------------------------------------
// Utilidades
// ---------------------------------------------------------------------------

/** Error fatal: el LED de la placa parpadea rápido para siempre. */
static void detenerConError(const char *mensaje) {
  Serial.print("ERROR: ");
  Serial.println(mensaje);
  for (;;) {
    digitalWrite(PIN_LED_PLACA, !digitalRead(PIN_LED_PLACA));
    delay(100);
  }
}

// ---------------------------------------------------------------------------
// setup() y loop()
// ---------------------------------------------------------------------------

void setup() {
  Serial.begin(VELOCIDAD_SERIE);
  Serial.println();
  Serial.println("Tira WS2812B + FreeRTOS en STM32");
  Serial.print("Placa: ");
  Serial.println(NOMBRE_PLACA);
  Serial.println(MODO_SIMULACION ? "Modo: simulador Wokwi (tira en PA7)"
                                 : "Modo: placa real (tira en PA10)");

  pinMode(PIN_LED_PLACA, OUTPUT);
  digitalWrite(PIN_LED_PLACA, LED_APAGADO);
  pinMode(PIN_BOTON, INPUT_PULLUP);

  // Prepara la salida de la tira (FastLED en la placa real, SPI en Wokwi).
  if (!iniciarTira(leds, NUM_LEDS)) {
    detenerConError("PIN_DATOS no coincide entre FastLED y STM32duino; usa PA10");
  }

  // Cola de hasta 4 mensajes de tipo Efecto.
  colaEfectos = xQueueCreate(4, sizeof(Efecto));
  if (colaEfectos == nullptr) {
    detenerConError("no hay memoria para la cola");
  }

  // Crea las tareas: función, nombre, pila (palabras), parámetro, prioridad, identificador.
  const BaseType_t t1 = xTaskCreate(tareaAnimacion, "Animacion", PILA_ANIMACION,
                                    nullptr, PRIORIDAD_ANIMACION, nullptr);
  const BaseType_t t2 = xTaskCreate(tareaSelector, "Selector", PILA_SELECTOR,
                                    nullptr, PRIORIDAD_SELECTOR, nullptr);
  const BaseType_t t3 = xTaskCreate(tareaLatido, "Latido", PILA_LATIDO,
                                    nullptr, PRIORIDAD_LATIDO, nullptr);
  if (t1 != pdPASS || t2 != pdPASS || t3 != pdPASS) {
    detenerConError("no hay memoria para las tareas");
  }

  Serial.println("Iniciando el planificador de FreeRTOS...");

  // A partir de aquí FreeRTOS reparte el procesador entre las tareas.
  // Esta función no regresa mientras el sistema funcione.
  vTaskStartScheduler();

  detenerConError("el planificador no pudo iniciar");
}

void loop() {
  // Con STM32duino FreeRTOS, loop() se ejecuta dentro de la tarea ociosa (idle)
  // cuando ninguna otra tarea necesita el procesador. Nunca debe bloquearse
  // (sin delay() ni esperas). Aquí no se necesita.
}
