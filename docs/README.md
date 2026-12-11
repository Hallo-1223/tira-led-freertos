# Documentación del proyecto

**Animación de una tira LED WS2812B con FreeRTOS en STM32 (STM32duino + PlatformIO)**

Esta carpeta documenta todo el proceso: desde la instalación de las
herramientas hasta la publicación en GitHub, junto con la explicación del
código.

## Enunciado y dónde se cumple cada punto

| # | Paso pedido | Documento |
| --- | --- | --- |
| 1 | Instalar Visual Studio Code | [01 - Instalación de herramientas](01-instalacion.md#1-visual-studio-code) |
| 2 | Instalar la extensión PlatformIO | [01 - Instalación de herramientas](01-instalacion.md#2-extensión-platformio-ide) |
| 3 | Crear un proyecto para la plataforma STM32duino | [02 - Proyecto y librerías](02-proyecto-y-librerias.md#1-crear-el-proyecto) |
| 4 | Instalar la librería "STM32duino FreeRTOS" | [02 - Proyecto y librerías](02-proyecto-y-librerias.md#3-instalar-stm32duino-freertos) |
| 5 | Instalar la librería FastLED | [02 - Proyecto y librerías](02-proyecto-y-librerias.md#4-instalar-fastled) |
| 6 | Programa en C++ con una animación en una tira WS2812B | [03 - Código](03-codigo.md) y [04 - Simulación](04-simulacion-wokwi.md) |
| 7 | Subir el proyecto a GitHub | [05 - GitHub](05-github.md) |
| 8 | Documentar el proceso y el código | Esta carpeta y el [README](../README.md) del proyecto |

Nota sobre los nombres del enunciado: "freeLED" se interpretó como la
librería **FastLED**, y "WS2818B" como el chip **WS2812B**, que es el LED
direccionable más común con ese nombre.

## Documentos

1. [Instalación de herramientas](01-instalacion.md): VS Code, PlatformIO y Wokwi.
2. [Proyecto y librerías](02-proyecto-y-librerias.md): creación del proyecto, `platformio.ini`, FreeRTOS y FastLED.
3. [Código](03-codigo.md): arquitectura con FreeRTOS y explicación de cada archivo.
4. [Simulación en Wokwi](04-simulacion-wokwi.md): cómo se simula y los problemas que se resolvieron.
5. [GitHub](05-github.md): cómo se subió el proyecto.
6. [Anexo: placa real](06-anexo-placa-real.md): conexiones y carga en una Blue Pill física.

## Resultado

En el simulador Wokwi, la tira de 30 LEDs muestra 5 efectos (arcoíris,
cometa, teatro, respiración y confeti). Cambia de efecto cada 10 segundos o
al pulsar el botón, y el LED verde de la placa destella una vez por segundo
para mostrar que FreeRTOS está corriendo.

## Herramientas y versiones

| Componente | Versión |
| --- | --- |
| Sistema operativo | Windows 11 |
| Visual Studio Code | Instalado previamente |
| PlatformIO IDE (extensión de VS Code) | Última disponible |
| Wokwi Simulator (extensión de VS Code) | Licencia Community |
| Plataforma PlatformIO `ststm32` | 20.1.0 |
| Núcleo STM32duino (`framework-arduinoststm32`) | 3.1.0 |
| Compilador `arm-none-eabi-gcc` | 12.3.1 |
| STM32duino FreeRTOS | 10.3.3 (FreeRTOS V10.3.1) |
| FastLED | 3.10.3 |
