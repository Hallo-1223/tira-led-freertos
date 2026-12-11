# 4. Simulación en Wokwi

[← Índice](README.md)

El proyecto no se probó con hardware físico. Se comprobó en **Wokwi**, un
simulador de microcontroladores que funciona dentro de VS Code.

## Archivos del simulador

### `wokwi.toml`

Le dice a Wokwi dónde está el programa compilado por PlatformIO:

```toml
[wokwi]
version = 1
firmware = '.pio/build/wokwi_c031c6/firmware.bin'
elf = '.pio/build/wokwi_c031c6/firmware.elf'
```

### `diagram.json`

Describe el circuito virtual:

| Componente | Tipo en Wokwi | Conexión |
| --- | --- | --- |
| Placa Nucleo C031C6 | `board-st-nucleo-c031c6` | — |
| Tira de 30 LEDs | `wokwi-led-strip` | DIN → PA7, VDD → 5V, VSS → GND |
| Botón verde | `wokwi-pushbutton` | Un lado → PB13, el otro → GND |
| Monitor serie | `$serialMonitor` | PA2 (TX de la placa) → RX, PA3 (RX de la placa) → TX |

El LED verde de la placa (LD4, en PA5) ya viene incluido en la placa simulada.

## Cómo simular

1. Compilar con **Build** (✓). El entorno por defecto es `wokwi_c031c6`.
2. Pulsar `F1` y elegir **Wokwi: Start Simulator**.
3. Se abre una pestaña con el circuito y, abajo, el monitor serie.
4. Para cambiar de efecto, hacer clic en el botón verde.
5. Si se cambia `diagram.json` o se vuelve a compilar, detener la simulación
   (`F1` → **Wokwi: Stop Simulator**) e iniciarla de nuevo.

Salida del monitor serie:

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

Resultado comprobado: la tira muestra los efectos, cambia cada 10 segundos y al
pulsar el botón, y el LED verde de la placa destella una vez por segundo.

## Problemas encontrados y cómo se resolvieron

### Por qué la tira se maneja con SPI en el simulador

**Problema:** con `FastLED.show()` la tira se quedaba negra en el simulador.

**Causa:** en STM32, FastLED genera la señal de la WS2812B "a mano": apaga las
interrupciones y cuenta ciclos del procesador con el contador DWT para subir y
bajar el pin en el momento exacto. El simulador no reproduce esa señal.

**Solución:** en el simulador, los colores se envían con el periférico SPI,
codificando cada bit de la WS2812B como 3 bits de SPI (ver
[03 - Código](03-codigo.md#simulador-modo_simulacion-1-ws2812b-por-spi)). El
hardware SPI marca los tiempos. Los efectos se siguen calculando con FastLED.

### Por qué el simulador usa la Nucleo C031C6

**Problema:** en la Blue Pill simulada, el programa se detenía justo después
de `Iniciando el planificador de FreeRTOS...`. Ninguna tarea corría.

**Investigación:** se agregaron mensajes de diagnóstico que escribían directo
en el registro del puerto serie (funcionan aunque las interrupciones estén
apagadas). Mostraron tres cosas:

1. **El NVIC simulado no guarda prioridades.** Al escribir `0xFF` en un registro
   de prioridad se leía `0x00` (el chip real devuelve `0xF0`). Las revisiones de
   FreeRTOS (`configASSERT` en `port.c`) fallaban por eso.
2. **La instrucción `svc 0` no hace nada.** El puerto `ARM_CM3` de FreeRTOS
   arranca la primera tarea con esa instrucción. En la Blue Pill simulada no
   saltaba al manejador `SVC_Handler`, y el programa caía en `prvTaskExitError()`.
3. **La interrupción del reloj entra aunque las interrupciones estén
   apagadas.** Los mensajes salían mezclados (`[diag] co[diag] reloj... rr`):
   la interrupción SysTick se metía en medio de una zona que FreeRTOS protege
   con `cpsid i`. Eso no puede pasar en un chip real.

**Intentos en la Blue Pill:**

- Usar el puerto `ARM_CM0` de FreeRTOS, que arranca la primera tarea sin `svc`.
  Las tareas empezaron a correr, pero después de su primera espera
  (`vTaskDelay`) no volvían a despertar.
- Pedir el cambio de tarea desde la tarea ociosa con `taskYIELD()`. No bastó:
  por el punto 3, la interrupción del reloj corrompe las listas internas de
  FreeRTOS y las tareas dormidas se pierden.

**Solución:** simular en la **Nucleo C031C6**, otra placa STM32 que Wokwi
simula y que también se programa con STM32duino y STM32duino FreeRTOS. Su
Cortex-M0+ usa el puerto `ARM_CM0` de FreeRTOS de forma natural, y en el
simulador funciona: las tareas, la cola, el reloj y el botón se comportan como
se espera. La Blue Pill se mantiene en el entorno `bluepill_f103c8` para una
placa real (ver [Anexo](06-anexo-placa-real.md)).

### Otros problemas resueltos

| Problema | Causa | Solución |
| --- | --- | --- |
| `'osMutexDef_t' has no member named 'mutex'` al compilar | FastLED 3.10.5 a 3.10.10 activa un código para CMSIS-RTOS incompatible con STM32duino FreeRTOS | Fijar FastLED en 3.10.3 |
| `This platform isn't recognized by FastLED` con la Nucleo | FastLED 3.10.3 no conoce el STM32C0 | `-D STM32F1` y `include/compat_fastled_c0.h` (ver [02](02-proyecto-y-librerias.md#fastled-en-el-chip-de-la-nucleo-stm32c0)) |
| FreeRTOS no leía `include/STM32FreeRTOSConfig.h` | PlatformIO no pasa la carpeta `include` del proyecto a las librerías | `-I include` en `build_flags` |
| Error `multiple definition of 'HardFault_Handler'` | La librería FreeRTOS ya define ese manejador (hace parpadear el LED 4 veces) | No definirlo en el proyecto |
| Conflicto entre el puerto serie y la tira en la Blue Pill | `Serial` usa USART1, cuyo pin RX es PA10, el pin de la tira | Mover `Serial` a USART2 (PA2/PA3) en `platformio.ini` |
| Pin de la tira distinto entre FastLED y STM32duino en la Blue Pill | Desde la 3.10.5, FastLED numera los pines de la Blue Pill diferente | Usar PA10, el único que coincide, y comprobarlo con `verificarPinDatos()` |
| La animación podía acaparar el procesador | Si un cuadro tarda más de 20 ms, `vTaskDelayUntil()` no duerme | Dormir al menos 1 tick por cuadro |

---

[← Código](03-codigo.md) · [Siguiente: GitHub →](05-github.md)
