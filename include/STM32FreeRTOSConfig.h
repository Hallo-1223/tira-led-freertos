/**
 * @file STM32FreeRTOSConfig.h
 * @brief Configuración de FreeRTOS para este proyecto.
 *
 * La librería STM32duino FreeRTOS usa este archivo en lugar de su
 * configuración por defecto cuando lo encuentra (platformio.ini agrega
 * "-I include" para que la librería vea esta carpeta).
 *
 * Por ahora se usa la configuración por defecto completa, sin cambios. Este
 * archivo queda como el lugar donde ajustar FreeRTOS si hiciera falta
 * (por ejemplo configTICK_RATE_HZ o configUSE_TIMERS): se escribe
 * "#undef" y luego "#define" con el valor nuevo, después del #include.
 */
#ifndef STM32_FREERTOS_CONFIG_PROYECTO_H
#define STM32_FREERTOS_CONFIG_PROYECTO_H

#include "FreeRTOSConfig_Default.h"

#endif /* STM32_FREERTOS_CONFIG_PROYECTO_H */
