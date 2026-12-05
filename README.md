# ARNO OS — Desk Buddy Firmware

Custom firmware for an ESP32-C3 SuperMini powering a tiny desktop companion with a 0.96" OLED screen: animated faces, 38+ mini-games, Wi-Fi manager, clock, notifications, and a privacy lock — paired with the Arno Link Android app.

## Features (current - v2.9)
- **Expressive animated faces** — 187 total, including 40 "emo"-style faces (side-swept fringe on every face; the newest 20 have big glowing bot-screen eyes, blush/heart/liner/note accents) plus your own custom drawn face
- **38 built-in games**: GTA-style open city ("GTA - NEW YORK", 30 missions, no time-out), 3D raycaster games (Maze 3D - untimed, Bunker Raid first-person shooter, Tunnel Rush, Sky Fighter), Tetris, Snake, Tank Battle, and more
- **Wi-Fi manager** — save up to 4 networks, auto-roam to the strongest signal
- **Clock** — auto NTP sync when online, manual date/time when offline, restored after a power cut
- **Notifications & media info** from your phone via the Arno Link Android app (Bluetooth)
- **Privacy Lock** — button-sequence password (touch pad only ever saves/confirms it, never part of the sequence itself), lock screen with time/date/weather, 10 wrong attempts triggers a factory reset
- **Main menu** in List or Grid (icon tile) style; Reboot sits next to Shutdown
- **Tools**: Pomodoro, Alarm, Stopwatch, Timer, Wi-Fi Scan, Hi-Scores, Oracle, Set Date/Time, Saved Wi-Fi, Dice Roller, Flashlight
- **Boot animation** — pick a built-in one, or send any GIF straight from the Arno Link app (see below)
- **Web Setup page + OTA firmware updates** (no cable needed after first flash)
- **System Info** (with a live Device page: uptime, CPU, temp, Wi-Fi, lock status) / Storage pages, adjustable brightness, sleep, and more in Settings

## Hardware
- **Board:** ESP32-C3 SuperMini
- **Display:** 0.96" SSD1306 OLED, I2C — SDA → GPIO8, SCL → GPIO9
- **Touch pad:** TTP223 → GPIO2
- **Buttons (tactile, to GND):** UP → GPIO0, DOWN → GPIO1, SELECT/OK → GPIO3
- **Optional buttons:** BACK → GPIO10, MENU → GPIO20
- **Optional buzzer/vibration motor:** GPIO21

All buttons and the touch pad use the internal pull-up — wire one leg to the GPIO and the other to GND, no external resistor needed.

## Flashing the firmware
You only need `esptool` (or the Flash Download Tool) and the release `.bin` file(s) from this repo.

**First-time flash (brand new board or full reset):**
```bash
esptool.py --chip esp32c3 --port <YOUR_PORT> write_flash 0x0 ARNO_OS_full.bin
