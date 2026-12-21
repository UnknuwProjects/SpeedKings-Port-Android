# Speed Kings — Android

Unofficial Android port of **Speed Kings** (original Xbox, USA, 2003),
statically recompiled to ARM64. First public release: **1.0.0**.

No game data is included. You bring your own legally acquired
Speed Kings (USA) Xbox ISO; the port reads it from your phone storage.

[![English](https://flagcdn.com/w20/gb.png) English](#english) · [![Bahasa Indonesia](https://flagcdn.com/w20/id.png) Bahasa Indonesia](#bahasa-indonesia)

[![Download](https://img.shields.io/badge/Download-1.0.0_APK-brightgreen?style=for-the-badge&logo=android&logoColor=white)](https://github.com/UnknuwProjects/SpeedKings-Port-Android/releases/tag/v1.0.0) [![Android](https://img.shields.io/badge/Android-10%2B-3DDC84?style=for-the-badge&logo=android&logoColor=white)](#requirements) [![Vulkan](https://img.shields.io/badge/Vulkan-1.1-AC162C?style=for-the-badge&logo=vulkan&logoColor=white)](#requirements) [![License](https://img.shields.io/badge/License-GPL--3.0-blue?style=for-the-badge)](LICENSE)

## English

### ✨ Features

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
  bloom, fog, VSync and FPS cap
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

### 📋 Requirements

- Android 10 or newer, 64-bit ARM (arm64-v8a)
- Vulkan 1.1 GPU
- Your own Speed Kings (USA) Xbox ISO, plus free storage for the copy
  the launcher makes (about 640 MB)

Tested on a Redmi Note 12 Pro 5G (Mali-G68). On older or hotter phones
(for example Poco F1) use the **Kentang** preset.

### 📱 Performance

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

### ⬇️ Install

1. Download `SpeedKings-1.0.0.apk` from
   [Releases](https://github.com/UnknuwProjects/SpeedKings-Port-Android/releases)
   and install it.
2. Open the app and allow file access when asked.
3. Tap **Pilih ISO / Pick ISO** and choose your Speed Kings (USA) ISO.
   It is copied once into the `SpeedKings` folder on your phone storage
   and read from there.
4. Tap **MAIN / Play**. The gear icon opens the settings panel.

Logs for bug reports land in `SpeedKings/logs/`.

### 🎮 Controls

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

### 🏍️ Cheats

Panel → Cheat. These are the original game's own profile-name cheats;
the panel just switches them:

- **Buka semua / Unlock all** — all bikes, tracks, license and respect
  tasks. Turning it off restores your progress.
- **Waktu berhenti / Freeze timer** — the race timer does not count down.
- **FastToggle**, **Bouncy**, **Mr Perfect**, **Al Gore** — built-in cheats.
- **NOS isi ulang / NOS refill** — boost meter starts full, drains
  normally, refills once empty.
- **Always NOS** — boost meter stays full.

### ⚠️ Known issues

- A sustained, stable 60 FPS in races is not guaranteed on every
  phone; try Seimbang or Kentang if it dips.
- Two-player split screen, Lap Times, Mag and a full License run are
  not yet verified.
- Some phones run hot; the Kentang preset and the 30 FPS cap help.

Found a bug? Please open an
[issue](https://github.com/UnknuwProjects/SpeedKings-Port-Android/issues)
with your phone model, Android version and the log from
`SpeedKings/logs/`.

### 🔨 Building

To build you need your own copy of the game: put its `default.xbe` in
`assets/`, then build the Android app with Gradle (`assembleRelease`).
The recompiled code is in `generated/game`; SDL3 is fetched
automatically. See `sdk/README.md` for the recompiler itself.

---

## Bahasa Indonesia

Port Android tidak resmi **Speed Kings** (Xbox original, USA, 2003),
di-recompile statis ke ARM64. Rilis publik pertama: **1.0.0**.

Data game tidak disertakan. Siapkan ISO Speed Kings (USA) Xbox milikmu
sendiri; port ini membacanya dari penyimpanan HP-mu.

### ✨ Fitur

- Race bisa dimainkan, menu 60 FPS, film intro, musik dan loading
  screen original
- Bahasa Indonesia penuh (591 string), bisa diganti Inggris/Indonesia
  di dalam game
- Launcher landscape dengan tombol **MAIN** besar, panel pengaturan,
  cek update dan bagikan log
- Panel pengaturan 5 tab: Cheat / Bahasa / Grafis / Rasio / Kontrol.
  Perubahan langsung berlaku, atau ditandai jelas kalau perlu mulai ulang
- Preset grafis **Kentang** (50%), **Seimbang** (70%) dan
  **Maks** (100%), plus skala render manual, resolusi dinamis, bloom,
  fog, VSync dan batas FPS
- Meter FPS satu baris (FPS, rata-rata, ms, grafik, GPU, CPU, SoC,
  RAM, baterai) dengan saklar per item, dan watermark
  **Port by - UnknuwProjects** yang bisa menyatu dengan meter atau
  terpisah di tepi bawah
- Kontrol sentuh dengan layout bawaan simetris dan editor layout:
  seret untuk memindah, cubit untuk ukuran, slider opasitas, reset.
  Chip kecil di tiap tombol adalah tombol Xbox-nya
- Setir pakai tombol atau analog bebas, **Auto Gas** (tahan GAS,
  geser ke atas, lalu sentuh ikon AUTO supaya gas jalan sendiri), dan
  **Gyro** — miringkan HP seperti setang untuk belok, lengkap dengan
  kekuatan, sensitivitas, deadzone dan kalibrasi permukaan datar
- Gamepad dengan remap tombol per fungsi, deadzone, getar on/off dan
  kekuatannya, serta membuka dan menavigasi panel dari controller
- Pilihan rasio layar, termasuk kamera ultrawide eksperimental
- Cheat bawaan game asli di panel (lihat di bawah)

### 📋 Syarat

- Android 10 atau lebih baru, ARM 64-bit (arm64-v8a)
- GPU Vulkan 1.1
- ISO Speed Kings (USA) Xbox milikmu sendiri, plus ruang kosong untuk
  salinan yang dibuat launcher (sekitar 640 MB)

Teruji di Redmi Note 12 Pro 5G (Mali-G68). HP lama atau yang cepat
panas (misalnya Poco F1) pakai preset **Kentang**.

### 📱 Performa

Hanya HP yang sudah teruji — angka dari log perangkat dan laporan
tester, bukan perkiraan.

| HP | GPU | Hasil | Status |
| --- | --- | --- | --- |
| Redmi Note 12 Pro 5G | Mali-G68 MC4 | Menu 60 FPS, race sampai 60 | ✅ Teruji, bisa dimainkan |
| Poco F1 | Adreno 630 | Rata-rata ~47 FPS, cepat panas | 🟨 Bisa dimainkan, disarankan Kentang |
| Samsung SM-A366B | Adreno 710 | Bisa dimainkan | Laporan tester |

Warna FPS: 🟩 60 Lancar · 🟨 30–59 Bisa dimainkan · 🟥 <30 Berat

Sudah mencoba di HP-mu? Lapor di
[Issues](https://github.com/UnknuwProjects/SpeedKings-Port-Android/issues)
beserta model HP dan log di `SpeedKings/logs/` supaya bisa ditambahkan
di sini.

### ⬇️ Cara pasang

1. Unduh `SpeedKings-1.0.0.apk` dari
   [Releases](https://github.com/UnknuwProjects/SpeedKings-Port-Android/releases)
   lalu pasang.
2. Buka aplikasinya dan izinkan akses file saat diminta.
3. Tap **Pilih ISO** dan pilih ISO Speed Kings (USA) milikmu. File
   disalin sekali ke folder `SpeedKings` di penyimpanan HP dan dibaca
   dari sana.
4. Tap **MAIN**. Ikon roda gigi membuka panel pengaturan.

Log untuk laporan bug ada di `SpeedKings/logs/`.

### 🎮 Kontrol

- **Sentuh:** tombol GAS / REM / SLIDE / SERANG / REBAH / BOOST /
  TRIK, plus tombol setir atau analog. Semua bisa diatur ulang di
  Panel → Kontrol → Atur tombol.
- **Auto Gas:** tahan GAS, geser ke atas, lalu sentuh ikon AUTO.
  Sentuh GAS lagi untuk mematikannya.
- **Gyro:** nyalakan di Panel → Kontrol, kalibrasi dengan HP datar di
  permukaan, lalu miringkan kiri/kanan untuk belok.
- **Gamepad:** sambungkan controller; stick kiri selalu untuk setir.
  Remap tombol di Panel → Kontrol. Pengaturan tersimpan.

### Cheat

Panel → Cheat. Ini cheat nama profil bawaan game aslinya; panel hanya
menyalakannya:

- **Buka semua** — semua motor, track, lisensi dan tugas respect.
  Dimatikan, progresmu kembali seperti semula.
- **Waktu berhenti** — timer race tidak berkurang.
- **FastToggle**, **Bouncy**, **Mr Perfect**, **Al Gore** — cheat bawaan.
- **NOS isi ulang** — meter boost mulai penuh, berkurang normal,
  terisi lagi begitu kosong.
- **Always NOS** — meter boost selalu penuh.

### ⚠️ Masalah yang diketahui

- 60 FPS stabil terus-menerus di race belum terjamin di semua HP;
  coba Seimbang atau Kentang kalau turun.
- Split screen 2 pemain, Lap Times, Mag dan License tuntas belum
  terverifikasi.
- Sebagian HP cepat panas; preset Kentang dan batas 30 FPS membantu.

Menemukan bug? Lapor di
[Issues](https://github.com/UnknuwProjects/SpeedKings-Port-Android/issues)
beserta model HP, versi Android, dan log di `SpeedKings/logs/`.

### 🔨 Build sendiri

Untuk build perlu copy game milikmu sendiri: taruh `default.xbe`-nya
di `assets/`, lalu build aplikasi Android dengan Gradle
(`assembleRelease`). Kode hasil recompile ada di `generated/game`;
SDL3 diambil otomatis. Soal recompiler-nya lihat `sdk/README.md`.

---

## 🙏 Credits

- [XboxXBE-Recomp](https://github.com/TGP482/XboxXBE-Recomp) by TGP482 —
  the static recompiler and runtime this port is built on; XDK 5344
  support was bootstrapped from this title
- [XbSymbolDatabase](https://github.com/Cxbx-Reloaded/XbSymbolDatabase)
  (Cxbx-Reloaded) — symbol identification
- [SDL3](https://github.com/libsdl-org/SDL)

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
