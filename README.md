# Tira LED WS2812B con FreeRTOS en STM32

Animación para una tira de LEDs direccionables WS2812B, programada con el
núcleo **STM32duino** en **PlatformIO**, organizada en tareas de **FreeRTOS**
(librería STM32duino FreeRTOS) y con los efectos calculados con **FastLED**.

El proyecto se prueba en el simulador **Wokwi** (dentro de VS Code) y también
está listo para una placa real Blue Pill.

La documentación completa del proceso (instalación, librerías, código,
simulación y GitHub) está en [`docs/`](docs/README.md).

## Qué hace

- Muestra 5 efectos: arcoíris, cometa, marquesina de teatro, respiración y confeti.
- Cambia de efecto cada 10 segundos o al presionar el botón.
- El LED de la placa da un destello por segundo para indicar que FreeRTOS está corriendo.
- Envía por el puerto serie (115200 baudios) el nombre de cada efecto.

## Dos entornos: simulador y placa real

| Entorno (`platformio.ini`) | Placa | Pin de la tira | Envío de colores | LED | Botón |
| --- | --- | --- | --- | --- | --- |
| `wokwi_c031c6` (por defecto) | Nucleo C031C6 en Wokwi | PA7 | SPI1 a 3 MHz | PA5 (verde, activo en alto) | PB13 |
| `bluepill_f103c8` | Blue Pill STM32F103C8 real | PA10 | `FastLED.show()` | PC13 (activo en bajo) | PB12 |

Cada entorno define `MODO_SIMULACION` (`1` o `0`, ver `include/modo.h`). En los
dos, los efectos se calculan con FastLED. Solo cambia `src/salida_tira.cpp`.

### Por qué el simulador usa la Nucleo C031C6

Al principio el simulador usaba la Blue Pill, pero ahí FreeRTOS no arranca:

1. El puerto `ARM_CM3` de FreeRTOS inicia la primera tarea con la instrucción
   `svc 0`, y la Blue Pill de Wokwi no la ejecuta.
2. El NVIC simulado no guarda prioridades, y la interrupción del reloj
   (SysTick) entra aunque las interrupciones estén apagadas. Eso corrompe las
   listas internas de FreeRTOS y las tareas dormidas nunca despiertan.

La Nucleo C031C6 también es una placa STM32 con STM32duino. Su Cortex-M0+ usa
el puerto `ARM_CM0` de FreeRTOS, que sí funciona en Wokwi.

### Por qué la tira se maneja con SPI en el simulador

`FastLED.show()` genera la señal WS2812B "a mano", contando ciclos de reloj, y
el simulador no la reproduce. En su lugar, el SPI envía cada bit de la WS2812B
como 3 bits: `100` para un 0 y `110` para un 1 (333 ns por bit a 3 MHz). Así el
hardware marca los tiempos.

## Tareas de FreeRTOS

| Tarea | Prioridad | Pila (palabras) | Función |
| --- | --- | --- | --- |
| `Animacion` | 3 | 384 | Dibuja un cuadro y lo envía a la tira 50 veces por segundo |
| `Selector` | 2 | 256 | Lee el botón y el temporizador; manda el siguiente efecto por la cola |
| `Latido` | 1 | 128 | Hace destellar el LED de la placa |

Las tareas se comunican con una cola (`colaEfectos`). Solo la tarea `Animacion`
toca el arreglo de LEDs y la tira, así que no hace falta un mutex.

## Simular en Wokwi

1. Instala la extensión **Wokwi Simulator** en VS Code y activa la licencia.
2. Compila con **Build** (✓) en la barra de PlatformIO. El entorno por defecto es `wokwi_c031c6`.
3. Pulsa `F1` y elige **Wokwi: Start Simulator**.

`wokwi.toml` indica dónde está el programa compilado y `diagram.json` describe
el circuito: Nucleo C031C6, tira de 30 LEDs en PA7, botón en PB13 y monitor
serie en PA2/PA3.

Salida esperada:

```text
Tira WS2812B + FreeRTOS en STM32
Placa: Nucleo C031C6 en simulador Wokwi
Modo: simulador Wokwi (tira en PA7)
Iniciando el planificador de FreeRTOS...
Tarea de animacion iniciada
Efecto: Arcoiris
[tiempo] Efecto: Cometa
[boton] Efecto: Teatro
```

## Placa real (Blue Pill)

Compila y carga con el entorno `bluepill_f103c8` (en la barra de PlatformIO,
elige ese entorno, o usa `pio run -e bluepill_f103c8 -t upload`).

| Blue Pill | Destino | Nota |
| --- | --- | --- |
| PA10 | DIN de la tira | Con una resistencia de 330 Ω en serie |
| GND | GND de la tira y de la fuente | Tierra común obligatoria |
| PB12 | Botón a GND | Opcional |
| PA2 (TX) | RX de un adaptador USB-serie | Opcional, para ver mensajes |
| SWDIO, SWCLK, GND, 3.3V | ST-Link V2 | Para cargar el programa |

La tira se alimenta con una fuente de 5 V aparte, con un capacitor de 1000 µF
entre 5 V y GND cerca de la entrada de la tira.

## Dependencias

| Componente | Versión |
| --- | --- |
| Plataforma `ststm32` | 20.1.0 (STM32duino 3.1.0) |
| `stm32duino/STM32duino FreeRTOS` | 10.3.3 |
| `fastled/FastLED` | 3.10.3 (fija) |

Notas sobre FastLED:

- Se fija en 3.10.3 porque las versiones 3.10.5 a 3.10.10 no compilan junto
  con STM32duino FreeRTOS (`'osMutexDef_t' has no member named 'mutex'`).
- En la Blue Pill se usa PA10, el único pin con el mismo número en FastLED y en
  STM32duino en las versiones nuevas de FastLED. `verificarPinDatos()` lo
  comprueba al arrancar.
- FastLED 3.10.3 no reconoce el STM32C0. En el entorno del simulador,
  `-D STM32F1` le indica que use su código para STM32, e
  `include/compat_fastled_c0.h` define nombres de reemplazo para el contador
  DWT, que el Cortex-M0+ no tiene. Ese código de FastLED no se ejecuta en el
  simulador.

## Estructura

```
platformio.ini                Entornos, placas, librerías y opciones de compilación
wokwi.toml                    Dónde está el programa compilado, para Wokwi
diagram.json                  Circuito virtual de Wokwi
include/modo.h                MODO_SIMULACION (1 = Wokwi, 0 = placa real)
include/config.h              Pines, número de LEDs, brillo, tiempos, pilas y prioridades
include/STM32FreeRTOSConfig.h Configuración de FreeRTOS (la de la librería, sin cambios)
include/compat_fastled_c0.h   Permite compilar FastLED 3.10.3 para el STM32C0
include/efectos.h             Lista de efectos
include/salida_tira.h         Funciones para enviar los colores a la tira
src/efectos.cpp               Dibujo de cada efecto
src/salida_tira.cpp           Envío a la tira: FastLED (placa real) o SPI (Wokwi)
src/main.cpp                  Tareas de FreeRTOS, cola, setup() y loop()
```
