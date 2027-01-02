# Install in your launcher

It is the same everywhere: **two files go into your launcher's `mods` folder.**

> [!IMPORTANT]
> Close the game and back up your saves first. Money and weapons stay in the save.

## The 3 steps

1. **Download** [`NeonTrainer-VODKA.zip`](https://github.com/captainRapipo/NeonHook/releases) and open its `mods` folder. The same ZIP is for every launcher below.
2. **Copy** `ViceHook.dll` and `NeonTrainer.asi` into your launcher's mods folder. Find it in the table.
3. **Play**, load your save and press <kbd>F4</kbd>.

## Where is my mods folder?

**If it starts with `%`:** copy it, paste it into the address bar of File Explorer and press <kbd>Enter</kbd>.<br>
**If the folder isn't there:** start the launcher once, close it, then make a new folder called `mods`.

| Launcher | Mods folder | Do this too |
|---|---|---|
| **VODKA** (`vodka-continued.exe`) | `mods` next to `vodka-continued.exe` | Nothing |
| **VODKA**, the older one (`vodka.exe`) | `mods` next to `vodka.exe` | Nothing |
| **larp**, **larp-more-better** | `mods` next to `larp.exe` | Nothing |
| **VIctory**, **VIctory-NVIDIA**, **foxhound** | `%LOCALAPPDATA%\victory\mods` | Nothing |
| **VIctory Bogdy** | `mods` next to `victory-amd.exe`, `victory-nvidia.exe` or `victory-intel.exe` | Keep a copy of its own `ViceHook.dll`, then replace it with ours |
| **Suspect**, Classic and Native | `%LOCALAPPDATA%\Suspect\mods` | In **Mods → Keys and controls**, leave F1 to F4 to your mods |
| **Darner** | `%LOCALAPPDATA%\darner\mods` | Nothing |
| **EngineHook** | `mods` next to `enginehook.exe`, not the one inside `data` | Nothing |
| **Nerr** | `mods` next to `larp.exe` | On its **Mods** page, turn on **Load local DLL and ASI mods** |
| **WingVIn** | `mods` next to `WingVIn.exe` | Copy **only** `NeonTrainer.asi`, and turn on **VISE**. It has its own ViceHook |
| **Coroq** | Any folder you like | In the **Mods** tab, click **Add a mod…** and pick `ViceHook.dll` from that folder |

> [!NOTE]
> Only **vodka-continued** with its Native renderer has been tried in the game with this trainer. The others come from the launchers' own files and from [ViceHook's launcher guide](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/launchers.md). Did it work for you? [Tell us](https://github.com/captainRapipo/NeonHook/issues/new?template=1-feedback.yml) and we'll mark it here.

## Update, in every launcher

1. Close the game.
2. Copy the new `ViceHook.dll` and `NeonTrainer.asi` to the same folder and choose **Replace**. In WingVIn, only `NeonTrainer.asi`.
3. Play. Your saves, favorites and switches stay. If you changed the menu key, don't copy the new `NeonTrainer.ini`.

## F4 does something else?

Darner, Bogdy, Suspect Native and WingVIn use <kbd>F4</kbd> themselves. To give the trainer another key:

1. Copy `NeonTrainer.ini` next to `NeonTrainer.asi` too.
2. Open it in Notepad and change `key=F4` to `key=Home`.

Any key from F1 to F12 works, and so do Delete, Home, End, PageUp and PageDown. Insert doesn't.

## Nothing happens?

Look in your mods folder for a file called `ViceHook.log`.

- **It isn't there:** the files are in the wrong folder, or mods are turned off in your launcher.
- **It is there:** wait until your save has loaded, click the game and press <kbd>F4</kbd> again. Some keyboards need <kbd>Fn</kbd> + <kbd>F4</kbd>.
- **Mods are gone after a crash** (larp, EngineHook): close the game the normal way and start it again. In EngineHook, turn them back on in its **Mods** page.
- **Still nothing:** [report it](https://github.com/captainRapipo/NeonHook/issues/new?template=2-problem.yml) with your launcher's name and `ViceHook.log`. Take your Windows user name out of it first.

## My launcher isn't here

- It has a mods folder that takes `.dll` or `.asi` files: put the two files there.
- It has none, but it loads the game's own DLLs: use `NeonTrainer-GameFolder.zip` and follow the README inside.
- It only takes mods with a `mod.json`, like Leonida and Keystone: the trainer doesn't work there.
- More launchers are in [ViceHook's guide](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/launchers.md).

[← Back to Neon Trainer](README.md)
