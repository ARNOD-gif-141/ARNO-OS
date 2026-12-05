#pragma once
#include <Arduino.h>

enum Mode {
  M_FACE, M_WEATHER, M_TIME, M_MAN1, M_SYS, M_SETUP, M_ANALOG, M_SLEEP, M_NOTIF,
  M_FORECAST, M_DINO, M_MAN2, M_STOPWATCH, M_COUNTDOWN, M_TIMERDONE, M_LOCATION,
  M_MUSIC, M_TOAST, M_EVENT, M_EGG, M_CHAT, M_COIN, M_OTA, M_MENU, M_GAME, M_CALL, M_MAIN, M_SETTINGS, M_VIDEO, M_TOOLS, M_POMO, M_ALARM, M_WSCAN, M_SCORES, M_ORACLE, M_SETCLK, M_WSAVED, M_DICE, M_NUMPICK, M_TORCH, M_LOCK, M_LOCKSET, M_UNLOCK
};
#define OS_VER "V2.9"   // shown on the boot screen, System Info and About

// Pad 1 (GPIO2) = RIGHT touch pad,  Pad 2 (GPIO3) = LEFT touch pad
struct Pad {
  uint8_t pin; bool st, raw, armed, pressed; uint32_t chg, downAt, lastRel; uint8_t taps;
  Pad(uint8_t p) : pin(p), st(false), raw(false), armed(false), pressed(false), chg(0), downAt(0), lastRel(0), taps(0) {}
};

struct Btn { uint8_t pin; bool st; bool raw; uint32_t chg; volatile bool ev; };   // tactile button (debounced by a 1 ms task; ev = press waiting)
struct BootSrc { const uint8_t (*f)[1024]; const uint16_t *dur; uint32_t n; uint32_t tot; };   // one boot GIF
