# ARNO OS — Desk Buddy Firmware

Custom firmware for an ESP32-C3 SuperMini powering a tiny desktop companion with a 0.96" OLED screen: animated faces, 37+ mini-games, Wi-Fi manager, clock, notifications, and a privacy lock — paired with the **Arno Link** Android app.

## Features
- Expressive animated face modes with idle, reaction, and custom (image-based) faces
- 37+ built-in games: GTA-style open city, 3D raycaster games (Maze, Bunker Raid, Tunnel Rush, Sky Fighter), Tetris, Snake, and more
- Wi-Fi manager — save multiple networks, auto-roam to the strongest signal
- Clock — auto NTP sync when online, manual date/time when offline
- Notifications & media info from your phone via the **Arno Link** Android app (Bluetooth)
- Privacy Lock — button-sequence password, lock screen with time/date/weather, 10 wrong attempts triggers a factory reset
- Web Setup page + OTA firmware updates (no cable needed after first flash)
- System Info / Storage pages, adjustable brightness, sleep, and more in Settings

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
- Set one from **Settings → Privacy Lock → Set / Change Pass**: press any sequence of 4–8 buttons (UP/DOWN/OK/BACK/MENU/touch), then hold any button to save, then repeat the same sequence to confirm.
- Once set, the lock screen appears on power-on and shows the time, date, weather, and "Created by Arnod."
- Enter the same sequence to unlock. **10 wrong attempts trigger a factory reset.**
- Remove or re-lock anytime from the same Settings menu.

## Pairing the Arno Link app
Install the **Arno Link** Android app (APK in Releases), enable Bluetooth, and pair with the device from the app to get notifications and media controls mirrored on the OLED.

## License
Personal / hobby project — feel free to fork and adapt for your own build.
