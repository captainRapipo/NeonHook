<p align="center"><img src="media/banner.png" alt="Neon Trainer: a clean story mode trainer for GTA VI on PC, for VODKA Native and Legacy"></p>

<p align="center">
  <a href="https://github.com/captainRapipo/NeonHook/releases"><img src="https://img.shields.io/badge/Download-for_VODKA-E8307F?style=for-the-badge" alt="Download"></a>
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

1. Open **`NeonTrainer-VODKA.zip`** from [Releases](https://github.com/captainRapipo/NeonHook/releases).
2. Drag its `mods` folder into your VODKA folder, next to `vodka-continued.exe`.
3. Play, load your save and press <kbd>F4</kbd>. Some keyboards need <kbd>Fn</kbd> + <kbd>F4</kbd>.

### Another launcher?

**[Open the 3-step guide](INSTALL.md)** for larp, VIctory, Suspect, Darner, EngineHook, Nerr, WingVIn, Coroq and more. It is the same ZIP.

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
<summary><b>Remove it</b></summary>

<br>

Delete `ViceHook.dll`, `NeonTrainer.asi` and `NeonTrainer.ini` from `mods`. If you used the game folder ZIP, put your copy of the game's DLL back too.

</details>

## 🌴 What you get

<p align="center"><img src="media/features.png" alt="Six menus: Player, Money, Vehicles, Weapons, Teleport and World"></p>

### Examples

| Main menu | Player | Fill up 🆕 |
|:---:|:---:|:---:|
| <img src="media/example-menu.jpg" alt="Main menu: Player, Weapons, Vehicle, Teleport, World" width="270"> | <img src="media/example-player.jpg" alt="Player menu with god mode on and six stars picked" width="270"> | <img src="media/example-fill.jpg" alt="Fill up menu: everything, Zombix, adrenaline, ammo, armor, focus" width="270"> |
| **Vehicle** | **Weapons** | **Hair and beard** 🆕 |
| <img src="media/example-vehicle.jpg" alt="Vehicle menu with Track this car selected" width="270"> | <img src="media/example-weapons.jpg" alt="Weapons menu with no reload on and the weapon types" width="270"> | <img src="media/example-hair.jpg" alt="Hair and beard menu with Random hair selected" width="270"> |
| **Clothes** 🆕 | **Outfits** 🆕 | **Spawn vehicle** |
| <img src="media/example-clothes.jpg" alt="Clothes menu with Random GTA Fits selected" width="270"> | <img src="media/example-outfits.jpg" alt="A list of outfits for Lucia, each naming its maker" width="270"> | <img src="media/example-spawn.jpg" alt="Spawn vehicle menu with the car types first" width="270"> |

<p align="center"><sub>Previews drawn in the trainer's own sizes and colours, not in-game captures.</sub></p>

> [!NOTE]
> 💇 **New in 0.1.8:** Random GTA Fits with 125 looks from 95 of the top fits on gtafits.com, a **Hair and beard** menu, and Remove $50,000. They pass the simulator checks but haven't been tried in the game yet, so back up your save first.
>
> 👕 **0.1.7** added clothes, and they work in the game. **0.1.5** added Fill up, Unlimited focus, the car tracker, No police heat and your own menu key.

| You want to | Press |
|---|---|
| Top up Zombix, adrenaline, ammo and armor at once 🆕 | **Player → Fill up → Fill everything** |
| Wear a random fit from gtafits.com 🆕 | **Player → Clothes → Random GTA Fits** |
| Get a new hairstyle and color 🆕 | **Player → Hair and beard → Random hair** |
| Keep time slowed down 🆕 | **Player → Unlimited focus** |
| Start a six star chase | **Player → Wanted level**, <kbd>→</kbd> six times, <kbd>Enter</kbd> |
| Add $50,000 | **Player → Add $50,000** |
| Take $50,000 off 🆕 | **Player → Remove $50,000**. Wallet only, so up to what it holds |
| Find your car on the map 🆕 | Sit in it, then **Vehicle → Track this car** |

<details>
<summary><b>The full list</b></summary>

<br>

| Menu | Inside |
|---|---|
| **Player** | God mode, heal, fill up (Zombix to 5, adrenaline to 3, ammo, armor if you wear body armor, focus), clothes (random GTA fits, mix and match, random from all clothes, 125 outfits to pick), hair and beard (232 hairstyles, 76 hair colors, 43 beards, 16 beard colors), your own look back, never wanted, 0 to 6 stars, no police heat after the stars, super jump, fast run, unlimited stamina, unlimited focus, no ragdoll, invisible |
| **Money** | $50,000 on every press |
| **Vehicles** | Spawn any vehicle by type, a tracker on the map for spawned cars or your own, repair and clean, flip, make it indestructible, boost keys |
| **Weapons** | Everything at once, by type or one by one, and no reload |
| **Teleport** | To your waypoint, back to where you were, or to story places |
| **World** | Sun, rain, fog or a hurricane, the time of day, slow motion |

</details>

## 🎮 Keys

| Key | Action |
|---|---|
| <kbd>F4</kbd> | Open or close the menu. Another key: change it in `NeonTrainer.ini` |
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

**Remove $50,000** takes from the wallet only. The game has no safe way for a trainer to lower the bank, so spend or withdraw it in the game.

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
| ✅ | No police heat cleared the police search (0.1.5) |
| ✅ | Clothes: random looks and all of Lucia's outfits from 0.1.7 went on, about a second each |
| 🟡 | The money and weapon results are from 0.1.3 |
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

## 💬 Feedback

Tried it? Tell us what works and what doesn't. It takes a minute and needs a free GitHub account.

**[Give feedback](https://github.com/captainRapipo/NeonHook/issues/new?template=1-feedback.yml)** · **[Report a problem](https://github.com/captainRapipo/NeonHook/issues/new?template=2-problem.yml)** · **[Ask or chat](https://github.com/captainRapipo/NeonHook/discussions)**

## 💜 Thanks

| | |
|---|---|
| [ViceHook](https://github.com/0x000NULL/vicehook) by Ethan Aldrich | Connects the trainer to the game. Included, MIT |
| [Kerosene](https://github.com/ACDevkit/Kerosene) by ACDevkit and contributors | The list of the game's clothes and hair, the way beards are put on, the way to fill Zombix and adrenaline, and what we know about armor and six stars. MIT |
| [GTA 6 Fits](https://gtafits.com/) and the people who share outfits there | The outfits. The menu names who made each one |
| [PortWatch VI](https://portwatch-vi.xyz/) | Follows all the launchers |
| Everyone who tests it | Tell us what works and what doesn't in [Feedback](#-feedback) |

---

<sub>Fan-made, for offline story mode. It has no game files, does not help anyone get the game, and is not connected to Rockstar Games or Take-Two. Licences of the projects it uses are in <code>third_party</code>.</sub>
