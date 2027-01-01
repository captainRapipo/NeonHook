<p align="center"><img src="media/banner.png" alt="Neon Trainer: a clean story mode trainer for GTA VI on PC, for VODKA Native and Legacy"></p>

<p align="center">
  <a href="../../releases"><img src="https://img.shields.io/badge/Download-for_VODKA-E8307F?style=for-the-badge" alt="Download"></a>
  <img src="https://img.shields.io/badge/VODKA-Native_%2B_Legacy-FF7A3D?style=for-the-badge" alt="VODKA Native and Legacy">
  <img src="https://img.shields.io/badge/Game_build-1.0.2.1-6D3BF0?style=for-the-badge" alt="Game build 1.0.2.1">
  <img src="https://img.shields.io/badge/Offline-story_mode_only-1A1147?style=for-the-badge" alt="Offline, story mode only">
</p>

<p align="center"><img src="media/demo.webp" alt="Opening the menu, turning on god mode, setting six stars and adding cash"></p>
<p align="center"><sub>Preview: the menu drawn over real game footage, in the trainer's own sizes and colours. Not an in-game capture. <a href="media/demo.mp4">Video</a> · <a href="media/menu.jpg">Image</a></sub></p>

## 🌅 Install in VODKA

<p align="center"><img src="media/install.png" alt="1. Open the ZIP. 2. Drag the mods folder into VODKA, next to vodka-continued.exe. 3. Play and press F4 once your save has loaded."></p>

> [!IMPORTANT]
> Close the game and back up your saves first. Money and weapons stay in the save.

1. Open **`NeonTrainer-VODKA.zip`** from [Releases](../../releases).
2. Drag its `mods` folder into your VODKA folder, next to `vodka-continued.exe`.
3. Play, load your save and press <kbd>F4</kbd>. Some keyboards need <kbd>Fn</kbd> + <kbd>F4</kbd>.

### Native or Legacy?

You install it once, the same way. To see or change your renderer, open **Settings → Graphics → Renderer** in the launcher.

| Renderer | Where `mods` goes | Tested |
|---|---|---|
| **Native**, the new default | Next to `vodka-continued.exe` | ✅ In the game, with vodka-continued 1.1.5 |
| **Legacy**, called Normal before | Next to `vodka-continued.exe` | 🟡 Not in the game yet |

> [!WARNING]
> Don't put it in the **game** folder for VODKA. Native doesn't load mods from there, so <kbd>F4</kbd> does nothing.

<details>
<summary><b>Update to a new version</b></summary>

<br>

Close the game, drag the new ZIP's `mods` folder to the same place and choose **Replace**. Your saves and settings are not touched.

</details>

<details>
<summary><b>F4 does nothing?</b></summary>

<br>

- **You are in the main menu:** the trainer starts once your save has loaded.
- **Another window is in front:** click the game first.
- **There is no `mods\ViceHook.log`:** the folder is in the wrong place, or native mods are turned off on the launcher's **Mods** page.
- **The game doesn't start:** hold <kbd>F8</kbd> while it starts to run it without plugins.
- **Still nothing:** open an issue with your launcher, your renderer and `ViceHook.log`. Remove your Windows user name from it first.

</details>

<details>
<summary><b>Other launchers</b></summary>

<br>

Put the same `mods` folder where your launcher looks for it. We haven't tried these in the game yet.

| Launcher | Mods folder |
|---|---|
| larp, larp-more-better | `mods` next to `larp.exe` |
| Nerr | The same as larp, with **Load local DLL and ASI mods** turned on |
| VIctory and its forks | `%LOCALAPPDATA%\victory\mods` |
| darner | `%LOCALAPPDATA%\darner\mods` |
| Another one | See [ViceHook's launcher list](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/launchers.md) |

**No mods folder in your launcher?** `NeonTrainer-GameFolder.zip` goes into the game folder instead. It replaces one small game DLL, `amd_fidelityfx_loader_xbox.dll`, with ours, so keep a copy of the game's file. It only works in launchers that load the game's own DLLs.

[PortWatch VI](https://portwatch-vi.xyz/) follows all the launchers and how far each one has come.

</details>

<details>
<summary><b>Remove it</b></summary>

<br>

Delete `ViceHook.dll` and `NeonTrainer.asi` from `mods`. If you used the game folder ZIP, put your copy of the game's DLL back too.

</details>

## 🌴 What you get

<p align="center"><img src="media/features.png" alt="Six menus: Player, Money, Vehicles, Weapons, Teleport and World"></p>

<details>
<summary><b>The full list</b></summary>

<br>

| Menu | Inside |
|---|---|
| **Player** | God mode, heal, never wanted, 0 to 6 stars, super jump, fast run, unlimited stamina, no ragdoll, invisible |
| **Money** | $50,000 on every press |
| **Vehicles** | Spawn any vehicle by type, repair and clean, flip, make it indestructible, boost keys |
| **Weapons** | Everything at once, by type or one by one, and no reload |
| **Teleport** | To your waypoint, back to where you were, or to story places |
| **World** | Sun, rain, fog or a hurricane, the time of day, slow motion |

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
    A[VODKA<br>Native or Legacy] -->|mods folder| B[ViceHook]
    B --> C[Neon Trainer]
    C -->|calls the game's functions| D[Game]
```

- **VODKA** loads `ViceHook.dll` from its `mods` folder before the game starts.
- **[ViceHook](https://github.com/0x000NULL/vicehook)** by Ethan Aldrich connects plugins to the game, like ScriptHookV does for GTA V.
- **Neon Trainer** draws the menu and asks the game to do things. It paints the menu only when something on it changes, to stay light.

## 🚧 Status

Early version. This is what the game's log shows from vodka-continued 1.1.5 with the **Native** renderer:

| | |
|---|---|
| ✅ | The trainer loads and its menu works |
| ✅ | One press added $50,000: $20,000 to the wallet and $30,000 to the bank |
| 🟡 | All weapons: the game kept 30 of 96 |
| 🟡 | The smaller menu of 0.1.4 passes the same checks as before, but is new: the results above are from 0.1.3 |
| ⬜ | Everything else passes in ViceHook's simulator, but hasn't been confirmed in the game yet |

**Antivirus warning?** Mods that load into a game can look suspicious to it. The source is here, and you can build it yourself.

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
