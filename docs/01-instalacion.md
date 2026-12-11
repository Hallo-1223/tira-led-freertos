# 1. Instalación de herramientas

[← Índice](README.md)

Se necesitan tres programas: Visual Studio Code (el editor), PlatformIO IDE
(compila y administra placas y librerías) y Wokwi Simulator (simula la placa,
la tira y el botón, sin hardware).

## 1. Visual Studio Code

En este proyecto **Visual Studio Code ya estaba instalado** en la computadora,
así que no hubo que instalarlo. Para una computadora nueva, los pasos son:

1. Entrar a https://code.visualstudio.com/
2. Pulsar **Download for Windows**. Se descarga el instalador "User Installer" (`VSCodeUserSetup-x64-....exe`).
3. Abrir el instalador y aceptar el acuerdo de licencia.
4. Dejar la carpeta de instalación propuesta y pulsar **Siguiente**.
5. En "Tareas adicionales" conviene marcar:
   - **Agregar a PATH** (permite abrir VS Code desde la terminal con `code`).
   - **Agregar la acción "Abrir con Code"** al menú contextual de archivos y carpetas.
6. Pulsar **Instalar** y, al terminar, **Finalizar**.
7. Opcional: para ver VS Code en español, abrir la vista de extensiones
   (`Ctrl+Shift+X`), buscar **Spanish Language Pack for Visual Studio Code**,
   instalarlo y reiniciar VS Code.

## 2. Extensión PlatformIO IDE

PlatformIO es la herramienta que crea el proyecto, descarga la plataforma
STM32, el compilador y las librerías, y compila el programa.

1. En VS Code, abrir la vista de extensiones (`Ctrl+Shift+X`).
2. Buscar **PlatformIO IDE** (autor: PlatformIO).
3. Pulsar **Install**.
4. Esperar a que termine. La primera vez, PlatformIO descarga su núcleo
   (PlatformIO Core) e instala Python por su cuenta. El progreso aparece abajo
   a la derecha. Puede tardar varios minutos.
5. Cuando lo pida, pulsar **Reload Now** (o cerrar y volver a abrir VS Code).
6. Aparece el icono de PlatformIO (una cabeza de hormiga) en la barra
   izquierda y la página **PIO Home**.

La barra azul inferior de VS Code muestra los botones de PlatformIO:
**Build** (✓, compilar), **Upload** (→, cargar a una placa), **Clean**
(papelera) y **Serial Monitor** (enchufe).

## 3. Extensión Wokwi Simulator

No se contaba con hardware (placa, programador ni tira), así que el resultado
se comprueba en el simulador Wokwi, que funciona dentro de VS Code.

1. En la vista de extensiones, buscar **Wokwi Simulator** e instalarla.
2. Pulsar `F1`, escribir **Wokwi: Request a New License** y aceptar.
3. Se abre el navegador: iniciar sesión en wokwi.com y pedir la licencia
   gratuita (**Community License**).
4. Volver a VS Code y aceptar la licencia cuando lo pregunte.

Con eso, el comando **Wokwi: Start Simulator** queda disponible. Su uso se
explica en [04 - Simulación en Wokwi](04-simulacion-wokwi.md).

---

[Siguiente: Proyecto y librerías →](02-proyecto-y-librerias.md)
