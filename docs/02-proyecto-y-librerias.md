# 2. Proyecto y librerías

[← Índice](README.md)

## 1. Crear el proyecto

STM32duino es el núcleo Arduino oficial de STMicroelectronics para sus
microcontroladores STM32. En PlatformIO se elige con la plataforma **ST STM32**
y el framework **Arduino**.

1. Abrir **PIO Home** (icono de la hormiga → **Quick Access** → **PIO Home** → **Open**).
2. Pulsar **+ New Project**.
3. Llenar el formulario:
   - **Name:** `tira-led-freertos`
   - **Board:** `BluePill F103C8 (Generic)`. Al escribir "bluepill" aparece en la lista.
   - **Framework:** `Arduino`. En las placas STM32, Arduino significa STM32duino.
   - **Location:** dejar marcada **Use default location**. El proyecto queda en
     `Documentos\PlatformIO\Projects\tira-led-freertos`.
4. Pulsar **Finish**. La primera vez, PlatformIO descarga la plataforma
   `ststm32`, el núcleo STM32duino y el compilador ARM. Tarda unos minutos.

PlatformIO crea esta estructura:

```
tira-led-freertos/
├── include/         cabeceras (.h) del proyecto
├── lib/             librerías propias (no se usa)
├── src/             código fuente (.cpp)
├── test/            pruebas (no se usa)
└── platformio.ini   configuración del proyecto
```

## 2. El archivo `platformio.ini`

Al principio el proyecto solo tenía la Blue Pill. Después se agregó un segundo
entorno para el simulador, con la placa **Nucleo C031C6**; en
[04 - Simulación](04-simulacion-wokwi.md#por-qué-el-simulador-usa-la-nucleo-c031c6)
se explica por qué. El archivo quedó así (resumido):

```ini
[platformio]
default_envs = wokwi_c031c6        ; entorno que se compila con Build

[env]                              ; opciones comunes a los dos entornos
platform = ststm32
framework = arduino
monitor_speed = 115200
lib_deps =
    stm32duino/STM32duino FreeRTOS@^10.3.3
    fastled/FastLED@3.10.3
build_flags =
    -I include

[env:wokwi_c031c6]                 ; simulador Wokwi
board = nucleo_c031c6
build_flags =
    ${env.build_flags}
    -D MODO_SIMULACION=1
    -D STM32F1
    -include compat_fastled_c0.h

[env:bluepill_f103c8]              ; placa real
board = bluepill_f103c8
upload_protocol = stlink
debug_tool = stlink
build_flags =
    ${env.build_flags}
    -D MODO_SIMULACION=0
    -D SERIAL_UART_INSTANCE=2
    -D PIN_SERIAL_TX=PA2
    -D PIN_SERIAL_RX=PA3
```

| Opción | Para qué sirve |
| --- | --- |
| `platform = ststm32` | Plataforma de STMicroelectronics (incluye STM32duino) |
| `board` | Placa: `nucleo_c031c6` (simulador) o `bluepill_f103c8` (real) |
| `framework = arduino` | Programar con funciones Arduino (`pinMode`, `Serial`...) usando STM32duino |
| `default_envs` | Entorno que se compila al pulsar Build |
| `lib_deps` | Librerías que PlatformIO descarga solo, con su versión |
| `-I include` | Deja que las librerías lean la carpeta `include` del proyecto (FreeRTOS busca ahí `STM32FreeRTOSConfig.h`) |
| `-D MODO_SIMULACION=...` | Elige en el código si se maneja la tira para el simulador (1) o para la placa real (0) |
| `-D STM32F1` e `-include compat_fastled_c0.h` | Permiten compilar FastLED 3.10.3 para el chip de la Nucleo (ver abajo) |
| `-D SERIAL_UART_INSTANCE=2` y pines | En la Blue Pill, `Serial` usa USART2 (PA2/PA3) para dejar libre PA10, el pin de la tira |
| `upload_protocol = stlink` | Carga el programa a la Blue Pill real con un ST-Link V2 |

## 3. Instalar STM32duino FreeRTOS

FreeRTOS es un sistema operativo de tiempo real: permite dividir el programa
en **tareas** que corren "al mismo tiempo", con prioridades, colas y esperas
que no bloquean al resto. La librería **STM32duino FreeRTOS** lo adapta al
núcleo STM32duino.

Forma gráfica:

1. **PIO Home** → **Libraries**.
2. Buscar `STM32duino FreeRTOS` (autor: stm32duino).
3. Abrirla y pulsar **Add to Project**.
4. Elegir el proyecto `tira-led-freertos` y pulsar **Add**.

PlatformIO agrega la línea a `lib_deps` en `platformio.ini`:

```ini
lib_deps =
    stm32duino/STM32duino FreeRTOS@^10.3.3
```

En el código se usa con:

```cpp
#include <STM32FreeRTOS.h>
```

La configuración de FreeRTOS (frecuencia del reloj del sistema, cantidad de
prioridades, temporizadores...) se puede cambiar en
`include/STM32FreeRTOSConfig.h`. Este proyecto usa la configuración por
defecto de la librería sin cambios: reloj de 1000 Hz (1 tick = 1 ms) y
`loop()` dentro de la tarea ociosa.

## 4. Instalar FastLED

FastLED es la librería más usada para tiras de LEDs direccionables. Aporta el
tipo de color `CRGB`, colores HSV (`CHSV`), funciones como `fill_rainbow()` y
`fadeToBlackBy()`, matemáticas rápidas de 8 bits y el envío de datos a la tira.

1. **PIO Home** → **Libraries**.
2. Buscar `FastLED` (autor: fastled).
3. En el selector de versión elegir **3.10.3** y pulsar **Add to Project**.

Queda en `lib_deps` con la versión fija (sin `^`, para que no se actualice sola):

```ini
    fastled/FastLED@3.10.3
```

### Por qué FastLED 3.10.3 y no la más nueva

Las versiones 3.10.5 a 3.10.10 no compilan junto con STM32duino FreeRTOS.
Desde la 3.10.5, FastLED detecta que existe `cmsis_os.h` (que trae la librería
de FreeRTOS) y activa un código para RTOS que usa un campo inexistente:

```
error: 'osMutexDef_t' has no member named 'mutex'
```

Se probaron la 3.10.8 (falla) y la 3.10.3 (compila). La 3.10.4 no existe en el
registro de PlatformIO.

### FastLED en el chip de la Nucleo (STM32C0)

FastLED 3.10.3 no reconoce la familia STM32C0 de la Nucleo C031C6
(`#error "This platform isn't recognized by FastLED"`). En el entorno del
simulador:

- `-D STM32F1` hace que FastLED use su código para STM32. Esa macro solo la lee
  FastLED: el núcleo STM32duino usa `STM32C0xx`, así que no le afecta.
- `include/compat_fastled_c0.h` define nombres de reemplazo para el contador de
  ciclos DWT, que el Cortex-M0+ no tiene y que FastLED menciona en su envío
  "clockless". Ese código no se ejecuta en el simulador, porque ahí la tira se
  maneja con SPI.

Los efectos (`CRGB`, `fill_rainbow`, etc.) funcionan igual en las dos placas.

## 5. Compilar

Pulsar **Build** (✓) en la barra inferior. La primera vez PlatformIO descarga
las librerías. Debe terminar en:

```
========================= [SUCCESS] =========================
```

Para compilar un entorno en concreto desde la terminal de PlatformIO:

```powershell
pio run -e wokwi_c031c6        # simulador
pio run -e bluepill_f103c8     # placa real
```

Uso de memoria:

| Entorno | RAM | Flash |
| --- | --- | --- |
| `wokwi_c031c6` | 2504 B de 12 KB (20.4 %) | 26 008 B de 32 KB (79.4 %) |
| `bluepill_f103c8` | 2136 B de 20 KB (10.4 %) | 24 020 B de 64 KB (36.7 %) |

---

[← Instalación](01-instalacion.md) · [Siguiente: Código →](03-codigo.md)
