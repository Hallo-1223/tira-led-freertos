# Anexo: placa real (Blue Pill)

[← Índice](README.md)

El proyecto se probó solo en el simulador. Este anexo describe cómo usarlo
con hardware real. El código para la placa real compila sin errores (entorno
`bluepill_f103c8`), pero **no se ha probado en una placa física**.

## Materiales

| Material | Nota |
| --- | --- |
| Blue Pill (STM32F103C8T6) | |
| Programador ST-Link V2 | Para cargar el programa por SWD |
| Tira WS2812B de 30 LEDs | 5 V |
| Fuente de 5 V, 2 A o más | Cada LED puede consumir hasta 60 mA en blanco a brillo máximo |
| Resistencia de 330 Ω | En serie con la línea de datos |
| Capacitor electrolítico de 1000 µF, 6.3 V o más | Entre 5 V y GND de la tira |
| Botón pulsador | Opcional |
| Adaptador USB-serie (3.3 V) | Opcional, para ver los mensajes |

## Conexiones

| Blue Pill | Destino | Nota |
| --- | --- | --- |
| PA10 | DIN de la tira | A través de la resistencia de 330 Ω |
| GND | GND de la tira y de la fuente | Tierra común obligatoria |
| PB12 | Un lado del botón | El otro lado del botón a GND |
| PA2 (TX) | RX del adaptador USB-serie | 115200 baudios |
| SWDIO, SWCLK, GND, 3.3V | Pines iguales del ST-Link V2 | |

- La tira se alimenta directo de la fuente de 5 V, **no** desde la Blue Pill.
- El capacitor va lo más cerca posible de la entrada de la tira, respetando la
  polaridad.
- La Blue Pill da 3.3 V en sus pines. La mayoría de las WS2812B aceptan esa
  señal con 5 V de alimentación. Si la tira parpadea o muestra colores
  erróneos, hace falta un adaptador de nivel (por ejemplo 74AHCT125).

## Cargar el programa

1. Conectar el ST-Link a la Blue Pill y a la computadora.
2. En la barra inferior de VS Code, cambiar el entorno a
   `env:bluepill_f103c8` (o usar la terminal de PlatformIO).
3. Pulsar **Upload** (→), o en la terminal:

   ```powershell
   pio run -e bluepill_f103c8 -t upload
   ```

4. Para ver los mensajes: **Serial Monitor** a 115200 baudios con el
   adaptador USB-serie.

## Diferencias con el simulador

| | Simulador | Placa real |
| --- | --- | --- |
| Placa | Nucleo C031C6 | Blue Pill STM32F103C8 |
| Pin de la tira | PA7 | PA10 |
| Envío | SPI (3 bits por bit) | `FastLED.show()` |
| Brillo | Completo | 64 de 255, con límite de 1500 mA |
| LED de la placa | PA5, activo en alto | PC13, activo en bajo |
| Botón | PB13 | PB12 |

Si la placa se detiene por un fallo del procesador, el LED PC13 parpadea en
grupos: 4 veces = HardFault, 5 = BusFault, 6 = UsageFault. Esos manejadores
los define la librería STM32duino FreeRTOS.

---

[← GitHub](05-github.md) · [Índice](README.md)
