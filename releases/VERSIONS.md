# ARNO OS versions (from my notes - early ones are approximate)
| Ver | Main features | Known bugs then |
|---|---|---|
| 1.6 | 2 touch pads, Colab build, boot GIF, Arno Link v2 | needed 2 pads; manual build steps |
| 1.8 | ONE pad (GPIO2), web control page (AP "Arno OS-Setup"), BLE app, Gemini AI, ~70 faces | - |
| 2.0 | "ARNO OS Booting" screen + smooth % bar | bar looked jumpy |
| 2.1-2.2 | games menu, weather + 3-day, music mode, call overlay, find-my-phone, dino 1702 egg, 100-140 faces, Anime Mode | faceIdx / swStart compile errors, Colab download blocked |
| 2.3 | 5 more games (23), Chrome-style dino gravity, original Flappy gravity, rotating-disc music UI, gyro on GPIO4/5 | gyro "none" / not working, boot animation choppy |
| 2.4 | Anime Mode (20 faces), Transformer boot GIF, 3 tactile buttons (GPIO0/1/3) | bird boot picture too small, dizzy-face spiral bug |
| 2.5 | Main Menu (7 taps), Settings, Boot Animation choice, dino continue/quit, smoother boot | Sound Wave face felt stuck; menu buttons slow; Manual + gyro unused |
| 2.6 | instant buttons (1 ms task), BACK/MENU, Shutdown, WiFi/BT switch, Reset Game Scores, 5 new boot anims, 3 button games, 6 faces, video mirror, Manual + gyro removed | not yet tested on hardware |

## v2.7
+ Cyberpunk Bluetooth/Wi-Fi toasts; Tools menu (Pomodoro, Alarm, Stopwatch, Countdown, Wi-Fi Scan, Hi-Scores, Oracle, Torch)
+ Beep/vibration toggle (GPIO21), auto-brightness + night mode (19:00-06:00)
+ Games: Arno City (GTA-style top-down), Soul Fight (Undertale-style tribute); 3D-style games first in menu
+ Fixes: Flappy start gravity, first car game, System Info 2 pages (storage used/free)

## v2.8
+ GTA - NEW YORK (was Arno City): health + stamina bars, 4 characters (cap, ponytail, shades, hood - 2 quick taps to switch), 30 missions (pizza, taxi, hit, police chase, damaged delivery, boss, street race)
+ New games: Tunnel Rush 3D, Maze 3D, Sky Fighter 3D, Tetris, Simon Says; 3D games first in the Games menu
+ +20 Arno faces (167 Arno / 187 total with Anime)
+ Storage entry in the main menu (replaces Video); System Info is now one page; screen mirror removed
+ Fixes: Games menu opened the wrong game (Flip the Coin), Shutdown rebooting (no BLE deinit, stop button task, longer release wait), music mode reads real media sessions (YouTube Music, Google Files, any player) with play/pause state + artist, disc spins only while playing

## v2.8 (clock)
+ Tools > Set Date/Time (year, month, day, hour, minute); NTP when online, own clock when offline ("NTP"/"OWN" tag on the Time screen); last time saved to flash (every 30 min, on Shutdown, on manual set) and restored after a power cut

## v2.8 (games 3 + Wi-Fi manager)
+ Games: Cannon Puzzle (Angry Birds style), Neon Runner (power-ups S/T/2), Tank Battle (waves)
+ Tools > Saved Wi-Fi: 4 saved networks, tap to connect, Auto-switch (strongest saved network at reconnect, roams to a clearly stronger one when signal < -75 dBm), Reconnect now
+ Fix: pausing a newer game no longer breaks its timers (Maze 3D timer, GTA missions, etc.)

## v2.8 (build b)
- Boot screen shows the real version (OS_VER macro). First start with empty settings opens the face (no surprise Setup page).
- Privacy Lock (Settings > Privacy Lock): button-sequence password, 10 wrong = factory reset, lock screen with time/date/weather, unlock animation.
- System Info: new Device page (uptime, CPU, temp, Wi-Fi, lock). Anime faces: wandering eyes, sway, twinkles.

## v2.8 (build c)
- Setup page restored to v2.6 behavior: shows once on first power-on only; open it again anytime from Menu > Web Setup.
- Removed Anime Mode entirely (faces menu toggle, settings, commands).
- Added Bunker Raid: first-person shooter in the same 3D maze as Maze 3D (UP/DOWN turn, hold OK to walk and auto-fire).
- Settings: "Face Mode" replaced with "Menu Style" (List / Grid) - main menu can now show a 3-tile icon grid instead of the list.
- Refined the unlock animation: spark, shake, shackle lift, expanding rings, floating icon, checkmark.
- Dropped the spare-4th-button idea (not wired).

## v2.9
+ 40 emo-style faces: every Arno face now wears one small side-swept fringe; the 20 newest faces redrawn with big glowing "bot-screen" eyes, moodier expressions, blush/heart/liner/note accents
+ Reboot added next to Shutdown in the main menu
+ Settings > Menu Style (List / Grid) - main menu can show a 3-tile icon grid instead of the list
+ Tools > Dice Roller
+ Boot animation: the Arno Link app can now convert any .gif and upload it to the device as "My GIF" (Settings > Boot Animation) - no recompiling needed
+ Original wiring diagram (wiring_diagram.png) added for the repo
+ Fixes: Privacy Lock - the touch pad no longer counts as part of the password itself, only as one more way to hold-and-save while setting it; GTA - NEW YORK missions and Maze 3D no longer time out (time only affects the GTA speed bonus, never fails the run)

## v2.9 (build b)
+ Number Picker (Tools): set player count (2-20), spin a wheel to fairly pick one
+ I2C bumped to 800kHz (from 400kHz) - every game's screen push is ~2x faster = smoother
+ Removed Snake and Snake Pro from the Games menu and Hi-Scores (near-duplicates of each other)
