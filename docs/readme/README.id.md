[![English](https://flagcdn.com/w20/gb.png) English](../../README.md) · [![Bahasa Indonesia](https://flagcdn.com/w20/id.png) Bahasa Indonesia](README.id.md)

# Speed Kings — Android

Port Android tidak resmi **Speed Kings** (Xbox original, USA, 2003),
di-recompile statis ke ARM64. Rilis terbaru: **1.0.5**.

> [!NOTE]
> Data game tidak disertakan. Siapkan ISO Speed Kings (USA) Xbox
> milikmu sendiri; port ini membacanya dari penyimpanan HP-mu.

[![Download](https://img.shields.io/badge/Download-1.0.5_APK-brightgreen?style=for-the-badge&logo=android&logoColor=white)](https://github.com/UnknuwProjects/SpeedKings-Port-Android/releases/latest) [![Android](https://img.shields.io/badge/Android-10%2B-3DDC84?style=for-the-badge&logo=android&logoColor=white)](../../README.md#requirements) [![Vulkan](https://img.shields.io/badge/Vulkan-1.1-AC162C?style=for-the-badge&logo=vulkan&logoColor=white)](../../README.md#requirements) [![License](https://img.shields.io/badge/License-GPL--3.0-blue?style=for-the-badge)](../../LICENSE)

## ✨ Fitur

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
  fog, VSync, batas FPS dan Frame Pacing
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

## 📋 Syarat

- Android 10 atau lebih baru, ARM 64-bit (arm64-v8a)
- GPU Vulkan 1.1
- ISO Speed Kings (USA) Xbox milikmu sendiri di penyimpanan internal,
  microSD, atau USB OTG. ISO yang dipilih dari penyimpanan luar
  dimainkan langsung di tempatnya tanpa disalin; pilihan dari internal
  disalin sekali ke folder `SpeedKings` (sekitar 640 MB)

Teruji di Redmi Note 12 Pro 5G (Mali-G68). HP lama atau yang cepat
panas (misalnya Poco F1) pakai preset **Kentang**.

## 📱 Performa

Hanya HP yang sudah teruji — angka dari log perangkat dan laporan
tester, bukan perkiraan.

**📱 Redmi Note 12 Pro 5G**

![MediaTek Dimensity 1080](https://img.shields.io/badge/Dimensity-1080-ED1C24?style=flat-square&logo=mediatek&logoColor=white) ![Mali-G68 MC4](https://img.shields.io/badge/Mali--G68-MC4-0091BD?style=flat-square&logo=arm&logoColor=white) ![60 FPS](https://img.shields.io/badge/FPS-60-brightgreen?style=flat-square) ![Teruji — bisa dimainkan](https://img.shields.io/badge/%E2%9C%85_Teruji-bisa_dimainkan-brightgreen?style=flat-square)

**📱 Poco F1**

![Adreno 630](https://img.shields.io/badge/Adreno-630-ED1C24?style=flat-square&logo=qualcomm&logoColor=white) ![~47 FPS rata-rata](https://img.shields.io/badge/FPS-%7E47_rata--rata-yellow?style=flat-square) ![Laporan tester](https://img.shields.io/badge/Laporan-tester-blue?style=flat-square)

**📱 Samsung SM-A366B**

![Adreno 710](https://img.shields.io/badge/Adreno-710-ED1C24?style=flat-square&logo=qualcomm&logoColor=white) ![Laporan tester](https://img.shields.io/badge/Laporan-tester-blue?style=flat-square)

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

## ⬇️ Cara pasang

1. Unduh APK terbaru dari
   [Releases](https://github.com/UnknuwProjects/SpeedKings-Port-Android/releases/latest)
   lalu pasang.
2. Buka aplikasinya dan izinkan akses file saat diminta.
3. Tap **Pilih ISO** dan pilih ISO Speed Kings (USA) milikmu. Dari
   microSD atau USB OTG file dimainkan langsung di tempatnya; dari
   penyimpanan internal file disalin sekali ke folder `SpeedKings`.
   Save, pengaturan, dan log selalu tetap di penyimpanan internal.
4. Tap **MAIN**. Ikon roda gigi membuka panel pengaturan.

Log untuk laporan bug ada di `SpeedKings/logs/`.

## 🎮 Kontrol

- **Sentuh:** tombol GAS / REM / SLIDE / SERANG / REBAH / BOOST /
  TRIK, plus tombol setir atau analog. Semua bisa diatur ulang di
  Panel → Kontrol → Atur tombol.
- **Auto Gas:** tahan GAS, geser ke atas, lalu sentuh ikon AUTO.
  Sentuh GAS lagi untuk mematikannya.
- **Gyro:** nyalakan di Panel → Kontrol, kalibrasi dengan HP datar di
  permukaan, lalu miringkan kiri/kanan untuk belok.
- **Gamepad:** sambungkan controller; stick kiri selalu untuk setir.
  Remap tombol di Panel → Kontrol. Pengaturan tersimpan.

## 🏍️ Cheat

Panel → Cheat. Ini cheat nama profil bawaan game aslinya; panel hanya
menyalakannya:

- **Buka semua** — semua motor, track, lisensi dan tugas respect.
  Dimatikan, progresmu kembali seperti semula.
- **Waktu berhenti** — timer race tidak berkurang.
- **FastToggle**, **Bouncy**, **Mr Perfect**, **Al Gore** — cheat bawaan.
- **NOS isi ulang** — meter boost mulai penuh, berkurang normal,
  terisi lagi begitu kosong.
- **Always NOS** — meter boost selalu penuh.

## ⚠️ Masalah yang diketahui

- 60 FPS stabil terus-menerus di race belum terjamin di semua HP;
  coba Seimbang atau Kentang kalau turun.
- Split screen 2 pemain, Lap Times, Mag dan License tuntas belum
  terverifikasi.
- Sebagian HP cepat panas; preset Kentang dan batas 30 FPS membantu.

Menemukan bug? Lapor di
[Issues](https://github.com/UnknuwProjects/SpeedKings-Port-Android/issues)
beserta model HP, versi Android, dan log di `SpeedKings/logs/`.

## 🔨 Build sendiri

Untuk build perlu copy game milikmu sendiri: taruh `default.xbe`-nya
di `assets/`, lalu build aplikasi Android dengan Gradle
(`assembleRelease`). Kode hasil recompile ada di `generated/game`;
SDL3 diambil otomatis. Soal recompiler-nya lihat `sdk/README.md`.

## 🙏 Kredit

- [XboxXBE-Recomp](https://github.com/TGP482/XboxXBE-Recomp) oleh
  TGP482 — recompiler statis dan runtime yang jadi dasar port ini;
  dukungan XDK 5344 di-bootstrap dari judul ini
- [XbSymbolDatabase](https://github.com/Cxbx-Reloaded/XbSymbolDatabase)
  (Cxbx-Reloaded) — identifikasi simbol
- [SDL3](https://github.com/libsdl-org/SDL)
- [Android Frame Pacing (Swappy)](https://developer.android.com/games/sdk/frame-pacing)
  2.1.2 — Apache-2.0, lihat [docs/licenses/Apache-2.0.txt](../licenses/Apache-2.0.txt)

Speed Kings adalah merek dagang pemiliknya masing-masing. Ini port
penggemar tidak resmi dan tidak berafiliasi atau didukung oleh mereka.

## ❤️ Dukungan

Port ini gratis untuk semua orang. Kalau kamu menikmatinya, dukungan
sukarela membantu pengembangan berikutnya — terima kasih.

[Sociabuzz](https://sociabuzz.com/unknuw/tribe) ·
[Saweria](https://saweria.co/Unknuw) ·
[Ko-fi](https://ko-fi.com/unknuwprojects) ·
[Trakteer](https://trakteer.id/UnknuwProjects)

<details>
<summary>QRIS (Indonesia) — pindai untuk mendukung</summary>

<p align="center">
  <img src="../../qris.jpg" alt="QRIS Unknuw Projects" width="320">
</p>

</details>

## 📄 Lisensi

GPL-3.0, lihat [LICENSE](../../LICENSE). Folder `sdk/` yang disertakan
memakai lisensinya sendiri (MIT, lihat `sdk/LICENSE` dan
`sdk/THIRD_PARTY.txt`).
