[![English](https://flagcdn.com/w20/gb.png) English](README.md) · [![Bahasa Indonesia](https://flagcdn.com/w20/id.png) Bahasa Indonesia](docs/readme/README.id.md)

# Speed Kings — Android

Unofficial Android port of **Speed Kings** (original Xbox, USA, 2003),
statically recompiled to ARM64. Latest release: **1.0.5**.

> [!NOTE]
> No game data is included. You bring your own legally acquired
> Speed Kings (USA) Xbox ISO; the port reads it from your phone storage.

[![Download](https://img.shields.io/badge/Download-1.0.5_APK-brightgreen?style=for-the-badge&logo=android&logoColor=white)](https://github.com/UnknuwProjects/SpeedKings-Port-Android/releases/latest) [![Android](https://img.shields.io/badge/Android-10%2B-3DDC84?style=for-the-badge&logo=android&logoColor=white)](#requirements) [![Vulkan](https://img.shields.io/badge/Vulkan-1.1-AC162C?style=for-the-badge&logo=vulkan&logoColor=white)](#requirements) [![License](https://img.shields.io/badge/License-GPL--3.0-blue?style=for-the-badge)](LICENSE)

## ✨ Features

- Playable races, menus at 60 FPS, original intro movies, music and
  loading screens
- Full Bahasa Indonesia translation (591 strings), switchable in-game
  between English and Indonesian
- Landscape launcher with a large **MAIN / Play** button, settings
  panel, update check and log sharing
- Settings panel with 5 tabs: Cheat / Language / Graphics / Aspect /
  Controls. Changes apply right away, or are clearly marked when a
  restart is needed
- Graphics presets **Kentang** (50%), **Seimbang** (70%) and
  **Maks** (100%), plus manual render scale, dynamic resolution,
  bloom, fog, VSync, FPS cap and Frame Pacing
- One-line FPS meter (FPS, average, frame time, graph, GPU, CPU, SoC,
  RAM, battery) with a toggle per item, and a
  **Port by - UnknuwProjects** watermark that can merge into the meter
  or sit separately at the bottom edge
- Native touch controls with a symmetric default layout and a layout
  editor: drag to move, pinch to resize, opacity slider, reset. The
  small chip on each button is its Xbox button
- Steering by buttons or a free analog stick, **Auto Gas** (hold GAS
  and swipe up, then tap the AUTO icon to keep the throttle on), and
  **Gyro** steering by tilting the phone like a handlebar, with
  strength, sensitivity, deadzone and flat-surface calibration
- Gamepad support with per-function button remapping, deadzone,
  rumble on/off and strength, and opening/navigating the panel from
  the controller
- Aspect ratio options, including an experimental ultrawide camera
- The original game's own cheats in the panel (see below)

## 📋 Requirements

- Android 10 or newer, 64-bit ARM (arm64-v8a)
- Vulkan 1.1 GPU
- Your own Speed Kings (USA) Xbox ISO on internal storage, a microSD
  card or USB OTG storage. An ISO picked from external storage is
  played in place, with no copy made; internal picks are copied once
  into the `SpeedKings` folder (about 640 MB)

Tested on a Redmi Note 12 Pro 5G (Mali-G68). On older or hotter phones
(for example Poco F1) use the **Kentang** preset.

## 📱 Performance

Tested devices only — numbers come from real device logs and tester
reports, not estimates.

**📱 Redmi Note 12 Pro 5G**

![MediaTek Dimensity 1080](https://img.shields.io/badge/Dimensity-1080-ED1C24?style=flat-square&logo=mediatek&logoColor=white) ![Mali-G68 MC4](https://img.shields.io/badge/Mali--G68-MC4-0091BD?style=flat-square&logo=arm&logoColor=white) ![60 FPS](https://img.shields.io/badge/FPS-60-brightgreen?style=flat-square) ![Tested — playable](https://img.shields.io/badge/%E2%9C%85_Tested-playable-brightgreen?style=flat-square)

**📱 Poco F1**

![Adreno 630](https://img.shields.io/badge/Adreno-630-ED1C24?style=flat-square&logo=qualcomm&logoColor=white) ![~47 FPS avg](https://img.shields.io/badge/FPS-%7E47_avg-yellow?style=flat-square) ![Tester report](https://img.shields.io/badge/Tester-report-blue?style=flat-square)

**📱 Samsung SM-A366B**

![Adreno 710](https://img.shields.io/badge/Adreno-710-ED1C24?style=flat-square&logo=qualcomm&logoColor=white) ![Tester report](https://img.shields.io/badge/Tester-report-blue?style=flat-square)

| Phone | GPU | Result | Status |
| --- | --- | --- | --- |
| Redmi Note 12 Pro 5G | Mali-G68 MC4 | 60 FPS menus, races up to 60 | ✅ Tested, playable |
| Poco F1 | Adreno 630 | ~47 FPS average, runs hot | 🟨 Playable, Kentang advised |
| Samsung SM-A366B | Adreno 710 | Playable | Tester report |

FPS colours: 🟩 60 Smooth · 🟨 30–59 Playable · 🟥 <30 Heavy

Tested your phone? Open an
[issue](https://github.com/UnknuwProjects/SpeedKings-Port-Android/issues)
with your model and log from `SpeedKings/logs/` and it can be added here.

## ⬇️ Install

1. Download the latest APK from
   [Releases](https://github.com/UnknuwProjects/SpeedKings-Port-Android/releases/latest)
   and install it.
2. Open the app and allow file access when asked.
3. Tap **Pilih ISO / Pick ISO** and choose your Speed Kings (USA) ISO.
   From a microSD card or USB OTG storage it is played directly in
   place; from internal storage it is copied once into the
   `SpeedKings` folder. Saves, settings and logs always stay on
   internal storage.
4. Tap **MAIN / Play**. The gear icon opens the settings panel.

Logs for bug reports land in `SpeedKings/logs/`.

## 🎮 Controls

- **Touch:** GAS / REM (brake) / SLIDE / SERANG (attack) /
  REBAH (lean) / BOOST / TRIK (trick) buttons, plus steering buttons
  or the analog stick. Rearrange everything under
  Panel → Kontrol → Atur tombol.
- **Auto Gas:** hold GAS, swipe up, then tap the AUTO icon. Tap GAS
  again to turn it off.
- **Gyro:** turn it on under Panel → Kontrol, calibrate with the phone
  flat on a surface, then tilt left/right to steer.
- **Gamepad:** connect a controller; the left stick always steers.
  Remap buttons under Panel → Kontrol. Bindings are saved.

## 🏍️ Cheats

Panel → Cheat. These are the original game's own profile-name cheats;
the panel just switches them:

- **Buka semua / Unlock all** — all bikes, tracks, license and respect
  tasks. Turning it off restores your progress.
- **Waktu berhenti / Freeze timer** — the race timer does not count down.
- **FastToggle**, **Bouncy**, **Mr Perfect**, **Al Gore** — built-in cheats.
- **NOS isi ulang / NOS refill** — boost meter starts full, drains
  normally, refills once empty.
- **Always NOS** — boost meter stays full.

## ⚠️ Known issues

- A sustained, stable 60 FPS in races is not guaranteed on every
  phone; try Seimbang or Kentang if it dips.
- Two-player split screen, Lap Times, Mag and a full License run are
  not yet verified.
- Some phones run hot; the Kentang preset and the 30 FPS cap help.

Found a bug? Please open an
[issue](https://github.com/UnknuwProjects/SpeedKings-Port-Android/issues)
with your phone model, Android version and the log from
`SpeedKings/logs/`.

## 🔨 Building

To build you need your own copy of the game: put its `default.xbe` in
`assets/`, then build the Android app with Gradle (`assembleRelease`).
The recompiled code is in `generated/game`; SDL3 is fetched
automatically. See `sdk/README.md` for the recompiler itself.

## 🙏 Credits

- [XboxXBE-Recomp](https://github.com/TGP482/XboxXBE-Recomp) by TGP482 —
  the static recompiler and runtime this port is built on; XDK 5344
  support was bootstrapped from this title
- [XbSymbolDatabase](https://github.com/Cxbx-Reloaded/XbSymbolDatabase)
  (Cxbx-Reloaded) — symbol identification
- [SDL3](https://github.com/libsdl-org/SDL)
- [Android Frame Pacing (Swappy)](https://developer.android.com/games/sdk/frame-pacing)
  2.1.2 — Apache-2.0, see [docs/licenses/Apache-2.0.txt](docs/licenses/Apache-2.0.txt)

Speed Kings is a trademark of its respective owners. This is an
unofficial fan port and is not affiliated with or endorsed by them.

## ❤️ Support

This port is free for everyone. If you enjoy it, voluntary support
helps future development — thank you.

[Sociabuzz](https://sociabuzz.com/unknuw/tribe) ·
[Saweria](https://saweria.co/Unknuw) ·
[Ko-fi](https://ko-fi.com/unknuwprojects) ·
[Trakteer](https://trakteer.id/UnknuwProjects)

<details>
<summary>QRIS (Indonesia) — scan to support</summary>

<p align="center">
  <img src="qris.jpg" alt="QRIS Unknuw Projects" width="320">
</p>

</details>

## 📄 License

GPL-3.0, see [LICENSE](LICENSE). The bundled `sdk/` keeps its own
license (MIT, see `sdk/LICENSE` and `sdk/THIRD_PARTY.txt`).
