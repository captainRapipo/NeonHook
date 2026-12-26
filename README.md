<p align="center"><img src="media/banner.png" alt="Neon Trainer: a clean story mode trainer for GTA VI on PC"></p>

<p align="center">
  <a href="../../releases"><img src="https://img.shields.io/badge/Download-NeonTrainer.zip-E8307F?style=for-the-badge" alt="Download"></a>
  <img src="https://img.shields.io/badge/Game_build-1.0.2.1-6D3BF0?style=for-the-badge" alt="Game build 1.0.2.1">
  <img src="https://img.shields.io/badge/Offline-story_mode_only-1A1147?style=for-the-badge" alt="Offline, story mode only">
</p>

<p align="center"><img src="media/demo.webp" alt="Opening the menu, turning on god mode, setting six stars and adding cash"></p>
<p align="center"><sub>Preview: the menu drawn over real game footage, in the trainer's own sizes and colours. Not an in-game capture. <a href="media/demo.mp4">Video</a> · <a href="media/menu.jpg">Image</a></sub></p>

## 🌴 What you get

<table>
<tr>
<td width="50%" valign="top"><h3>Player</h3>God mode, heal, never wanted, <b>0 to 6 stars</b>, super jump, fast run, unlimited stamina, no ragdoll, invisible</td>
<td width="50%" valign="top"><h3>Money</h3><b>$50,000 on every press.</b> Wallet first, then the bank. What is over the bank's limit waits as Pending in BuckMe</td>
</tr>
<tr>
<td valign="top"><h3>Vehicles</h3>Spawn any vehicle by type, repair and clean, flip, make it indestructible, boost keys</td>
<td valign="top"><h3>Weapons</h3>Everything at once, by type or one by one, and no reload</td>
</tr>
<tr>
<td valign="top"><h3>Teleport</h3>To your waypoint, back to where you were, or to story places</td>
<td valign="top"><h3>World</h3>Sun, rain, fog or a hurricane, the time of day, slow motion</td>
</tr>
</table>

## 🌅 Install

> [!IMPORTANT]
> Close the game and back up your saves first. Money and weapons stay in the save.

1. Download `NeonTrainer.zip` from [Releases](../../releases) and open it.
2. Open your game folder, the one with `game_scarlett_master.exe`.
3. Rename `amd_fidelityfx_loader_xbox.dll` to `amd_fidelityfx_loader_xbox_original.dll`.
4. Drag `mods` and `amd_fidelityfx_loader_xbox.dll` from the ZIP into the game folder.
5. Start the game with your launcher, load a save and press <kbd>F4</kbd>.

You don't need to create a `mods` folder: it is in the ZIP. The game folder should now look like this:

```
game
├── game_scarlett_master.exe
├── amd_fidelityfx_loader_xbox.dll            from the ZIP
├── amd_fidelityfx_loader_xbox_original.dll   the game's own file, renamed
└── mods                                      from the ZIP
    ├── ViceHook.dll
    └── NeonTrainer.asi
```

<details>
<summary><b>F4 does nothing? Use your launcher's mods folder</b></summary>

<br>

Undo steps 3 and 4. Then put `ViceHook.dll` and `NeonTrainer.asi` here, and create the folder if it is missing:

| Launcher | Mods folder |
|---|---|
| VODKA, vodka-continued | `mods` next to its `.exe` |
| larp, larp-more-better | `mods` next to `larp.exe` |
| Nerr | The same as larp, with **Load local DLL and ASI mods** turned on |
| VIctory and its forks | `%LOCALAPPDATA%\victory\mods` |
| darner | `%LOCALAPPDATA%\darner\mods` |
| Another one | See [ViceHook's launcher list](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/launchers.md) |

[PortWatch VI](https://portwatch-vi.xyz/) follows all the launchers and how far each one has come.

</details>

<details>
<summary><b>Remove it</b></summary>

<br>

Delete `ViceHook.dll` and `NeonTrainer.asi` from `mods`, delete our `amd_fidelityfx_loader_xbox.dll`, and give the original file its name back.

</details>

## 🎮 Keys

| Key | Action |
|---|---|
| <kbd>F4</kbd> | Open or close the menu |
| <kbd>↑</kbd> <kbd>↓</kbd> or <kbd>Num 8</kbd> <kbd>Num 2</kbd> | Move |
| <kbd>←</kbd> <kbd>→</kbd> or <kbd>Num 4</kbd> <kbd>Num 6</kbd> | Change the stars, or jump a page |
| <kbd>Enter</kbd> or <kbd>Num 5</kbd> | Select |
| <kbd>Backspace</kbd> or <kbd>Num 0</kbd> | Back |
| <kbd>Num 9</kbd> <kbd>Num 3</kbd> | Boost or stop the car, once turned on in the menu |

## 💵 Where the $50,000 goes

1. **Wallet**, up to the game's $20,000 limit.
2. **BuckMe checking** gets the rest. Its limit starts at $15,000 and rises with the story.
3. **Pending** is where the game keeps deposits that are over that limit. They come in as you spend. The trainer can't read this amount, so check it in BuckMe.

If your save has no bank account yet, the rest goes to the stash instead.

## ⚙️ How it works

```mermaid
flowchart LR
    A[Launcher] --> B[Game]
    B --> C[Loader<br>in the game folder]
    C --> D[ViceHook]
    D --> E[Neon Trainer]
    E -->|calls the game's functions| B
```

- **The loader** takes the place of a small DLL the game always loads. It starts ViceHook and passes the graphics calls on to the original file. If your launcher already loaded ViceHook, it won't load it again.
- **[ViceHook](https://github.com/0x000NULL/vicehook)** by Ethan Aldrich connects plugins to the game, like ScriptHookV does for GTA V.
- **Neon Trainer** draws the menu and asks the game to do things.

## 🚧 Status

Early version. It passes its checks in ViceHook's simulator, and the loader starts ViceHook when vodka-continued's own loading code runs it. **It has not been confirmed in the running game yet**, in any launcher. If you try it, open an issue with your launcher's name and the file `mods\ViceHook.log`.

- **No `ViceHook.log`:** ViceHook was not loaded. Use your launcher's mods folder.
- **The game doesn't start:** hold <kbd>F8</kbd> while it starts to run it without plugins.
- **Antivirus warning:** malware also uses DLLs that take another file's name. The source is here, and you can build it yourself.

<details>
<summary><b>Build it yourself</b></summary>

<br>

Needs Visual Studio 2022 with C++.

```powershell
pwsh -File scripts/build.ps1
```

`tests/simulator.sh <vhsim.exe>` runs the checks. The simulator's source is in the `SDK/sim` folder of ViceHook's release.

</details>

---

<sub>Fan-made, for offline story mode. It has no game files, does not help anyone get the game, and is not connected to Rockstar Games or Take-Two. ViceHook is included under the MIT licence; its licences are in <code>third_party/vicehook</code>.</sub>
