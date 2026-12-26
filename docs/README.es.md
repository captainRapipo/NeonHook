# Neon Trainer

[English](../README.md) · [עברית](README.he.md) · **Español** · [Русский](README.ru.md)

Un menú de trucos limpio para el modo historia de GTA VI en PC (versión 1.0.2.1). Pulsa **F4**, elige lo que quieras y sigue jugando.

![El menú, paso a paso](../media/demo.webp)

<sub>Vista previa: el menú está dibujado sobre imágenes reales del juego, con las medidas y los colores del trainer. No es una captura del trainer en el juego. [Vídeo completo](../media/demo.mp4) · [Imagen](../media/menu.jpg)</sub>

## Qué hace

| Página | Opciones |
|---|---|
| **Player** | Modo dios, curarse, sin policía, nivel de búsqueda de 0 a 6 estrellas, **añadir $50,000**, supersalto, carrera rápida, resistencia ilimitada, sin caídas, invisible |
| **Weapons** | Todas las armas a la vez, por tipo o de una en una, sin recargar |
| **Vehicle** | Crear cualquier vehículo por tipo, reparar y limpiar, enderezar, indestructible, teclas de aceleración |
| **Teleport** | A tu marcador, de vuelta a donde estabas, lugares de la historia |
| **World** | Clima, hora del día, cámara lenta |

## Instalación

> [!IMPORTANT]
> Cierra el juego y haz antes una copia de tus partidas. El dinero y las armas se quedan en la partida guardada.

Descarga `NeonTrainer.zip` desde [Releases](../../../releases/latest).

**En la carpeta del juego**

1. Abre la carpeta donde está `game_scarlett_master.exe`.
2. Cambia el nombre de `amd_fidelityfx_loader_xbox.dll` a `amd_fidelityfx_loader_xbox_original.dll`.
3. Arrastra a esa carpeta `mods` y `amd_fidelityfx_loader_xbox.dll` desde el ZIP.
4. Inicia el juego con tu launcher, carga una partida y pulsa **F4**.

**En la carpeta de mods de tu launcher**, si F4 no hace nada. Deshaz los pasos anteriores y pon aquí los dos archivos de la carpeta `mods` del ZIP:

| Launcher | Carpeta de mods |
|---|---|
| VODKA, vodka-continued | `mods` junto a su `.exe` |
| larp, larp-more-better | `mods` junto a `larp.exe` |
| Nerr | Igual que larp, con **Load local DLL and ASI mods** activado |
| VIctory y sus forks | `%LOCALAPPDATA%\victory\mods` |
| darner | `%LOCALAPPDATA%\darner\mods` |
| Otro | [Lista de launchers de ViceHook](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/launchers.md) |

**Para quitarlo**, borra `ViceHook.dll` y `NeonTrainer.asi` de `mods`. Si usaste la carpeta del juego, borra también nuestro `amd_fidelityfx_loader_xbox.dll` y devuelve su nombre al archivo original.

## Teclas

| Tecla | Acción |
|---|---|
| F4 | Abrir o cerrar |
| Arriba / Abajo, o Num 8 / Num 2 | Moverse |
| Izquierda / Derecha, o Num 4 / Num 6 | Cambiar las estrellas o saltar una página |
| Enter, o Num 5 | Elegir |
| Retroceso, o Num 0 | Volver |
| Num 9 / Num 3 | Acelerar o parar el coche, si lo activas en el menú |

## Cómo funciona

1. **Tu launcher** inicia el juego.
2. **El cargador** (`src/gamefolder.cpp`) ocupa el lugar de una DLL pequeña que el juego siempre carga. Inicia ViceHook y pasa las llamadas gráficas al archivo original. Si el launcher ya cargó ViceHook, no lo carga otra vez.
3. **[ViceHook](https://github.com/0x000NULL/vicehook)**, de Ethan Aldrich, conecta los plugins con el juego, como ScriptHookV en GTA V.
4. **El trainer** (`src/neontrainer.cpp`) dibuja el menú y le pide cosas al juego: curar al jugador, crear un coche, cambiar el clima.

**Los $50,000:** en la cartera caben $20,000 como máximo, así que el resto va al banco, o al escondite si la partida aún no tiene cuenta bancaria. Después el menú muestra lo que el juego aceptó de verdad.

## Estado

Versión temprana. Las 23 pruebas pasan en el simulador de ViceHook, y el cargador de la carpeta del juego inicia ViceHook cuando lo carga el propio código de vodka-continued. **Todavía no se ha confirmado en el juego en marcha**, en ningún launcher. Si lo pruebas, abre un issue con el nombre de tu launcher y el archivo `mods\ViceHook.log`.

- **F4 no hace nada:** busca `mods\ViceHook.log`. Si no existe, ViceHook no se cargó: usa la carpeta de mods de tu launcher.
- **El juego no arranca:** mantén **F8** pulsado al iniciar para arrancar sin plugins.
- **Aviso del antivirus:** el malware también usa DLL con el nombre de otra. El código está aquí y puedes compilarlo tú.

## Uso

Solo para el modo historia, sin conexión. Este proyecto no contiene archivos del juego, no ayuda a conseguirlo y no tiene relación con Rockstar Games ni Take-Two. ViceHook se incluye con licencia MIT; sus licencias están en `third_party/vicehook`.
