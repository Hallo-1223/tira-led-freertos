# 5. Subir el proyecto a GitHub

[← Índice](README.md)

> **Repositorio:** _(se completa al publicarlo)_

Git guarda el historial de cambios del proyecto y GitHub lo publica en
internet.

## 1. Instalar Git

1. Descargar **Git for Windows** desde https://git-scm.com/download/win
2. Ejecutar el instalador y aceptar todas las opciones por defecto.
3. Cerrar y volver a abrir VS Code.
4. Comprobar en una terminal:

   ```powershell
   git --version
   ```

## 2. Configurar el autor

Una sola vez por computadora, con el nombre y el correo que aparecerán en el
historial:

```powershell
git config --global user.name "Nombre Apellido"
git config --global user.email "correo@ejemplo.com"
```

## 3. Qué no se sube: `.gitignore`

El archivo `.gitignore` excluye lo que se genera solo al compilar y no debe ir
al repositorio:

```text
.pio                              # programa compilado y librerías descargadas
.vscode/.browse.c_cpp.db*         # archivos de VS Code que se regeneran
.vscode/c_cpp_properties.json
.vscode/launch.json
.vscode/ipch
```

Cualquiera que clone el repositorio obtiene todo de nuevo al pulsar **Build**:
PlatformIO descarga la plataforma y las librerías indicadas en
`platformio.ini`.

## 4. Crear el repositorio local y el primer commit

En la terminal, dentro de la carpeta del proyecto:

```powershell
git init
git add .
git status          # revisar que .pio NO aparezca en la lista
git commit -m "Proyecto inicial: animacion WS2812B con FreeRTOS en STM32"
git branch -M main
```

## 5. Publicar en GitHub

Desde VS Code:

1. `Ctrl+Shift+P` → **Publish to GitHub**.
2. Si lo pide, iniciar sesión en GitHub en el navegador y autorizar a VS Code.
3. Elegir **public** o **private** y aceptar el nombre `tira-led-freertos`.
4. VS Code crea el repositorio en GitHub y sube la rama `main`.

Alternativa por terminal: crear en github.com un repositorio vacío llamado
`tira-led-freertos` (sin README ni `.gitignore`) y ejecutar:

```powershell
git remote add origin https://github.com/USUARIO/tira-led-freertos.git
git push -u origin main
```

La primera vez, Git Credential Manager abre el navegador para iniciar sesión.

## 6. Cambios posteriores

```powershell
git add .
git commit -m "Descripcion corta del cambio"
git push
```

---

[← Simulación en Wokwi](04-simulacion-wokwi.md) · [Anexo: placa real →](06-anexo-placa-real.md)
