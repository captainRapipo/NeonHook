<p align="center"><img src="media/banner.png" alt="Neon Trainer: a clean story mode trainer for GTA VI on PC, for VODKA Native and Legacy"></p>

<p align="center">
  <a href="https://github.com/captainRapipo/NeonHook/releases"><img src="https://img.shields.io/github/v/release/captainRapipo/NeonHook?include_prereleases&style=flat-square&label=release&labelColor=1A1147&color=E8307F" alt="Latest release"></a>
  <img src="https://img.shields.io/badge/game_build-1.0.2.1-6D3BF0?style=flat-square&labelColor=1A1147" alt="Game build 1.0.2.1">
  <img src="https://img.shields.io/badge/mode-offline_story-6D3BF0?style=flat-square&labelColor=1A1147" alt="Offline story mode only">
  <img src="https://img.shields.io/badge/status-early_version-6D3BF0?style=flat-square&labelColor=1A1147" alt="Early version">
</p>

<p align="center">
  <a href="https://github.com/captainRapipo/NeonHook/releases"><b>Download</b></a> ·
  <a href="#installation">Installation</a> ·
  <a href="#features">Features</a> ·
  <a href="#controls">Controls</a> ·
  <a href="#test-status">Test status</a> ·
  <a href="#privacy-and-security">Privacy</a> ·
  <a href="#feedback">Feedback</a>
</p>

Neon Trainer is a free, open source trainer for GTA VI story mode on PC. It adds one menu for your character, clothes, vehicles, weapons, bodyguards, teleport and the world, for the keyboard or the mouse. It is built on [ViceHook](https://github.com/0x000NULL/vicehook) by Ethan Aldrich.

<p align="center"><img src="media/demo.webp" alt="Opening the menu, turning on god mode, setting six stars and adding cash"></p>
<p align="center"><sub>Preview: the menu drawn over real game footage. Not an in-game capture. <a href="media/demo.mp4">Video</a> · <a href="media/menu.jpg">Image</a></sub></p>

## Installation

<p align="center"><img src="media/install.png" alt="1. Open the ZIP. 2. Drag the mods folder into VODKA, next to vodka-continued.exe. 3. Play and press F4 once your save has loaded."></p>

1. **Close the game and back up your saves.** Money and weapons stay in the save.
2. Open **`NeonTrainer-VODKA.zip`** from [Releases](https://github.com/captainRapipo/NeonHook/releases) and drag its `mods` folder next to `vodka-continued.exe`.
3. Play, load your save and press <kbd>F4</kbd>. Some keyboards need <kbd>Fn</kbd> + <kbd>F4</kbd>.

It is the same for VODKA **Native** and **Legacy**. Don't use the game folder: Native doesn't load mods from there.

### Every other launcher

The same ZIP works in all of them: copy `ViceHook.dll` and `NeonTrainer.asi` from its `mods` folder into your launcher's folder.

| Launcher | Put the files here | Do this too |
|---|---|---|
| **VODKA** (`vodka-continued.exe` or the older `vodka.exe`) | `mods` next to the launcher's `.exe` | Nothing |
| **larp**, **larp-more-better** | `mods` next to `larp.exe` | Nothing |
| **VIctory**, **VIctory-NVIDIA**, **foxhound** | `%LOCALAPPDATA%\victory\mods` | Nothing |
| **VIctory Bogdy** | `mods` next to `victory-amd.exe`, `victory-nvidia.exe` or `victory-intel.exe` | Keep a copy of its own `ViceHook.dll`, then replace it with ours |
| **Suspect**, Classic and Native | `%LOCALAPPDATA%\Suspect\mods` | In **Mods → Keys and controls**, leave F1 to F4 to your mods |
| **Darner** | `%LOCALAPPDATA%\darner\mods` | Nothing |
| **EngineHook** | `mods` next to `enginehook.exe`, not the one inside `data` | Nothing |
| **Nerr** | `mods` next to `larp.exe` | On its **Mods** page, turn on **Load local DLL and ASI mods** |
| **WingVIn** | `mods` next to `WingVIn.exe` | Copy **only** `NeonTrainer.asi`, and turn on **VISE** |
| **Coroq** | Any folder you like | In the **Mods** tab, click **Add a mod…** and pick `ViceHook.dll` from that folder |

A path that starts with `%` goes into the address bar of File Explorer. Only vodka-continued with its Native renderer has been tried in the game; the other folders come from the launchers' own files and ViceHook's guide. F4 taken, or your launcher isn't here? [Open the guide](INSTALL.md).

<details>
<summary><b>Update to a new version</b></summary>

<br>

**VODKA:** close the game, drag the new ZIP's `mods` folder to the same place and choose **Replace**.<br>
**Every other launcher:** close the game, copy the new `ViceHook.dll` and `NeonTrainer.asi` to the folder in the table above and choose **Replace**. In WingVIn, only `NeonTrainer.asi`.

 Your saves, favorites and switches are not touched. If you changed the menu key, don't copy the new `NeonTrainer.ini`.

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

Delete `ViceHook.dll`, `NeonTrainer.asi`, `NeonTrainer.ini`, `NeonTrainer.settings.ini` and the `ViceHook` files from `mods`. If you used the game folder ZIP, put your copy of the game's DLL back too.

</details>

## Features

<p align="center"><img src="media/features.png" alt="Player, style, vehicles, weapons, teleport and world"></p>

| Menu | Feature | Details |
|---|---|---|
| **Player** | Protection | God mode, heal, no ragdoll, invisible |
| | Fill up | Zombix to 5, adrenaline to 3, ammo, armor and focus, all at once or one by one. Armor needs body armor on |
| | Police | 0 to 6 stars, never wanted, no search area after the stars |
| | Money | Add or remove $50,000 per press |
| | Movement | Super jump, fast run, unlimited stamina, unlimited focus |
| **Player → Clothes** | Random GTA Fits | 125 looks from the top fits on [gtafits.com](https://gtafits.com/): 61 for Jason, 64 for Lucia. You can also pick one |
| | Random by style | Casual, sporty, street, luxury, night out, western, tactical, rock and biker, summer |
| | More random | Mix and match, or anything from the game's clothes |
| | Favorite looks | Save up to 30 looks and put them on again in any game |
| | Add to my wardrobe | Puts the clothes you wear into the game's own wardrobe, piece by piece. They stay in your save, so back it up first |
| | Remove extras | Hat, glasses, mask, jewelry and jacket off in one press |
| **Player → Hair and beard** | Hair | 232 hairstyles and 76 colors. Pick a hairstyle before a color |
| | Beard | 43 beards and 16 colors, only for Jason |
| | Keep my hair | Your hair and beard come back after every load. Favorite hair saves more than one |
| | My own look | Puts your own clothes and hair back |
| **Vehicle** | Wanted cars | The cars Randy, Wyman and Moses ask for |
| | Spawn vehicle | Any vehicle, sorted by type |
| | Tracker | A car icon on the map for spawned cars or your own |
| | Auto-drive | The car drives to your waypoint, or just cruises. Press a driving key and you have the wheel |
| | Favorite cars | Save a car with its paint and parts, and spawn it again |
| | Care and speed | Repair and clean, flip upright, indestructible, boost keys |
| **Weapons** | Get weapons | Everything at once, by type or one by one |
| | No reload | The clip never runs out |
| **Bodyguards** | Your team | Up to 6 guards who follow you, ride with you and fight whoever attacks you. Five weapons to choose from |
| **Teleport** | Places | Your waypoint, your last spot, story places |
| **World** | Weather and time | Sun, rain, fog or a hurricane, the time of day, slow motion |
| **Settings** | Mouse and memory | Turn the mouse off, and choose if switches stay as you left them |

<details>
<summary><b>The wanted cars</b></summary>

<br>

| List | Cars |
|---|---|
| **Randy's wish list** (22) | Granforma Zorrusso, Pegassi Vitello, '96 Infernus, Pegassi Tempesta, Gauntlet Hellfire, Coquette D10, Piccia Furia, Ascot Paragon, Bravado Banshee, Grotti Itali RSX, Windsor Drop, Pegassi Toros, Ocelot Jugular, Pfister Growler, Baller ST-D, Benefactor Dubsta, Buckingham Jubilee, Grotti Carbonizzare, Pfister Neon, Ubermacht Cypher, Mamba GT, Truffade Thrax |
| **Wyman's classics** (5) | '67 Transgressor, '70 Riata, '64 Mamba GT, Reynolds Kit Car, '72 Deviant |
| **Moses's list** (7) | '82 Canis Crawler, Yosemite 1500, '85 Karin Futo, '95 Annis Hellion, BF '77 Bandito, '74 Declasse Vamos, Western Nightblade |

It has not been tested whether the story accepts a spawned car. Keep a save from before you deliver one.

</details>

<details>
<summary><b>How the $50,000 is paid</b></summary>

<br>

1. **Wallet**, up to the game's $20,000 limit.
2. **BuckMe checking**. Its limit starts at $15,000 and rises with the story.
3. **Pending**, where the game keeps the rest until you spend.

With no bank account yet, the rest goes to the stash. **Remove $50,000** takes from the wallet only, up to what it holds.

</details>

### Menu previews

| Bodyguards | Auto-drive | Clothes |
|:---:|:---:|:---:|
| <img src="media/example-guards.jpg" alt="Bodyguards menu with Call a bodyguard selected" width="270"> | <img src="media/example-drive.jpg" alt="Auto-drive menu with Drive to waypoint selected" width="270"> | <img src="media/example-clothes.jpg" alt="Clothes menu with Add to my wardrobe selected" width="270"> |
| **Wanted cars** | **Random by style** | **Hair and beard** |
| <img src="media/example-randy.jpg" alt="Randy's wish list, with Gauntlet Hellfire selected" width="270"> | <img src="media/example-style.jpg" alt="Random by style menu with Luxury selected" width="270"> | <img src="media/example-hair.jpg" alt="Hair and beard menu with Keep my hair selected" width="270"> |
| **Player** | **Fill up** | **Vehicle** |
| <img src="media/example-player.jpg" alt="Player menu with god mode on and six stars picked" width="270"> | <img src="media/example-fill.jpg" alt="Fill up menu: everything, Zombix, adrenaline, ammo, armor, focus" width="270"> | <img src="media/example-vehicle.jpg" alt="Vehicle menu with Wanted cars selected" width="270"> |

<p align="center"><sub>Previews drawn in the trainer's own sizes and colours, not in-game captures.</sub></p>

## Controls

| Key | Action |
|---|---|
| <kbd>F4</kbd> | Open or close the menu. Another key: change it in `NeonTrainer.ini` |
| <kbd>↑</kbd> <kbd>↓</kbd> or <kbd>Num 8</kbd> <kbd>Num 2</kbd> | Move |
| <kbd>←</kbd> <kbd>→</kbd> or <kbd>Num 4</kbd> <kbd>Num 6</kbd> | Change the stars, or jump a page |
| <kbd>Enter</kbd> or <kbd>Num 5</kbd> | Select |
| <kbd>Backspace</kbd> or <kbd>Num 0</kbd> | Back |
| Mouse | Click selects, the wheel scrolls, right click goes back. While the menu is open the mouse doesn't move the camera |
| <kbd>Num 9</kbd> <kbd>Num 3</kbd> | Boost or stop the car, once turned on in the menu |

## Test status

This is an early version for game build **1.0.2.1**. In the game it has only been tried with vodka-continued 1.1.5 and the **Native** renderer.

| Status | Features |
|---|---|
| **Works in the game** | The menu, clothes for Lucia, Add $50,000, Remove $50,000, No police heat |
| **Works in part** | Give all weapons: the game kept 30 of 96 |
| **Simulator only, not tried in the game yet** | Everything new in 0.1.10, the fix for Jason's clothes, wanted cars, Random by style, hair and beard, and everything else |

## Privacy and security

**Neon Trainer collects nothing and sends nothing.** It has no network code, no accounts and no statistics.

| What | Where it stays |
|---|---|
| Your switches, favorites and kept hair | `NeonTrainer.settings.ini` in `mods` |
| ViceHook's log | `ViceHook.log` in `mods`. It can show folder names with your Windows user name: take it out before you share the file |
| Save backups made by ViceHook | `%LOCALAPPDATA%\ViceHook\save-backups`. Delete the folder if you don't want them |

ViceHook can ask GitHub if there is a newer version. That is off unless you turn it on, and nothing in these downloads does.

**Check your download.** Get it only from this page's [Releases](https://github.com/captainRapipo/NeonHook/releases). Each release lists the SHA-256 of its files. Compare it in PowerShell:

```powershell
Get-FileHash .\NeonTrainer-VODKA.zip
```

If it is different, don't run it. Some antivirus programs warn about mods that load into a game. The files are not code-signed, but the full source is here and you can build it yourself.

Favorites shared by others: only use a `NeonTrainer.settings.ini` from someone you trust. It can switch cheats on and dress your character.

<details>
<summary><b>Build it yourself</b></summary>

<br>

Needs Visual Studio 2022 with C++.

```powershell
pwsh -File scripts/build.ps1
```

`tests/simulator.sh <vhsim.exe>` runs the checks. The simulator's source is in the `SDK/sim` folder of ViceHook's release.

</details>

## Feedback

Reports of what works and what doesn't are welcome. They need a free GitHub account.

- [Give feedback](https://github.com/captainRapipo/NeonHook/issues/new?template=1-feedback.yml)
- [Report a problem](https://github.com/captainRapipo/NeonHook/issues/new?template=2-problem.yml)
- [Ask a question](https://github.com/captainRapipo/NeonHook/discussions)

## Credits

| Project | Used for |
|---|---|
| [ViceHook](https://github.com/0x000NULL/vicehook) by Ethan Aldrich | Connects the trainer to the game. Included, MIT |
| [Kerosene](https://github.com/ACDevkit/Kerosene) by ACDevkit and contributors | The list of the game's clothes and hair, the way beards are put on, the way to fill Zombix and adrenaline, how auto-drive, bodyguards and the wardrobe work, and what we know about armor and six stars. MIT |
| [GTA 6 Fits](https://gtafits.com/) and the people who share outfits there | The outfits. The menu names who made each one |
| [PortWatch VI](https://portwatch-vi.xyz/) | Follows all the launchers |

---

<sub>Fan-made, for offline story mode. It has no game files, does not help anyone get the game, and is not connected to Rockstar Games or Take-Two. Licences of the projects it uses are in <code>third_party</code>.</sub>
