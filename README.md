<div align="center">

<img src="arno_logo.png" width="260" alt="ARNO OS logo">

# ARNO OS

**Custom firmware for a pocket-sized ESP32-C3 desk companion — animated faces, 38+ mini-games, Wi-Fi, a privacy lock, and a phone app, all on a 0.96" OLED.**

[![License](https://img.shields.io/badge/license-MIT-brightgreen)](LICENSE)
[![Version](https://img.shields.io/badge/version-v2.9-blue)](../../releases)
[![Platform](https://img.shields.io/badge/board-ESP32--C3-orange)](https://www.espressif.com/en/products/socs/esp32-c3)
[![Status](https://img.shields.io/badge/status-active-success)](../../commits/main)

</div>

---

> **A note on releases:** earlier builds (including v2.9) were deleted from this repo by mistake and couldn't be restored. **From now on every firmware version and every Arno Link app build will be uploaded here as a Release going forward — stay tuned, and always grab the latest version**, not an older one that might still be linked somewhere.

## Getting Started

1. Go to **[Releases](../../releases)** and download the newest `ARNO_OS_full.bin` (first flash) and the **Arno Link** `.apk`.
2. Flash it with [esptool](https://github.com/espressif/esptool):
   ```
   esptool.py --chip esp32c3 --port <YOUR_PORT> write_flash 0x0 ARNO_OS_full.bin
   ```
3. On first power-up, Desk Buddy shows a one-time **Setup** page to join Wi-Fi. After that it boots straight to your face.
4. For every update after that, use `ARNO_OS_update.bin` over OTA (**Menu → Web Setup**, join `OTA-UPDATE` / `OTA1234`) instead of re-flashing, so your saved faces, Wi-Fi, clock, and Privacy Lock stay put.

## Connection Diagram

<div align="center">

![Wiring diagram](releases/wiring_diagram.png)

</div>

| Part | Pin |
|---|---|
| OLED SDA | GPIO8 |
| OLED SCL | GPIO9 |
| Touch pad (TTP223) | GPIO2 |
| Button UP | GPIO0 |
| Button DOWN | GPIO1 |
| Button SELECT / OK | GPIO3 |
| Button BACK *(optional)* | GPIO10 |
| Button MENU *(optional)* | GPIO20 |
| Buzzer / vibration *(optional)* | GPIO21 |

All buttons and the touch pad use the internal pull-up — one leg to the GPIO, the other to GND, no resistor needed.

## Features (v2.9)

- **187 animated faces** — 40 emo-style (side-swept fringe on every face; the newest 20 have big glowing "bot-screen" eyes, blush/heart/liner/note accents) plus your own custom face
- **38 mini-games** — GTA-style open city (**GTA - NEW YORK**, 30 missions, no time-out), 3D raycaster games (**Maze 3D** - untimed, **Bunker Raid**, Tunnel Rush, Sky Fighter), Tetris, Tank Battle, Number Picker wheel, and more
- **Wi-Fi manager** — save up to 4 networks, auto-roams to the strongest one
- **Clock** — NTP when online, manual date/time offline, survives a power cut
- **Notifications & media** from your phone via the **Arno Link** app (Bluetooth)
- **Privacy Lock** — your own button-sequence password; the touch pad is *only* ever used to hold-and-save/confirm it, never as a symbol in the password itself; 10 wrong attempts triggers a factory reset
- **List or Grid** main menu style; **Reboot** sits next to Shutdown
- **Boot animation** — pick a built-in one, or send any `.gif` straight from the Arno Link app
- **Web Setup + OTA** updates, no cable needed after the first flash
- **System Info** (live Device page: uptime, CPU, temp, Wi-Fi, lock status) and Storage page

## Privacy Lock

- Default: **no password** — the device never asks until you set one.
- Set it from **Settings → Privacy Lock**: press any sequence of 4–8 buttons (UP/DOWN/OK/BACK/MENU), then **hold any button or the touch pad to save**, and repeat the same sequence to confirm.
- Once set, the lock screen shows a lock icon, time, date, weather, and "Created by Arnod". Enter the same sequence to unlock, with a short animation on success.
- **10 wrong attempts = factory reset.**

## Pairing the Arno Link app

Install **Arno Link** (APK in [Releases](../../releases)), enable Bluetooth, and pair it with the device to mirror notifications and media controls on the OLED — and to send it a custom boot GIF from **Settings → Boot animation from a GIF**.

## Version history

| Version | New in this version | Known bugs fixed by a later version |
|---|---|---|
| 2.6 | Instant 1 ms button task, BACK/MENU buttons, Shutdown, Wi-Fi/BT switches, 5 new boot animations, 6 faces | Boot screen stuck on "V2.6"; device could reboot instead of shutting down |
| 2.7 | Cyberpunk toasts, Tools menu, auto-brightness + night mode, Arno City (GTA-style) | Flappy Bird start gravity bug; Games menu sometimes opened the wrong game |
| 2.8 | GTA - NEW YORK rewrite, 20 new faces, Maze 3D / Bunker Raid / Tunnel Rush / Sky Fighter / Tetris / Simon Says / Cannon Puzzle / Neon Runner / Tank Battle, manual + NTP clock, Saved Wi-Fi manager, Privacy Lock, Storage page | Games menu wrong-game bug; Shutdown rebooting; music mode not reading real media sessions; boot text frozen at "V2.6"; settings-wipe jumping into Setup; pausing a timed game corrupting its timer |
| **2.9** | 40 emo-style faces, Reboot menu item, Grid menu style, Dice Roller, Number Picker, app-uploaded GIF boot animation, 800 kHz I2C for smoother games, original wiring diagram | GTA missions and Maze 3D no longer time out; Privacy Lock touch pad no longer counts as a password symbol; Anime Mode removed; Snake/Snake Pro removed as duplicates |

Full change notes: [`releases/VERSIONS.md`](releases/VERSIONS.md) · Build/flash steps: [`releases/STEPS.md`](releases/STEPS.md)

## Repo layout

```
arno-os/
├── .github/workflows/build.yml   # builds the Arno Link APK on every push
├── app/                           # Arno Link Android app (Flutter + Kotlin)
├── firmware/                      # ARNO OS firmware (PlatformIO / Arduino-ESP32)
├── releases/                      # docs: VERSIONS.md, STEPS.md, wiring_diagram.png
└── README.md
```

## License

Personal / hobby project — MIT licensed, feel free to fork and adapt for your own build.
