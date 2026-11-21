# ELDEN RING Ultrawide Fix

Removes the black bars in ELDEN RING on ultrawide monitors – **any resolution and aspect ratio**
(21:9, 32:9, 2560x1080, 3440x1440, 3840x1600, 5120x1440, …). The resolution is detected
automatically, no configuration needed.

*Deutsch weiter unten.*

## What it does

The fix is an ASI plugin that patches the game **in memory** at startup. `eldenring.exe` and the
other game files are never modified.

| Patch | Effect |
|---|---|
| Black bars | Removes the forced 16:9 pillarboxing |
| Resolution | Adds your monitor resolution to the in-game resolution list |
| Vignette | Removes the dark edges (the vignette is sized for 16:9) |
| Animation distance | Characters at the sides of the screen animate at full rate instead of slow motion |

All patches are located by byte pattern, so they usually survive game updates. If a pattern is not
found exactly once, that patch is skipped and logged instead of risking a crash. On 16:9 screens the
plugin does nothing.

Tested with game version 2.7.2 (Steam build 25827938) together with Seamless Co-op 2.0.3.

## ⚠️ Offline / Easy Anti-Cheat

Like every DLL mod, this only works **without Easy Anti-Cheat**. Do not use it for official online play.
Typical ways to play without EAC:

- **Seamless Co-op**: start the game with `ersc_launcher.exe`.
- **Offline**: create `steam_appid.txt` containing `1245620` in the `Game` folder and start `eldenring.exe` directly (Steam must be running).

Before playing online with EAC again, delete `dinput8.dll` from the `Game` folder.

## Installation

1. Download `ERUltrawide-x.y.z.zip` from [Releases](../../releases).
2. Extract it into the game folder, e.g. `C:\Program Files (x86)\Steam\steamapps\common\ELDEN RING\Game`
   (where `eldenring.exe` is). You should then have `Game\dinput8.dll` and `Game\scripts\ERUltrawide.asi`.
3. Start the game (see above), go to **System → Graphics → Screen Resolution** and select your
   monitor resolution. It replaces the 16:9 entry with the same height (e.g. 3440x1440 is where
   2560x1440 was, 2560x1080 where 1920x1080 was). Screen mode *Borderless* or *Fullscreen* both work.

Already using another ASI/DLL loader (e.g. Elden Mod Loader)? Then skip `dinput8.dll` and load
`ERUltrawide.asi` with your loader instead (rename it to `.dll` if needed).

### Settings (`scripts\ERUltrawide.ini`)

| Key | Default | Meaning |
|---|---|---|
| `Width`, `Height` | `0` | Render resolution; `0` = current monitor resolution |
| `DisableVignette` | `1` | `0` keeps the vanilla vignette |
| `FullRateAnimations` | `1` | `0` keeps vanilla animation distance |

### Troubleshooting

Every start writes `scripts\ERUltrawide.log`. Every line should say `applied`. If something says
`skipped`, a game update moved the code – please open an issue with the log and your game version.

Known limits: pre-rendered videos (intro, endings) stay 16:9, and the HUD stretches to the screen edges.

### Uninstall

Delete `dinput8.dll` and `scripts\ERUltrawide.*`.

## Building

Needs [zig](https://ziglang.org/) (or `pip install ziglang`), curl, unzip and zip:

```sh
./build.sh   # -> build/ERUltrawide-<version>.zip
```

## Credits

- Patch locations: [gurrgur/er-patcher](https://github.com/gurrgur/er-patcher) and
  [uberhalit/EldenRingFpsUnlockAndMore](https://github.com/uberhalit/EldenRingFpsUnlockAndMore) (MIT)
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG (MIT), bundled as `dinput8.dll`

---

## Deutsch

Entfernt in ELDEN RING die schwarzen Balken auf Ultrawide-Monitoren – **für jede Auflösung**
(21:9, 32:9, 2560x1080, 3440x1440, 5120x1440 …). Die Monitorauflösung wird automatisch erkannt.
Die Spieldateien werden nicht verändert, gepatcht wird nur im Speicher.

**Nur ohne Easy Anti-Cheat** (Seamless Coop oder offline), nicht für das offizielle Online-Spiel.

1. `ERUltrawide-x.y.z.zip` unter [Releases](../../releases) herunterladen.
2. In den Ordner `ELDEN RING\Game` entpacken (dort, wo `eldenring.exe` liegt).
3. Spiel starten (Seamless Coop: `ersc_launcher.exe`), unter **System → Grafik → Bildschirmauflösung**
   die eigene Auflösung wählen. Sie steht an der Stelle des 16:9-Eintrags mit gleicher Höhe
   (z. B. 3440x1440 statt 2560x1440).

Einstellungen in `scripts\ERUltrawide.ini`, Protokoll in `scripts\ERUltrawide.log`.
Deinstallieren: `dinput8.dll` und `scripts\ERUltrawide.*` löschen.
