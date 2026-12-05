# ARNO OS — Desk Buddy Firmware

Custom firmware for an ESP32-C3 SuperMini powering a tiny desktop companion with a 0.96" OLED screen: animated faces, 38+ mini-games, Wi-Fi manager, clock, notifications, and a privacy lock — paired with the **Arno Link** Android app.

![Wiring diagram](wiring_diagram.png)

## Features (current - v2.9)
- Expressive animated faces — 187 total, including 40 "emo"-style faces (side-swept fringe on every face; the newest 20 have big glowing bot-screen eyes, blush/heart/liner/note accents) plus your own custom drawn face
- 38 built-in games: GTA-style open city ("GTA - NEW YORK", 30 missions, no time-out), 3D raycaster games (Maze 3D - untimed, Bunker Raid first-person shooter, Tunnel Rush, Sky Fighter), Tetris, Snake, Tank Battle, and more
- Wi-Fi manager — save up to 4 networks, auto-roam to the strongest signal
- Clock — auto NTP sync when online, manual date/time when offline, restored after a power cut
- Notifications & media info from your phone via the **Arno Link** Android app (Bluetooth)
- Privacy Lock — button-sequence password (touch pad only ever saves/confirms it, never part of the sequence itself), lock screen with time/date/weather, 10 wrong attempts triggers a factory reset
- Main menu in List or Grid (icon tile) style; Reboot sits next to Shutdown
- Tools: Pomodoro, Alarm, Stopwatch, Timer, Wi-Fi Scan, Hi-Scores, Oracle, Set Date/Time, Saved Wi-Fi, Dice Roller, Flashlight
- Boot animation — pick a built-in one, or send any GIF straight from the Arno Link app (see below)
- Web Setup page + OTA firmware updates (no cable needed after first flash)
- System Info (with a live Device page: uptime, CPU, temp, Wi-Fi, lock status) / Storage pages, adjustable brightness, sleep, and more in Settings

## Hardware
- **Board:** ESP32-C3 SuperMini
- **Display:** 0.96" SSD1306 OLED, I2C — SDA → GPIO8, SCL → GPIO9
- **Touch pad:** TTP223 → GPIO2
- **Buttons (tactile, to GND):** UP → GPIO0, DOWN → GPIO1, SELECT/OK → GPIO3
- **Optional buttons:** BACK → GPIO10, MENU → GPIO20
- **Optional buzzer/vibration motor:** GPIO21

All buttons and the touch pad use the internal pull-up — wire one leg to the GPIO and the other to GND, no external resistor needed.

## Flashing the firmware
You only need [esptool](https://github.com/espressif/esptool) (or the Flash Download Tool) and the release `.bin` file(s) from this repo.

**First-time flash (brand new board or full reset):**
```
esptool.py --chip esp32c3 --port <YOUR_PORT> write_flash 0x0 ARNO_OS_full.bin
```
This erases and writes everything, including a clean settings area.

**Updating an existing device without losing your settings:**
Use `ARNO_OS_update.bin` over OTA instead of a USB flash (see below) — a full-bin flash wipes saved Wi-Fi, clock, faces, and your privacy lock password.

## First boot
On first power-up the device shows the **Setup** page once (connect it to Wi-Fi, set your name, etc.). After that it boots straight to the face screen. You can open Setup again anytime from **Menu → Web Setup**.

## OTA updates (after the first flash)
1. On the device, open **Menu → Web Setup** (or it starts automatically if Wi-Fi isn't configured) and note the **OTA-UPDATE** access point.
2. Connect your computer/phone to Wi-Fi network `OTA-UPDATE`, password `OTA1234`.
3. Open the device's update page in a browser and upload `ARNO_OS_update.bin`.
4. The device reboots automatically into the new firmware with your settings kept.

## Privacy Lock
- Default: **no password** — the device never asks on power-on until you set one.
- Set one from **Settings → Privacy Lock → Set / Change Pass**: press any sequence of 4–8 buttons (UP/DOWN/OK/BACK/MENU — the touch pad is **not** one of the symbols), then hold any button **or** the touch pad to save, then repeat the same sequence to confirm.
- Once set, the lock screen appears on power-on and shows a lock icon, the time, date, weather, and "Created by Arnod" at the bottom.
- Enter the same button sequence to unlock, with a short animation on success. **10 wrong attempts trigger a factory reset.**
- Remove or re-lock anytime from the same Settings menu.

## Boot animation
- Pick any built-in animation from **Settings → Boot Animation**.
- Want your own? In the **Arno Link** app, go to Settings and use **"Boot animation from a GIF"** — pick any `.gif` on your phone, the app converts it to the device's own format and sends it over its Wi-Fi. Select **"My GIF"** in the device's Boot Animation list afterwards. Your phone needs to be on the Desk Buddy's own Wi-Fi network while sending it.
- The built-in boot GIFs are still compiled in from source (`gif2h.py` + `colab_build_cell.py`) if you want to add your own permanently instead.

## Pairing the Arno Link app
Install the **Arno Link** Android app (APK in Releases), enable Bluetooth, and pair with the device from the app to get notifications and media controls mirrored on the OLED.

## Version history

| Version | New in this version | Known bugs fixed by a later version |
|---|---|---|
| 2.6 | Instant 1 ms button task, BACK/MENU buttons, Shutdown, Wi-Fi/BT switches, 5 new boot animations, 6 faces | Boot screen stuck on "V2.6" even in later builds (fixed in 2.8); device could reboot instead of shutting down (fixed in 2.8) |
| 2.7 | Cyberpunk toasts, Tools menu (Pomodoro/Alarm/Stopwatch/Countdown/Wi-Fi Scan/Hi-Scores/Oracle/Torch), auto-brightness + night mode, Arno City (GTA-style) | Flappy Bird start gravity bug; Games menu sometimes opened the wrong game |
| 2.8 | GTA - NEW YORK rewrite (missions, characters, HP/stamina), 20 new faces, Maze 3D / Bunker Raid / Tunnel Rush / Sky Fighter / Tetris / Simon Says / Cannon Puzzle / Neon Runner / Tank Battle, manual + NTP clock, Saved Wi-Fi manager, Privacy Lock, Storage page | Games menu wrong-game bug; Shutdown rebooting; music mode not reading real media sessions; boot text frozen at "V2.6"; device jumping into Setup after a settings wipe; pausing a timed game corrupting its timer |
| **2.9** | 40 emo-style faces, Reboot menu item, Grid menu style, Dice Roller, GIF boot animation from the app, original wiring diagram | GTA missions and Maze 3D no longer time out; Privacy Lock touch pad no longer counts as a password symbol; Anime Mode removed entirely (was an unused/unwanted toggle) |

## Archive & Future Releases Note

Please note that source code, firmware binaries (`.bin`), and companion app builds (`.apk`) for versions prior to **v2.9** (such as v2.6, v2.7, and v2.8) are no longer available. Those earlier local builds and project files were cleared out during development and cleanup before this repository was created, so v2.9 serves as the baseline public release of **ARNO OS**.

Starting from **v2.9** onward, every new firmware update, source file revision, compiled binary, and Arno Link app release will be archived and uploaded directly to this repository and its **Releases** tab so nothing gets lost again. Thank you for checking out the project—stay tuned and stay with us as ARNO OS continues to grow with new features, faces, and games!

## License
Personal / hobby project — feel free to fork and adapt for your own build.

