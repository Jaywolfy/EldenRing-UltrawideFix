# ELDEN RING Ultrawide Fix

**No more black bars on ultrawide monitors.** Works with any ultrawide resolution, including 21:9, 32:9,
2560x1080, 3440x1440, 3840x1600 and 5120x1440. The mod detects your monitor automatically, so you don't
have to configure anything.

**[⬇ Download the latest release](../../releases/latest)** · *[Deutsche Anleitung weiter unten](#deutsch)*

---

## Contents

- [What the mod does](#what-the-mod-does)
- [Important: Easy Anti-Cheat](#important-easy-anti-cheat)
- [Installation (step by step)](#installation-step-by-step)
- [Starting the game](#starting-the-game)
- [Choosing the resolution](#choosing-the-resolution)
- [Settings](#settings)
- [Checking that it works](#checking-that-it-works)
- [FAQ & troubleshooting](#faq--troubleshooting)
- [Uninstall](#uninstall)
- [For developers](#for-developers)
- [Credits](#credits)

## What the mod does

ELDEN RING always renders in 16:9. On a wider monitor it adds black bars on the left and right. This mod
fixes that when the game starts:

| Fix | What you notice |
|---|---|
| **Black bars removed** | The game fills your whole screen |
| **Your resolution in the menu** | Your monitor resolution can be selected in the graphics settings |
| **Vignette removed** | The dark shading at the screen edges, which is made for 16:9, is gone |
| **Full-rate animations** | Enemies at the edges of the screen no longer move in slow motion |

- **Your game files are never changed.** The mod only changes the game while it is running, in memory.
  If you delete the mod, the game is exactly as before.
- **It is safe across game updates.** Each fix checks that it has found exactly the right spot. If an
  update moves something, that fix is skipped and written to the log instead of crashing the game.
- **It does nothing on normal 16:9 monitors**, so it is harmless if you switch screens.

Tested with ELDEN RING 2.7.2 (Steam build 25827938) and Seamless Co-op 2.0.3.

## Important: Easy Anti-Cheat

ELDEN RING uses **Easy Anti-Cheat (EAC)** for official online play. EAC blocks all mods of this kind.
That means:

- ✅ Works with **Seamless Co-op** (it starts the game without EAC)
- ✅ Works **offline** (see [Starting the game](#starting-the-game))
- ❌ **Not** for official online play (summoning signs, invasions on FromSoftware servers)

If you want to play officially online again, uninstall the mod first (see [Uninstall](#uninstall)).

## Installation (step by step)

### 1. Download

Open the [latest release](../../releases/latest) and download **`ERUltrawide-x.y.z.zip`**. The file is
under *Assets*. Don't download "Source code".

### 2. Open the game folder

1. Open **Steam** and go to your **Library**.
2. **Right-click ELDEN RING → Manage → Browse local files**.
3. A folder opens. Open the **`Game`** folder.
   You're in the right place when you can see **`eldenring.exe`**.

   The usual path is `C:\Program Files (x86)\Steam\steamapps\common\ELDEN RING\Game`.

### 3. Extract the files

1. Right-click the downloaded ZIP → **Extract All…**, or open it with 7-Zip or WinRAR.
2. Copy **everything inside the ZIP** into the `Game` folder from step 2.
3. If Windows asks whether to replace files, click **Yes**.

Afterwards the `Game` folder should look like this:

```
ELDEN RING\Game\
├── eldenring.exe              (was already there)
├── dinput8.dll                ← new (loads the mod)
├── LICENSE-…txt               ← new (license texts, can be deleted)
└── scripts\                   ← new folder
    ├── ERUltrawide.asi        ← the mod
    └── ERUltrawide.ini        ← settings
```

> **Common mistake:** The files must **not** end up in an extra folder like `Game\ERUltrawide-1.0.0\…`.
> `dinput8.dll` has to be next to `eldenring.exe`.

That's it. The mod is installed.

## Starting the game

Because of Easy Anti-Cheat, **don't** start the game with the normal *Play* button in Steam. Choose one
of these two ways instead:

### Option A: Seamless Co-op (recommended if you play co-op)

If you have [Seamless Co-op](https://www.nexusmods.com/eldenring/mods/510) installed, start the game with
**`ersc_launcher.exe`** in the `Game` folder.

Tip: right-click `ersc_launcher.exe` → *Show more options* → **Send to → Desktop (create shortcut)**.
Then you can start it from your desktop.

### Option B: Offline without Seamless Co-op

1. Make sure Windows shows file extensions: Explorer → **View → Show → File name extensions**.
2. In the `Game` folder, right-click → **New → Text Document** and name it **`steam_appid.txt`**.
   With extensions shown, check that it isn't called `steam_appid.txt.txt`.
3. Open the file, type **`1245620`**, save and close it.
4. Make sure **Steam is running**, then double-click **`eldenring.exe`**.

The game then starts in offline mode without EAC.

## Choosing the resolution

You only need to do this once:

1. In the game, open **System → Graphics**.
2. Set **Screen Mode** to *Borderless window* (recommended) or *Full screen*.
3. Under **Screen Resolution**, select **your monitor resolution**.

Your resolution replaces the 16:9 entry with the same height:

| Your monitor | Appears in the list where this was |
|---|---|
| 2560x1080 | 1920x1080 |
| 3440x1440 | 2560x1440 |
| 5120x1440 | 2560x1440 |
| 3840x1600, others | 1920x1080 |

## Settings

The file **`scripts\ERUltrawide.ini`** can be opened with Notepad. Normally you don't need to change
anything.

| Setting | Default | Meaning |
|---|---|---|
| `Width` / `Height` | `0` | `0` = detect monitor resolution automatically. Or enter your own, e.g. `Width = 2560` and `Height = 1080` |
| `DisableVignette` | `1` | `1` = no dark edges, `0` = original vignette |
| `FullRateAnimations` | `1` | `1` = full-rate animations at the screen edges, `0` = original behavior |

Restart the game after changing settings.

## Checking that it works

Every time the game starts, the mod writes **`scripts\ERUltrawide.log`**. It should look like this:

```
ERUltrawide 1.0.1 started
Game: eldenring.exe, version 2.7.2.0
Target resolution 3440x1440
Black bars: applied (…)
Resolution table: 2560x1440 -> 3440x1440 applied
Vignette: applied (…)
Animation distance: applied (…)
done
```

- **No log file at all?** The mod wasn't loaded. Check that `dinput8.dll` is next to `eldenring.exe` and
  that you started the game without EAC.
- **A line says `waiting in the background`?** Your mod loader started the mod before the game had
  unpacked its code. That's fine: the mod keeps looking and then writes `All fixes applied after … s`.
- **A line says `skipped`?** A game update probably moved that part of the game. Please
  [open an issue](../../issues) and attach the log.

## FAQ & troubleshooting

**Can I get banned?**
The mod only works without Easy Anti-Cheat. Without EAC you can't connect to the official servers, so
there is nothing to be banned for. Just never start the game with EAC while the mod is installed. If you
do, Steam's *Play* button will refuse to start or show an EAC error. Remove `dinput8.dll` first.

**The game still has black bars.**
Check the log (see above). In the graphics settings, make sure your monitor resolution is selected
(**System → Graphics → Screen Resolution**).

**Cutscene videos still have black bars.**
That's normal. Pre-rendered videos (intro, endings) are made in 16:9 and can't be stretched without
distortion. In-game cutscenes are shown in full width.

**The HUD (health bar, map) is at the very edge of the screen.**
That's how the game places the HUD on wide screens, and it can't be changed with this mod.

**My antivirus complains about `dinput8.dll` or `ERUltrawide.asi`.**
DLL mods are sometimes flagged as false positives. The full source code is in this repository, and
`dinput8.dll` is the unmodified [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader).

**I already use another mod loader (Elden Mod Loader, ModEngine 2, me3 …).**
Then you don't need the included `dinput8.dll`. Load `ERUltrawide.asi` with your loader instead. For DLL
loaders, rename it to `ERUltrawide.dll`. Since version 1.0.1 this also works with loaders that inject very
early (before 1.0.1 the log said `pattern found 0 times` for every fix).

**Does it work with the FPS unlock or other mods?**
Yes. It only changes the four spots listed above and works alongside other mods.

**The game was updated. Do I need to do anything?**
Usually not. Check the log after the update. If everything says `applied`, it still works.

## Uninstall

Delete these files from the `Game` folder:

- `dinput8.dll`
- `scripts\ERUltrawide.asi`, `scripts\ERUltrawide.ini`, `scripts\ERUltrawide.log`
- If it is empty now: the `scripts` folder
- If you created it for Option B: `steam_appid.txt`

After that the game is back to original, and the *Play* button in Steam works with EAC again.

## For developers

The mod is a small C file ([`src/ERUltrawide.c`](src/ERUltrawide.c)). Building it needs
[zig](https://ziglang.org/) (or `pip install ziglang`), plus `curl`, `unzip` and `zip`:

```sh
./build.sh        # -> build/ERUltrawide-<version>.zip
```

`build.sh` cross-compiles the ASI for Windows x64, downloads Ultimate ASI Loader v9.7.4 and packs the
release ZIP.

## Credits

- Patch locations are based on [gurrgur/er-patcher](https://github.com/gurrgur/er-patcher) and
  [uberhalit/EldenRingFpsUnlockAndMore](https://github.com/uberhalit/EldenRingFpsUnlockAndMore) (MIT)
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG (MIT), included as `dinput8.dll`
- License: [MIT](LICENSE)

---

<a id="deutsch"></a>
## 🇩🇪 Deutsch

**Keine schwarzen Balken mehr auf Ultrawide-Monitoren.** Der Mod funktioniert mit jeder Ultrawide-Auflösung
(21:9, 32:9, 2560x1080, 3440x1440, 3840x1600, 5120x1440 …) und erkennt deinen Monitor automatisch.

**Deine Spieldateien werden nicht verändert.** Der Mod ändert das Spiel nur im laufenden Betrieb.

### ⚠️ Wichtig: Easy Anti-Cheat

Der Mod funktioniert nur **ohne Easy Anti-Cheat**, also mit **Seamless Coop** oder **offline**. Für das
offizielle Online-Spiel musst du den Mod vorher entfernen.

### Installation

1. Unter [Releases](../../releases/latest) die Datei **`ERUltrawide-x.y.z.zip`** herunterladen
   (unter *Assets*, nicht „Source code“).
2. Den Spielordner öffnen: In Steam **Rechtsklick auf ELDEN RING → Verwalten → Lokale Dateien
   durchsuchen** und dann den Ordner **`Game`** öffnen. Dort liegt `eldenring.exe`.
3. **Den gesamten Inhalt der ZIP** in diesen `Game`-Ordner kopieren. Danach liegt `dinput8.dll` direkt
   neben `eldenring.exe`, dazu kommt ein Ordner `scripts` mit `ERUltrawide.asi` und `ERUltrawide.ini`.

> Die Dateien dürfen **nicht** in einem Unterordner wie `Game\ERUltrawide-1.0.0\` landen.

### Spiel starten

Nicht über den normalen *Spielen*-Knopf in Steam starten, der startet Easy Anti-Cheat. Stattdessen:

- **Mit Seamless Coop:** `ersc_launcher.exe` im `Game`-Ordner starten. Tipp: Rechtsklick → *Senden an →
  Desktop (Verknüpfung erstellen)*.
- **Offline ohne Seamless Coop:**
  1. Im Explorer unter **Ansicht → Einblenden → Dateinamenerweiterungen** die Endungen einblenden.
  2. Im `Game`-Ordner eine Textdatei **`steam_appid.txt`** anlegen. Sie darf nicht `steam_appid.txt.txt`
     heißen.
  3. `1245620` hineinschreiben und speichern.
  4. Steam laufen lassen und **`eldenring.exe`** per Doppelklick starten.

### Auflösung wählen (einmalig)

1. Im Spiel **System → Grafik** öffnen.
2. Bildschirmmodus *Randloses Fenster* oder *Vollbild* wählen.
3. Unter **Bildschirmauflösung** deine Monitorauflösung auswählen. Sie steht an der Stelle des
   16:9-Eintrags mit gleicher Höhe, also z. B. 3440x1440 statt 2560x1440 oder 2560x1080 statt 1920x1080.

### Funktioniert es?

Nach jedem Spielstart steht in **`scripts\ERUltrawide.log`**, was der Mod gemacht hat. Steht überall
`applied`, ist alles in Ordnung.

- **Keine Log-Datei?** Dann wurde der Mod nicht geladen. Prüfe, ob `dinput8.dll` neben `eldenring.exe`
  liegt und ob du ohne EAC gestartet hast.
- **Steht dort `waiting in the background`?** Dein Mod-Loader hat den Mod sehr früh gestartet. Kein
  Problem: Der Mod sucht weiter und meldet dann `All fixes applied after … s`.
- **Steht irgendwo `skipped`?** Dann hat vermutlich ein Spiel-Update etwas verschoben. Bitte ein
  [Issue](../../issues) mit der Log-Datei eröffnen.

### Häufige Fragen

- **Videos haben noch Balken?** Das ist normal. Vorgerenderte Videos sind 16:9.
- **Virenscanner meldet sich?** Das kommt bei DLL-Mods öfter vor und ist ein Fehlalarm. Der Quellcode ist
  komplett hier im Repo.
- **Einstellungen?** `scripts\ERUltrawide.ini` mit dem Editor öffnen (siehe Tabelle oben unter
  [Settings](#settings)).

### Deinstallieren

Diese Dateien aus dem `Game`-Ordner löschen:

- `dinput8.dll`
- `scripts\ERUltrawide.*`
- ggf. `steam_appid.txt`

Danach ist das Spiel wieder original.
