# ARNO OS v2.8 - Desk Buddy   (By- Arnod)

## Build + flash
1. Colab: run colab_build_cell.py, upload: arno_os.ino faces.h screens.h types.h webui.h platformio.ini gif2h.py + GIFs
   (giphy (1).gif = Transformer, your Bird GIF (name has "bird"), Glitch.gif, LIB.gif, Ultra_.gif). Missing GIFs are skipped; "Arno Pulse" needs no file.
2. Flash ARNO_OS_full.bin @0x0 (first time) or ARNO_OS_update.bin via OTA (AP "OTA-UPDATE" / "OTA1234").
3. App: replace lib/main.dart, .github/workflows/build.yml, MainActivity.kt in the GitHub repo (NotifService.kt, pubspec.yaml unchanged).

## Buttons (each press acts at once - no tap window, no hold)
| Button | Pin (other leg to GND) | Does |
|---|---|---|
| UP | GPIO0 | previous / up / yes / jump / start |
| DOWN | GPIO1 | next / down / no / back / pause |
| SELECT (OK) | GPIO3 | face screen = open Menu, menus = pick, game = tap |
| BACK (optional) | GPIO10 | back / pause |
| MENU (optional) | GPIO20 | open Menu |
UP + DOWN together = back everywhere. System Info bottom line shows live button test: BTN:UDSBM.
Touch pad (GPIO2) unchanged: 1 next face, 2 weather, 3 time, 4 or 7 Menu, 5 music, 6 coin; hold 1 s sys info, 3 s games, 5 s web setup.

## Menu (first = Shutdown)
Shutdown (asks, then deep sleep; any button wakes it), Faces, Weather, Time, Music, Games, Coin Flip, Find Phone, System Info, Web Setup, Video, Settings.

## Settings
Boot Animation (The Bird default, Transformer, Glitch, LIB, Ultra, Arno Pulse) | Brightness | Sleep Timer (1/3/5/10 min/Never) | Time Format 12/24h |
Temperature C/F | Face Mode Arno/Anime | WiFi on/off | Bluetooth on/off (both restart the Buddy) | General Mgmt: Reset Settings, Reset Game Scores, Factory Reset | About.
The dino 1702 egg shows once; Reset Game Scores brings it back.

## New games (buttons): Pong Pro, Snake Pro, Road Racer 3D (pseudo-3D).  Faces: +6 (Hamster, Snail, Ice Cream, Cactus, Jellyfish, Teddy).
## Video: Menu > Video (or app > Mirror to Buddy). Phone and Buddy on the same WiFi; phone sends 128x64 black/white frames (UDP 4210). Landscape = best. No sound.
## YouTube in music mode: when a song / YouTube video notification starts, the app opens music mode with its title.
