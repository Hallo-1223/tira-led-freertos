# 3. Código

[← Índice](README.md)

## Arquitectura

El programa se divide en **3 tareas de FreeRTOS** que se comunican por una
**cola**:

```
                    colaEfectos (4 lugares)
  ┌──────────────┐  ───────────────────────>  ┌────────────────┐     mostrarTira()     ┌──────────────┐
  │ tareaSelector│   "siguiente efecto"       │ tareaAnimacion │  ──────────────────>  │ Tira WS2812B │
  │ prioridad 2  │                            │ prioridad 3    │                       │   30 LEDs    │
  └──────────────┘                            └────────────────┘                       └──────────────┘
   lee el botón cada 20 ms                     50 cuadros por segundo
   y cuenta 10 s por efecto

  ┌──────────────┐
  │ tareaLatido  │  destello del LED de la placa: 100 ms encendido, 900 ms apagado
  │ prioridad 1  │
  └──────────────┘
```

| Tarea | Prioridad | Pila | Qué hace |
| --- | --- | --- | --- |
| `Animacion` | `tskIDLE_PRIORITY + 3` | 384 palabras (1536 B) | Cada 20 ms revisa la cola, dibuja un cuadro del efecto y lo envía a la tira |
| `Selector` | `tskIDLE_PRIORITY + 2` | 256 palabras (1024 B) | Cada 20 ms lee el botón; si se pulsó o pasaron 10 s, manda el siguiente efecto por la cola |
| `Latido` | `tskIDLE_PRIORITY + 1` | 128 palabras (512 B) | Hace destellar el LED de la placa para mostrar que el sistema funciona |

Decisiones de diseño:

- **La animación tiene la prioridad más alta**, para que su ritmo de 50 cuadros
  por segundo no se interrumpa por las otras tareas.
- **Solo `tareaAnimacion` toca el arreglo `leds[]` y la tira.** Las demás
  tareas le piden cambios por la cola. Así no hay dos tareas modificando lo
  mismo a la vez y no hace falta un mutex.
- **Ninguna tarea usa `delay()`.** Usan `vTaskDelay()` o `vTaskDelayUntil()`,
  que duermen la tarea y dejan el procesador a las demás.
- **`loop()` está vacío.** Con STM32duino FreeRTOS, `loop()` corre dentro de la
  tarea ociosa (la de menor prioridad) y nunca debe bloquearse.

## Archivos

| Archivo | Contenido |
| --- | --- |
| `include/modo.h` | Macro `MODO_SIMULACION`: 1 = simulador Wokwi, 0 = placa real |
| `include/config.h` | Pines, número de LEDs, brillo, tiempos, pilas y prioridades |
| `include/efectos.h` / `src/efectos.cpp` | Lista de efectos y dibujo de cada uno |
| `include/salida_tira.h` / `src/salida_tira.cpp` | Envío de los colores a la tira (SPI en el simulador, FastLED en la placa real) |
| `include/STM32FreeRTOSConfig.h` | Configuración de FreeRTOS (la de la librería, sin cambios) |
| `include/compat_fastled_c0.h` | Permite compilar FastLED 3.10.3 para el STM32C0 (ver [02](02-proyecto-y-librerias.md#fastled-en-el-chip-de-la-nucleo-stm32c0)) |
| `src/main.cpp` | Tareas, cola, `setup()` y `loop()` |

## `include/config.h`

Reúne todo lo que normalmente se ajusta, para no buscar números por el código:

| Constante | Valor | Significado |
| --- | --- | --- |
| `NUM_LEDS` | 30 | LEDs de la tira |
| `PIN_DATOS` | PA10 | Pin de la tira en la placa real |
| `PIN_DATOS_SIMULACION` | PA7 | Pin de la tira en el simulador (MOSI de SPI1) |
| `PIN_SCK_SIMULACION` | PB3 | Reloj de SPI1 en el simulador (sin conectar; se aparta de PA5, que es el LED) |
| `PIN_LED_PLACA` | PA5 (Nucleo) / PC13 (Blue Pill) | LED de la placa |
| `LED_ENCENDIDO` / `LED_APAGADO` | HIGH/LOW (Nucleo), LOW/HIGH (Blue Pill) | El LED de la Blue Pill se enciende con nivel bajo |
| `PIN_BOTON` | PB13 (Nucleo) / PB12 (Blue Pill) | Botón a GND con resistencia pull-up interna |
| `TIPO_LED`, `ORDEN_COLOR` | WS2812B, GRB | Chip de la tira y orden de los colores (verde, rojo, azul) |
| `BRILLO` | 64 | Brillo en la placa real (25 %) |
| `LIMITE_MILIAMPERES` | 1500 | Corriente máxima de la fuente de 5 V (placa real) |
| `CUADROS_POR_SEGUNDO` | 50 | Velocidad de la animación |
| `SEGUNDOS_POR_EFECTO` | 10 | Tiempo antes de pasar al siguiente efecto |
| `PILA_*`, `PRIORIDAD_*` | ver tabla de tareas | Tamaño de pila y prioridad de cada tarea |

## `src/main.cpp`

### `setup()`

Se ejecuta una vez al arrancar, antes de FreeRTOS:

1. Abre el puerto serie a 115200 baudios e imprime la placa y el modo.
2. Configura el LED de la placa como salida y el botón como entrada con pull-up.
3. Llama a `iniciarTira()` para preparar el envío a la tira.
4. Crea la cola: `xQueueCreate(4, sizeof(Efecto))`.
5. Crea las 3 tareas con `xTaskCreate(función, nombre, pila, parámetro, prioridad, identificador)`.
6. Arranca FreeRTOS con `vTaskStartScheduler()`. Esta función no regresa: desde
   aquí FreeRTOS reparte el procesador entre las tareas.

Si algo falla (no hay memoria para la cola o las tareas), `detenerConError()`
imprime el error y hace parpadear el LED rápido para siempre.

### `tareaAnimacion`

```cpp
for (;;) {
  Efecto nuevo;
  if (xQueueReceive(colaEfectos, &nuevo, 0) == pdPASS) {  // ¿llegó un efecto? (sin esperar)
    efecto = nuevo;
    cuadro = 0;
    fill_solid(leds, NUM_LEDS, CRGB::Black);              // el nuevo efecto empieza limpio
  }
  dibujarEfecto(efecto, leds, NUM_LEDS, cuadro);           // dibuja un cuadro
  cuadro++;
  mostrarTira(leds, NUM_LEDS);                             // lo envía a la tira
  // duerme hasta el siguiente cuadro (20 ms)
}
```

- La cola se revisa con tiempo de espera **0**: si no hay mensaje, la animación
  sigue sin detenerse.
- `vTaskDelayUntil(&ultimoDespertar, periodo)` duerme hasta el siguiente
  múltiplo de 20 ms. A diferencia de `vTaskDelay()`, mantiene un periodo exacto
  aunque dibujar tarde más o menos.
- Si un cuadro tardara más de 20 ms, `vTaskDelayUntil()` no dormiría nada y esta
  tarea, que es la de mayor prioridad, no dejaría correr a las demás. Para
  evitarlo, en ese caso se reinicia la cuenta y se duerme 1 tick con
  `vTaskDelay(1)`.

### `tareaSelector`

- Lee el botón cada 20 ms. Detecta el **flanco** de ALTO a BAJO, el momento en
  que se pulsa, para que mantenerlo pulsado no cambie varios efectos. Leer cada
  20 ms también filtra los rebotes mecánicos del botón.
- Calcula el tiempo con `xTaskGetTickCount()`. Si pasaron 10 s o se pulsó el
  botón, avanza al siguiente efecto (`(indice + 1) % total`), lo manda con
  `xQueueSend()` e imprime `[boton] Efecto: X` o `[tiempo] Efecto: X`.

### `tareaLatido`

Enciende el LED 100 ms y lo apaga 900 ms con `vTaskDelay()`. Si el LED
destella, FreeRTOS está repartiendo el procesador correctamente.

## `src/efectos.cpp`

Cada efecto es una función que **dibuja un solo cuadro** a partir del número de
cuadro (0, 1, 2...). No espera ni envía nada a la tira. Así los efectos no
dependen del tiempo real y es fácil agregar más.

| Efecto | Cómo funciona |
| --- | --- |
| **Arcoíris** | `fill_rainbow()` reparte los 256 tonos entre los 30 LEDs; el tono inicial avanza 2 por cuadro, así el arcoíris se desplaza |
| **Cometa** | `fadeToBlackBy(leds, n, 64)` oscurece todo un 25 % por cuadro (la estela) y se pinta un punto que va y viene; un viaje de ida y vuelta son `2·(n−1)` pasos |
| **Teatro** | Se enciende 1 de cada 3 LEDs (`i % 3 == desplazamiento`); el patrón avanza un lugar cada 5 cuadros y el color cambia poco a poco |
| **Respiración** | `cubicwave8()` convierte una rampa en una onda suave 0→255→0; toda la tira (`fill_solid`) sube y baja de brillo, y cambia de color en cada ciclo |
| **Confeti** | Cada 2 cuadros aparece un destello de color en una posición al azar (`random16`), y `fadeToBlackBy(leds, n, 10)` los apaga poco a poco |

`dibujarEfecto()` es el único punto de entrada: elige la función con un
`switch`. `nombreEfecto()` devuelve el nombre para el puerto serie.

## `src/salida_tira.cpp`

Esconde la diferencia entre el simulador y la placa real. El resto del programa
solo llama a `iniciarTira()` y `mostrarTira()`.

### Simulador (`MODO_SIMULACION 1`): WS2812B por SPI

La WS2812B recibe 24 bits por LED (verde, rojo y azul, 8 bits cada uno) por un
solo cable. Distingue un 0 de un 1 por cuánto dura el pulso en alto:

| Bit | Pulso en alto | Pulso en bajo |
| --- | --- | --- |
| 0 | corto (~0.35 µs) | largo (~0.8 µs) |
| 1 | largo (~0.7 µs) | corto (~0.6 µs) |

Con el SPI a **3 MHz** cada bit de SPI dura 333 ns. Cada bit de la WS2812B se
arma con 3 bits de SPI:

```
bit 0  ->  1 0 0   (333 ns en alto, 667 ns en bajo)
bit 1  ->  1 1 0   (667 ns en alto, 333 ns en bajo)
```

`codificarByte()` convierte un byte de color en 3 bytes de SPI. Cada LED ocupa
9 bytes. Al final se agregan 120 bytes en cero (320 µs en bajo), la señal de
"fin de trama" que hace que los LEDs muestren los colores. Se envía todo con
`SPI.transfer()`. El hardware SPI marca los tiempos, así que no hace falta
apagar interrupciones.

El SPI1 se configura con MOSI = PA7 (a la tira) y SCK = PB3, porque el pin de
reloj normal, PA5, es el LED de la Nucleo.

### Placa real (`MODO_SIMULACION 0`): FastLED

```cpp
FastLED.addLeds<WS2812B, PA10, GRB>(leds, n).setCorrection(TypicalLEDStrip);
FastLED.setBrightness(64);
FastLED.setMaxPowerInVoltsAndMilliamps(5, 1500);
...
FastLED.show();
```

- `setMaxPowerInVoltsAndMilliamps()` baja el brillo automáticamente si un cuadro
  pidiera más corriente de la que da la fuente.
- `verificarPinDatos()` comprueba al arrancar que FastLED y STM32duino apunten
  al mismo pin físico. En las versiones nuevas de FastLED, PA10 es el único pin
  de la Blue Pill con el mismo número en las dos.

---

[← Proyecto y librerías](02-proyecto-y-librerias.md) · [Siguiente: Simulación en Wokwi →](04-simulacion-wokwi.md)
