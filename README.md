# Neon Trainer

**English** · [עברית](docs/README.he.md) · [Español](docs/README.es.md) · [Русский](docs/README.ru.md)

A clean trainer menu for GTA VI story mode on PC (build 1.0.2.1). Press **F4**, pick what you want, keep playing.

![The menu, step by step](media/demo.webp)

<sub>Preview: the menu is drawn over real game footage with the trainer's own sizes and colours. It is not an in-game capture. [Full video](media/demo.mp4) · [Still image](media/menu.jpg)</sub>

## What it does

| Page | Options |
|---|---|
| **Player** | God mode, heal, never wanted, wanted level from 0 to 6 stars, **add $50,000**, super jump, fast run, unlimited stamina, no ragdoll, invisible |
| **Weapons** | All weapons at once, by type or one by one, no reload |
| **Vehicle** | Spawn any vehicle by type, repair and clean, flip, indestructible, boost keys |
| **Teleport** | To your waypoint, back to where you were, story places |
| **World** | Weather, time of day, slow motion |

## Install

> [!IMPORTANT]
> Close the game and back up your saves first. Money and weapons stay in the save.

Download `NeonTrainer.zip` from [Releases](../../releases/latest).

**In the game folder**

1. Open the folder that holds `game_scarlett_master.exe`.
2. Rename `amd_fidelityfx_loader_xbox.dll` to `amd_fidelityfx_loader_xbox_original.dll`.
3. Drag `mods` and `amd_fidelityfx_loader_xbox.dll` from the ZIP into that folder.
4. Start the game with your launcher, load a save and press **F4**.

**In your launcher's mods folder**, if F4 does nothing. Undo the steps above, then put the two files from the ZIP's `mods` folder here:

| Launcher | Mods folder |
|---|---|
| VODKA, vodka-continued | `mods` next to its `.exe` |
| larp, larp-more-better | `mods` next to `larp.exe` |
| Nerr | The same as larp, with **Load local DLL and ASI mods** turned on |
| VIctory and its forks | `%LOCALAPPDATA%\victory\mods` |
| darner | `%LOCALAPPDATA%\darner\mods` |
| Another one | See [ViceHook's launcher list](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/launchers.md) |

**To remove it**, delete `ViceHook.dll` and `NeonTrainer.asi` from `mods`. If you used the game folder, also delete our `amd_fidelityfx_loader_xbox.dll` and give the original its name back.

## Keys

| Key | Action |
|---|---|
| F4 | Open or close |
| Up / Down, or Num 8 / Num 2 | Move |
| Left / Right, or Num 4 / Num 6 | Change the stars, or jump a page |
| Enter, or Num 5 | Select |
| Backspace, or Num 0 | Back |
| Num 9 / Num 3 | Speed up or stop the car, once turned on in the menu |

## How it works

```mermaid
flowchart LR
    A[Your launcher] --> B[The game]
    B --> C[amd_fidelityfx_loader_xbox.dll<br>in the game folder]
    A -.->|or its own mods folder| D
    C --> D[ViceHook.dll]
    D --> E[NeonTrainer.asi<br>the menu]
    E -->|calls the game's own functions| B
```

- **The loader** (`src/gamefolder.cpp`) takes the place of a small DLL the game always loads. It starts ViceHook and passes the graphics calls on to the original file. If your launcher already loaded ViceHook, it does nothing more.
- **[ViceHook](https://github.com/0x000NULL/vicehook)** by Ethan Aldrich connects plugins to the game, like ScriptHookV does for GTA V.
- **The trainer** (`src/neontrainer.cpp`) draws the menu and asks the game to do things: heal the player, create a car, change the weather.

**The $50,000:** the wallet holds $20,000 at most, so the rest goes to the bank, or to the stash if the save has no bank account yet. The menu then shows what the game really accepted.

## Status

Early version. All 23 checks pass in ViceHook's simulator, and the game-folder loader starts ViceHook when loaded by vodka-continued's own loader code. **It has not been confirmed in the running game yet**, in any launcher. If you try it, open an issue with your launcher's name and `mods\ViceHook.log`.

- **Nothing happens on F4:** look for `mods\ViceHook.log`. If there isn't one, ViceHook was not loaded, so use your launcher's mods folder.
- **The game doesn't start:** hold **F8** while it starts to run it without plugins.
- **An antivirus warning:** a DLL that takes another's name is a trick malware uses too. The source is here, and you can build it yourself.

## Build

Needs Visual Studio 2022 with C++.

```powershell
pwsh -File scripts/build.ps1
```

`tests/simulator.sh <vhsim.exe>` runs the checks. The simulator's source is in the `SDK/sim` folder of ViceHook's release.

## Fair use

Offline story mode only. This project has no game files, does not help anyone get the game, and is not connected to Rockstar Games or Take-Two. ViceHook is included under the MIT licence; its licences are in `third_party/vicehook`.
