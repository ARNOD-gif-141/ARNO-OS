#ifndef OS_VER
#define OS_VER "V2.8"
#endif
#pragma once
// ARNO OS build 2.5 - drawing-only screens (no globals of the firmware are used here)
#include <Arduino.h>
#include <Adafruit_SSD1306.h>
extern Adafruit_SSD1306 d;

// ---------- tiny helpers ----------
static int typedN(const char *s, uint32_t el, uint32_t msPer) { uint32_t n = el / msPer; int L = strlen(s); return (int)(n > (uint32_t)L ? L : n); }
static void printN(const char *s, int n) { for (int i = 0; i < n && s[i]; i++) d.write((uint8_t)s[i]); }
static int cx6(const char *s, int size = 1) { int x = (128 - (int)strlen(s) * 6 * size) / 2; return x < 0 ? 0 : x; }
static void marquee(int x, int y, int w, const char *s, uint32_t now) {
  int cols = w / 6, L = strlen(s); d.setCursor(x, y);
  if (L <= cols) { d.print(s); return; }
  int off = (now / 220) % (L + 4);
  for (int i = 0; i < cols; i++) { int k = (off + i) % (L + 4); d.write(k < L ? (uint8_t)s[k] : ' '); }
}
static void wrapText(const char *s, int x, int y, int cols, int maxLines) {
  int line = 0, col = 0; d.setCursor(x, y);
  for (int i = 0; s[i] && line < maxLines; i++) {
    char ch = s[i]; if (ch < 32 || ch > 126) ch = '?';
    d.write(ch); if (++col >= cols) { col = 0; line++; d.setCursor(x, y + line * 9); }
  }
}
static bool cfg24h = false, cfgUnitF = false;   // Settings: 24-hour clock, temperature in F
static void headerBar(const char *t) { d.fillRect(0, 0, 128, 9, 1); d.setTextColor(0); d.setTextSize(1); d.setCursor(2, 1); d.print(t); d.setTextColor(1); }

// signal bars (replaces the WiFi icon): bars 1-4 by strength, X when not connected
static void drawSignal(int x, int y, int bars, bool conn, uint16_t c) {
  if (!conn) {
    for (int i = 0; i < 4; i++) d.drawPixel(x + i * 3, y + 7, c);
    d.drawLine(x + 4, y, x + 10, y + 7, c); d.drawLine(x + 10, y, x + 4, y + 7, c); return;
  }
  for (int i = 0; i < 4; i++) { int h = 2 + i * 2; if (i < bars) d.fillRect(x + i * 3, y + 8 - h, 2, h, c); else d.drawPixel(x + i * 3, y + 7, c); }
}

// small happy face for toasts
static void happyFace(int cx, int cy, int r, uint32_t t) {
  cy += (int)(sinf(t / 170.0f) * 2);
  d.drawCircle(cx, cy, r, 1); d.drawCircle(cx, cy, r - 1, 1);
  int e = r / 3;
  arcP(cx - e - 1, cy - 1, 4, 200, 340, 2); arcP(cx + e + 1, cy - 1, 4, 200, 340, 2);
  arcP(cx, cy + 1, r / 2 + 1, 25, 155, 2);
  d.drawPixel(cx - e - 5, cy + 5, 1); d.drawPixel(cx + e + 5, cy + 5, 1);
}

// ---------- boot screen: helmet (left) + ARNO OS V2.0 Booting + % + bar ----------
// "Arno Pulse" - our own boot animation (no GIF): a line opens up, ARNO OS types in with a glitch, then a light sweeps over it. Only this custom text is shown.
static void drawBootCustom(uint32_t ms) {
  static const char TXT[] = "ARNO OS";
  d.setTextColor(1); d.setTextSize(2);
  float e = ms < 700 ? ms / 700.0f : 1.0f; int hw = (int)(60 * (1.0f - (1.0f - e) * (1.0f - e)));
  float sp = ms < 700 ? 0 : (ms < 1300 ? (ms - 700) / 600.0f : 1.0f); int off = (int)(14 * sp);
  d.drawFastHLine(64 - hw, 32 - off, hw * 2, 1); if (off > 2) d.drawFastHLine(64 - hw, 32 + off, hw * 2, 1);
  if (ms >= 500) { int n = (ms - 500) / 140; if (n > 7) n = 7;
    for (int i = 0; i < n; i++) { int gl = 0; uint32_t since = ms - (500 + i * 140); if (since < 220) { uint32_t h = (ms / 40 + i * 7) * 2654435761u; gl = (int)((h >> 24) % 5) - 2; }
      d.setCursor(22 + i * 12 + gl, 25 + (since < 220 ? (int)(((ms / 40 + i) * 2654435761u >> 28) % 3) - 1 : 0)); d.print(TXT[i]); } }
  if (ms > 2000) { int sx = (int)(((ms - 2000) / 7) % 170) - 30; d.fillRect(sx, 22, 9, 22, 2); }
  d.setTextSize(1);
  d.drawFastHLine(2, 2, 8, 1); d.drawFastVLine(2, 2, 8, 1); d.drawFastHLine(118, 2, 8, 1); d.drawFastVLine(125, 2, 8, 1);
  d.drawFastHLine(2, 61, 8, 1); d.drawFastVLine(2, 53, 8, 1); d.drawFastHLine(118, 61, 8, 1); d.drawFastVLine(125, 53, 8, 1);
  if (ms > 1500) for (int i = 0; i < 3; i++) { int r = ((ms / 180 + i) % 3 == 0) ? 2 : 1; d.fillCircle(58 + i * 6, 56, r, 1); }
}
static void drawBootText(float pct, uint32_t now) {
  d.setTextColor(1); d.setTextSize(2); d.setCursor(62, 2); d.print("ARNO");
  d.setTextSize(1); d.setCursor(62, 21); d.print("OS " OS_VER);
  d.setCursor(62, 32); d.print("Booting");
  int dots = (now / 350) % 4; for (int i = 0; i < dots; i++) d.print('.');
  char b[8]; int p = (int)(pct + 0.5f); if (p > 100) p = 100; snprintf(b, sizeof b, "%d%%", p);
  d.setTextSize(1); d.setCursor(62, 45); d.print(b);
  // bar: outline + smooth fractional fill with a moving shine
  d.drawRect(62, 56, 66, 8, 1);   // the loading bar lives on the right, so the boot picture can use the full height
  int w = (int)(62.0f * pct / 100.0f); if (w > 62) w = 62;
  d.fillRect(64, 58, w, 4, 1);
  if (w > 6) { int sx = 64 + (int)((now / 12) % (uint32_t)w); d.drawFastVLine(sx, 58, 4, 0); }
}

// ---------- toast: "Connected to WiFi / Bluetooth" + name ----------
static void drawToast(uint8_t kind, const char *name, uint32_t el, uint32_t now) {   // cyberpunk "link established" HUD (WiFi / Bluetooth / USB)
  d.setTextColor(1); d.setTextSize(1);
  d.drawLine(4, 0, 123, 0, 1); d.drawLine(123, 0, 127, 4, 1); d.drawLine(127, 4, 127, 59, 1); d.drawLine(127, 59, 123, 63, 1);
  d.drawLine(123, 63, 4, 63, 1); d.drawLine(4, 63, 0, 59, 1); d.drawLine(0, 59, 0, 4, 1); d.drawLine(0, 4, 4, 0, 1);
  const int cx = 24, cy = 33; float rot = el / 900.0f;
  for (int i = 0; i < 6; i++) { float a = rot + i * 1.0472f, b = a + 1.0472f; d.drawLine(cx + 21 * cosf(a), cy + 21 * sinf(a), cx + 21 * cosf(b), cy + 21 * sinf(b), 1); }
  int pr = 5 + (int)((el / 90) % 6); d.drawCircle(cx, cy, pr + 12 > 19 ? 19 : pr + 12, 1);
  if (kind == 0) {   // WiFi: three arcs light up one by one
    d.fillCircle(cx, cy + 12, 2, 1);
    for (int k = 0; k < 3; k++) if (el > 150u + k * 280u || (el > 100u + k * 280u && (el / 40) & 1)) arcP(cx, cy + 12, 7 + k * 7, 228, 312, 2);
  } else if (kind == 1) {   // Bluetooth rune
    d.drawLine(24, 18, 24, 48, 1); d.drawLine(25, 18, 25, 48, 1); d.drawLine(24, 18, 33, 27, 1); d.drawLine(33, 27, 16, 41, 1); d.drawLine(24, 48, 33, 39, 1); d.drawLine(33, 39, 16, 25, 1);
  } else {   // USB plug
    d.drawRect(16, 26, 16, 12, 1); d.drawFastVLine(24, 38, 10, 1); d.drawFastHLine(18, 22, 4, 1); d.drawFastHLine(26, 22, 4, 1); d.drawFastVLine(18, 22, 4, 1); d.drawFastVLine(29, 22, 4, 1);
  }
  d.fillRect(48, 4, 76, 9, 1); d.setTextColor(0); d.setCursor(50, 5);
  const char *h = kind == 0 ? "NET.LINK//OK" : kind == 1 ? "BT.LINK//OK" : "USB.LINK//OK"; printN(h, typedN(h, el, 35)); d.setTextColor(1);
  if (el > 350) { const char *lab = kind == 0 ? "WIFI ONLINE" : kind == 1 ? "BT PAIRED" : "USB LINKED"; d.setCursor(50, 18); printN(lab, typedN(lab, el - 350, 45)); }
  if (el > 800) { d.setCursor(50, 29); d.print('>'); if ((int)strlen(name) > 10) marquee(58, 29, 66, name, el); else { d.setCursor(58, 29); printN(name, typedN(name, el - 800, 50)); } }
  if (el > 1100) { int pct = (int)((el - 1100) / 12); if (pct > 100) pct = 100; d.drawRect(50, 41, 72, 7, 1); d.fillRect(52, 43, (int)(68 * pct / 100), 3, 1);
    char b[20]; if (pct < 100) snprintf(b, sizeof b, "SYNC %d%%", pct); else snprintf(b, sizeof b, "LINK STABLE"); d.setCursor(50, 52);
    if (pct >= 100 && ((now / 350) & 1)) { d.fillRect(48, 51, 70, 10, 1); d.setTextColor(0); d.setCursor(50, 52); d.print(b); d.setTextColor(1); } else d.print(b); }
  if (el < 500 || el % 1700 < 90) { uint32_t hs = (now / 30) * 2654435761u; for (int k = 0; k < 4; k++) { uint32_t h2 = hs * (k + 3) * 40503u; d.fillRect((h2 >> 8) % 100, (h2 >> 16) % 60, 10 + (h2 >> 4) % 40, 1 + h2 % 3, 2); } }
}

// ---------- timer completed ----------
static void drawTimerDone(uint32_t el, uint32_t now, const char *a = "Timer", const char *b = "Completed") {
  if ((now / 500) % 2) d.drawRect(0, 0, 128, 64, 1);
  d.setTextColor(1); d.setTextSize(2);
  int na = typedN(a, el, 70), nb = typedN(b, el > 350 ? el - 350 : 0, 70);
  for (int i = 0; i < na; i++) { d.setCursor((128 - (int)strlen(a) * 12) / 2 + i * 12, 5 + (int)(sinf(now / 190.0f + i * 0.8f) * 3)); d.write(a[i]); }
  for (int i = 0; i < nb; i++) { d.setCursor((128 - (int)strlen(b) * 12) / 2 + i * 12, 24 + (int)(sinf(now / 190.0f + i * 0.8f + 1.5f) * 3)); d.write(b[i]); }
  d.setTextSize(1);
  if (el > 1300) {
    d.setCursor(cx6("press right touch pad"), 45); d.print("press right touch pad");
    d.setCursor(cx6("to continue"), 54); d.print("to continue");
    if ((now / 400) % 2) d.fillTriangle(118, 52, 118, 60, 124, 56, 1);
  }
}

// ---------- 1702 easter egg (typed one by one) ----------
// returns true once the player is allowed to answer (left = continue, right = quit)
static bool drawEgg(uint32_t el, uint32_t now) {
  static const char *T[5] = {"You Did It", "You Find It DOB of", "ISH_TA", "\x18  Continue", "\x19  Quit"};
  uint32_t st[6]; st[0] = 0;
  for (int i = 0; i < 5; i++) st[i + 1] = st[i] + strlen(T[i]) * 75 + (i < 3 ? 1100 : 700);
  int stage = 0; while (stage < 4 && el >= st[stage + 1]) stage++;
  uint32_t le = el - st[stage]; d.setTextColor(1);
  for (int i = 0; i < 5; i++) star4(12 + i * 26, 6 + (i % 2) * 52, 3, now / 250.0f + i);
  if (stage < 3) {
    const char *s = T[stage]; int sz = (stage == 2) ? 2 : 1; int n = typedN(s, le, 75);
    if (stage == 2) { d.setTextSize(2); d.setCursor(cx6(s, 2), 24); printN(s, n); d.setTextSize(1); }
    else { d.setTextSize(1); int w = strlen(s); d.setCursor(cx6(s), 28); printN(s, n); if (n < w && (now / 150) % 2) d.print('_'); }
    (void)sz;
  } else {
    d.setTextSize(1); char tb[40];
    int n1 = (stage == 3) ? typedN(T[3], le, 75) : (int)strlen(T[3]);
    memcpy(tb, T[3], n1); tb[n1] = 0; wrapText(tb, 6, 18, 21, 1);
    if (stage >= 4) { int n2 = typedN(T[4], le, 75); memcpy(tb, T[4], n2); tb[n2] = 0; wrapText(tb, 6, 40, 21, 1); }
  }
  return stage >= 3;
}

// ---------- music ----------
static void drawMusic(int state, const char *app, const char *title, const char *artist, uint32_t now, bool phone, uint32_t elapsed = 0) {
  headerBar("NOW PLAYING");
  d.setTextColor(1); d.setTextSize(1);
  bool has = phone && state != 2 && title[0];
  bool play = has && state == 1;
  // turntable: big pinned vinyl that rotates while the song plays + tonearm that swings onto the record
  const int ax = 24, ay = 33;
  float a = play ? now / 230.0f : 0.5f;
  d.fillCircle(ax, ay, 20, 1); d.drawCircle(ax, ay, 17, 0); d.drawCircle(ax, ay, 13, 0);
  for (int j = 0; j < 2; j++) { float g = a + j * 3.1416f; for (int e = 0; e < 3; e++) { float h = g + e * 0.09f;
    d.drawLine(ax + (int)(10 * cosf(h)), ay + (int)(10 * sinf(h)), ax + (int)(19 * cosf(h)), ay + (int)(19 * sinf(h)), 0); } }
  d.fillCircle(ax, ay, 7, 0); d.drawCircle(ax, ay, 7, 1);
  d.fillCircle(ax + (int)(4.5f * cosf(a * 1.0f)), ay + (int)(4.5f * sinf(a * 1.0f)), 1, 1);   // label mark: shows the spin
  d.fillCircle(ax, ay, 1, 1); d.drawPixel(ax, ay, 0);                                         // centre pin
  d.fillCircle(46, 15, 3, 1); d.drawPixel(46, 15, 0);                                         // tonearm pivot pin
  if (play) { d.drawLine(46, 15, 39, 20, 1); d.drawLine(39, 20, 36, 23, 0); d.fillCircle(36, 23, 1, 0); }
  else { d.drawLine(46, 15, 45, 27, 1); d.fillCircle(45, 27, 1, 1); }
  if (has) {
    marquee(55, 13, 71, title, now);
    marquee(55, 24, 71, artist[0] ? artist : "Unknown artist", now);
    char ap[7]; strlcpy(ap, app[0] ? app : "Phone", sizeof ap);
    int w = (int)strlen(ap) * 6 + 4;
    d.fillRect(55, 35, w, 9, 1); d.setTextColor(0); d.setCursor(57, 36); d.print(ap); d.setTextColor(1);
    uint32_t sec = elapsed / 1000; char tb[10]; snprintf(tb, sizeof tb, "%u:%02u", (unsigned)(sec / 60), (unsigned)(sec % 60));
    d.setCursor(126 - (int)strlen(tb) * 6, 36); d.print(tb);
    d.drawRect(50, 47, 76, 5, 1);
    int fill = (int)((sec % 180) * 65 / 180); d.fillRect(57, 49, fill, 1, 1);
    if (play) { int p = 57 + (int)((now / 40) % 65); d.drawPixel(p, 49, 1); d.drawPixel(p, 50, 1); }
    d.fillCircle(57 + fill, 49, 2, 1);
  } else {
    d.setCursor(55, 18); d.print(phone ? "No song" : "Phone not");
    d.setCursor(55, 30); d.print(phone ? "Play one on" : "connected");
    if (phone) { d.setCursor(55, 40); d.print("your phone"); }
  }
  d.drawFastHLine(0, 54, 128, 1);
  d.setCursor(2, 56); d.print("\x19 exit");
  d.setCursor(64, 56); d.print("\x18");
  if (play) { d.fillRect(75, 56, 3, 7, 1); d.fillRect(80, 56, 3, 7, 1); }
  else if (has) d.fillTriangle(75, 56, 75, 62, 82, 59, 1);
  d.setCursor(94, 56); d.print("pause");
}

// ---------- live location ----------
static void drawLocation(bool ok, bool wifi, bool busy, const char *city, const char *region, const char *country, float lat, float lon, uint32_t now) {
  headerBar("LIVE LOCATION");
  d.setTextColor(1); d.setTextSize(1);
  if (!ok) {
    d.setCursor(cx6(wifi ? "Locating..." : "Needs WiFi"), 26); d.print(wifi ? "Locating" : "Needs WiFi");
    if (wifi) { int n = (now / 300) % 4; for (int i = 0; i < n; i++) d.print('.'); }
    return;
  }
  d.setTextSize(city[0] && strlen(city) <= 10 ? 2 : 1); d.setCursor(2, 13); d.print(city); d.setTextSize(1);
  d.setCursor(2, 31); d.print(region); d.setCursor(2, 40); d.print(country);
  char b[28]; snprintf(b, sizeof b, "%.3f, %.3f", lat, lon); d.setCursor(2, 54); d.print(b);
  int px = 112, py = 36; d.drawCircle(px, py, 8 + (int)((now / 150) % 5), 1); d.fillCircle(px, py, 3, 1);
  (void)busy;
}

// ---------- sleep screens ----------
static void closedEyes(int ox, int oy) { arcP(38 + ox, 6 + oy, 9, 25, 155, 2); arcP(90 + ox, 6 + oy, 9, 25, 155, 2); }

// sleep screen: big closed eyes "- -", 12h time, date, By- Arnod at the bottom
static void drawSleepClock(bool ok, int h24, int mn, const char *dateStr, uint32_t now) {
  int ox = (int)((now / 30000) % 5) - 2, oy = (int)((now / 45000) % 3) - 1;   // slow drift = no burn-in
  d.setTextColor(1);
  d.fillRect(14 + ox, 3 + oy, 40, 7, 1); d.fillRect(74 + ox, 3 + oy, 40, 7, 1);
  if (ok) {
    int h = cfg24h ? h24 : (h24 % 12 == 0 ? 12 : h24 % 12);
    char b[8]; snprintf(b, sizeof b, cfg24h ? "%02d:%02d" : "%d:%02d", h, mn);
    int w = strlen(b) * 18; int x = (128 - w - (cfg24h ? 0 : 14)) / 2 + ox;
    d.setTextSize(3); d.setCursor(x, 15 + oy); d.print(b);
    d.setTextSize(1); if (!cfg24h) { d.setCursor(x + w + 2, 31 + oy); d.print(h24 >= 12 ? "PM" : "AM"); }
    d.setCursor(cx6(dateStr) + ox, 42 + oy); d.print(dateStr);
  } else { d.setTextSize(3); d.setCursor(19 + ox, 15 + oy); d.print("--:--"); d.setTextSize(1); }
  d.setCursor(cx6("By- Arnod") + ox, 54 + oy); d.print("By- Arnod");
}

// auto sleep (5 min idle): animated sleepy face + wake text
static void drawSleepyFace(uint32_t now) {
  d.setTextColor(1);
  int br = (int)(sinf(now / 700.0f) * 2);
  arcP(40, 16, 10, 25, 155, 2); arcP(88, 16, 10, 25, 155, 2);
  ellA(64, 33 + br / 2, 4, 3 + (br > 0 ? 1 : 0));
  for (int i = 0; i < 3; i++) { int ph = (int)((now / 40 + i * 45) % 135); int x = 96 + ph / 6, y = 24 - ph / 6; if (y > 0) { d.setCursor(x, y); d.print(i == 1 ? 'Z' : 'z'); } }
  d.setCursor(cx6("Tap any pad"), 46); d.print("Tap any pad");
  d.setCursor(cx6("to wake up"), 55); d.print("to wake up");
}

// ---------- event / birthday greeting ----------
static void drawEvent(const char *title, const char *msg, uint32_t el, uint32_t now) {
  d.fillRect(0, 0, 128, 10, 1); d.setTextColor(0); d.setCursor(2, 1); d.print("TODAY "); d.print(title); d.setTextColor(1);
  int n = typedN(msg, el, 35); d.setCursor(0, 13);
  int line = 0, col = 0; d.setCursor(0, 13);
  for (int i = 0; i < n && line < 5; i++) { char ch = msg[i]; if (ch < 32 || ch > 126) ch = '?'; d.write(ch); if (++col >= 21) { col = 0; line++; d.setCursor(0, 13 + line * 9); } }
  for (int i = 0; i < 6; i++) { int ph = (int)((now / 25 + i * 29) % 64); d.drawPixel((i * 53 + 11) % 127, ph, 1); }
}

// ---------- manual (single pad), 2 pages that flip every 3.5 s ----------
static void drawManual(uint32_t el) {
  static const char *L[10] = {"1 tap: next face", "2 tap: weather/3day", "3 tap: time", "4 tap: this manual", "5 tap: music mode",
                              "6 coin, 7 find phone", "hold 1s: sys info", "hold 3s: games", "hold 5s: web setup", "music: 2tap=pause"};
  int pg = (el / 3500) % 2;
  headerBar(pg ? "MANUAL 2/2" : "MANUAL 1/2");
  int from = pg ? 5 : 0, n = pg ? 5 : 5;
  for (int i = 0; i < n; i++) { d.setCursor(0, 13 + i * 10); d.print(L[from + i]); }
}

// ---------- Buddy AI chat:  "<user>- question"  /  "Buddy AI- answer" ----------
static void drawChat(const char *user, const char *q, const char *a, int state, uint32_t el, uint32_t now) {
  d.setTextColor(0); d.fillRect(0, 0, 128, 9, 1); d.setCursor(2, 1);
  char hb[24]; snprintf(hb, sizeof hb, "%.14s-", user); d.print(hb); d.setTextColor(1);
  int line = 0, col = 0; d.setCursor(0, 11);
  for (int i = 0; q[i] && line < 2; i++) { char ch = q[i]; if (ch < 32 || ch > 126) ch = '?'; d.write(ch); if (++col >= 21) { col = 0; line++; d.setCursor(0, 11 + line * 8); } }
  d.fillRect(0, 28, 128, 9, 1); d.setTextColor(0); d.setCursor(2, 29); d.print("Buddy AI-"); d.setTextColor(1);
  if (state == 1) { d.setCursor(0, 40); d.print("thinking"); int n = (now / 300) % 4; for (int i = 0; i < n; i++) d.print('.'); return; }
  int cap = 63, len = strlen(a), pages = (len + cap - 1) / cap; if (pages < 1) pages = 1;
  int pg = (el / 3500) % pages; line = 0; col = 0; d.setCursor(0, 40);
  for (int i = pg * cap; a[i] && i < (pg + 1) * cap; i++) { char ch = a[i]; if (ch < 32 || ch > 126) ch = '?'; d.write(ch); if (++col >= 21) { col = 0; line++; d.setCursor(0, 40 + line * 8); } }
  if (pages > 1) { char b[8]; snprintf(b, sizeof b, "%d/%d", pg + 1, pages); d.setTextColor(0); d.setCursor(104, 29); d.print(b); d.setTextColor(1); }
}

// ---------- flip a coin ----------
// st: 0 ready, 1 spinning, 2 result (res 0 = HEADS, 1 = TAILS)
static void drawCoin(int st, int res, uint32_t el, uint32_t now) {
  d.setTextColor(1); d.setTextSize(1);
  int cx = 30, cy = 28;
  if (st == 1) {   // spinning: width follows |cos|, coin hops up
    float ph = el / 1000.0f * 14.0f; int rx = 3 + (int)(fabsf(cosf(ph)) * 19);
    int hop = (int)(sinf((el > 1400 ? 1400 : el) / 1400.0f * 3.1416f) * 14); int y = cy - hop;
    for (int dx = -1; dx <= 1; dx++) d.drawFastVLine(cx + dx, y - 20, 41, 0);
    for (int a = 0; a < 360; a += 6) { int x = cx + (int)(cosf(rad(a)) * rx), yy = y + (int)(sinf(rad(a)) * 20); d.drawPixel(x, yy, 1); d.drawPixel(x, yy + 1, 1); }
    d.fillRect(cx - rx + 2, y - 2, max(1, 2 * rx - 4), 4, (el / 70) % 2);
  } else {
    d.drawCircle(cx, cy, 21, 1); d.drawCircle(cx, cy, 20, 1); d.drawCircle(cx, cy, 16, 1);
    if (st == 0) { d.setTextSize(3); d.setCursor(cx - 8, cy - 11); d.print("?"); d.setTextSize(1); }
    else if (res == 0) { d.fillCircle(cx, cy - 4, 6, 1); d.fillTriangle(cx - 11, cy + 13, cx + 11, cy + 13, cx, cy + 3, 1); d.fillRect(cx - 3, cy + 1, 7, 4, 1); }
    else { d.setTextSize(3); d.setCursor(cx - 8, cy - 11); d.print("T"); d.setTextSize(1); }
  }
  if (st == 2) {
    d.setCursor(62, 12); d.print("It is");
    d.setTextSize(2); d.setCursor(62, 26); d.print(res ? "TAILS" : "HEADS"); d.setTextSize(1);
  } else {
    d.setCursor(62, 14); d.print("HEADS");
    d.setCursor(62, 25); d.print("or");
    d.setCursor(62, 36); d.print(st == 1 ? "TAILS..." : "TAILS?");
  }
  d.drawFastHLine(0, 53, 128, 1);
  d.setCursor(cx6("\x18 flip   \x19 quit"), 56); d.print("\x18 flip   \x19 quit");
}

// ---------- OTA update screen ----------
// st: 0 waiting for the phone, 1 receiving, 2 done, 3 failed
static void drawOta(int st, int pct, uint32_t now) {
  headerBar("OTA UPDATES");
  d.setTextColor(1); d.setTextSize(1);
  // spinner: 10 dots with a fading tail
  int cx = 20, cy = 29;
  for (int i = 0; i < 10; i++) {
    float a = rad(i * 36.0f - 90.0f); int x = cx + (int)(cosf(a) * 13), y = cy + (int)(sinf(a) * 13);
    int lead = (int)((now / 90) % 10); int age = (lead - i + 10) % 10;
    if (st == 2) d.fillCircle(x, y, 2, 1); else if (age == 0) d.fillCircle(x, y, 2, 1); else if (age < 4) d.fillCircle(x, y, 1, 1); else d.drawPixel(x, y, 1);
  }
  d.drawCircle(cx, cy, 5, 1); d.fillCircle(cx, cy, (now / 200) % 2 ? 2 : 3, 1);
  // flowing chevrons
  if (st < 2) for (int i = 0; i < 3; i++) { int x = 42 + ((int)(now / 60) + i * 4) % 12; d.drawLine(x, 24, x + 3, 27, 1); d.drawLine(x + 3, 27, x, 30, 1); }
  if (st == 0) {
    d.setCursor(58, 14); d.print("Join WiFi:"); d.setCursor(58, 24); d.print("OTA-UPDATE");
    d.setCursor(58, 34); d.print("Pass:"); d.setCursor(58, 43); d.print("OTA1234");
  } else if (st == 1) {
    d.setCursor(58, 16); d.print("Receiving"); d.setCursor(58, 26); d.print("firmware...");
    char b[8]; snprintf(b, sizeof b, "%d%%", pct); d.setTextSize(2); d.setCursor(58, 36); d.print(b); d.setTextSize(1);
  } else if (st == 2) {
    d.setTextSize(2); d.setCursor(48, 20); d.print("DONE!"); d.setTextSize(1); d.setCursor(48, 40); d.print("Restarting...");
  } else {
    d.setTextSize(2); d.setCursor(44, 18); d.print("FAILED"); d.setTextSize(1); d.setCursor(44, 40); d.print("Restarting...");
  }
  // progress bar with moving stripes
  d.drawRect(2, 53, 124, 9, 1);
  int w = (st == 2) ? 120 : (pct * 120) / 100;
  if (w > 0) { d.fillRect(4, 55, w, 5, 1); for (int x = 4 + (int)((now / 40) % 6); x < 4 + w; x += 6) d.drawLine(x, 55, x + 2, 59, 0); }
}

// ---------- 3-day forecast ----------
static void wxIconL(int code, int cx, int cy) {   // ~24 x 18 px weather icon centred on cx,cy
  if (code <= 1) {
    d.fillCircle(cx, cy, 5, 1);
    for (int k = 0; k < 8; k++) { float a = k * 0.7854f; d.drawLine(cx + (int)(8 * cosf(a)), cy + (int)(8 * sinf(a)), cx + (int)(10 * cosf(a)), cy + (int)(10 * sinf(a)), 1); }
    return;
  }
  if (code == 2) { d.fillCircle(cx + 5, cy - 5, 4, 1); for (int k = 0; k < 8; k++) { float a = k * 0.7854f; d.drawPixel(cx + 5 + (int)(7 * cosf(a)), cy - 5 + (int)(7 * sinf(a)), 1); } }
  int y = cy - 1;
  d.fillCircle(cx - 6, y + 2, 4, 1); d.fillCircle(cx, y - 2, 6, 1); d.fillCircle(cx + 7, y + 2, 4, 1); d.fillRect(cx - 6, y + 2, 14, 5, 1);
  if (code == 2) { d.drawFastHLine(cx - 9, y + 7, 20, 0); }
  if ((code >= 51 && code <= 67) || (code >= 80 && code <= 82)) for (int i = 0; i < 4; i++) d.drawLine(cx - 7 + i * 5, y + 9, cx - 9 + i * 5, y + 13, 1);
  if ((code >= 71 && code <= 77) || code == 85 || code == 86) for (int i = 0; i < 4; i++) { d.drawPixel(cx - 7 + i * 5, y + 10, 1); d.drawPixel(cx - 8 + i * 5, y + 12, 1); }
  if (code >= 95) { d.drawLine(cx + 1, y + 7, cx - 2, y + 12, 1); d.drawLine(cx - 2, y + 12, cx + 2, y + 12, 1); d.drawLine(cx + 2, y + 12, cx - 1, y + 17, 1); }
  if (code == 45 || code == 48) for (int i = 0; i < 3; i++) d.drawFastHLine(cx - 10, y + 9 + i * 3, 21, 1);
}
static void tempLine(int cx, int y, int v, bool up) {   // arrow + number, centred
  char b[6]; snprintf(b, sizeof b, "%d", v); int w = 7 + (int)strlen(b) * 6; int x = cx - w / 2;
  if (up) d.fillTriangle(x, y + 5, x + 4, y + 5, x + 2, y + 1, 1); else d.fillTriangle(x, y + 1, x + 4, y + 1, x + 2, y + 5, 1);
  d.setCursor(x + 7, y); d.print(b);
}
static void drawForecastScr(const int *code, const float *hi, const float *lo, char day[3][4], const char *city, bool online, uint32_t now) {
  d.fillRect(0, 0, 128, 9, 1); d.setTextColor(0); d.setTextSize(1); d.setCursor(2, 1); d.print("FORECAST");
  int cl = (int)strlen(city); if (cl > 12) cl = 12; if (cl) { char cb[14]; strlcpy(cb, city, cl + 1); d.setCursor(126 - cl * 6, 1); d.print(cb); }
  d.setTextColor(1);
  for (int i = 0; i < 3; i++) {
    int x0 = (i * 128) / 3, x1 = ((i + 1) * 128) / 3, cx = (x0 + x1) / 2;
    if (i) for (int y = 12; y < 62; y += 2) d.drawPixel(x0, y, 1);   // dotted divider
    char nm[8]; if (i == 0) strlcpy(nm, "TODAY", sizeof nm); else { strlcpy(nm, day[i], sizeof nm); for (char *p = nm; *p; p++) { if (*p >= 'a' && *p <= 'z') *p -= 32; } }
    d.setCursor(cx - (int)strlen(nm) * 3, 12); d.print(nm);
    wxIconL(code[i], cx, 28 + ((now / 700 + i) % 2 ? 0 : 1));   // gentle bobbing
    tempLine(cx, 46, (int)roundf(hi[i]), true);
    tempLine(cx, 55, (int)roundf(lo[i]), false);
  }
  if (!online) { d.fillRect(100, 0, 28, 9, 1); d.setTextColor(0); d.setCursor(102, 1); d.print("old"); d.setTextColor(1); }
}

// =====================================================================================
//  GAME MENU + 13 MINI GAMES   (hold the pad 3 s -> menu: 2 taps next, 1 tap select, 3 taps quit)
//  In every game: 3 taps = quit to the menu.  Everything is tuned to be easy.
// =====================================================================================
void enterMenu();   // defined in the sketch
#define NG 37
static const char* const GAME_NAMES[NG + 2] = {"Dino", "Flip The Coin", "Flappy Bird", "Geometry Dash", "Jetpack Joyride", "Canabalt", "Subway Surfers", "Helicopter", "Space Invaders", "Tiny Wings", "Ski Safari", "Missile Command", "Laser Dodge", "Pac-Man", "Knife Hit", "Undertale Mini", "Snake", "Whack-a-Mole", "Stack Tower", "Fruit Catch", "Brick Breaker", "Ping Pong", "Doodle Hop", "Road Hopper", "Moon Lander", "Pong Pro", "Snake Pro", "Road Racer 3D", "GTA - NEW YORK", "Soul Fight", "Tunnel Rush 3D", "Maze 3D", "Sky Fighter 3D", "Tetris", "Simon Says", "Cannon Puzzle", "Neon Runner", "Tank Battle", "Bunker Raid"};
static const char* const GM_HOW[NG][3] = {
  {"Tap = flap up", "Fly through gaps", "Avoid the pipes"},
  {"Tap = jump", "Hold = rejump", "Hop the spikes"},
  {"Hold = fly up", "Release = drop", "Dodge the zaps"},
  {"Tap = leap", "Cross the roofs", "Gets faster"},
  {"Tap = jump", "Hold = slide", "Dodge obstacles"},
  {"Hold = climb", "Release = fall", "Stay in the cave"},
  {"Ship moves alone", "Tap = fire", "Stop the invaders"},
  {"Hold = dive hills", "Release=takeoff", "Go far in 45 sec"},
  {"Tap = jump rocks", "Hold in air =", "backflip for pts"},
  {"Aim sweeps by", "Tap = shoot", "Save the 4 cities"},
  {"Tap = switch rail", "Hold = shield", "Dodge the beams"},
  {"Runs by itself", "Tap = turn at", "the next junction"},
  {"Tap = throw knife", "Hit the log, not", "the other knives"},
  {"Tap = turn around", "Hold = slow down", "Dodge the bullets"},
  {"Tap = turn right", "Hold = turn left", "Eat, dont bite"},
  {"Cursor hops by", "Tap = whack mole", "5 misses = over"},
  {"Block slides", "Tap = drop it", "Stack it high"},
  {"Tap = turn around", "Hold = stop", "Catch the fruit"},
  {"Tap = turn around", "Hold = stop", "Break all bricks"},
  {"Hold = paddle up", "Release = down", "Beat the robot"},
  {"Auto bounce up", "Tap = turn around", "Hold = stop"},
  {"Tap = hop ahead", "Wait for a gap", "Cross 4 roads"},
  {"Hold = engine on", "Release = fall", "Land on the pad"},
  {"\x18 = paddle up", "\x19 = paddle down", "OK = smash hit"},
  {"\x18 = turn left", "\x19 = turn right", "OK = speed up"},
  {"\x18 = steer left", "\x19 = steer right", "OK = turbo"},
  {"\x18\x19 turn, OK = go", "tap=shoot 2x=char", "30 NYC missions"},
  {"\x18\x19 = move, OK = jump", "OK = choose in menus", "ACT x3 then MERCY"},
  {"\x18 = lane left", "\x19 = lane right", "Dodge the blocks"},
  {"\x18\x19 = turn", "hold OK = walk", "Find the exit"},
  {"\x18\x19 = aim", "OK = fire", "Stop the ships"},
  {"\x18\x19 = move", "tap OK = rotate", "hold OK = drop"},
  {"Watch the pattern", "\x18 \x19 OK = repeat", "How long can you go"},
  {"\x18\x19 = angle", "hold OK = power", "release = fire"},
  {"OK = jump (hold=high)", "\x19 = duck", "S T 2 = power-ups"},
  {"\x18\x19 = turn", "hold OK = drive", "tap OK = fire"},
  {"\x18\x19 = turn", "hold OK = walk+fire", "clear every wave"}};
// 8x8 menu icons (menu order: 0 dino, 1 coin, then the 13 games)
static const uint8_t GM_ICON[NG + 3][8] = {
  {0x1E, 0x17, 0x1F, 0x1C, 0xDC, 0xFC, 0x7C, 0x2C}, {0x3C, 0x42, 0x99, 0xBD, 0xBD, 0x99, 0x42, 0x3C},
  {0x3C, 0x7A, 0xFF, 0xE7, 0xFE, 0x7E, 0x3C, 0x00}, {0xFF, 0x81, 0xA5, 0x81, 0xBD, 0x81, 0xFF, 0x00},
  {0x18, 0x3C, 0x3C, 0x3C, 0x7E, 0x7E, 0x24, 0x42}, {0x00, 0x0E, 0x0E, 0x00, 0x7E, 0x7E, 0x7E, 0xFF},
  {0x3C, 0x24, 0x3C, 0x18, 0x7E, 0x18, 0x24, 0x66}, {0x08, 0xFF, 0x08, 0x3C, 0x7E, 0x7E, 0x3C, 0x00},
  {0x18, 0x3C, 0x7E, 0xDB, 0xFF, 0x24, 0x5A, 0x81}, {0x00, 0x00, 0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0xFF},
  {0x10, 0x38, 0x10, 0x28, 0x10, 0xFE, 0x7C, 0x00}, {0x10, 0x10, 0x28, 0x54, 0x82, 0x28, 0x28, 0xFE},
  {0x00, 0xFF, 0x00, 0x00, 0x3C, 0x00, 0xFF, 0x00}, {0x3C, 0x7E, 0xF8, 0xF0, 0xF8, 0x7E, 0x3C, 0x00},
  {0x18, 0x18, 0x3C, 0x42, 0x5A, 0x5A, 0x42, 0x3C},
  {0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00}, {0x3C, 0x40, 0x40, 0x3C, 0x02, 0x02, 0x7C, 0x00}, {0x00, 0x3C, 0x7E, 0xDB, 0xFF, 0x7E, 0x3C, 0x00}, {0x00, 0x3C, 0x00, 0x7E, 0x00, 0xFF, 0x00, 0xFF}, {0x08, 0x10, 0x3C, 0x7E, 0x7E, 0x7E, 0x3C, 0x00},
  {0xEE, 0xEE, 0x00, 0x00, 0x08, 0x00, 0x00, 0x7E}, {0x00, 0x81, 0x81, 0x91, 0x81, 0x81, 0x00, 0x00}, {0x3C, 0x5A, 0x7E, 0x24, 0x00, 0x00, 0xFF, 0x00},
  {0x00, 0x00, 0x3C, 0x7E, 0xFF, 0xFF, 0x66, 0x00}, {0x18, 0x3C, 0x3C, 0x7E, 0x24, 0x42, 0x00, 0xFF}, {0x00, 0x80, 0x80, 0x8C, 0x8C, 0x80, 0x80, 0x00}, {0x00, 0x7C, 0x04, 0x7C, 0x40, 0x7C, 0x00, 0x00}, {0x18, 0x18, 0x24, 0x24, 0x42, 0x42, 0x81, 0xFF},
  {0x00, 0x7E, 0x42, 0x5A, 0x5A, 0x42, 0x7E, 0x00}, {0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00}, {0xFF, 0x81, 0xBD, 0xA5, 0xA5, 0xBD, 0x81, 0xFF}, {0xFE, 0x82, 0xBA, 0xAA, 0xA2, 0xBE, 0x80, 0xFE}, {0x18, 0x18, 0x3C, 0x7E, 0xFF, 0xE7, 0xC3, 0x81}, {0x00, 0x3C, 0x3C, 0x18, 0x1E, 0x1E, 0x00, 0x00}, {0x00, 0xDB, 0xDB, 0x00, 0x00, 0xDB, 0xDB, 0x00}, {0x00, 0x30, 0x58, 0xFC, 0xFE, 0x0F, 0x06, 0x00}, {0x1C, 0x1C, 0x08, 0x3E, 0x08, 0x14, 0x22, 0x22}, {0x00, 0x08, 0x08, 0x3E, 0x7F, 0x7F, 0x55, 0x00},
  {0x08, 0x0C, 0xFE, 0x0C, 0x30, 0x7F, 0x30, 0x10},
  {0x18, 0x3C, 0x18, 0x7E, 0xFF, 0x24, 0x24, 0x42}};
static void gmIcon(int x, int y, int idx, int sc, uint16_t col) {
  for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (GM_ICON[idx][r] & (0x80 >> c)) { if (sc == 1) d.drawPixel(x + c, y + r, col); else d.fillRect(x + c * sc, y + r * sc, sc, sc, col); }
}
static uint8_t menuSel = 0, gmId = 0, gmSt = 0;   // gmSt: 0 how-to screen, 1 playing, 2 game over
static uint32_t gmLast = 0, gmDeadAt = 0, gmScore = 0, gmHi[NG] = {0};
static bool gmDirty = false, gTap = false, gHeld = false, gPrevHeld = false, gSlide = false;
static uint32_t gPressAt = 0, lastShot = 0, lastBomb = 0;
static float gy = 0, gvy = 0, gT = 0, gT2 = 0, gAng = 0, gBuf = 0;
static float gox[6], goy[6], gwd[6]; static uint8_t goh[6];
static uint8_t cTop[64], cBot[64]; static int ccen = 34;
static uint8_t inv[4]; static float invX = 8, invY = 12, invDir = 1, bx[3], by[3], bmx[2], bmy[2], shipX = 60, shipDir = 1; static uint8_t wave = 0;
// tiny wings / ski / missile / laser / pac / knife state
static float twWx = 0, twV = 1.6f, twPrev = 0; static bool twAir = false; static uint32_t twB = 0;
static float mga[6], msp[2], msTx[2], msTy[2], mxCross = 64, myCross = 28; static uint8_t cities = 0x0F; static float boomX[6], boomY[6], boomT[6];
static const int CITY_X[4] = {14, 40, 88, 114};
static uint8_t lzPhase = 0, gRail = 1; static uint32_t lzAt = 0; static uint8_t lzRail = 0; static float shE = 100;
static const char* const MAZE[7] = {"################", "#......##......#", "#.####.##.####.#", "#..............#", "#.####.##.####.#", "#......##......#", "################"};
static const int8_t PDX[4] = {1, 0, -1, 0}, PDY[4] = {0, 1, 0, -1};
static uint16_t pdots[7]; static int pc, pr, pdir, gc, gr, gdr, pLives, pLevel; static float pprog, gprog; static bool pTap; static uint32_t pTapAt;
static float kLog = 0, kSpd = 0.02f, kA[16], kY = 60, kBounce = 0; static int kN = 0, kNeed = 5, kLv = 1; static bool kFly = false;

// soul dodge / snake / whack-a-mole / stack tower / fruit catch state
static float soulX = 64, soulDir = 1; static int soulHp = 5; static uint32_t soulInv = 0, soulSpawn = 0;
static uint8_t snx[130], sny[130], fdX, fdY; static int snLen, snDir; static uint32_t snAt; static bool snHoldDone;
static int wmUp = -1, wmCur = 0, wmLives = 5, wmHitHole = -1; static uint32_t wmUpAt = 0, wmNext = 0, wmCurAt = 0, wmHitAt = 0;
static int16_t tkX[160], tkW[160]; static int tkN; static float tkPos, tkDir, pcX, pcY, pcW; static bool pcOn;
static float fcX = 64, fcDir = 1; static int fcLives = 5; static uint32_t fcSpawn = 0;
// brick breaker / ping pong / doodle hop / road hopper / moon lander state
static float bkX, bkY, bkVx, bkVy, bkP = 64, bkD = 1; static uint16_t bkRow[4]; static int bkLv; static uint32_t bkGo = 0;
static float pgY = 32, pgAI = 32, pgBx = 64, pgBy = 32, pgVx, pgVy; static int pgLv; static uint32_t pgGo = 0;
static float dhX = 64, dhD = 1, dhUp = 0;
static int rhRow, rhLv; static float rhX[8], rhS[4]; static uint32_t rhInv = 0;
static float mlX = 64, mlD = 1, mlPad = 64;
static uint8_t gKeys = 0, gKeysPrev = 0; static float rcX = 0, rcPos = 0, rcCurve = 0; static bool pgSmash = false;
static void gmDie(uint32_t now) { if (gmSt != 1) return; gmSt = 2; gmDeadAt = now; if (gmScore > gmHi[gmId]) { gmHi[gmId] = gmScore; gmDirty = true; } }
static float farX() { float m = gox[0]; for (int i = 1; i < 6; i++) if (gox[i] > m) m = gox[i]; return m; }
static float terr(float x) { return 42 + 8 * sinf(x * 0.045f) + 3 * sinf(x * 0.11f + 1.0f); }
static bool mz(int c, int r) { return c >= 0 && c < 16 && r >= 0 && r < 7 && MAZE[r][c] != '#'; }
static void pacFill() { for (int r = 0; r < 7; r++) { pdots[r] = 0; for (int c = 0; c < 16; c++) if (MAZE[r][c] != '#') pdots[r] |= (1 << c); } pdots[3] &= ~(1 << 1); }
static void pacPlace() { pc = 1; pr = 3; pdir = 0; pprog = 0; gc = 14; gr = 5; gdr = 2; gprog = 0; pTap = false; }
static void kNew() { kN = 0; kNeed = 3 + kLv; if (kNeed > 8) kNeed = 8; kSpd = 0.015f + kLv * 0.002f; if (kSpd > 0.04f) kSpd = 0.04f; if (kLv & 1) kSpd = -kSpd; kFly = false; kY = 60; }
static void snFood() { for (int t = 0; t < 60; t++) { int x = random(0, 32), y = random(0, 13); bool ok = true; for (int i = 0; i < snLen; i++) if (snx[i] == x && sny[i] == y) ok = false; if (ok) { fdX = x; fdY = y; return; } } fdX = 0; fdY = 0; }
static bool flRdy = false; static void cityBegin(uint32_t now); static void soulBegin(uint32_t now); static void tnBegin(uint32_t now); static void mqBegin(uint32_t now); static void skBegin(uint32_t now); static void ttBegin(uint32_t now); static void smBegin(uint32_t now); static void cnBegin(); static void rnBegin(); static void tbBegin(uint32_t now);
static void brBegin(uint32_t now);
static void gmBegin(uint32_t now) {
  gmSt = 1; gmLast = now; gmScore = 0; gT = 0; gT2 = 0; gAng = 0; gTap = false; gvy = 0; gPrevHeld = gHeld; gPressAt = now; gSlide = false; gBuf = 0;
  for (int i = 0; i < 6; i++) { gox[i] = -100; goy[i] = 0; gwd[i] = 0; goh[i] = 0; }
  switch (gmId) {
    case 0: flRdy = false; gy = 30; for (int i = 0; i < 3; i++) { gox[i] = 150 + i * 62; goy[i] = 28 + random(0, 13); goh[i] = 0; } break;
    case 1: gy = 56; for (int i = 0; i < 4; i++) { gox[i] = 160 + i * 100; goh[i] = random(0, 4) == 0 ? 16 : 8; } break;
    case 2: gy = 34; for (int i = 0; i < 3; i++) { gox[i] = 160 + i * 90; goy[i] = 22 + random(0, 22); goh[i] = 10 + random(0, 9); } break;
    case 3: gy = 40; gox[0] = 0; gwd[0] = 170; for (int i = 1; i < 4; i++) { gox[i] = gox[i - 1] + gwd[i - 1] + 14 + random(0, 8); gwd[i] = 55 + random(0, 40); } break;
    case 4: gy = 56; for (int i = 0; i < 3; i++) { gox[i] = 170 + i * 105; goh[i] = random(0, 2); } break;
    case 5: gy = 34; ccen = 34; for (int c = 0; c < 64; c++) { cTop[c] = 15; cBot[c] = 53; } break;
    case 6: shipX = 60; shipDir = 1; for (int r = 0; r < 4; r++) inv[r] = r < 3 ? 0xFF : 0; invX = 8; invY = 12; invDir = 1; wave = 0;
      for (int b = 0; b < 3; b++) by[b] = -10; for (int b = 0; b < 2; b++) bmy[b] = -10; lastShot = lastBomb = now; break;
    case 7: twWx = 0; twV = 1.8f; twAir = false; twB = 0; twPrev = 0; gy = terr(30) - 4; break;
    case 8: gy = 52; twB = 0; for (int i = 0; i < 3; i++) { gox[i] = 170 + i * 105; goh[i] = 5 + random(0, 4); gwd[i] = 7; } break;
    case 9: cities = 0x0F; msp[0] = msp[1] = -1; for (int i = 0; i < 6; i++) { goh[i] = 0; boomT[i] = -1; } lastBomb = now + 800; break;
    case 10: gRail = 1; gy = 46; shE = 100; lzPhase = 0; lzAt = now + 1500; break;
    case 11: pacFill(); pacPlace(); pLives = 3; pLevel = 1; break;
    case 12: kLv = 1; kLog = 0; kNew(); break;
    case 13: soulX = 64; soulDir = 1; soulHp = 5; soulInv = 0; soulSpawn = now + 900; break;
    case 14: snLen = 4; for (int i = 0; i < 4; i++) { snx[i] = 16 - i; sny[i] = 6; } snDir = 0; snAt = now + 700; snHoldDone = false; snFood(); break;
    case 15: wmUp = -1; wmCur = 0; wmLives = 5; wmCurAt = now; wmNext = now + 700; wmHitHole = -1; break;
    case 16: tkN = 1; tkX[0] = 44; tkW[0] = 40; tkPos = 8; tkDir = 1; pcOn = false; break;
    case 17: fcX = 64; fcDir = 1; fcLives = 5; fcSpawn = now + 800; for (int i = 0; i < 6; i++) goh[i] = 0; break;
    case 18: bkP = 64; bkD = 1; bkLv = 5; for (int r = 0; r < 4; r++) bkRow[r] = 0x3FF; bkX = 64; bkY = 53; bkVx = 0; bkVy = 0; bkGo = now + 900; break;
    case 19: pgY = 32; pgAI = 32; pgBx = 64; pgBy = 32; pgVx = 0; pgVy = 0; pgLv = 3; pgGo = now + 900; break;
    case 20: dhX = 64; dhD = 1; dhUp = 0; gy = 50; gvy = -5.4f; for (int i = 0; i < 6; i++) { gox[i] = i ? 2 + random(0, 100) : 52; goy[i] = 58 - i * 17; gwd[i] = 24; } break;
    case 21: rhRow = 0; rhLv = 3; rhInv = 0; for (int l = 0; l < 4; l++) { rhS[l] = ((l & 1) ? -1 : 1) * (0.5f + l * 0.1f); rhX[2 * l] = random(0, 60); rhX[2 * l + 1] = 70 + random(0, 50); } break;
    case 22: gy = 16; gvy = 0; mlX = 20 + random(0, 88); mlD = 1; mlPad = 24 + random(0, 80); break;
    case 23: pgY = 36; pgAI = 36; pgBx = 64; pgBy = 36; pgVx = 0; pgVy = 0; pgLv = 3; pgGo = now + 900; pgSmash = false; gKeysPrev = gKeys; break;
    case 24: snLen = 4; for (int i = 0; i < 4; i++) { snx[i] = 16 - i; sny[i] = 6; } snDir = 0; snAt = now + 700; snFood(); gKeysPrev = gKeys; break;
    case 26: cityBegin(now); gKeysPrev = gKeys; break;
    case 27: soulBegin(now); gKeysPrev = gKeys; break;
    case 28: tnBegin(now); gKeysPrev = gKeys; break;
    case 29: mqBegin(now); gKeysPrev = gKeys; break;
    case 30: skBegin(now); gKeysPrev = gKeys; break;
    case 31: ttBegin(now); gKeysPrev = gKeys; break;
    case 32: smBegin(now); gKeysPrev = gKeys; break;
    case 33: cnBegin(); gKeysPrev = gKeys; break;
    case 34: rnBegin(); gKeysPrev = gKeys; break;
    case 35: tbBegin(now); gKeysPrev = gKeys; break;
    case 36: brBegin(now); gKeysPrev = gKeys; break;
    case 25: rcX = 0; rcPos = 0; rcCurve = 0; for (int i = 0; i < 3; i++) { gox[i] = 220 + i * 110; goy[i] = random(-70, 71) / 100.0f; } gKeysPrev = gKeys; break;
  }
}
static void gmEnter(uint8_t id) { gmId = id; gmSt = 0; gTap = false; }
static uint32_t gPauseAt = 0;
static void gmPause(uint32_t now) { if (gmSt == 1) { gmSt = 3; gPauseAt = now; gTap = false; } }
static void gmShiftNew(uint32_t dl);
static void gmResume(uint32_t now) {   // shift every time-based timer by the pause length
  if (gmSt != 3) return; uint32_t dl = now - gPauseAt;
  lzAt += dl; lastBomb += dl; lastShot += dl; gPressAt += dl; pTapAt += dl; snAt += dl; wmNext += dl; wmCurAt += dl; wmUpAt += dl; wmHitAt += dl; soulSpawn += dl; soulInv += dl; fcSpawn += dl; bkGo += dl; pgGo += dl; rhInv += dl; gmShiftNew(dl);
  gmLast = now; gPrevHeld = gHeld; gTap = false; gmSt = 1;
}

// ---------- game logic ----------
static void stepFlappy(float k, uint32_t now) {
  if (!flRdy) { gy = 30 + sinf(now / 180.0f) * 3; gvy = 0; if (gTap) { flRdy = true; gvy = -2.1f; gTap = false; } return; }   // get ready: the bird floats until your first tap
  gvy += 0.15f * k; gy += gvy * k;   // original Flappy proportions: constant gravity, every tap sets the same upward speed
  if (gTap) { gvy = -2.1f; gTap = false; }
  if (gvy > 3.6f) gvy = 3.6f;
  float sp = 1.0f + gmScore * 0.015f; if (sp > 1.5f) sp = 1.5f;
  for (int i = 0; i < 3; i++) {
    gox[i] -= sp * k;
    if (gox[i] < -14) { gox[i] += 186; goy[i] = 28 + random(0, 13); goh[i] = 0; }
    if (!goh[i] && gox[i] + 12 < 28) { goh[i] = 1; gmScore++; }
    if (35 > gox[i] && 29 < gox[i] + 12 && (gy - 3 < goy[i] - 18 || gy + 3 > goy[i] + 18)) gmDie(now);
  }
  if (gy < 13) { gy = 13; if (gvy < 0) gvy = 0; }
  if (gy > 55) gmDie(now);
}
static void stepGeo(float k, uint32_t now) {
  float sp = 1.5f + gmScore * 0.01f; if (sp > 2.4f) sp = 2.4f;
  if (gTap) { gBuf = 9; gTap = false; } if (gBuf > 0) gBuf -= k;
  if (gy >= 56 && (gBuf > 0 || gHeld)) { gvy = -5.2f; gBuf = 0; }
  gvy += 0.55f * k; gy += gvy * k; if (gy >= 56) { gy = 56; gvy = 0; }
  gAng = (gy < 56) ? gAng + 0.17f * k : roundf(gAng / 1.5708f) * 1.5708f;
  gT += sp * k / 8; gmScore = (uint32_t)gT;
  for (int i = 0; i < 4; i++) {
    gox[i] -= sp * k;
    if (gox[i] < -20) { gox[i] = farX() + 85 + random(0, 50); goh[i] = random(0, 6) == 0 ? 16 : 8; }
    if (gox[i] + 3 < 27 && gox[i] + goh[i] - 3 > 21 && gy > 52) gmDie(now);
  }
}
static void stepJet(float k, uint32_t now) {
  if (gHeld) gvy -= 0.22f * k; else gvy += 0.16f * k;
  if (gvy > 2.2f) gvy = 2.2f; if (gvy < -2.2f) gvy = -2.2f;
  gy += gvy * k; if (gy < 17) { gy = 17; if (gvy < 0) gvy = 0; } if (gy > 51) { gy = 51; if (gvy > 0) gvy = 0; }
  float sp = 1.2f + gmScore * 0.003f; if (sp > 2.0f) sp = 2.0f;
  gT += sp * k / 6; gmScore = (uint32_t)gT;
  for (int i = 0; i < 3; i++) {
    gox[i] -= sp * k;
    if (gox[i] < -10) { gox[i] = farX() + 80 + random(0, 50); goy[i] = 22 + random(0, 24); goh[i] = 8 + random(0, 7); }
    if (gox[i] - 1 < 26 && gox[i] + 1 > 22 && gy + 4 > goy[i] - goh[i] / 2 && gy - 5 < goy[i] + goh[i] / 2) gmDie(now);
  }
}
static void stepCana(float k, uint32_t now) {
  float sp = 1.5f + gmScore * 0.008f; if (sp > 2.8f) sp = 2.8f; const float TOP = 40;
  for (int i = 0; i < 4; i++) gox[i] -= sp * k;
  for (int i = 0; i < 4; i++) if (gox[i] + gwd[i] < -4) {
    float r = -100; for (int j = 0; j < 4; j++) if (gox[j] + gwd[j] > r) r = gox[j] + gwd[j];
    gox[i] = r + 12 + random(0, (int)(sp * 4) + 1); gwd[i] = 55 + random(0, 40);
  }
  if (gTap) { gBuf = 9; gTap = false; } if (gBuf > 0) gBuf -= k;
  gvy += 0.5f * k; float ny = gy + gvy * k; bool on = false;
  bool over = false; for (int i = 0; i < 4; i++) if (gox[i] <= 31 && 29 <= gox[i] + gwd[i]) over = true;
  if (over && gvy >= 0 && gy <= TOP + 3 && ny >= TOP) { gy = TOP; gvy = 0; on = true; } else gy = ny;
  if (on && gBuf > 0) { gvy = -5.4f; gBuf = 0; }
  gT += sp * k / 8; gmScore = (uint32_t)gT;
  if (gy > 72) gmDie(now);
}
static void stepSubway(float k, uint32_t now) {
  float sp = 1.3f + gmScore * 0.005f; if (sp > 2.4f) sp = 2.4f; bool ground = gy >= 56;
  if (gHeld && !gPrevHeld) gPressAt = now;
  if (!gHeld && gPrevHeld && now - gPressAt < 230 && ground && !gSlide) gvy = -5.4f;
  gSlide = ground && gHeld && (now - gPressAt >= 230);
  gPrevHeld = gHeld; gTap = false;
  gvy += 0.55f * k; gy += gvy * k; if (gy >= 56) { gy = 56; gvy = 0; }
  gT += sp * k / 8; gmScore = (uint32_t)gT;
  for (int i = 0; i < 3; i++) {
    gox[i] -= sp * k;
    if (gox[i] < -14) { gox[i] = farX() + 90 + random(0, 50); goh[i] = random(0, 2); }
    if (gox[i] < 30 && gox[i] + 8 > 22) {
      if (goh[i] == 0) { if (gy > 47) gmDie(now); }
      else { if (!gSlide && gy > 38) gmDie(now); }
    }
  }
}
static void stepHeli(float k, uint32_t now) {
  if (gHeld) gvy -= 0.18f * k; else gvy += 0.14f * k;
  if (gvy > 2.0f) gvy = 2.0f; if (gvy < -2.0f) gvy = -2.0f; gy += gvy * k;
  float sp = 1.15f + gmScore * 0.002f; if (sp > 2.0f) sp = 2.0f;
  gT += sp * k / 6; gmScore = (uint32_t)gT; gT2 += sp * k / 2.0f;
  while (gT2 >= 1) {
    gT2 -= 1; for (int c = 0; c < 63; c++) { cTop[c] = cTop[c + 1]; cBot[c] = cBot[c + 1]; }
    int gap = 44 - (int)(gmScore / 60); if (gap < 32) gap = 32;
    ccen += random(-1, 2); if (ccen < 10 + gap / 2) ccen = 10 + gap / 2; if (ccen > 58 - gap / 2) ccen = 58 - gap / 2;
    cTop[63] = ccen - gap / 2; cBot[63] = ccen + gap / 2;
  }
  for (int c = 13; c <= 16; c++) if (gy - 2 < cTop[c] || gy + 3 > cBot[c]) gmDie(now);
}
static void stepInvaders(float k, uint32_t now) {
  shipX += shipDir * 1.2f * k; if (shipX > 116) { shipX = 116; shipDir = -1; } if (shipX < 4) { shipX = 4; shipDir = 1; }
  if (gTap && now - lastShot > 180) { for (int b = 0; b < 3; b++) if (by[b] < 0) { bx[b] = shipX + 4; by[b] = 54; lastShot = now; break; } }
  gTap = false;
  int alive = 0, minC = 8, maxC = -1, lowR = -1;
  for (int r = 0; r < 3; r++) for (int c = 0; c < 8; c++) if (inv[r] & (1 << c)) { alive++; if (c < minC) minC = c; if (c > maxC) maxC = c; if (r > lowR) lowR = r; }
  for (int b = 0; b < 3; b++) if (by[b] >= 0) {
    by[b] -= 4 * k; if (by[b] < 10) { by[b] = -10; continue; }
    float dx = bx[b] - invX, dy = by[b] - invY;
    if (dx >= 0 && dy >= 0) { int c = (int)(dx / 12), r = (int)(dy / 9);
      if (c < 8 && r < 3 && (inv[r] & (1 << c)) && (dx - c * 12) < 10 && (dy - r * 9) < 8) { inv[r] &= ~(1 << c); by[b] = -10; gmScore += 10; } }
  }
  if (alive == 0) { wave++; for (int r = 0; r < 3; r++) inv[r] = 0xFF; invX = 8; invY = 12; invDir = 1; gmScore += 50; return; }
  float sv = 0.14f + wave * 0.05f + (24 - alive) * 0.008f; invX += invDir * sv * k;
  if ((invDir < 0 && invX + minC * 12 < 2) || (invDir > 0 && invX + maxC * 12 + 9 > 126)) { invDir = -invDir; invY += 4; }
  if (lowR >= 0 && invY + lowR * 9 + 7 >= 52) gmDie(now);
  int gapMs = 3000 - wave * 150; if (gapMs < 1700) gapMs = 1700;
  if (now - lastBomb > (uint32_t)gapMs) {
    int c = random(0, 8); int r = -1; for (int q = 2; q >= 0; q--) if (inv[q] & (1 << c)) { r = q; break; }
    if (r >= 0) for (int m = 0; m < 2; m++) if (bmy[m] < 0) { bmx[m] = invX + c * 12 + 4; bmy[m] = invY + r * 9 + 7; lastBomb = now; break; }
  }
  for (int m = 0; m < 2; m++) if (bmy[m] >= 0) { bmy[m] += 1.1f * k; if (bmy[m] > 58) bmy[m] = -10; else if (bmy[m] > 54 && fabsf(bmx[m] - (shipX + 4)) < 5) gmDie(now); }
}
// ----- Tiny Wings: hold on downhills to dive (speed), release at the top of a hill to fly. 45 s, no crashing -----
static void stepTiny(float k, uint32_t now) {
  gTap = false; gT += k / 60.0f; if (gT >= 45) { gmDie(now); return; }
  if (!twAir) {
    float sl = (terr(twWx + 31) - terr(twWx + 29)) * 0.5f;
    twV += sl * 0.10f * k; if (gHeld && sl > 0) twV += 0.03f * k; twV -= 0.003f * k;
    if (twV < 1.3f) twV = 1.3f; if (twV > 3.4f) twV = 3.4f;
    twWx += twV * k; gy = terr(twWx + 30) - 4;
    float s2 = (terr(twWx + 31) - terr(twWx + 29)) * 0.5f;
    if (twPrev < 0 && s2 >= 0 && !gHeld) { twAir = true; gvy = -(twV * 0.55f + 0.5f); }
    twPrev = s2;
  } else {
    gvy += (gHeld ? 0.20f : 0.09f) * k; gy += gvy * k; twWx += twV * k;
    if (gy < 13) { gy = 13; if (gvy < 0) gvy = 0; }
    float ty = terr(twWx + 30) - 4; if (gy >= ty) { gy = ty; twAir = false; twB += 3; twPrev = (terr(twWx + 31) - terr(twWx + 29)) * 0.5f; }
  }
  gmScore = (uint32_t)(twWx / 14) + twB;
}
// ----- Ski Safari: tap = jump rocks, hold in the air = backflip (flips give points). Rocks are the only danger -----
static void stepSki(float k, uint32_t now) {
  float sp = 1.4f + gmScore * 0.004f; if (sp > 2.2f) sp = 2.2f;
  if (gTap) { gBuf = 9; gTap = false; } if (gBuf > 0) gBuf -= k;
  bool ground = gy >= 52;
  if (ground && gBuf > 0) { gvy = -4.7f; gBuf = 0; gAng = 0; }
  if (!ground && gHeld) gAng += 0.2f * k;
  gvy += 0.42f * k; gy += gvy * k;
  if (gy >= 52) { if (gAng > 0) { twB += 5 * (uint32_t)(gAng / 6.2832f + 0.2f); gAng = 0; } gy = 52; gvy = 0; }
  gT += sp * k / 10; gmScore = (uint32_t)gT + twB;
  for (int i = 0; i < 3; i++) {
    gox[i] -= sp * k;
    if (gox[i] < -12) { gox[i] = farX() + 95 + random(0, 60); goh[i] = 4 + random(0, 4); }
    if (gox[i] < 29 && gox[i] + gwd[i] > 23 && gy > 52 - goh[i] + 2) gmDie(now);
  }
}
// ----- Missile Command: crosshair sweeps, tap fires an interceptor to it -----
static void stepMissile(float k, uint32_t now) {
  gT += k; mxCross = 64 + 56 * sinf(gT * 0.028f); myCross = 30 + 12 * sinf(gT * 0.019f + 1);
  if (gTap) { gTap = false; for (int m = 0; m < 2; m++) if (msp[m] < 0) { msp[m] = 0; msTx[m] = mxCross; msTy[m] = myCross; break; } }
  for (int m = 0; m < 2; m++) if (msp[m] >= 0) {
    msp[m] += 0.05f * k;
    if (msp[m] >= 1) { for (int b = 0; b < 6; b++) if (boomT[b] < 0) { boomX[b] = msTx[m]; boomY[b] = msTy[m]; boomT[b] = 0; break; } msp[m] = -1; }
  }
  int wv = gmScore / 120;
  if (now > lastBomb) {
    for (int i = 0; i < 6; i++) if (!goh[i]) {
      int tc = -1; for (int t = 0, n = random(0, 4); t < 8 && tc < 0; t++) { int c = (n + t) & 3; if (cities & (1 << c)) tc = c; }
      float tx = tc < 0 ? 64 : (float)CITY_X[tc]; gox[i] = 6 + random(0, 116); goy[i] = 10; mga[i] = 0.22f + wv * 0.025f; if (mga[i] > 0.42f) mga[i] = 0.42f;
      gwd[i] = (tx - gox[i]) / ((55 - 10) / mga[i]); goh[i] = 1; break; }
    int gapMs = 2500 - wv * 120; if (gapMs < 1400) gapMs = 1400; lastBomb = now + gapMs;
  }
  for (int b = 0; b < 6; b++) if (boomT[b] >= 0) { boomT[b] += 0.035f * k; if (boomT[b] >= 1) boomT[b] = -1; }
  for (int i = 0; i < 6; i++) if (goh[i]) {
    gox[i] += gwd[i] * k; goy[i] += mga[i] * k;
    for (int b = 0; b < 6; b++) if (boomT[b] >= 0) { float r = 4 + 9 * sinf(boomT[b] * 3.1416f); float dx = gox[i] - boomX[b], dy = goy[i] - boomY[b]; if (dx * dx + dy * dy < (r + 2) * (r + 2)) { goh[i] = 0; gmScore += 10; for (int q = 0; q < 6; q++) if (boomT[q] < 0) { boomX[q] = gox[i]; boomY[q] = goy[i]; boomT[q] = 0.45f; break; } break; } }
    if (goh[i] && goy[i] >= 55) { goh[i] = 0; for (int q = 0; q < 6; q++) if (boomT[q] < 0) { boomX[q] = gox[i]; boomY[q] = 56; boomT[q] = 0.3f; break; }
      for (int c = 0; c < 4; c++) { if (fabsf(gox[i] - CITY_X[c]) < 9) cities &= ~(1 << c); } }
  }
  if (!(cities & 15)) gmDie(now);
}
// ----- Laser Dodge: tap = other rail, hold = shield (limited energy) -----
static void stepLaser(float k, uint32_t now) {
  static const float RY[2] = {24, 46};
  if (gTap) { gRail ^= 1; gTap = false; }
  gy += (RY[gRail] - gy) * 0.3f * k;
  bool sh = gHeld && shE > 0; if (sh) { shE -= 0.9f * k; if (shE < 0) shE = 0; } else { shE += 0.5f * k; if (shE > 100) shE = 100; }
  gAng = sh ? 1 : 0;
  if (lzPhase == 0 && now >= lzAt) { lzRail = random(0, 2); lzPhase = 1; lzAt = now + 1300; }
  else if (lzPhase == 1 && now >= lzAt) { lzPhase = 2; lzAt = now + 380; }
  else if (lzPhase == 2) {
    if (fabsf(gy - RY[lzRail]) < 9 && !sh) gmDie(now);
    if (now >= lzAt) { lzPhase = 0; gmScore++; int g = 1500 - (int)gmScore * 15; if (g < 800) g = 800; lzAt = now + g; }
  }
}
// ----- Pac-Man: runs by itself, tap = turn at the next junction -----
static void pacMove(int &c, int &r, int &dir, float &prog, float spd, float k, bool isPac, uint32_t now) {
  prog += spd * k;
  while (prog >= 1) {
    prog -= 1; c += PDX[dir]; r += PDY[dir];
    if (isPac) { if (pdots[r] & (1 << c)) { pdots[r] &= ~(1 << c); gmScore++; } }
    int nd = dir; bool turned = false;
    if (isPac) {
      if (pTap && now - pTapAt > 1500) pTap = false;
      if (pTap) { int a = (dir + 1) & 3, b = (dir + 3) & 3; if (mz(c + PDX[a], r + PDY[a])) { nd = a; turned = true; } else if (mz(c + PDX[b], r + PDY[b])) { nd = b; turned = true; } if (turned) pTap = false; }
      if (!turned && !mz(c + PDX[dir], r + PDY[dir])) { int a = (dir + 1) & 3, b = (dir + 3) & 3; if (mz(c + PDX[a], r + PDY[a])) nd = a; else if (mz(c + PDX[b], r + PDY[b])) nd = b; else nd = (dir + 2) & 3; }
    } else {
      int opt[3], n = 0; for (int i = 0; i < 4; i++) { if (i == ((dir + 2) & 3)) continue; if (mz(c + PDX[i], r + PDY[i])) opt[n++] = i; }
      if (n == 0) nd = (dir + 2) & 3;
      else { nd = opt[random(0, n)]; if (random(0, 100) < 35) { int best = 999; for (int i = 0; i < n; i++) { int dd = abs(c + PDX[opt[i]] - pc) + abs(r + PDY[opt[i]] - pr); if (dd < best) { best = dd; nd = opt[i]; } } } }
    }
    dir = nd;
  }
}
static void stepPac(float k, uint32_t now) {
  if (gTap) { pTap = true; pTapAt = now; gTap = false; }
  float sp = 0.04f + pLevel * 0.002f; if (sp > 0.055f) sp = 0.055f;
  pacMove(pc, pr, pdir, pprog, sp, k, true, now);
  pacMove(gc, gr, gdr, gprog, sp * 0.5f, k, false, now);
  float px = pc + PDX[pdir] * pprog, py = pr + PDY[pdir] * pprog, ghx = gc + PDX[gdr] * gprog, ghy = gr + PDY[gdr] * gprog;
  if (fabsf(px - ghx) + fabsf(py - ghy) < 0.7f) { if (--pLives <= 0) { gmDie(now); return; } pacPlace(); }
  bool any = false; for (int r = 0; r < 7; r++) if (pdots[r]) any = true;
  if (!any) { pLevel++; gmScore += 20; pacFill(); pacPlace(); }
}
// ----- Knife Hit -----
static float aNorm(float a) { while (a > 3.1416f) a -= 6.2832f; while (a < -3.1416f) a += 6.2832f; return a; }
static void stepKnife(float k, uint32_t now) {
  kLog += kSpd * k;
  if (kBounce > 0) { kBounce -= k; if (kBounce <= 0) gmDie(now); return; }
  if (gTap && !kFly) { kFly = true; kY = 58; } gTap = false;
  if (kFly) {
    kY -= 5.0f * k;
    if (kY <= 40) {
      float a = aNorm(1.5708f - kLog); bool hit = false;
      for (int i = 0; i < kN; i++) if (fabsf(aNorm(kA[i] - a)) < 0.22f) hit = true;
      if (hit) { kBounce = 22; kFly = false; return; }
      kA[kN++] = a; kFly = false; gmScore++;
      if (kN >= kNeed) { gmScore += 5; kLv++; kNew(); }
    }
  }
}

// ----- Soul Dodge: a heart sweeps left-right inside a box. Tap = turn around, hold = slow. Dodge the falling bullets (5 HP) -----
static void stepSoul(float k, uint32_t now) {
  if (gTap) { soulDir = -soulDir; gTap = false; }
  soulX += soulDir * (gHeld ? 0.5f : 1.0f) * k; if (soulX < 28) { soulX = 28; soulDir = 1; } if (soulX > 100) { soulX = 100; soulDir = -1; }
  gT += k / 60.0f; gmScore = (uint32_t)gT;
  if (now > soulSpawn) {
    for (int i = 0; i < 6; i++) if (!goh[i]) { goh[i] = random(0, 5) == 0 ? 2 : 1; gox[i] = 27 + random(0, 75); goy[i] = 13; gwd[i] = 0.6f + gmScore * 0.008f; if (gwd[i] > 1.0f) gwd[i] = 1.0f; break; }
    int g = 1200 - (int)gmScore * 8; if (g < 750) g = 750; soulSpawn = now + g;
  }
  for (int i = 0; i < 6; i++) if (goh[i]) {
    goy[i] += gwd[i] * k; if (goy[i] > 57) { goh[i] = 0; continue; }
    float hh = goh[i] == 2 ? 5 : 2;
    if (now > soulInv && fabsf(gox[i] - soulX) < 4 && goy[i] + hh > 48 && goy[i] - hh < 54) { goh[i] = 0; soulInv = now + 1400; if (--soulHp <= 0) gmDie(now); }
  }
}
// ----- Snake (walls wrap around): tap = turn right, hold = turn left -----
static void stepSnake(float k, uint32_t now) {
  (void)k; gTap = false;
  if (gHeld && !gPrevHeld) { gPressAt = now; snHoldDone = false; }
  if (!gHeld && gPrevHeld && now - gPressAt < 250) snDir = (snDir + 1) & 3;
  if (gHeld && !snHoldDone && now - gPressAt >= 250) { snDir = (snDir + 3) & 3; snHoldDone = true; }
  gPrevHeld = gHeld;
  int ms = 210 - (int)gmScore * 3; if (ms < 150) ms = 150;
  if (now < snAt) return; snAt = now + ms;
  int nx = (snx[0] + PDX[snDir] + 32) % 32, ny = (sny[0] + PDY[snDir] + 13) % 13; bool eat = (nx == fdX && ny == fdY);
  int lim = eat ? snLen : snLen - 1; for (int i = 0; i < lim; i++) if (snx[i] == nx && sny[i] == ny) { gmDie(now); return; }
  if (eat && snLen < 125) snLen++;
  for (int i = snLen - 1; i > 0; i--) { snx[i] = snx[i - 1]; sny[i] = sny[i - 1]; }
  snx[0] = nx; sny[0] = ny; if (eat) { gmScore++; snFood(); }
}
// ----- Whack-a-Mole: the hammer hops from hole to hole by itself, tap to whack. Moles stay up long enough to always be reachable -----
static void stepWhack(float k, uint32_t now) {
  (void)k;
  if (now - wmCurAt >= 300) { wmCur = (wmCur + 1) % 6; wmCurAt = now; }
  if (gTap) { gTap = false; if (wmUp == wmCur) { gmScore++; wmHitHole = wmUp; wmHitAt = now; wmUp = -1; wmNext = now + 450; } }
  if (wmUp < 0) { if (now >= wmNext) { wmUp = random(0, 6); wmUpAt = now; } }
  else { int stay = 2700 - (int)gmScore * 25; if (stay < 2100) stay = 2100; if ((int)(now - wmUpAt) > stay) { wmUp = -1; wmNext = now + 500; if (--wmLives <= 0) gmDie(now); } }
}
// ----- Stack Tower: a block slides, tap to drop it on the tower -----
static void stepStack(float k, uint32_t now) {
  int cw = tkW[tkN - 1]; float sp = 1.2f + (gmScore > 40 ? 40 : gmScore) * 0.025f;
  tkPos += tkDir * sp * k; if (tkPos < 4) { tkPos = 4; tkDir = 1; } if (tkPos > 124 - cw) { tkPos = 124 - cw; tkDir = -1; }
  if (pcOn) { pcY += 3 * k; if (pcY > 66) pcOn = false; }
  if (!gTap) return; gTap = false;
  int px = tkX[tkN - 1], pw = tkW[tkN - 1], nx = (int)tkPos, o0 = max(nx, px), o1 = min(nx + pw, px + pw), ov = o1 - o0;
  if (ov <= 0) { gmDie(now); return; }
  int vis0 = tkN > 9 ? tkN - 9 : 0; pcY = 58 - (tkN - vis0) * 5;
  if (abs(nx - px) <= 2) { nx = px; ov = pw; gmScore += 2; pcOn = false; }
  else { gmScore++; pcOn = true; if (nx < px) { pcX = nx; pcW = o0 - nx; } else { pcX = o1; pcW = nx + pw - o1; } }
  tkX[tkN] = (int16_t)(abs(nx - px) <= 0 ? px : o0); tkW[tkN] = (int16_t)ov; tkN++;
  if (tkN >= 156) { gmDie(now); return; }
  tkDir = -tkDir; tkPos = (tkDir > 0) ? 4 : 124 - ov;
}
// ----- Fruit Catch: basket moves by itself; tap = turn around, hold = stand still -----
static void stepFruit(float k, uint32_t now) {
  if (gTap) { fcDir = -fcDir; gTap = false; }
  if (!gHeld) fcX += fcDir * 1.1f * k; if (fcX < 12) { fcX = 12; fcDir = 1; } if (fcX > 116) { fcX = 116; fcDir = -1; }
  if (now > fcSpawn) {
    for (int i = 0; i < 6; i++) if (!goh[i]) { goh[i] = 1 + random(0, 3); gox[i] = 8 + random(0, 112); goy[i] = 10; gwd[i] = 0.5f + (gmScore > 30 ? 30 : gmScore) * 0.015f; break; }
    int g = 1500 - (int)gmScore * 15; if (g < 800) g = 800; fcSpawn = now + g;
  }
  for (int i = 0; i < 6; i++) if (goh[i]) {
    goy[i] += gwd[i] * k;
    if (goy[i] >= 48 && goy[i] <= 58 && fabsf(gox[i] - fcX) < 12) { goh[i] = 0; gmScore++; }
    else if (goy[i] > 60) { goh[i] = 0; if (--fcLives <= 0) gmDie(now); }
  }
}

static void stepBrick(float k, uint32_t now) {
  if (gTap) { bkD = -bkD; gTap = false; }
  if (!gHeld) bkP += bkD * 1.5f * k; if (bkP < 15) { bkP = 15; bkD = 1; } if (bkP > 113) { bkP = 113; bkD = -1; }
  if (bkVy == 0) { bkX = bkP; bkY = 53; if (now > bkGo) { bkVx = bkD * 0.7f; bkVy = -1.2f; } return; }
  float sp = 1.0f + (gmScore > 60 ? 60 : gmScore) * 0.005f;
  bkX += bkVx * sp * k; bkY += bkVy * sp * k;
  if (bkX < 2) { bkX = 2; bkVx = fabsf(bkVx); } if (bkX > 125) { bkX = 125; bkVx = -fabsf(bkVx); }
  if (bkY < 10) { bkY = 10; bkVy = fabsf(bkVy); }
  if (bkY >= 12 && bkY < 32 && bkX >= 4 && bkX < 124) {
    int r = (int)((bkY - 12) / 5), c = (int)((bkX - 4) / 12);
    if (r < 4 && c < 10 && (bkRow[r] & (1 << c))) { bkRow[r] &= ~(1 << c); gmScore++; bkVy = -bkVy; }
  }
  if (bkVy > 0 && bkY >= 54 && bkY <= 58 && fabsf(bkX - bkP) <= 16) {
    bkVy = -fabsf(bkVy); bkVx = (bkX - bkP) * 0.06f; if (fabsf(bkVx) < 0.25f) bkVx = bkVx < 0 ? -0.25f : 0.25f; bkY = 53;
  }
  if (bkY > 63) { if (--bkLv <= 0) gmDie(now); else { bkVy = 0; bkGo = now + 700; } }
  if (!bkRow[0] && !bkRow[1] && !bkRow[2] && !bkRow[3]) { for (int r = 0; r < 4; r++) bkRow[r] = 0x3FF; bkVy = 0; bkGo = now + 700; }
}
static void stepPong(float k, uint32_t now) {
  pgY += (gHeld ? -1.8f : 1.8f) * k; if (pgY < 17) pgY = 17; if (pgY > 55) pgY = 55;
  if (pgVx == 0) { pgBx = 64; pgBy = 36; if (now > pgGo) { pgVx = 1.3f; pgVy = random(-8, 9) * 0.1f; } }
  else {
    pgBx += pgVx * k; pgBy += pgVy * k;
    if (pgBy < 12) { pgBy = 12; pgVy = fabsf(pgVy); } if (pgBy > 61) { pgBy = 61; pgVy = -fabsf(pgVy); }
    if (pgVx < 0 && pgBx <= 10 && pgBx >= 4 && fabsf(pgBy - pgY) <= 9) { pgVx = fabsf(pgVx) * 1.04f; if (pgVx > 2.2f) pgVx = 2.2f; pgVy += (pgBy - pgY) * 0.12f; if (pgVy > 1.8f) pgVy = 1.8f; if (pgVy < -1.8f) pgVy = -1.8f; pgBx = 11; }
    if (pgVx > 0) { float df = pgBy - pgAI, mv = 0.8f * k; pgAI += df > mv ? mv : (df < -mv ? -mv : df); }
    if (pgAI < 17) pgAI = 17; if (pgAI > 55) pgAI = 55;
    if (pgVx > 0 && pgBx >= 117 && pgBx <= 124 && fabsf(pgBy - pgAI) <= 8) { pgVx = -fabsf(pgVx); pgBx = 116; }
    if (pgBx > 127) { gmScore++; pgVx = 0; pgGo = now + 700; }
    else if (pgBx < 0) { if (--pgLv <= 0) gmDie(now); else { pgVx = 0; pgGo = now + 700; } }
  }
}
static void stepDoodle(float k, uint32_t now) {
  if (gTap) { dhD = -dhD; gTap = false; }
  if (!gHeld) dhX += dhD * 1.4f * k; if (dhX < -2) dhX = 130; if (dhX > 130) dhX = -2;
  gvy += 0.30f * k; float ny = gy + gvy * k;
  if (gvy > 0) for (int i = 0; i < 6; i++) if (gox[i] - 3 <= dhX && dhX <= gox[i] + gwd[i] + 3 && gy <= goy[i] && ny >= goy[i]) { ny = goy[i]; gvy = -5.4f; break; }
  gy = ny;
  if (gy < 28) { float sh = 28 - gy; gy = 28; dhUp += sh; for (int i = 0; i < 6; i++) goy[i] += sh; gmScore = (uint32_t)(dhUp / 8); }
  for (int i = 0; i < 6; i++) if (goy[i] > 66) { float m = 999; for (int j = 0; j < 6; j++) if (goy[j] < m) m = goy[j]; goy[i] = m - (15 + random(0, 5)); gox[i] = 2 + random(0, 100); }
  if (gy > 66) gmDie(now);
}
static void stepHopper(float k, uint32_t now) {
  float lv = 1.0f + (gmScore > 10 ? 10 : gmScore) * 0.06f;
  for (int l = 0; l < 4; l++) for (int c = 0; c < 2; c++) { float &x = rhX[2 * l + c]; x += rhS[l] * lv * k; if (x > 134) x = -16; if (x < -16) x = 134; }
  if (gTap) { gTap = false; if (rhRow < 5) rhRow++; if (rhRow == 5) { gmScore++; rhRow = 0; } }
  if (rhRow >= 1 && rhRow <= 4 && now > rhInv) { int l = rhRow - 1;
    for (int c = 0; c < 2; c++) if (rhX[2 * l + c] < 67 && rhX[2 * l + c] + 14 > 61) { rhInv = now + 900; rhRow = 0; if (--rhLv <= 0) gmDie(now); break; } }
}
static void stepLander(float k, uint32_t now) {
  mlX += mlD * 0.55f * k; if (mlX < 8) { mlX = 8; mlD = 1; } if (mlX > 120) { mlX = 120; mlD = -1; }
  float g = 0.045f + (gmScore > 10 ? 10 : gmScore) * 0.002f;
  gvy += (gHeld ? -0.10f : g) * k; if (gvy > 3) gvy = 3; if (gvy < -2) gvy = -2;
  gy += gvy * k; if (gy < 14) { gy = 14; if (gvy < 0) gvy = 0; }
  if (gy >= 56) { gy = 56;
    if (gvy < 1.8f && fabsf(mlX - mlPad) <= 14) { gmScore++; gy = 16; gvy = 0; mlPad = 24 + random(0, 80); mlX = 20 + random(0, 88); }
    else gmDie(now); }
}

// ---------- drawing ----------
static void gmHud() { char b[28]; snprintf(b, sizeof b, "%lu  HI %lu", (unsigned long)gmScore, (unsigned long)gmHi[gmId]); d.setTextColor(1); d.setTextSize(1); d.setCursor(2, 0); d.print(b); }
static void cloud(int x, int y) { d.drawFastHLine(x + 3, y, 6, 1); d.drawFastHLine(x + 1, y + 1, 10, 1); d.drawFastHLine(x, y + 2, 12, 1); d.drawPixel(x + 5, y - 1, 1); }
static void hatch(int x, int y, int w, int h, int ph = 0) { for (int yy = y; yy < y + h; yy++) for (int xx = x; xx < x + w; xx++) if (((xx + yy + ph) & 1) == 0) d.drawPixel(xx, yy, 1); }
static void clouds(uint32_t now, int y0) { for (int i = 0; i < 3; i++) { int cx = 130 - (int)((now / 70 + i * 62) % 190); cloud(cx, y0 + (i * 7) % 12); } }

static void drawBrickG(uint32_t now) {
  (void)now;
  for (int r = 0; r < 4; r++) for (int c = 0; c < 10; c++) if (bkRow[r] & (1 << c)) { int x = 4 + c * 12, y = 12 + r * 5; if (r & 1) { d.fillRect(x, y, 11, 4, 1); d.drawFastHLine(x + 2, y + 1, 7, 0); } else { d.fillRect(x, y, 11, 4, 1); d.drawRect(x + 2, y + 1, 7, 2, 0); } }
  d.fillRoundRect((int)bkP - 14, 56, 29, 4, 1, 1); d.drawFastHLine((int)bkP - 10, 57, 21, 0);
  d.fillCircle((int)bkX, (int)bkY, 1, 1); d.drawPixel((int)bkX, (int)bkY - 2, 1); d.drawPixel((int)bkX - 2, (int)bkY, 1); d.drawPixel((int)bkX + 2, (int)bkY, 1);
  for (int i = 0; i < bkLv; i++) d.fillRect(104 + i * 4, 62, 3, 1, 1);
}
static void drawPongG(uint32_t now) {
  (void)now;
  d.drawRect(0, 10, 128, 54, 1); for (int y = 12; y < 62; y += 4) d.drawFastVLine(64, y, 2, 1);
  d.fillRoundRect(4, (int)pgY - 7, 4, 15, 1, 1); d.fillRoundRect(120, (int)pgAI - 7, 4, 15, 1, 1); d.drawFastVLine(5, (int)pgY - 5, 11, 0);
  d.fillCircle((int)pgBx, (int)pgBy, 2, 1); d.drawPixel((int)pgBx - 1, (int)pgBy - 1, 0);
  for (int i = 0; i < pgLv; i++) d.fillCircle(100 + i * 7, 4, 2, 1);
}
static void drawDoodleG(uint32_t now) {
  (void)now;
  for (int i = 0; i < 6; i++) { int x = (int)gox[i], y = (int)goy[i]; if (y < 9 || y > 63) continue; d.fillRect(x, y, (int)gwd[i], 3, 1); d.drawFastHLine(x + 1, y + 1, (int)gwd[i] - 2, 0); d.drawPixel(x + 3, y + 1, 1); }
  int x = (int)dhX, y = (int)gy;
  d.fillRoundRect(x - 4, y - 10, 9, 8, 2, 1); d.drawPixel(x - 2, y - 7, 0); d.drawPixel(x + 1, y - 7, 0); d.drawFastHLine(x - 1, y - 4, 3, 0);
  d.drawFastVLine(x - 3, y - 2, gvy < 0 ? 3 : 2, 1); d.drawFastVLine(x + 3, y - 2, gvy < 0 ? 3 : 2, 1); d.drawPixel(x + (int)dhD * 5, y - 7, 1);
}
static void drawHopperG(uint32_t now) {
  for (int r = 0; r <= 5; r++) { int y = 55 - r * 9; if (r == 0 || r == 5) { for (int x = 0; x < 128; x += 4) d.drawPixel(x + (r ? 2 : 0), y + 1, 1); } else { for (int x = 0; x < 128; x += 8) d.drawFastHLine(x, y + 4, 4, 1); } }
  for (int l = 0; l < 4; l++) { int y = 55 - (l + 1) * 9; for (int c = 0; c < 2; c++) { int x = (int)rhX[2 * l + c]; bool fw = rhS[l] > 0;
    d.fillRect(x, y - 5, 14, 6, 1); d.fillRect(x + (fw ? 8 : 2), y - 4, 4, 3, 0); d.drawPixel(x + 2, y + 1, 1); d.drawPixel(x + 11, y + 1, 1); d.drawPixel(fw ? x + 14 : x - 1, y - 2, 1); } }
  int y = 55 - rhRow * 9; if (now < rhInv && ((now / 90) & 1)) return;
  d.fillRect(61, y - 5, 7, 6, 1); d.drawPixel(66, y - 4, 0); d.drawPixel(67, y - 2, 1); d.drawPixel(68, y - 2, 1); d.drawPixel(62, y - 7, 1); d.drawPixel(63, y - 6, 1);
}
static void drawLanderG(uint32_t now) {
  for (int x = 0; x < 128; x += 8) { int h = 1 + ((x * 7) % 5); d.drawLine(x, 60 - h, x + 8, 60 - ((x + 8) * 7 % 5) - 1, 1); }
  d.fillRect((int)mlPad - 16, 58, 33, 3, 1); d.drawFastVLine((int)mlPad - 16, 52, 6, 1); d.fillTriangle((int)mlPad - 16, 52, (int)mlPad - 16, 55, (int)mlPad - 11, 53, 1);
  for (int i = 0; i < 8; i++) d.drawPixel((i * 37 + 11) % 128, 12 + (i * 13) % 20, 1);
  int x = (int)mlX, y = (int)gy;
  d.fillRect(x - 4, y - 8, 9, 6, 1); d.drawCircle(x, y - 6, 3, 1); d.fillCircle(x, y - 6, 1, 0); d.drawLine(x - 4, y - 2, x - 6, y, 1); d.drawLine(x + 4, y - 2, x + 6, y, 1);
  d.drawFastHLine(x - 3, y - 2, 7, 0);
  if (gHeld) { int f = (now / 60) % 3; d.fillTriangle(x - 2, y - 1, x + 2, y - 1, x, y + 3 + f, 1); }
  char b[8]; snprintf(b, sizeof b, "v%d", (int)(gvy * 10)); d.setCursor(100, 12); d.print(b);
}
static void drawFlappyG(uint32_t now) {
  clouds(now, 14);
  d.drawFastHLine(0, 58, 128, 1); for (int x = 0; x < 128; x++) if (((x + (int)(now / 25)) & 3) == 0) d.drawPixel(x, 60, 1); for (int x = 0; x < 128; x += 2) d.drawPixel(x + ((now / 25) & 1), 62, 1);
  for (int i = 0; i < 3; i++) { int x = (int)gox[i]; if (x > 127 || x < -14) continue; int gt = (int)goy[i] - 18, gb = (int)goy[i] + 18;
    d.fillRect(x, 10, 12, gt - 10, 1); d.fillRect(x - 2, gt - 5, 16, 5, 1); d.fillRect(x, gb + 5, 12, 53 - gb, 1); d.fillRect(x - 2, gb, 16, 5, 1);
    d.drawFastVLine(x + 3, 11, gt - 17 > 0 ? gt - 17 : 0, 0); d.drawFastVLine(x + 3, gb + 6, 50 - gb > 0 ? 50 - gb : 0, 0); d.drawFastVLine(x + 9, 11, gt - 15 > 0 ? gt - 15 : 0, 0); d.drawFastVLine(x + 9, gb + 6, 50 - gb > 0 ? 50 - gb : 0, 0);
    d.drawFastHLine(x - 1, gt - 3, 14, 0); d.drawFastHLine(x - 1, gb + 2, 14, 0); }
  int y = (int)gy; d.fillCircle(32, y, 4, 1); d.drawFastHLine(30, y + 2, 5, 0); d.drawPixel(29, y + 3, 0);   // body + belly
  d.fillCircle(34, y - 1, 1, 0); d.drawPixel(34, y - 2, 1);   // eye + glint
  d.fillTriangle(36, y - 1, 40, y + 1, 36, y + 2, 1); d.drawFastHLine(36, y + 1, 4, 0);   // beak
  d.drawLine(28, y, 25, y - 1 + (gvy < 0 ? -1 : 1), 1); d.drawLine(28, y + 1, 25, y + 1, 1);   // tail
  int w = (gvy < 0 || (now / 120) % 2) ? -3 : 3; d.fillTriangle(30, y, 27, y + w, 32, y + 1, 0); d.drawLine(30, y, 27, y + w, 1); d.drawLine(27, y + w, 32, y + 1, 1);   // wing
}
static void drawGeoG(uint32_t now) {
  for (int s = 0; s < 14; s++) d.drawPixel((s * 37 + 11 - (int)(gT * 2)) & 127, 12 + (s * 13) % 30, 1);   // stars
  d.drawFastHLine(0, 57, 128, 1); for (int x = -((int)(gT * 8) % 16); x < 128; x += 16) { d.drawFastHLine(x, 59, 6, 1); d.drawFastHLine(x + 8, 61, 4, 1); }
  for (int i = 0; i < 4; i++) { int x = (int)gox[i]; if (x > 127 || x < -20) continue; for (int s = 0; s < goh[i]; s += 8) { d.fillTriangle(x + s, 57, x + s + 8, 57, x + s + 4, 49, 1); d.drawLine(x + s + 4, 51, x + s + 4, 56, 0); } }
  float c = cosf(gAng), s = sinf(gAng); int cx = 24, cy = (int)gy - 4;
  int px[4], py[4]; const int qx[4] = {-4, 4, 4, -4}, qy[4] = {-4, -4, 4, 4};
  for (int j = 0; j < 4; j++) { px[j] = cx + (int)lroundf(qx[j] * c - qy[j] * s); py[j] = cy + (int)lroundf(qx[j] * s + qy[j] * c); }
  d.fillTriangle(px[0], py[0], px[1], py[1], px[2], py[2], 1); d.fillTriangle(px[0], py[0], px[2], py[2], px[3], py[3], 1);
  int ex = cx + (int)lroundf(-1.5f * c + (-1) * -s), ey = cy + (int)lroundf(-1.5f * s + (-1) * c); d.fillRect(cx - 2, cy - 1, 2, 2, 0); d.fillRect(cx + 1, cy - 1, 2, 2, 0); d.drawFastHLine(cx - 2, cy + 2, 5, 0); (void)ex; (void)ey;
  if (gy < 56) for (int t = 1; t < 4; t++) d.drawPixel(cx - 7 - t * 3, cy + 3 + t, 1);
}
static void drawJetG(uint32_t now) {
  d.fillRect(0, 10, 128, 3, 1); d.fillRect(0, 56, 128, 3, 1); for (int x = -((int)(gT * 6) % 12); x < 128; x += 12) { d.drawFastVLine(x, 13, 3, 1); d.drawFastVLine(x + 6, 53, 3, 1); }
  for (int x = -((int)(gT * 3) % 20); x < 128; x += 20) { d.drawRect(x, 22, 6, 4, 1); d.drawRect(x + 9, 40, 6, 4, 1); }   // background panels
  for (int i = 0; i < 3; i++) { int x = (int)gox[i]; if (x > 127 || x < -6) continue; int t = (int)goy[i] - goh[i] / 2, b = (int)goy[i] + goh[i] / 2;
    d.fillRect(x - 2, t - 3, 5, 4, 1); d.fillRect(x - 2, b, 5, 4, 1); d.drawPixel(x, t - 2, 0); d.drawPixel(x, b + 1, 0);
    for (int y = t + 1; y < b; y += 2) d.drawPixel(x + (((y + now / 50) & 3) == 0 ? 1 : (((y + now / 50) & 3) == 2 ? -1 : 0)), y, 1); }
  int y = (int)gy; d.fillRect(20, y - 5, 4, 9, 1); d.drawRect(20, y - 5, 4, 9, 1); d.drawFastVLine(21, y - 3, 5, 0);   // jetpack
  d.fillRect(24, y - 4, 5, 7, 1); d.fillCircle(27, y - 7, 3, 1); d.fillRect(28, y - 8, 2, 2, 0);   // body + head + visor
  d.drawFastVLine(25, y + 3, 4, 1); d.drawFastVLine(28, y + 3, 4, 1); d.drawFastHLine(24, y + 7, 3, 1); d.drawFastHLine(28, y + 7, 3, 1);
  if (gHeld) { int f = 3 + (int)(now / 50) % 3; d.fillTriangle(20, y + 5, 23, y + 5, 21, y + 5 + f * 2, 1); d.drawPixel(21, y + 6, 0); }
}
static void drawCanaG(uint32_t now) {
  for (int x = -((int)(gT * 8 / 3) % 30); x < 128; x += 30) { d.drawRect(x, 28, 14, 12, 1); d.drawRect(x + 4, 22, 6, 6, 1); hatch(x + 1, 29, 12, 10); }   // far skyline
  for (int i = 0; i < 4; i++) { int x = (int)gox[i], w = (int)gwd[i]; if (x > 127 || x + w < 0) continue; d.fillRect(x, 40, w, 24, 0); d.drawRect(x, 40, w, 24, 1); d.drawFastHLine(x, 42, w, 1);
    for (int wx = x + 5; wx < x + w - 5; wx += 9) for (int wy = 46; wy < 60; wy += 7) { d.drawRect(wx, wy, 5, 4, 1); d.drawPixel(wx + 1, wy + 1, 1); }
    d.drawLine(x + w / 2, 40, x + w / 2, 33, 1); d.drawPixel(x + w / 2, 32, 1); }
  int y = (int)gy; int ph = (int)(now / 80) % 2; bool air = y < 40;
  d.fillCircle(30, y - 14, 3, 1); d.fillRect(31, y - 15, 2, 1, 0);   // head + eye
  d.drawLine(30, y - 11, 30, y - 5, 1); d.drawLine(31, y - 11, 31, y - 5, 1);
  d.drawLine(30, y - 9, air ? 36 : 34, air ? y - 13 : y - 6 + ph * 2, 1); d.drawLine(30, y - 9, air ? 25 : 26, air ? y - 7 : y - 6 - ph * 2, 1);
  d.drawLine(30, y - 5, air ? 36 : 28 + ph * 5, air ? y - 3 : y, 1); d.drawLine(30, y - 5, air ? 25 : 33 - ph * 5, y, 1);
  if (air) d.drawFastHLine(18, y - 8, 5, 1);
}
static void drawSubwayG(uint32_t now) {
  for (int x = -((int)(gT * 4) % 24); x < 128; x += 24) { d.drawRect(x, 14, 16, 30, 1); hatch(x + 2, 16, 12, 26); }   // buildings
  d.fillRect(0, 57, 128, 2, 1); d.drawFastHLine(0, 62, 128, 1); for (int x = -((int)(gT * 8) % 10); x < 128; x += 10) d.drawFastVLine(x, 59, 3, 1);
  for (int i = 0; i < 3; i++) { int x = (int)gox[i]; if (x > 127 || x < -10) continue;
    if (goh[i] == 0) { d.fillRect(x, 46, 8, 11, 1); for (int s = 0; s < 11; s += 4) d.drawLine(x, 46 + s, x + 7, 50 + s > 56 ? 56 : 50 + s, 0); d.drawFastHLine(x - 1, 46, 10, 1); }
    else { d.drawFastVLine(x, 30, 27, 1); d.drawFastVLine(x + 7, 30, 27, 1); d.fillRect(x - 2, 36, 12, 8, 1); for (int s = 0; s < 12; s += 4) d.drawLine(x - 2 + s, 43, x + s + 1, 37, 0); } }
  int y = (int)gy;
  if (gSlide) { d.fillRect(19, 51, 11, 5, 1); d.fillCircle(32, 52, 3, 1); d.fillRect(33, 51, 2, 1, 0); d.drawLine(18, 56, 30, 56, 1); }
  else { int ph = (int)(now / 90) % 2; d.fillCircle(26, y - 14, 3, 1); d.fillRect(27, y - 15, 2, 1, 0); d.fillRect(25, y - 12, 2, 1, 1); d.fillRect(24, y - 11, 5, 7, 1); d.drawLine(24, y - 4, ph ? 22 : 26, y, 1); d.drawLine(28, y - 4, ph ? 30 : 26, y, 1); d.drawLine(24, y - 10, 21, y - 6, 1); d.drawLine(29, y - 10, 32, y - 7, 1); d.fillRect(22, y - 6, 4, 2, 0); }
}
static void drawHeliG(uint32_t now) {
  for (int c = 0; c < 64; c++) { int x = c * 2; d.fillRect(x, 10, 2, cTop[c] - 10, 1); d.fillRect(x, cBot[c], 2, 59 - cBot[c], 1);
    if (((c * 7) & 7) == 0) { d.drawPixel(x, cTop[c] - 3, 0); d.drawPixel(x + 1, cBot[c] + 3, 0); } d.drawPixel(x, cTop[c], 0); d.drawPixel(x + 1, cBot[c] - 1, 0); }
  int y = (int)gy; ellA(28, y, 6, 3); d.fillCircle(28, y, 2, 1); d.fillRect(29, y - 2, 3, 2, 0); d.drawLine(22, y, 13, y - 2, 1); d.drawLine(13, y - 2, 13, y - 4, 1);
  d.drawFastVLine(28, y - 6, 3, 1);
  if ((now / 40) % 2) d.drawFastHLine(19, y - 6, 18, 1); else d.drawFastHLine(23, y - 6, 10, 1); d.drawFastHLine(25, y + 4, 8, 1); d.drawFastVLine(26, y + 3, 2, 1); d.drawFastVLine(32, y + 3, 2, 1);
}
static const uint8_t INV_A[6] = {0x3C, 0x7E, 0xDB, 0xFF, 0x24, 0x5A}, INV_B[6] = {0x3C, 0x7E, 0xDB, 0xFF, 0x5A, 0xA5}, INV_C[6] = {0x18, 0x3C, 0x7E, 0xDB, 0xFF, 0x42}, INV_D[6] = {0x18, 0x3C, 0x7E, 0xDB, 0xFF, 0x24};
static void drawInvadersG(uint32_t now) {
  for (int s = 0; s < 10; s++) d.drawPixel((s * 29 + 5) & 127, 12 + (s * 11) % 40, 1);
  for (int r = 0; r < 3; r++) for (int c = 0; c < 8; c++) if (inv[r] & (1 << c)) {
    int x = (int)invX + c * 12, y = (int)invY + r * 9; const uint8_t *p = (r % 2) ? ((now / 400) % 2 ? INV_C : INV_D) : ((now / 400) % 2 ? INV_A : INV_B);
    for (int yy = 0; yy < 6; yy++) for (int xx = 0; xx < 8; xx++) if (p[yy] & (0x80 >> xx)) d.drawPixel(x + xx, y + yy, 1); }
  for (int b = 0; b < 3; b++) if (by[b] >= 0) { d.drawFastVLine((int)bx[b], (int)by[b], 4, 1); d.drawPixel((int)bx[b] - 1, (int)by[b] + 3, 1); d.drawPixel((int)bx[b] + 1, (int)by[b] + 3, 1); }
  for (int m = 0; m < 2; m++) if (bmy[m] >= 0) { d.drawFastVLine((int)bmx[m], (int)bmy[m], 3, 1); d.drawPixel((int)bmx[m] + ((now / 90) % 2 ? 1 : -1), (int)bmy[m] + 1, 1); }
  int x = (int)shipX; d.fillRect(x, 59, 9, 4, 1); d.fillRect(x + 2, 57, 5, 2, 1); d.fillRect(x + 4, 54, 1, 3, 1); d.drawPixel(x + 4, 60, 0); d.drawFastHLine(0, 63, 128, 1);
}
static void drawTinyG(uint32_t now) {
  int sy = 20 + (int)(gT * 0.2f); d.fillCircle(108, sy, 6, 1); for (int a = 0; a < 8; a++) { float an = a * 0.785f + now / 900.0f; d.drawLine(108 + 8 * cosf(an), sy + 8 * sinf(an), 108 + 11 * cosf(an), sy + 11 * sinf(an), 1); }
  clouds(now, 16);
  for (int x = 0; x < 128; x++) { int ty = (int)terr(twWx + x); d.drawFastVLine(x, ty, 2, 1); for (int y = ty + 2; y < 64; y++) if (((x + y) & 3) == 0) d.drawPixel(x, y, 1); if ((((int)twWx + x) % 23) == 0) d.drawFastVLine(x, ty - 3, 3, 1); }
  int y = (int)gy; d.fillCircle(30, y, 4, 1); d.fillCircle(32, y - 1, 1, 0); d.drawFastHLine(26, y + 2, 4, 0); d.fillTriangle(34, y, 37, y + 1, 34, y + 2, 1);
  if (twAir) { d.drawLine(26, y - 4, 23, y - 6, 1); d.drawLine(27, y - 4, 25, y - 7, 1); }
  int tl = 45 - (int)gT; if (tl < 0) tl = 0; d.fillRect(0, 62, tl * 128 / 45, 2, 1);
}
static void drawSkiG(uint32_t now) {
  for (int x = -((int)(gT * 1.2f) % 48); x < 128; x += 48) { d.drawLine(x, 40, x + 14, 20, 1); d.drawLine(x + 14, 20, x + 28, 40, 1); d.drawLine(x + 10, 26, x + 14, 29, 1); d.drawLine(x + 14, 29, x + 18, 25, 1); d.drawLine(x + 22, 33, x + 28, 40, 1); }
  for (int x = -((int)(gT * 3) % 40); x < 128; x += 40) { d.drawLine(x + 6, 46, x + 6, 52, 1); d.drawLine(x + 6, 40, x + 2, 46, 1); d.drawLine(x + 6, 40, x + 10, 46, 1); d.drawLine(x + 3, 45, x + 9, 45, 1); }
  d.drawFastHLine(0, 53, 128, 1); for (int x = 0; x < 128; x += 3) d.drawPixel((x + (int)(now / 20)) & 127, 56 + (x % 5 == 0), 1); hatch(0, 58, 128, 6, 0);
  for (int i = 0; i < 3; i++) { int x = (int)gox[i], h = goh[i]; if (x > 127 || x < -12) continue; d.fillTriangle(x, 53, x + 7, 53, x + 4, 53 - h, 1); d.drawLine(x + 2, 52, x + 4, 53 - h + 3, 0); d.drawPixel(x + 4, 53 - h - 1, 1); }
  float c = cosf(-gAng), s = sinf(-gAng); int ox = 26, oy = (int)gy - 7;
#define SKP(px, py) ox + (int)lroundf((px) * c - (py) * s), oy + (int)lroundf((px) * s + (py) * c)
  d.fillCircle(SKP(0, -6), 2, 1); d.drawLine(SKP(0, -4), SKP(0, 2), 1); d.drawLine(SKP(1, -4), SKP(1, 2), 1); d.drawLine(SKP(0, -3), SKP(5, -1), 1); d.drawLine(SKP(0, 2), SKP(-2, 6), 1); d.drawLine(SKP(1, 2), SKP(3, 6), 1);
  d.drawLine(SKP(-6, 7), SKP(7, 7), 1); d.drawLine(SKP(-6, 8), SKP(7, 8), 1);
#undef SKP
}
static void drawMissileG(uint32_t now) {
  for (int s = 0; s < 12; s++) if ((now / 400 + s) % 5) d.drawPixel((s * 23 + 9) & 127, 11 + (s * 7) % 34, 1);
  d.drawFastHLine(0, 62, 128, 1); d.fillTriangle(58, 62, 70, 62, 64, 55, 1); d.drawPixel(64, 58, 0);
  for (int c = 0; c < 4; c++) { int x = CITY_X[c] - 6; if (cities & (1 << c)) { d.fillRect(x, 56, 12, 6, 1); d.fillRect(x + 2, 52, 3, 4, 1); d.fillRect(x + 7, 50, 3, 6, 1); for (int w = 0; w < 3; w++) d.drawPixel(x + 2 + w * 4, 59, 0); } else { d.drawFastHLine(x, 61, 12, 1); d.drawPixel(x + 3, 60, 1); d.drawPixel(x + 8, 59, 1); } }
  for (int i = 0; i < 6; i++) if (goh[i]) { int x = (int)gox[i], y = (int)goy[i]; d.fillCircle(x, y, 2, 1); d.drawLine(x, y, x - (int)(gwd[i] * 22), y - (int)(mga[i] * 22), 1); d.drawPixel(x - (int)(gwd[i] * 33), y - (int)(mga[i] * 33), 1); }
  for (int m = 0; m < 2; m++) if (msp[m] >= 0) { float p = msp[m]; int x = 64 + (int)((msTx[m] - 64) * p), y = 56 + (int)((msTy[m] - 56) * p); d.drawLine(64, 56, x, y, 1); d.fillCircle(x, y, 1, 1); }
  for (int b = 0; b < 6; b++) if (boomT[b] >= 0) { int r = 2 + (int)(9 * sinf(boomT[b] * 3.1416f)); d.drawCircle((int)boomX[b], (int)boomY[b], r, 1); if (r > 4) d.drawCircle((int)boomX[b], (int)boomY[b], r - 3, 1); hatch((int)boomX[b] - r / 2, (int)boomY[b] - r / 2, r, r, 0); }
  int cx = (int)mxCross, cy = (int)myCross; d.drawCircle(cx, cy, 5, 1); d.drawFastHLine(cx - 8, cy, 5, 1); d.drawFastHLine(cx + 4, cy, 5, 1); d.drawFastVLine(cx, cy - 8, 5, 1); d.drawFastVLine(cx, cy + 4, 5, 1);
}
static void drawLaserG(uint32_t now) {
  static const int RY[2] = {24, 46};
  for (int x = -((int)(now / 20) % 16); x < 128; x += 16) { d.drawFastVLine(x, 11, 3, 1); d.drawFastVLine(x + 8, 57, 3, 1); }
  d.drawFastHLine(0, 10, 128, 1); d.drawFastHLine(0, 60, 128, 1);
  for (int r = 0; r < 2; r++) { for (int x = 30; x < 118; x += 6) d.drawPixel(x, RY[r], 1); d.fillRect(118, RY[r] - 6, 8, 12, 1); d.fillRect(119, RY[r] - 4, 4, 8, 0); d.drawPixel(121, RY[r], 1); d.fillRect(2, RY[r] - 2, 4, 4, 1); }
  if (lzPhase == 1) { if ((now / 120) % 2) { for (int x = 30; x < 118; x += 3) d.drawPixel(x, RY[lzRail], 1); d.setCursor(100, RY[lzRail] - 12); d.print("!"); } d.drawRect(116, RY[lzRail] - 8, 12, 16, 1); }
  if (lzPhase == 2) { int y = RY[lzRail]; d.fillRect(8, y - 2, 110, 5, 1); for (int x = 8; x < 118; x += 4) { d.drawPixel(x + (int)(now / 30) % 4, y - 4, 1); d.drawPixel(x + (int)(now / 25) % 4, y + 4, 1); } d.drawFastHLine(8, y, 110, 0); }
  int y = (int)gy; d.fillTriangle(16, y - 5, 16, y + 5, 30, y, 1); d.fillRect(19, y - 1, 5, 2, 0); d.fillRect(12, y - 3, 4, 6, 1); if ((now / 60) % 2) d.drawFastHLine(7, y, 5, 1);
  if (gAng > 0) { d.drawCircle(21, y, 11, 1); d.drawCircle(21, y, 10, 1); if ((now / 50) % 2) d.drawCircle(21, y, 9, 1); }
}
static void drawPacG(uint32_t now) {
  for (int r = 0; r < 7; r++) for (int c = 0; c < 16; c++) { int x = c * 8, y = 13 + r * 7;
    if (MAZE[r][c] == '#') { d.drawRect(x + 1, y + 1, 6, 5, 1); if (r > 0 && r < 6 && c > 0 && c < 15) d.drawPixel(x + 3, y + 3, 1); }
    else if (pdots[r] & (1 << c)) d.fillRect(x + 3, y + 3, 2, 2, 1); }
  float px = pc + PDX[pdir] * pprog, py = pr + PDY[pdir] * pprog; int X = (int)(px * 8 + 4), Y = (int)(13 + py * 7 + 3);
  d.fillCircle(X, Y, 3, 1); int m = (now / 110) % 3; if (m) { int ax = PDX[pdir] * 4, ay = PDY[pdir] * 4; int sx = PDY[pdir] * m, sy = PDX[pdir] * m; d.fillTriangle(X, Y, X + ax + sx, Y + ay + sy, X + ax - sx, Y + ay - sy, 0); }
  float gx = gc + PDX[gdr] * gprog, gy2 = gr + PDY[gdr] * gprog; int GX = (int)(gx * 8 + 4), GY = (int)(13 + gy2 * 7 + 3);
  d.fillCircle(GX, GY - 1, 3, 1); d.fillRect(GX - 3, GY - 1, 7, 4, 1); d.drawPixel(GX - 3, GY + 3, 0); d.drawPixel(GX, GY + 3, 0); d.drawPixel(GX + 3, GY + 3, 0);
  d.fillRect(GX - 2, GY - 2, 2, 2, 0); d.fillRect(GX + 1, GY - 2, 2, 2, 0); d.drawPixel(GX - 1 + PDX[gdr], GY - 2 + PDY[gdr] / 2, 1); d.drawPixel(GX + 2 + PDX[gdr], GY - 2 + PDY[gdr] / 2, 1);
  if (pTap) { d.fillRect(120, 11, 6, 2, 1); }
}
static void drawKnifeG(uint32_t now) {
  const int cx = 64, cy = 26, R = 13;
  d.fillCircle(cx, cy, R, 1); d.drawCircle(cx, cy, R - 3, 0); d.drawCircle(cx, cy, R - 7, 0); d.fillCircle(cx, cy, 2, 0);
  for (int g = 0; g < 4; g++) { float a = kLog + g * 1.5708f + 0.4f; d.drawLine(cx + (int)(3 * cosf(a)), cy + (int)(3 * sinf(a)), cx + (int)((R - 1) * cosf(a)), cy + (int)((R - 1) * sinf(a)), 0); }
  d.drawCircle(cx, cy, R + 1, 1);
  for (int i = 0; i < kN; i++) { float a = kA[i] + kLog; float c = cosf(a), s = sinf(a); int x0 = cx + (int)((R - 4) * c), y0 = cy + (int)((R - 4) * s), x1 = cx + (int)((R + 9) * c), y1 = cy + (int)((R + 9) * s);
    d.drawLine(x0, y0, x1, y1, 1); d.drawLine(x0 + 1, y0, x1 + 1, y1, 1); d.fillCircle(cx + (int)((R + 3) * c), cy + (int)((R + 3) * s), 1, 1); d.fillCircle(x1, y1, 1, 1); }
  if (kBounce > 0) { int ky = 40 + (int)(22 - kBounce) * 2; d.drawLine(63 + (int)(22 - kBounce) / 2, ky, 63 + (int)(22 - kBounce) / 2, ky + 9, 1); }
  else { int ky = kFly ? (int)kY : 58; d.drawLine(64, ky, 64, ky + 8, 1); d.drawLine(65, ky + 1, 65, ky + 7, 1); d.drawPixel(64, ky - 1, 1); d.drawFastHLine(62, ky + 9, 5, 1); d.fillRect(63, ky + 10, 3, 3, 1); }
  for (int i = 0; i < kNeed - kN; i++) { d.drawFastVLine(3 + i * 4, 50, 8, 1); d.drawFastHLine(2 + i * 4, 57, 3, 1); }
  char b[10]; snprintf(b, sizeof b, "LV %d", kLv); d.setCursor(100, 56); d.print(b);
}
static void drawSoulG(uint32_t now) {
  d.drawRect(22, 11, 84, 48, 1); d.drawRect(24, 13, 80, 44, 1);
  for (int i = 0; i < 6; i++) if (goh[i]) { int x = (int)gox[i], y = (int)goy[i];
    if (goh[i] == 1) { d.fillCircle(x, y, 2, 1); d.drawPixel(x, y - 3, 1); d.drawPixel(x - 3, y, 1); d.drawPixel(x + 3, y, 1); d.drawPixel(x, y + 3, 1); }
    else { d.fillRect(x - 1, y - 5, 3, 10, 1); d.fillRect(x - 2, y - 6, 5, 2, 1); d.fillRect(x - 2, y + 4, 5, 2, 1); d.drawPixel(x, y - 2, 0); d.drawPixel(x, y + 2, 0); } }
  if (now > soulInv || ((now / 90) & 1)) { int x = (int)soulX; d.fillCircle(x - 2, 50, 2, 1); d.fillCircle(x + 2, 50, 2, 1); d.fillTriangle(x - 4, 51, x + 4, 51, x, 55, 1); d.drawPixel(x - 2, 49, 0); }
  d.drawFastHLine(26 + (int)(soulX - 28) / 3, 58, 3, 1);
}
static void drawSnakeG(uint32_t now) {
  for (int i = 0; i < 128; i += 8) d.drawPixel(i, 12, 1); d.drawFastHLine(0, 11, 128, 1);
  for (int i = snLen - 1; i >= 0; i--) { int x = snx[i] * 4, y = 12 + sny[i] * 4; if (i == 0) { d.fillRect(x, y, 4, 4, 1); d.drawPixel(x + 1 + (PDX[snDir] > 0), y + 1 + (PDY[snDir] > 0), 0); } else { d.fillRect(x, y, 3, 3, 1); if (i & 1) d.drawPixel(x + 1, y + 1, 0); } }
  int fx = fdX * 4, fy = 12 + fdY * 4; bool bl = (now / 200) & 1; d.drawRect(fx, fy, 4, 4, 1); if (bl) d.drawPixel(fx + 1, fy + 1, 1); d.drawPixel(fx + 2, fy - 1, 1);
}
static void drawWhackG(uint32_t now) {
  static const int HX[3] = {24, 64, 104}, HY[2] = {34, 55};
  d.drawFastHLine(0, 62, 128, 1);
  for (int h = 0; h < 6; h++) { int x = HX[h % 3], y = HY[h / 3];
    if (wmUp == h) { int el = (int)(now - wmUpAt); int up = el < 250 ? el * 11 / 250 : 11; d.fillRect(x - 7, y - up, 15, up, 1); d.fillCircle(x, y - up + 2, 7, 1);
      if (up > 7) { d.fillRect(x - 4, y - up, 2, 2, 0); d.fillRect(x + 3, y - up, 2, 2, 0); d.fillRect(x - 1, y - up + 3, 3, 2, 0); d.drawFastHLine(x - 3, y - up + 6, 7, 0); } }
    d.fillRect(x - 11, y, 23, 2, 0); d.drawFastHLine(x - 10, y, 21, 1); d.drawFastHLine(x - 8, y + 1, 17, 1); d.drawFastHLine(x - 6, y + 2, 13, 1);
    if (wmHitHole == h && now - wmHitAt < 300) { d.drawPixel(x - 10, y - 10, 1); d.drawPixel(x + 10, y - 10, 1); d.drawLine(x - 9, y - 14, x - 5, y - 11, 1); d.drawLine(x + 9, y - 14, x + 5, y - 11, 1); } }
  int cx = HX[wmCur % 3], cy = HY[wmCur / 3]; int bob = (now / 120) & 1;
  d.drawLine(cx + 3, cy - 16 + bob, cx + 12, cy - 8 + bob, 1); d.drawLine(cx + 4, cy - 16 + bob, cx + 13, cy - 8 + bob, 1); d.fillRect(cx - 6, cy - 19 + bob, 11, 6, 1); d.drawPixel(cx - 4, cy - 17 + bob, 0);
  d.drawFastHLine(cx - 8, cy + 4, 4, 1); d.drawFastHLine(cx + 5, cy + 4, 4, 1);
}
static void drawStackG(uint32_t now) {
  int vis0 = tkN > 9 ? tkN - 9 : 0;
  for (int i = vis0; i < tkN; i++) { int y = 58 - (i - vis0) * 5, x = tkX[i], w = tkW[i]; d.fillRect(x, y, w, 4, 1); if (w > 4) { d.drawFastHLine(x + 1, y + 1, w - 2, 0); for (int q = x + 2; q < x + w - 2; q += 3) d.drawPixel(q, y + 1, 1); } }
  d.drawFastHLine(0, 62, 128, 1);
  if (pcOn) d.fillRect((int)pcX, (int)pcY, (int)pcW, 4, 1);
  if (gmSt == 1) { int y = 58 - (tkN - vis0) * 5; int w = tkW[tkN - 1]; int x = (int)tkPos; d.fillRect(x, y, w, 4, 1); d.drawFastHLine(x + 1, y + 1, w - 2 > 0 ? w - 2 : 0, 0); if ((now / 250) & 1) { d.drawPixel(x + w / 2, y - 2, 1); d.drawPixel(x + w / 2, y - 4, 1); } }
}
static void drawFruitG(uint32_t now) {
  d.drawFastHLine(0, 62, 128, 1);
  for (int i = 0; i < 6; i++) if (goh[i]) { int x = (int)gox[i], y = (int)goy[i];
    if (goh[i] == 1) { d.fillCircle(x, y, 4, 1); d.drawPixel(x - 1, y - 1, 0); d.drawLine(x, y - 4, x + 2, y - 7, 1); d.drawPixel(x + 3, y - 6, 1); }
    else if (goh[i] == 2) { d.fillCircle(x - 3, y + 1, 3, 1); d.fillCircle(x + 3, y + 1, 3, 1); d.drawLine(x - 3, y - 2, x, y - 7, 1); d.drawLine(x + 3, y - 2, x, y - 7, 1); }
    else { d.fillCircle(x, y, 4, 1); d.drawFastHLine(x - 3, y, 7, 0); d.drawFastVLine(x, y - 3, 7, 0); d.drawPixel(x, y, 1); } }
  int bx = (int)fcX; d.fillRect(bx - 11, 55, 23, 2, 1); for (int r = 0; r < 5; r++) d.drawFastHLine(bx - 10 + r, 57 + r, 21 - 2 * r, 1);
  for (int x = bx - 8; x < bx + 8; x += 4) d.drawFastVLine(x, 57, 4, 0); d.drawFastHLine(bx - 8, 59, 17, 0);
  if (gHeld) { d.setCursor(bx - 9, 47); }
}
// ---------- 3 games played with the 3 buttons (gKeys: bit0 UP, bit1 DOWN, bit2 SELECT) ----------
// ---------- GTA - NEW YORK: open world (top-down with roofs lifted for a 3D look). UP/DOWN turn, hold OK = go (hold longer = sprint / nitro), tap OK = shoot (stopped in a car = get out), 2 quick taps = switch character ----------
static const float DXT[16] = {1, .92f, .71f, .38f, 0, -.38f, -.71f, -.92f, -1, -.92f, -.71f, -.38f, 0, .38f, .71f, .92f};
static const float DYT[16] = {0, .38f, .71f, .92f, 1, .92f, .71f, .38f, 0, -.38f, -.71f, -.92f, -1, -.92f, -.71f, -.38f};
static float cpx, cpy, cSpd, cMx, cMy, cCx, cCy, cHPf, cSta, cPkg; static int cdir, cWanted, cWep, cCarT, cMType, cMi, cRace; static bool cInCar, cMOn, cCrate, cTired;
static int cChar = 0;   // 0 Arno (cap)  1 Mia (ponytail, fast)  2 Rex (shades, tough)  3 Zed (hood, quick hands) - kept between games
static uint32_t cWantT, cShootAt, cHitAt, cMEnd, cNextM, cWepT, cMsgT, cSelAt, cTurnAt, cTap2; static char cMsg[24];
static struct { float x, y, dx, dy; int life; } cB[4];
static struct { float x, y, vx, vy; bool alive; uint32_t t; } cCiv[8];
static struct { float x, y, vx, vy; bool alive; uint8_t kind; } cCar[7];   // 0-4 traffic, 5-6 police
static struct { float x, y, vx, vy; int hp; bool alive; } cBoss;
// 30 missions: 0 pizza run, 1 taxi, 2 hit, 3 police chase, 4 damaged delivery, 5 boss fight, 6 street race (3 checkpoints)
static const uint8_t CM_T[30] = {0, 1, 2, 0, 4, 6, 3, 2, 1, 5, 0, 4, 6, 3, 2, 1, 4, 3, 6, 5, 2, 0, 4, 3, 6, 2, 1, 3, 4, 5};
static const uint8_t CM_S[7] = {70, 70, 70, 55, 75, 90, 60};
static const char* const CM_N[7] = {"PIZZA", "TAXI", "HIT", "CHASE", "DELIVER", "BOSS", "RACE"};
static const char* const CH_N[4] = {"ARNO: CAP", "MIA: FAST", "REX: TOUGH", "ZED: GUNNER"};
static float cwd(float a, float b) { float v = a - b; while (v > 256) v -= 512; while (v < -256) v += 512; return v; }
static float cwr(float a) { while (a < 0) a += 512; while (a >= 512) a -= 512; return a; }
static bool cSolid(float x, float y) { int ix = ((int)cwr(x)) & 63, iy = ((int)cwr(y)) & 63; return ix >= 16 && iy >= 16; }
static void cRoad(float &x, float &y, float &vx, float &vy, float sp) {
  bool vert = random(0, 2); float k = random(0, 8) * 64 + 8 + (random(0, 2) ? -3 : 3), o = random(0, 512);
  if (vert) { x = k; y = o; vx = 0; vy = random(0, 2) ? sp : -sp; } else { y = k; x = o; vy = 0; vx = random(0, 2) ? sp : -sp; }
}
static void cSay(const char *m, uint32_t now) { strlcpy(cMsg, m, sizeof cMsg); cMsgT = now + 1600; }
static void cWant(int n, uint32_t now) { cWanted += n; if (cWanted > 3) cWanted = 3; cWantT = now + 16000; }
static bool cDmg(float a, uint32_t now) { if (cChar == 2) a *= 0.7f; cHPf -= a; if (cHPf <= 0) { cHPf = 0; cSay("WASTED", now); gmDie(now); return true; } return false; }
static void cPick(float &x, float &y) { for (int t = 0; t < 8; t++) { x = random(0, 8) * 64 + 8; y = random(0, 8) * 64 + 8; if (fabsf(cwd(x, cpx)) + fabsf(cwd(y, cpy)) > 120) break; } }
static void cNewMission(uint32_t now) {
  cMType = CM_T[cMi]; cMOn = true; int secs = CM_S[cMType] - cMi / 2; if (secs < 35) secs = 35; cMEnd = now + 1000UL * secs; cRace = 0; cPkg = 100;
  cPick(cMx, cMy);
  if (cMType == 2) { cCiv[0].x = cMx; cCiv[0].y = cMy; cCiv[0].vx = cCiv[0].vy = 0; cCiv[0].alive = true; cCiv[0].t = now + 999999; }
  if (cMType == 3) { cWanted = 3; cWantT = now + 150000; }
  if (cMType == 4) { cInCar = true; cCarT = 0; cSpd = 0; }
  if (cMType == 5) { cBoss.x = cMx; cBoss.y = cMy; cBoss.vx = cBoss.vy = 0; cBoss.hp = 8 + (cMi / 10) * 4; cBoss.alive = true; cWep = 2; cWepT = now + 90000; }
  char b[24]; snprintf(b, sizeof b, "M%d %s", cMi + 1, CM_N[cMType]); cSay(b, now);
}
static void cashIn(int n, uint32_t now) { gmScore += n; if (gmScore > gmHi[gmId]) gmHi[gmId] = gmScore; gmDirty = true; (void)now; }
static void cityBegin(uint32_t now) {
  cpx = 8; cpy = 8; cdir = 0; cSpd = 0; cInCar = false; cCarT = 0; cHPf = 100; cSta = 100; cTired = false; cWanted = 0; cWep = 0; cWantT = 0; cShootAt = 0; cHitAt = 0; cCrate = false; cMsgT = 0; cSelAt = 0; cTurnAt = 0; cTap2 = 0; cMi = 0; cBoss.alive = false;
  for (int i = 0; i < 4; i++) cB[i].life = 0;
  for (int i = 0; i < 8; i++) { cRoad(cCiv[i].x, cCiv[i].y, cCiv[i].vx, cCiv[i].vy, 0.25f); cCiv[i].alive = true; cCiv[i].t = now + random(500, 4000); }
  for (int i = 0; i < 7; i++) { cCar[i].alive = i < 5; cCar[i].kind = i < 5 ? i % 3 : 5; cRoad(cCar[i].x, cCar[i].y, cCar[i].vx, cCar[i].vy, 0.7f + (i % 3) * 0.12f); }
  cMOn = false; cNextM = now + 400; cNewMission(now);
}
static void cFire(uint32_t now) {
  uint32_t cd = cWep == 2 ? 130 : cWep == 1 ? 650 : 360; if (cChar == 3) cd = cd * 3 / 4; if (now < cShootAt) return; cShootAt = now + cd; int n = cWep == 1 ? 3 : 1;
  for (int j = 0; j < n; j++) { int s = -1; for (int i = 0; i < 4; i++) if (cB[i].life <= 0) { s = i; break; } if (s < 0) return;
    int dr = (cdir + (n == 3 ? j - 1 : 0) + 16) & 15; cB[s].x = cpx; cB[s].y = cpy; cB[s].dx = DXT[dr] * 3.2f; cB[s].dy = DYT[dr] * 3.2f; cB[s].life = 20; }
}
static void cMissionEnd(bool ok, uint32_t now) {
  cMOn = false;
  if (!ok) { cNextM = now + 1500; if (cMType == 2) cCiv[0].t = now; cBoss.alive = false; return; }
  int left = cMEnd > now ? (int)((cMEnd - now) / 1500) : 0, r = 40 + cMi * 5 + left; if (cMType == 5) r *= 3; if (cMType == 4) r = r * cPkg / 100 + 20;
  cashIn(r, now); cHPf += 25; if (cHPf > 100) cHPf = 100; cSta = 100; char b[24]; snprintf(b, sizeof b, "M%d DONE +$%d", cMi + 1, r); cSay(b, now);
  if (cMType == 3) cWanted = 0; if (cMType == 2) { cCiv[0].alive = false; cCiv[0].t = now + 2000; } cBoss.alive = false;
  cMi++; if (cMi >= 30) { cMi = 0; cashIn(1000, now); cSay("NEW YORK CLEARED +1000", now); }
  cNextM = now + 1400; cCx = (floorf(cpx / 64) + (random(0, 2) ? 1 : 0)) * 64 + 8; cCy = (floorf(cpy / 64) + (random(0, 2) ? 1 : 0)) * 64 + 8; cCrate = true;
}
static void stepCity(float k, uint32_t now, uint8_t edge, uint8_t rel) {
  if (edge & 4) cSelAt = now;
  bool go = (gKeys & 4) && now - cSelAt > 170;
  if ((rel & 4) && now - cSelAt <= 170) {
    if (cWep == 0 && cSpd < 0.3f && cTap2 && now - cTap2 < 320) { cChar = (cChar + 1) & 3; cSay(CH_N[cChar], now); cTap2 = 0; }   // 2 quick taps = next character
    else { cTap2 = now; if (cInCar && cSpd < 0.2f) { cInCar = false; cSay("ON FOOT", now); } else cFire(now); }
  }
  if ((gKeys & 3) && now - cTurnAt > 75) { if (gKeys & 1) cdir = (cdir + 15) & 15; if (gKeys & 2) cdir = (cdir + 1) & 15; cTurnAt = now; }
  bool spr = go && now - cSelAt > 650 && cSta > 0 && !cTired;   // hold longer = sprint / nitro, drains the stamina bar
  if (spr) { cSta -= 0.55f * k; if (cSta <= 0) { cSta = 0; cTired = true; cSay("OUT OF BREATH", now); } } else { cSta += (cChar == 1 ? 0.4f : 0.25f) * k; if (cSta > 100) cSta = 100; if (cTired && cSta > 30) cTired = false; }
  float mx = cInCar ? (cCarT == 1 ? 2.1f : cCarT == 2 ? 1.2f : 1.6f) : (cChar == 1 ? 0.8f : 0.7f);
  if (cInCar && cMOn && cMType == 4) mx *= 0.8f;   // the damaged delivery car is slow
  if (spr) mx *= cInCar ? 1.3f : 1.55f;
  cSpd += (go ? 0.06f : -0.05f) * k; if (cSpd < 0) cSpd = 0; if (cSpd > mx) cSpd = mx;
  float nx = cpx + DXT[cdir] * cSpd * k, ny = cpy + DYT[cdir] * cSpd * k;
  if (!cSolid(nx, ny)) { cpx = cwr(nx); cpy = cwr(ny); } else { if (cInCar && cSpd > 0.9f && cMOn && cMType == 4) { cPkg -= 15; cSay("CRASH! PKG DAMAGED", now); } cSpd = 0; }
  cHPf += 0.015f * k; if (cHPf > 100) cHPf = 100;
  if (cWep && now > cWepT) { cWep = 0; cSay("PISTOL", now); }
  // bullets
  for (int i = 0; i < 4; i++) if (cB[i].life > 0) { cB[i].life--; cB[i].x = cwr(cB[i].x + cB[i].dx * k); cB[i].y = cwr(cB[i].y + cB[i].dy * k); if (cSolid(cB[i].x, cB[i].y)) { cB[i].life = 0; continue; }
    for (int c = 0; c < 8; c++) if (cCiv[c].alive && fabsf(cwd(cCiv[c].x, cB[i].x)) < 4 && fabsf(cwd(cCiv[c].y, cB[i].y)) < 4) { cCiv[c].alive = false; cCiv[c].t = now + 5000; cB[i].life = 0; cashIn(10, now); cWant(1, now); }
    if (cBoss.alive && fabsf(cwd(cBoss.x, cB[i].x)) < 8 && fabsf(cwd(cBoss.y, cB[i].y)) < 8) { cB[i].life = 0; cBoss.hp--; if (cBoss.hp <= 0) { cBoss.alive = false; cSay("BOSS DOWN!", now); } }
    for (int c = 0; c < 7; c++) if (cCar[c].alive && fabsf(cwd(cCar[c].x, cB[i].x)) < 6 && fabsf(cwd(cCar[c].y, cB[i].y)) < 6) { cCar[c].alive = false; cB[i].life = 0; if (c >= 5) { cashIn(25, now); cWant(1, now); cSay("COP DOWN +$25", now); } else cWant(1, now); } }
  // civilians
  for (int c = 0; c < 8; c++) {
    if (!cCiv[c].alive) { if (now > cCiv[c].t) { cRoad(cCiv[c].x, cCiv[c].y, cCiv[c].vx, cCiv[c].vy, 0.25f); cCiv[c].alive = true; cCiv[c].t = now + 3000; } continue; }
    if (c == 0 && cMOn && cMType == 2) continue;
    float px = cCiv[c].x + cCiv[c].vx * k, py = cCiv[c].y + cCiv[c].vy * k;
    if (cSolid(px, py) || now > cCiv[c].t) { float sp = 0.25f; if (random(0, 2)) { cCiv[c].vx = random(0, 2) ? sp : -sp; cCiv[c].vy = 0; } else { cCiv[c].vy = random(0, 2) ? sp : -sp; cCiv[c].vx = 0; } cCiv[c].t = now + random(1500, 5000); }
    else { cCiv[c].x = cwr(px); cCiv[c].y = cwr(py); }
    if (cInCar && cSpd > 0.6f && fabsf(cwd(cCiv[c].x, cpx)) < 5 && fabsf(cwd(cCiv[c].y, cpy)) < 5) { cCiv[c].alive = false; cCiv[c].t = now + 5000; cashIn(5, now); cWant(1, now); cSay("RUN OVER +$5", now); if (cMOn && cMType == 4) cPkg -= 10; }
  }
  // boss: chases you and rams
  if (cBoss.alive) {
    float sp = 0.55f + 0.04f * (cMi / 10), dx = cwd(cpx, cBoss.x), dy = cwd(cpy, cBoss.y); bool hx = fabsf(dx) > fabsf(dy);
    float tvx = hx ? (dx > 0 ? sp : -sp) : 0, tvy = hx ? 0 : (dy > 0 ? sp : -sp);
    if (!cSolid(cBoss.x + tvx * 6, cBoss.y + tvy * 6)) { cBoss.vx = tvx; cBoss.vy = tvy; } else if (!cSolid(cBoss.x + (hx ? 0 : sp) * 6, cBoss.y + (hx ? sp : 0) * 6)) { cBoss.vx = hx ? 0 : sp; cBoss.vy = hx ? sp : 0; }
    float px = cBoss.x + cBoss.vx * k, py = cBoss.y + cBoss.vy * k; if (!cSolid(px, py)) { cBoss.x = cwr(px); cBoss.y = cwr(py); }
    cMx = cBoss.x; cMy = cBoss.y;
    if (fabsf(cwd(cBoss.x, cpx)) < 9 && fabsf(cwd(cBoss.y, cpy)) < 9 && now > cHitAt) { cHitAt = now + 1000; cSpd = 0; cSay("BOSS HIT!", now); if (cDmg(22, now)) return; }
  }
  // cars + police
  int cops = cWanted > 2 ? 2 : (cWanted ? 1 : 0);
  for (int c = 0; c < 7; c++) {
    if (c >= 5) { if (c - 5 >= cops) { cCar[c].alive = false; continue; } if (!cCar[c].alive) { cRoad(cCar[c].x, cCar[c].y, cCar[c].vx, cCar[c].vy, 0.8f); cCar[c].x = cwr(cpx + (random(0, 2) ? 140 : -140)); cCar[c].alive = true; } }
    else if (!cCar[c].alive) { if (random(0, 400) == 0) { cRoad(cCar[c].x, cCar[c].y, cCar[c].vx, cCar[c].vy, 0.7f); cCar[c].alive = true; } continue; }
    float sp = c >= 5 ? 0.85f + 0.1f * cWanted : 0.75f;
    if (c >= 5) { float dx = cwd(cpx, cCar[c].x), dy = cwd(cpy, cCar[c].y); bool hx = fabsf(dx) > fabsf(dy);
      float tvx = hx ? (dx > 0 ? sp : -sp) : 0, tvy = hx ? 0 : (dy > 0 ? sp : -sp); if (!cSolid(cCar[c].x + tvx * 6, cCar[c].y + tvy * 6)) { cCar[c].vx = tvx; cCar[c].vy = tvy; } else if (!cSolid(cCar[c].x + (hx ? 0 : sp) * 6, cCar[c].y + (hx ? sp : 0) * 6)) { cCar[c].vx = hx ? 0 : sp; cCar[c].vy = hx ? sp : 0; } }
    float px = cCar[c].x + cCar[c].vx * k, py = cCar[c].y + cCar[c].vy * k;
    if (cSolid(px + (cCar[c].vx > 0 ? 5 : cCar[c].vx < 0 ? -5 : 0), py + (cCar[c].vy > 0 ? 5 : cCar[c].vy < 0 ? -5 : 0))) { float v = 0.75f; if (cCar[c].vx != 0) { cCar[c].vx = 0; cCar[c].vy = random(0, 2) ? v : -v; } else { cCar[c].vy = 0; cCar[c].vx = random(0, 2) ? v : -v; } }
    else { cCar[c].x = cwr(px); cCar[c].y = cwr(py); }
    if (fabsf(cwd(cCar[c].x, cpx)) < 7 && fabsf(cwd(cCar[c].y, cpy)) < 7) {
      if (c < 5 && !cInCar && go) { cInCar = true; cCarT = cCar[c].kind; cCar[c].alive = false; cWant(1, now); cSay(cCarT == 1 ? "SPORTS CAR!" : cCarT == 2 ? "TRUCK!" : "SEDAN!", now); }
      else if (now > cHitAt) { cHitAt = now + 1300; cSpd = 0; cSay(c >= 5 ? "BUSTED?!" : "OUCH!", now); if (cMOn && cMType == 4) { cPkg -= 20; } if (cDmg(c >= 5 ? 18 : 12, now)) return; }
    }
  }
  if (cWanted && now > cWantT && !(cMOn && cMType == 3)) { cWanted--; cWantT = now + 14000; }
  // crate pickup
  if (cCrate && fabsf(cwd(cCx, cpx)) < 8 && fabsf(cwd(cCy, cpy)) < 8) { cCrate = false; int r = random(0, 3); if (r == 2) { cHPf = 100; cSay("MEDKIT!", now); } else { cWep = 1 + r; cWepT = now + 40000; cSay(cWep == 1 ? "SHOTGUN!" : "SMG!", now); } }
  // mission
  if (!cMOn) { if (now > cNextM) cNewMission(now); return; }
  if (cMType == 4 && cPkg <= 0) { cSay("PACKAGE LOST", now); cMissionEnd(false, now); return; }
  bool at = fabsf(cwd(cMx, cpx)) < 11 && fabsf(cwd(cMy, cpy)) < 11;
  if (cMType == 2) { if (!cCiv[0].alive) { cMissionEnd(true, now); return; } }
  else if (cMType == 5) { if (!cBoss.alive) { cMissionEnd(true, now); return; } }
  else if (at && (cMType == 0 || cMType == 3 || cInCar)) {
    if (cMType == 6 && ++cRace < 3) { cPick(cMx, cMy); cMEnd += 9000; char b[24]; snprintf(b, sizeof b, "CHECKPOINT %d/3", cRace + 1); cSay(b, now); }
    else { cMissionEnd(true, now); return; }
  }
}   // no time-out fail anymore: cMEnd only still counts down for the speed bonus payout, never ends the mission
static void cBody(int sx, int sy, int dir, int len, int wid, bool fill) {
  float fx = DXT[dir] * len / 2, fy = DYT[dir] * len / 2, px = -DYT[dir], py = DXT[dir];
  for (int w = -wid / 2; w <= wid / 2; w++) { if (!fill && w != -wid / 2 && w != wid / 2) continue; d.drawLine((int)(sx - fx + px * w), (int)(sy - fy + py * w), (int)(sx + fx + px * w), (int)(sy + fy + py * w), 1); }
  if (!fill) d.drawLine((int)(sx + fx - px * wid / 2), (int)(sy + fy - py * wid / 2), (int)(sx + fx + px * wid / 2), (int)(sy + fy + py * wid / 2), 1);
}
static int cDirOf(float vx, float vy) { return vx > 0 ? 0 : vx < 0 ? 8 : vy > 0 ? 4 : 12; }
static void cPerson(int x, int y, int dir, int ch, uint32_t now, bool armed) {   // the player on foot: head, shoulders, legs and a character-specific look
  float fx = DXT[dir], fy = DYT[dir], px = -fy, py = fx;
  d.drawLine((int)(x - px * 3 - fx), (int)(y - py * 3 - fy), (int)(x + px * 3 - fx), (int)(y + py * 3 - fy), 1);   // shoulders
  int st = (cSpd > 0.1f) ? (int)((now / 130) & 1) * 2 - 1 : 0;   // leg swing while walking
  d.drawPixel((int)(x - fx * 3 + px * st), (int)(y - fy * 3 + py * st), 1); d.drawPixel((int)(x - fx * 3 - px * st), (int)(y - fy * 3 - py * st), 1);
  d.fillCircle(x, y, ch == 2 ? 3 : 2, 1);
  if (ch == 0) { d.drawLine((int)(x + fx * 2 + px), (int)(y + fy * 2 + py), (int)(x + fx * 4 - px), (int)(y + fy * 4 - py), 1); d.drawLine((int)(x + fx * 3), (int)(y + fy * 3), (int)(x + fx * 4), (int)(y + fy * 4), 1); }   // cap brim
  else if (ch == 1) { d.drawLine((int)(x - fx * 2), (int)(y - fy * 2), (int)(x - fx * 4 + px * ((now / 200) & 1)), (int)(y - fy * 4 + py * ((now / 200) & 1)), 1); d.drawPixel((int)(x - fx * 5), (int)(y - fy * 5), 1); }   // ponytail
  else if (ch == 2) d.drawPixel((int)(x + fx * 2), (int)(y + fy * 2), 0);   // shades
  else d.drawCircle(x, y, 4, 1);   // hood
  if (armed) d.drawLine((int)(x + fx * 3 + px * 3), (int)(y + fy * 3 + py * 3), (int)(x + fx * 6 + px * 3), (int)(y + fy * 6 + py * 3), 1);
}
static void drawCity(uint32_t now) {
  const int CX = 64, CY = 36; int bx = (int)floorf(cpx / 64), by = (int)floorf(cpy / 64);
  for (int i = -1; i <= 2; i++) for (int j = -1; j <= 1; j++) {   // building blocks, roofs shifted away from the camera = fake height
    int x0 = CX + (bx + i) * 64 + 16 - (int)cpx, y0 = CY + (by + j) * 64 + 16 - (int)cpy; if (x0 > 127 || x0 + 48 < 0 || y0 > 63 || y0 + 48 < 9) continue;
    int rx = x0 + (x0 + 24 - CX) / 8, ry = y0 + (y0 + 24 - CY) / 8;
    d.drawRect(x0, y0, 48, 48, 1); d.drawLine(x0, y0, rx, ry, 1); d.drawLine(x0 + 47, y0, rx + 47, ry, 1); d.drawLine(x0, y0 + 47, rx, ry + 47, 1); d.drawLine(x0 + 47, y0 + 47, rx + 47, ry + 47, 1);
    d.drawRect(rx, ry, 48, 48, 1); for (int a = 0; a < 5; a++) for (int b = 0; b < 3; b++) d.drawPixel(rx + 6 + a * 9, ry + 10 + b * 14, 1);
  }
  for (int i = -1; i <= 2; i++) { int x = CX + (bx + i) * 64 + 8 - (int)cpx; for (int y = 9 - ((int)cpy & 15); y < 64; y += 16) d.drawFastVLine(x, y, 6, 1); }
  for (int j = -1; j <= 1; j++) { int y = CY + (by + j) * 64 + 8 - (int)cpy; if (y < 9 || y > 63) continue; for (int x = -((int)cpx & 15); x < 128; x += 16) d.drawFastHLine(x, y, 6, 1); }
  if (cCrate) { int sx = CX + (int)cwd(cCx, cpx), sy = CY + (int)cwd(cCy, cpy); d.drawRect(sx - 3, sy - 3, 7, 7, 1); d.drawPixel(sx, sy, 1); d.drawLine(sx - 3, sy - 3, sx + 3, sy + 3, 1); }
  for (int c = 0; c < 8; c++) if (cCiv[c].alive) { int sx = CX + (int)cwd(cCiv[c].x, cpx), sy = CY + (int)cwd(cCiv[c].y, cpy); if (sx < 0 || sx > 127 || sy < 9 || sy > 63) continue;
    if (c == 0 && cMOn && cMType == 2) { if ((now / 250) & 1) { d.drawCircle(sx, sy, 5, 1); } d.drawLine(sx - 2, sy - 2, sx + 2, sy + 2, 1); d.drawLine(sx - 2, sy + 2, sx + 2, sy - 2, 1); } else { d.fillRect(sx - 1, sy - 1, 2, 2, 1); d.drawPixel(sx, sy - 2, 1); } }
  for (int c = 0; c < 7; c++) if (cCar[c].alive) { int sx = CX + (int)cwd(cCar[c].x, cpx), sy = CY + (int)cwd(cCar[c].y, cpy); if (sx < -6 || sx > 133 || sy < 5 || sy > 68) continue;
    int dr = cDirOf(cCar[c].vx, cCar[c].vy); cBody(sx, sy, dr, c >= 5 ? 9 : 8 + (cCar[c].kind == 2 ? 3 : 0), 5, c >= 5 && ((now / 150) & 1)); if (c >= 5) d.drawPixel(sx, sy - 4, 1); }
  if (cBoss.alive) { int sx = CX + (int)cwd(cBoss.x, cpx), sy = CY + (int)cwd(cBoss.y, cpy);
    if (sx > -8 && sx < 136 && sy > 5 && sy < 70) { cBody(sx, sy, cDirOf(cBoss.vx, cBoss.vy), 13, 7, (now / 200) & 1); d.drawRect(sx - 6, sy - 7, 13, 3, 1); d.fillRect(sx - 5, sy - 6, cBoss.hp * 11 / (8 + (cMi / 10) * 4) + 1, 1, 1); } }
  for (int i = 0; i < 4; i++) if (cB[i].life > 0) d.fillRect(CX + (int)cwd(cB[i].x, cpx), CY + (int)cwd(cB[i].y, cpy), 2, 2, 1);
  if (cInCar) { cBody(CX, CY, cdir, cCarT == 2 ? 11 : 9, cCarT == 1 ? 3 : 5, true); d.drawPixel(CX + (int)(DXT[cdir] * 6), CY + (int)(DYT[cdir] * 6), 1);
    if (cMOn && cMType == 4) { d.drawPixel(CX - (int)(DXT[cdir] * 6) + random(-2, 3), CY - (int)(DYT[cdir] * 6) - 2 - (int)((now / 90) % 3), 1); } }   // smoke from the damaged car
  else cPerson(CX, CY, cdir, cChar, now, true);
  if (cMOn) { float dx = cwd(cMx, cpx), dy = cwd(cMy, cpy);
    if (fabsf(dx) < 58 && fabsf(dy) < 26 && cMType != 2 && cMType != 5) { int sx = CX + (int)dx, sy = CY + (int)dy; if ((now / 200) & 1) d.drawCircle(sx, sy, 7, 1); d.drawCircle(sx, sy, 3, 1); }
    else { float t = fminf(58.0f / (fabsf(dx) + 0.01f), 25.0f / (fabsf(dy) + 0.01f)); int ax = CX + (int)(dx * t), ay = CY + (int)(dy * t); d.fillCircle(ax, ay, 2, 1); d.drawLine(ax, ay, ax - (int)(dx * t * 0.12f), ay - (int)(dy * t * 0.12f), 1); } }
  // bottom bar: health + stamina, then the mission line
  d.fillRect(0, 55, 128, 9, 0); d.drawFastHLine(0, 55, 128, 1);
  d.drawPixel(1, 57, 1); d.drawPixel(3, 57, 1); d.drawFastHLine(0, 58, 5, 1); d.drawFastHLine(1, 59, 3, 1); d.drawPixel(2, 60, 1);   // heart
  d.drawRect(8, 57, 34, 4, 1); d.fillRect(9, 58, (int)(cHPf * 32 / 100), 2, 1);
  d.drawLine(3, 61, 1, 62, 1); d.drawLine(1, 62, 4, 62, 1); d.drawLine(4, 62, 2, 63, 1);   // stamina bolt
  d.drawRect(8, 61, 34, 3, 1); d.fillRect(9, 62, (int)(cSta * 32 / 100), 1, (cTired && ((now / 150) & 1)) ? 0 : 1);
  d.setTextColor(1);
  d.setCursor(46, 57);
  if (cMOn) { char b[24]; int dist = (int)(fabsf(cwd(cMx, cpx)) + fabsf(cwd(cMy, cpy))), s = (int)((cMEnd > now ? cMEnd - now : 0) / 1000);
    if (cMType == 4) snprintf(b, sizeof b, "PKG%d%% %ds", (int)cPkg, s); else if (cMType == 5) snprintf(b, sizeof b, "BOSS %d  %ds", cBoss.hp, s); else if (cMType == 6) snprintf(b, sizeof b, "R%d/3 %ds %dm", cRace + 1, s, dist); else snprintf(b, sizeof b, "%s %ds %dm", CM_N[cMType], s, dist);
    d.print(b); }
  else d.print("NEXT MISSION");
  if (now < cMsgT) { int w = (int)strlen(cMsg) * 6 + 6; d.fillRect(64 - w / 2, 11, w, 11, 0); d.drawRect(64 - w / 2, 11, w, 11, 1); d.setCursor(67 - w / 2, 13); d.print(cMsg); }
}
// ---------- Soul Fight: original turn-based fight with a bone-dodging soul (UP = left, DOWN = right, OK = jump / choose) ----------
static int sfPh, sfSel, sfSub, sfHP, sfMHP, sfAct, sfItems; static float sfX, sfY, sfVy, sfBar; static int8_t sfBd; static uint32_t sfT, sfHitAt, sfMsgAt, sfSpawn; static char sfMsg[24];
static struct { float x; int h; bool top; bool on; } sfB[5];
static void sfSay(const char *m, uint32_t now) { strlcpy(sfMsg, m, sizeof sfMsg); sfMsgAt = now; }
static void soulBegin(uint32_t now) { sfPh = 0; sfSel = 0; sfSub = 0; sfHP = 20; sfMHP = 24; sfAct = 0; sfItems = 3; sfBar = 0; sfBd = 1; sfHitAt = 0; for (int i = 0; i < 5; i++) sfB[i].on = false; sfSay("Blobby blocks the way!", now); }
static void sfDodgeStart(uint32_t now) { sfPh = 4; sfT = now + 5000; sfX = 64; sfY = 52; sfVy = 0; sfSpawn = now + 400; for (int i = 0; i < 5; i++) sfB[i].on = false; }
static void stepSoul(float k, uint32_t now, uint8_t edge) {
  if (sfPh == 0) { if (edge & 1) sfSel = (sfSel + 3) & 3; if (edge & 2) sfSel = (sfSel + 1) & 3;
    if (edge & 4) { if (sfSel == 0) { sfPh = 1; sfBar = 0; sfBd = 1; } else if (sfSel == 1) { sfPh = 2; sfSub = 0; } else if (sfSel == 2) {
        if (sfItems > 0) { sfItems--; sfHP = sfHP + 8 > 20 ? 20 : sfHP + 8; sfSay("Snack! HP up.", now); sfDodgeStart(now); } else sfSay("No snacks left.", now); }
      else { if (sfAct >= 3) { sfSay("You spared Blobby!", now); sfPh = 6; sfMsgAt = now; cashIn(10, now); } else { sfSay("Blobby is not ready.", now); sfDodgeStart(now); } } }
  } else if (sfPh == 1) { sfBar += sfBd * 1.7f * k; if (sfBar > 100) { sfBar = 100; sfBd = -1; } if (sfBar < 0) { sfBar = 0; sfBd = 1; }
    if (edge & 4) { int dmg = 12 - (int)(fabsf(sfBar - 50) / 5); if (dmg < 2) dmg = 2; sfMHP -= dmg; char b[24]; snprintf(b, sizeof b, "Hit! -%d", dmg); sfSay(b, now);
      if (sfMHP <= 0) { sfSay("Blobby fades away...", now); sfPh = 7; sfMsgAt = now; cashIn(5, now); } else sfDodgeStart(now); }
  } else if (sfPh == 2) { if (edge & 1) sfSub = (sfSub + 2) % 3; if (edge & 2) sfSub = (sfSub + 1) % 3;
    if (edge & 4) { if (sfSub == 0) sfSay("Blobby: 24HP. Shy.", now); else { sfAct++; sfSay(sfSub == 1 ? "You tell a joke." : "You pet Blobby.", now); if (sfAct >= 3) sfSay("Blobby wants mercy.", now); } sfDodgeStart(now); }
  } else if (sfPh == 4) {
    if (gKeys & 1) sfX -= 1.5f * k; if (gKeys & 2) sfX += 1.5f * k; if (sfX < 38) sfX = 38; if (sfX > 88) sfX = 88;
    sfVy += 0.2f * k; sfY += sfVy * k; if (sfY >= 52) { sfY = 52; sfVy = 0; if (edge & 4) sfVy = -2.8f; } if (sfY < 32) { sfY = 32; sfVy = 0; }
    if (now > sfSpawn) { sfSpawn = now + 650 + random(0, 400); for (int i = 0; i < 5; i++) if (!sfB[i].on) { sfB[i].on = true; sfB[i].x = 96; sfB[i].top = random(0, 3) == 0; sfB[i].h = sfB[i].top ? 12 : 7 + random(0, 4); break; } }
    for (int i = 0; i < 5; i++) if (sfB[i].on) { sfB[i].x -= (1.3f + (24 - sfMHP) * 0.02f) * k; if (sfB[i].x < 32) { sfB[i].on = false; continue; }
      int by0 = sfB[i].top ? 28 : 56 - sfB[i].h, by1 = sfB[i].top ? 28 + sfB[i].h : 56;
      if (now > sfHitAt && sfX + 2 > sfB[i].x - 1 && sfX - 2 < sfB[i].x + 2 && sfY + 2 > by0 && sfY - 2 < by1) { sfHitAt = now + 700; sfHP -= 3; if (sfHP <= 0) { sfPh = 8; sfMsgAt = now; sfSay("You fell...", now); } } }
    if (now > sfT && sfPh == 4) { sfPh = 0; sfSay("Your turn.", now); }
  } else if (now - sfMsgAt > 1800) gmDie(now);
}
static void drawSoul(uint32_t now) {
  d.setTextColor(1); bool happy = sfPh == 6;
  d.drawCircle(64, 18, 11, 1); d.drawCircle(64, 18, 12, 1); d.fillCircle(60, 15, 2, 1); d.fillCircle(68, 15, 2, 1);
  if (happy) { arcP(64, 19, 5, 25, 155, 1); d.drawCircle(52, 22, 2, 1); d.drawCircle(76, 22, 2, 1); } else d.drawFastHLine(60, 24, 9, 1);
  if (sfPh != 6 && sfPh != 7) { d.drawRect(30, 8, 3, 2 + 0, 1); d.drawRect(30, 11, 3, 1, 1); int w = 24 * sfMHP / 24; if (w < 0) w = 0; d.drawRect(86, 9, 26, 4, 1); d.fillRect(87, 10, w, 2, 1); }
  if (sfPh == 4) { d.drawRect(34, 28, 60, 29, 1); for (int i = 0; i < 5; i++) if (sfB[i].on) { if (sfB[i].top) d.fillRect((int)sfB[i].x - 1, 28, 3, sfB[i].h, 1); else d.fillRect((int)sfB[i].x - 1, 56 - sfB[i].h, 3, sfB[i].h, 1); }
    if (!(now < sfHitAt && (now / 70) & 1)) { int x = (int)sfX, y = (int)sfY; d.fillRect(x - 2, y - 2, 5, 3, 1); d.fillRect(x - 1, y + 1, 3, 1, 1); d.drawPixel(x, y + 2, 1); } }
  else { d.setCursor(2, 30); d.print(sfMsg);
    if (sfPh == 1) { d.drawRect(14, 40, 100, 7, 1); d.drawFastVLine(64, 38, 11, 1); d.fillRect(14 + (int)sfBar - 1, 38, 3, 11, 1); }
    else if (sfPh == 2) { static const char* const A[3] = {"Check", "Joke", "Pet"}; for (int i = 0; i < 3; i++) { int x = 4 + i * 42; if (i == sfSub) { d.fillRect(x - 2, 40, 40, 9, 1); d.setTextColor(0); } else d.setTextColor(1); d.setCursor(x + 2, 41); d.print(A[i]); } d.setTextColor(1); }
    else if (sfPh == 0) { static const char* const M[4] = {"FIGHT", "ACT", "ITEM", "MERCY"}; for (int i = 0; i < 4; i++) { int x = 1 + i * 32; if (i == sfSel) { d.fillRect(x, 40, 30, 10, 1); d.setTextColor(0); } else { d.drawRect(x, 40, 30, 10, 1); d.setTextColor(1); } d.setCursor(x + (30 - (int)strlen(M[i]) * 6) / 2 + 1, 42); d.print(M[i]); } d.setTextColor(1); } }
  d.setTextColor(1); char b[16]; snprintf(b, sizeof b, "HP %d/20", sfHP < 0 ? 0 : sfHP); d.setCursor(2, 56); d.print(b); d.drawRect(60, 57, 40, 6, 1); d.fillRect(61, 58, sfHP > 0 ? 38 * sfHP / 20 : 0, 4, 1);
  d.setCursor(104, 56); d.print("*"); d.print(sfItems);
}
// ---------- new games: Tunnel Rush 3D, Maze 3D, Sky Fighter 3D, Tetris, Simon Says (UP / DOWN / OK) ----------
static float tnX, tnZ, tnSpd; static int tnTgt; static uint32_t tnNext; static struct { float z; int lane; bool on; } tnO[6];
static void tnBegin(uint32_t now) { tnX = 2; tnTgt = 2; tnZ = 0; tnSpd = 0.03f; for (int i = 0; i < 6; i++) tnO[i].on = false; tnNext = now + 700; }
static void stepTunnel(float k, uint32_t now, uint8_t edge) {   // UP = lane left, DOWN = lane right
  if ((edge & 1) && tnTgt > 0) tnTgt--; if ((edge & 2) && tnTgt < 4) tnTgt++;
  float f = 0.35f * k; if (f > 1) f = 1; tnX += (tnTgt - tnX) * f;
  tnSpd = 0.03f + gmScore * 0.0012f; if (tnSpd > 0.075f) tnSpd = 0.075f; tnZ += tnSpd * k;
  if (now > tnNext) { for (int i = 0; i < 6; i++) if (!tnO[i].on) { tnO[i].on = true; tnO[i].z = 4.3f; tnO[i].lane = random(0, 5); break; } tnNext = now + (uint32_t)(15.0f / tnSpd) + random(0, 250); }
  for (int i = 0; i < 6; i++) if (tnO[i].on) { tnO[i].z -= tnSpd * k;
    if (tnO[i].z < 1.15f && tnO[i].z > 0.8f && fabsf(tnO[i].lane - tnX) < 0.7f) { gmDie(now); return; }
    if (tnO[i].z <= 0.8f) { tnO[i].on = false; gmScore++; } }
}
static void drawTunnel(uint32_t now) {
  float ph = fmodf(tnZ, 0.5f);
  for (int r = 7; r >= 0; r--) { float z = 1 + r * 0.5f - ph; if (z < 0.6f) continue; int x0 = 64 - (int)(70 / z), y0 = 30 - (int)(18 / z), y1 = 30 + (int)(26 / z); d.drawRect(x0, y0, 2 * (int)(70 / z), y1 - y0, 1); }
  for (int b = -2; b <= 3; b++) { float lb = b - 0.5f; d.drawLine(64 + (int)(lb * 22), 56, 64 + (int)(lb * 22 / 4.5f), 30 + (int)(26 / 4.5f), 1); }
  for (int j = 0; j < 6; j++) if (tnO[j].on) { float z = tnO[j].z; if (z < 0.8f) continue; int sx = 64 + (int)((tnO[j].lane - 2) * 22 / z), fy = 30 + (int)(26 / z), bw = (int)(16 / z) + 1, bh = (int)(14 / z) + 1;
    d.fillRect(sx - bw / 2, fy - bh, bw, bh, 1); if (bw > 6) { d.drawLine(sx - bw / 2 + 1, fy - bh + 1, sx + bw / 2 - 1, fy - 1, 0); d.drawLine(sx + bw / 2 - 1, fy - bh + 1, sx - bw / 2 + 1, fy - 1, 0); } }
  int px = 64 + (int)((tnX - 2) * 22);
  d.fillTriangle(px, 45, px - 7, 58, px + 7, 58, 1); d.fillTriangle(px, 51, px - 3, 58, px + 3, 58, 0); if ((now / 80) & 1) d.drawLine(px, 59, px, 62, 1);
}
// Maze 3D: first-person raycaster. UP / DOWN turn, hold OK = walk. Reach the exit (blinking dot on the map) before time runs out.
static uint8_t mq[17][17]; static float mqX, mqY, mqA; static uint32_t mqEnd;
static void mqGen() {
  for (int y = 0; y < 17; y++) for (int x = 0; x < 17; x++) mq[y][x] = 1;
  int st[64][2], sp = 0; st[0][0] = 0; st[0][1] = 0; sp = 1; mq[1][1] = 0; bool seen[8][8] = {{false}}; seen[0][0] = true;
  while (sp > 0) { int cx = st[sp - 1][0], cy = st[sp - 1][1], dirs[4], n = 0;
    if (cx > 0 && !seen[cy][cx - 1]) dirs[n++] = 0; if (cx < 7 && !seen[cy][cx + 1]) dirs[n++] = 1; if (cy > 0 && !seen[cy - 1][cx]) dirs[n++] = 2; if (cy < 7 && !seen[cy + 1][cx]) dirs[n++] = 3;
    if (!n) { sp--; continue; } int dd = dirs[random(0, n)], nx = cx + (dd == 1) - (dd == 0), ny = cy + (dd == 3) - (dd == 2);
    mq[cy * 2 + 1 + (ny - cy)][cx * 2 + 1 + (nx - cx)] = 0; mq[ny * 2 + 1][nx * 2 + 1] = 0; seen[ny][nx] = true; st[sp][0] = nx; st[sp][1] = ny; sp++; }
}
static void mqFace() { mqX = 1.5f; mqY = 1.5f; mqA = mq[1][2] == 0 ? 0.0f : 1.5708f; }
static void mqBegin(uint32_t now) { mqGen(); mqFace(); mqEnd = now; }   // mqEnd now just marks the start, for the elapsed-time readout; no more time-out
static void stepMaze(float k, uint32_t now) {
  if (gKeys & 1) mqA -= 0.075f * k; if (gKeys & 2) mqA += 0.075f * k;
  if (gKeys & 4) { float dx = cosf(mqA), dy = sinf(mqA), sp = 0.05f * k, nx = mqX + dx * (sp + 0.2f), ny = mqY + dy * (sp + 0.2f);
    if (mq[(int)mqY][(int)nx] == 0) mqX += dx * sp; if (mq[(int)ny][(int)mqX] == 0) mqY += dy * sp; }
  if ((int)mqX == 15 && (int)mqY == 15) { gmScore++; mqGen(); mqFace(); }
}
static void mqRender() {   // shared raycast wall renderer (Maze 3D and Bunker Raid both walk the same maze)
  float dx = cosf(mqA), dy = sinf(mqA), px = -dy * 0.66f, py = dx * 0.66f;
  float prevPd = 0; bool prevSide = false;
  for (int c = 0; c < 64; c++) {
    float cam = c / 32.0f - 1, rx = dx + px * cam, ry = dy + py * cam; int mx = (int)mqX, my = (int)mqY, sx, sy; bool side = false, hit = false;
    float ddx = fabsf(rx) < 1e-4f ? 1e4f : fabsf(1 / rx), ddy = fabsf(ry) < 1e-4f ? 1e4f : fabsf(1 / ry), sdx, sdy;
    if (rx < 0) { sx = -1; sdx = (mqX - mx) * ddx; } else { sx = 1; sdx = (mx + 1 - mqX) * ddx; }
    if (ry < 0) { sy = -1; sdy = (mqY - my) * ddy; } else { sy = 1; sdy = (my + 1 - mqY) * ddy; }
    for (int n = 0; n < 24 && !hit; n++) { if (sdx < sdy) { sdx += ddx; mx += sx; side = false; } else { sdy += ddy; my += sy; side = true; } if (mx < 0 || my < 0 || mx > 16 || my > 16 || mq[my][mx]) hit = true; }
    float pd = side ? sdy - ddy : sdx - ddx; if (pd < 0.12f) pd = 0.12f; int h = (int)(40 / pd); if (h > 52) h = 52;
    int y0 = 36 - h / 2, y1 = 36 + h / 2; if (y0 < 10) y0 = 10; if (y1 > 63) y1 = 63;
    for (int y = y0; y < y1; y++) { bool on = side ? (((y + c) & 1) == 0) : (pd < 1.4f ? ((y & 1) == 0 || (c & 1) == 0) : (((y + c) & 3) == 0)); if (on) { d.drawPixel(2 * c, y, 1); d.drawPixel(2 * c + 1, y, 1); } }
    d.drawPixel(2 * c, y0, 1); d.drawPixel(2 * c + 1, y0, 1); d.drawPixel(2 * c, y1, 1); d.drawPixel(2 * c + 1, y1, 1);   // top / bottom edge
    if (c && (fabsf(pd - prevPd) > 0.3f || side != prevSide)) d.drawFastVLine(2 * c, y0, y1 - y0 + 1, 1);   // corner line
    prevPd = pd; prevSide = side;
    d.drawPixel(2 * c, 63 - (int)(h / 3), 1);   // floor texture
  }
}
static void drawMaze(uint32_t now) {
  mqRender();
  for (int y = 0; y < 17; y++) for (int x = 0; x < 17; x++) if (mq[y][x]) d.drawPixel(109 + x, 11 + y, 1);   // map
  d.drawRect(108, 10, 19, 19, 1); d.drawPixel(109 + (int)mqX, 11 + (int)mqY, ((now / 150) & 1) ? 1 : 0); if ((now / 250) & 1) d.drawRect(109 + 14, 11 + 14, 3, 3, 1);
  d.fillRect(0, 55, 46, 9, 0); d.setTextColor(1); d.setCursor(1, 56); d.printf("%ds", (int)((now > mqEnd ? now - mqEnd : 0) / 1000));
}
// Bunker Raid: first-person shooter in the same maze. UP / DOWN turn, hold OK = walk + auto-fire when a target lines up.
#define BR_N 5
static struct { float x, y; int hp; bool on; } brE[BR_N];
static int brHp, brKills, brWave; static uint32_t brFire, brHitAt;
static void brPlace() {
  for (int i = 0; i < BR_N; i++) { int x, y, tries = 0; do { x = random(1, 16); y = random(1, 16); tries++; } while ((mq[y][x] || (fabsf(x - mqX) < 2 && fabsf(y - mqY) < 2)) && tries < 40);
    brE[i].x = x + 0.5f; brE[i].y = y + 0.5f; brE[i].hp = 2 + brWave / 3; brE[i].on = true; }
}
static void brBegin(uint32_t now) { mqGen(); mqFace(); brHp = 100; brKills = 0; brWave = 1; brFire = 0; brHitAt = 0; (void)now; brPlace(); }
static void stepBunker(float k, uint32_t now) {
  if (gKeys & 1) mqA -= 0.065f * k; if (gKeys & 2) mqA += 0.065f * k;
  bool moving = gKeys & 4;
  if (moving) { float dx = cosf(mqA), dy = sinf(mqA), sp = 0.045f * k, nx = mqX + dx * (sp + 0.2f), ny = mqY + dy * (sp + 0.2f);
    if (mq[(int)mqY][(int)nx] == 0) mqX += dx * sp; if (mq[(int)ny][(int)mqX] == 0) mqY += dy * sp; }
  int alive = 0;
  for (int i = 0; i < BR_N; i++) if (brE[i].on) { alive++;
    float ddx = mqX - brE[i].x, ddy = mqY - brE[i].y, dist = sqrtf(ddx * ddx + ddy * ddy);
    if (dist > 0.55f) { float st = (0.006f + brWave * 0.0006f) * k; brE[i].x += (ddx / dist) * st; brE[i].y += (ddy / dist) * st; }
    else if (now - brHitAt > 500) { brHp -= 6; brHitAt = now; if (brHp <= 0) { gmDie(now); return; } }
    float ang = atan2f(brE[i].y - mqY, brE[i].x - mqX), da = ang - mqA; while (da > 3.1416f) da -= 6.2832f; while (da < -3.1416f) da += 6.2832f;
    if (moving && fabsf(da) < 0.14f && dist < 6.0f && now - brFire > 240) { brFire = now; brE[i].hp--; if (brE[i].hp <= 0) { brE[i].on = false; brKills++; gmScore++; } }
  }
  if (!alive) { brWave++; brHp += 20; if (brHp > 100) brHp = 100; brPlace(); }
}
static void drawBunker(uint32_t now) {
  mqRender();
  for (int i = 0; i < BR_N; i++) if (brE[i].on) {
    float dx = brE[i].x - mqX, dy = brE[i].y - mqY, dirx = cosf(mqA), diry = sinf(mqA), plx = -diry * 0.66f, ply = dirx * 0.66f;
    float invDet = 1.0f / (plx * diry - dirx * ply), tx = invDet * (diry * dx - dirx * dy), ty = invDet * (-ply * dx + plx * dy);
    if (ty > 0.2f) { int sx = (int)(64 * (1 + tx / ty)), sz = (int)(28 / ty); if (sz > 2 && sz < 60 && sx > -10 && sx < 138) {
      int y0 = 36 - sz / 2; if (y0 < 10) y0 = 10; int y1 = y0 + sz; if (y1 > 60) y1 = 60;
      d.fillRoundRect(sx - sz / 4, y0, sz / 2 + 1, y1 - y0, 1, 1); d.fillCircle(sx, y0 - sz / 6, sz / 5 + 1, 1); } }
  }
  d.drawFastHLine(60, 32, 8, 1); d.drawFastVLine(64, 28, 8, 1);   // crosshair
  d.fillRect(0, 55, 128, 9, 0); d.setTextColor(1); d.setCursor(1, 56); d.printf("HP%3d K%d W%d", brHp, brKills, brWave);
  if (now - brHitAt < 150) d.fillRect(0, 0, 128, 9, 1);
}
// Sky Fighter 3D: first-person space shooter. UP / DOWN = aim left / right, OK = fire
static struct { float x, y, z; bool on; } skE[5]; static float skX, skSt[14][3]; static int skHull; static uint32_t skNext, skFire, skLast;
static void skBegin(uint32_t now) { skX = 64; skHull = 3; for (int i = 0; i < 5; i++) skE[i].on = false; skNext = now + 800; skFire = 0; skLast = 0; for (int i = 0; i < 14; i++) { skSt[i][0] = random(-60, 61); skSt[i][1] = random(-24, 25); skSt[i][2] = random(1, 10) * 0.2f; } }
static void stepSky(float k, uint32_t now, uint8_t edge) {
  if (gKeys & 1) skX -= 2.4f * k; if (gKeys & 2) skX += 2.4f * k; if (skX < 6) skX = 6; if (skX > 122) skX = 122;
  float sp = 0.012f + gmScore * 0.0004f; if (sp > 0.03f) sp = 0.03f;
  if (now > skNext) { for (int i = 0; i < 5; i++) if (!skE[i].on) { skE[i].on = true; skE[i].x = random(-110, 111) / 100.0f; skE[i].y = random(-30, 31) / 100.0f; skE[i].z = 4.5f; break; } skNext = now + 800 - (gmScore > 20 ? 400 : gmScore * 20); }
  if ((edge & 4) || ((gKeys & 4) && now - skFire > 260)) { if (now - skLast > 180) { skLast = now; skFire = now;
    int best = -1; float bz = 99; for (int i = 0; i < 5; i++) if (skE[i].on) { float sx = 64 + skE[i].x * 40 / skE[i].z, sy = 34 + skE[i].y * 18 / skE[i].z, sz = 14 / skE[i].z; if (fabsf(sx - skX) < sz / 2 + 4 && fabsf(sy - 34) < sz / 2 + 8 && skE[i].z < bz) { bz = skE[i].z; best = i; } }
    if (best >= 0) { skE[best].on = false; gmScore++; } } }
  for (int i = 0; i < 5; i++) if (skE[i].on) { skE[i].z -= sp * k; if (skE[i].z < 0.45f) { skE[i].on = false; skHull--; if (skHull <= 0) { gmDie(now); return; } } }
  for (int i = 0; i < 14; i++) { skSt[i][2] -= 0.03f * k; if (skSt[i][2] < 0.25f) { skSt[i][0] = random(-60, 61); skSt[i][1] = random(-24, 25); skSt[i][2] = 2; } }
}
static void drawSky(uint32_t now) {
  for (int i = 0; i < 14; i++) d.drawPixel(64 + (int)(skSt[i][0] / skSt[i][2]), 34 + (int)(skSt[i][1] / skSt[i][2]), 1);
  for (int i = 0; i < 5; i++) if (skE[i].on) { float z = skE[i].z; int sx = 64 + (int)(skE[i].x * 40 / z), sy = 34 + (int)(skE[i].y * 18 / z), sz = (int)(14 / z); if (sz < 2) { d.drawPixel(sx, sy, 1); continue; }
    d.drawRect(sx - sz / 3, sy - sz / 3, 2 * sz / 3 + 1, 2 * sz / 3 + 1, 1); d.drawFastVLine(sx - sz / 2, sy - sz / 2, sz, 1); d.drawFastVLine(sx + sz / 2, sy - sz / 2, sz, 1); d.drawFastHLine(sx - sz / 2, sy, sz, 1); }
  int cx = (int)skX; d.drawCircle(cx, 34, 5, 1); d.drawFastHLine(cx - 8, 34, 4, 1); d.drawFastHLine(cx + 5, 34, 4, 1); d.drawFastVLine(cx, 24, 4, 1); d.drawFastVLine(cx, 41, 4, 1);
  if (now - skFire < 90) { d.drawLine(18, 63, cx, 34, 1); d.drawLine(110, 63, cx, 34, 1); }
  d.fillTriangle(64, 52, 40, 63, 88, 63, 1); d.fillTriangle(64, 57, 54, 63, 74, 63, 0); d.drawLine(40, 63, 18, 63, 1); d.drawLine(88, 63, 110, 63, 1);
  for (int i = 0; i < skHull; i++) { d.fillRect(2 + i * 8, 11, 6, 4, 1); }
}
// Tetris: UP / DOWN move, tap OK = rotate, hold OK = drop fast
static const uint16_t TT_P[7] = {0x0F00, 0x6600, 0x4E00, 0x6C00, 0xC600, 0x8E00, 0x2E00};
static uint16_t ttB[13], ttM; static int ttX, ttY, ttN, ttLines; static uint32_t ttAt, ttRep, ttOk;
static bool ttFit(uint16_t m, int x, int y) { for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (m & (0x8000 >> (r * 4 + c))) { int bx = x + c, by = y + r; if (bx < 0 || bx > 9 || by > 12) return false; if (by >= 0 && (ttB[by] & (1 << bx))) return false; } return true; }
static uint16_t ttRot(uint16_t m) { uint16_t o = 0; for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (m & (0x8000 >> (r * 4 + c))) o |= 0x8000 >> (c * 4 + (3 - r)); return o; }
static void ttSpawn(uint32_t now) { ttM = TT_P[ttN]; ttN = random(0, 7); ttX = 3; ttY = (ttM == 0x0F00) ? -1 : 0; ttAt = now + 400; if (!ttFit(ttM, ttX, ttY)) gmDie(now); }
static void ttBegin(uint32_t now) { for (int i = 0; i < 13; i++) ttB[i] = 0; ttN = random(0, 7); ttLines = 0; ttRep = 0; ttOk = 0; ttSpawn(now); }
static void stepTetris(float k, uint32_t now, uint8_t edge) {
  (void)k;
  if (edge & 1) { if (ttFit(ttM, ttX - 1, ttY)) ttX--; ttRep = now + 230; } else if ((gKeys & 1) && ttRep && now >= ttRep) { if (ttFit(ttM, ttX - 1, ttY)) ttX--; ttRep = now + 80; }
  if (edge & 2) { if (ttFit(ttM, ttX + 1, ttY)) ttX++; ttRep = now + 230; } else if ((gKeys & 2) && ttRep && now >= ttRep) { if (ttFit(ttM, ttX + 1, ttY)) ttX++; ttRep = now + 80; }
  if (!(gKeys & 3)) ttRep = 0;
  if (edge & 4) { ttOk = now; uint16_t r = ttRot(ttM); if (ttFit(r, ttX, ttY)) ttM = r; else if (ttFit(r, ttX - 1, ttY)) { ttM = r; ttX--; } else if (ttFit(r, ttX + 1, ttY)) { ttM = r; ttX++; } }
  bool fast = (gKeys & 4) && now - ttOk > 280; uint32_t iv = fast ? 45 : (uint32_t)(620 - (ttLines > 18 ? 18 : ttLines) * 28);
  if (now >= ttAt) { ttAt = now + iv;
    if (ttFit(ttM, ttX, ttY + 1)) ttY++;
    else { for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (ttM & (0x8000 >> (r * 4 + c))) { int by = ttY + r; if (by >= 0) ttB[by] |= 1 << (ttX + c); else { gmDie(now); return; } }
      int n = 0; for (int r = 12; r >= 0; r--) if (ttB[r] == 0x3FF) { for (int q = r; q > 0; q--) ttB[q] = ttB[q - 1]; ttB[0] = 0; n++; r++; }
      if (n) { ttLines += n; gmScore += n == 1 ? 10 : n == 2 ? 30 : n == 3 ? 60 : 100; } else gmScore++;
      ttSpawn(now); } }
}
static void drawTetris(uint32_t now) {
  (void)now; d.drawRect(43, 9, 42, 55, 1);
  for (int r = 0; r < 13; r++) for (int c = 0; c < 10; c++) if (ttB[r] & (1 << c)) d.fillRect(44 + c * 4, 10 + r * 4, 3, 3, 1);
  for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (ttM & (0x8000 >> (r * 4 + c))) { int y = ttY + r; if (y >= 0) d.fillRect(44 + (ttX + c) * 4, 10 + y * 4, 3, 3, 1); }
  d.setCursor(92, 12); d.print("NEXT"); for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) if (TT_P[ttN] & (0x8000 >> (r * 4 + c))) d.fillRect(94 + c * 4, 24 + r * 4, 3, 3, 1);
  d.setCursor(92, 46); d.print("LN"); d.setCursor(92, 55); d.print(ttLines); d.setCursor(2, 22); d.print("\x1b"); d.print(" \x1a"); d.setCursor(2, 34); d.print("OK=");
  d.setCursor(2, 44); d.print("turn");
}
// Simon Says: copy the pattern with UP / DOWN / OK
static uint8_t smSeq[40]; static int smN, smI, smPh; static uint32_t smAt; static int smLit;
static void smBegin(uint32_t now) { smN = 1; smSeq[0] = random(0, 3); smPh = 0; smI = 0; smAt = now + 800; smLit = -1; }
static void stepSimon(float k, uint32_t now, uint8_t edge) {
  (void)k;
  if (smPh == 0) { if (now >= smAt) { if (smLit >= 0) { smLit = -1; smAt = now + 200; if (smI >= smN) { smPh = 1; smI = 0; } } else if (smI < smN) { smLit = smSeq[smI++]; smAt = now + 450; } } }
  else if (smPh == 1) { int p = (edge & 1) ? 0 : (edge & 2) ? 1 : (edge & 4) ? 2 : -1; if (smLit >= 0 && now >= smAt) smLit = -1;
    if (p >= 0) { smLit = p; smAt = now + 220;
      if (p != smSeq[smI]) { gmDie(now); return; }
      smI++; if (smI >= smN) { gmScore = smN; if (smN < 39) smSeq[smN++] = random(0, 3); smPh = 0; smI = 0; smLit = -1; smAt = now + 800; } } }
}
static void drawSimon(uint32_t now) {
  (void)now; static const char* const L[3] = {"\x18", "\x19", "OK"};
  for (int i = 0; i < 3; i++) { int x = 6 + i * 40; if (smLit == i) d.fillRoundRect(x, 18, 36, 28, 4, 1); else d.drawRoundRect(x, 18, 36, 28, 4, 1); d.setTextSize(2); d.setTextColor(smLit == i ? 0 : 1); d.setCursor(x + (i == 2 ? 6 : 12), 25); d.print(L[i]); d.setTextSize(1); d.setTextColor(1); }
  const char *t = smPh == 0 ? "WATCH..." : "YOUR TURN"; d.setCursor(64 - (int)strlen(t) * 3, 52); d.print(t);
}

// ---------- Cannon Puzzle (Angry Birds style): UP / DOWN = angle, HOLD OK = charge, RELEASE = fire. Smash the towers, hit every pig ----------
static float cnA = 45, cnP, cnBx, cnBy, cnVx, cnVy; static int cnH[8], cnShots, cnLvl, cnBounce, cnDir = 1; static bool cnFly, cnCharge;
static struct { int c; float y, vy, fall; bool alive; } cnPig[5];
static float cnRest(int c) { return 58 - 7 * cnH[c] - 3; }
static void cnLevel() {
  for (int c = 0; c < 8; c++) cnH[c] = random(0, 2 + (cnLvl / 2 > 3 ? 3 : cnLvl / 2));
  int np = 1 + (cnLvl + 1) / 2; if (np > 5) np = 5; bool used[8] = {false};
  for (int i = 0; i < 5; i++) { cnPig[i].alive = false; if (i >= np) continue; int c; do c = random(0, 8); while (used[c]); used[c] = true; cnPig[i].c = c; cnPig[i].y = cnRest(c); cnPig[i].vy = 0; cnPig[i].fall = 0; cnPig[i].alive = true; }
  cnShots = np + 3; cnFly = false; cnCharge = false; cnP = 0; cnA = 45;
}
static void cnBegin() { cnLvl = 0; cnLevel(); }
static void stepCannon(float k, uint32_t now, uint8_t edge, uint8_t rel) {
  if (!cnFly) {
    if (gKeys & 1) cnA += 0.9f * k; if (gKeys & 2) cnA -= 0.9f * k; if (cnA < 10) cnA = 10; if (cnA > 80) cnA = 80;
    if ((edge & 4) && cnShots > 0) { cnCharge = true; cnP = 0; cnDir = 1; }
    if (cnCharge && (gKeys & 4)) { cnP += 1.7f * k * cnDir; if (cnP >= 100) { cnP = 100; cnDir = -1; } if (cnP <= 0) { cnP = 0; cnDir = 1; } }
    if (cnCharge && (rel & 4)) { cnCharge = false;
      if (cnP >= 6) { float v = 1.0f + cnP * 0.028f, a = cnA * 0.0174533f; cnBx = 8 + cosf(a) * 10; cnBy = 55 - sinf(a) * 10; cnVx = cosf(a) * v; cnVy = -sinf(a) * v; cnFly = true; cnShots--; cnBounce = 0; } }
  } else {
    cnVy += 0.09f * k; cnBx += cnVx * k; cnBy += cnVy * k;
    if (cnBy >= 57) { cnBy = 57; cnVy = -cnVy * 0.4f; cnVx *= 0.7f; cnBounce++; if (cnBounce >= 3 || fabsf(cnVy) < 0.45f) cnFly = false; }
    int c = (int)((cnBx - 66) / 7);
    if (cnFly && cnBx >= 66 && c >= 0 && c < 8 && cnH[c] > 0 && cnBy >= 58 - 7 * cnH[c] && cnBy < 58) { cnH[c]--; gmScore++; cnBx -= cnVx * k; cnVx *= 0.5f; cnVy *= 0.6f; if (fabsf(cnVx) < 0.15f) cnFly = false; }
    for (int i = 0; i < 5; i++) if (cnPig[i].alive && fabsf(cnBx - (69 + cnPig[i].c * 7)) < 5 && fabsf(cnBy - cnPig[i].y) < 5) { cnPig[i].alive = false; gmScore += 10; cnVx *= 0.7f; }
    if (cnBx > 132 || cnBx < -6 || cnBy > 70) cnFly = false;
  }
  bool moving = false;   // pigs fall when the block under them is destroyed; a long fall kills them
  for (int i = 0; i < 5; i++) if (cnPig[i].alive) { float rest = cnRest(cnPig[i].c);
    if (cnPig[i].y < rest - 0.1f) { moving = true; cnPig[i].vy += 0.15f * k; cnPig[i].y += cnPig[i].vy * k; cnPig[i].fall += cnPig[i].vy * k;
      if (cnPig[i].y >= rest) { cnPig[i].y = rest; if (cnPig[i].fall > 12) { cnPig[i].alive = false; gmScore += 10; } cnPig[i].vy = 0; cnPig[i].fall = 0; } } else cnPig[i].y = rest; }
  if (!cnFly && !moving) { bool any = false; for (int i = 0; i < 5; i++) if (cnPig[i].alive) any = true;
    if (!any) { gmScore += cnShots * 5; cnLvl++; cnLevel(); } else if (cnShots <= 0) gmDie(now); }
}
static void drawCannon(uint32_t now) {
  (void)now; d.drawFastHLine(0, 58, 128, 1); for (int x = 0; x < 128; x += 4) d.drawPixel(x, 60 + ((x >> 2) & 1), 1);
  float a = cnA * 0.0174533f; d.fillCircle(8, 56, 4, 1); d.drawLine(8, 55, 8 + (int)(cosf(a) * 10), 55 - (int)(sinf(a) * 10), 1); d.drawLine(8, 56, 9 + (int)(cosf(a) * 10), 56 - (int)(sinf(a) * 10), 1);
  if (!cnFly) { float v = 1.0f + (cnCharge ? cnP : 55) * 0.028f, x = 8 + cosf(a) * 10, y = 55 - sinf(a) * 10, vx = cosf(a) * v, vy = -sinf(a) * v;   // dotted aim preview
    for (int i = 0; i < 40; i++) { vy += 0.09f; x += vx; y += vy; if (i % 4 == 3 && x < 128 && y < 58) d.drawPixel((int)x, (int)y, 1); } }
  for (int c = 0; c < 8; c++) for (int r = 0; r < cnH[c]; r++) { int x = 66 + c * 7, y = 58 - 7 * (r + 1); d.drawRect(x, y, 7, 7, 1); d.drawPixel(x + 3, y + 3, 1); d.drawLine(x, y, x + 6, y + 6, 1); }
  for (int i = 0; i < 5; i++) if (cnPig[i].alive) { int x = 69 + cnPig[i].c * 7, y = (int)cnPig[i].y; d.fillCircle(x, y, 3, 1); d.drawPixel(x - 1, y - 1, 0); d.drawPixel(x + 1, y - 1, 0); d.drawPixel(x, y + 1, 0); }
  if (cnFly) d.fillCircle((int)cnBx, (int)cnBy, 2, 1);
  d.drawRect(18, 61, 42, 3, 1); d.fillRect(19, 62, (int)(cnP * 40 / 100), 1, 1);
  for (int i = 0; i < cnShots && i < 9; i++) d.fillCircle(70 + i * 6, 62, 1, 1);
  d.setCursor(112, 10); d.printf("L%d", cnLvl + 1);
}
// ---------- Neon Runner: OK = jump (hold = higher), DOWN = duck / fast fall. Grab coins and power-ups: S shield, T slow-mo, 2 double score ----------
static float rnY, rnVy, rnSpd, rnDist, rnSince, rnGap, rnAcc; static bool rnDuck; static int rnShield; static uint32_t rnSlow, rnX2, rnFlash;
static struct { float x; uint8_t t; bool on; } rnO[8];
static void rnBegin() { rnY = 54; rnVy = 0; rnSpd = 1.6f; rnDist = 0; rnSince = 0; rnGap = 60; rnAcc = 0; rnShield = 0; rnSlow = rnX2 = rnFlash = 0; for (int i = 0; i < 8; i++) rnO[i].on = false; }
static void rnSpawn() {
  int r = random(0, 100), n = 0, t; float x = 134;
  if (r < 55) { t = random(0, 3); n = 1; } else if (r < 85) { t = 3; n = 3; } else { t = 4 + random(0, 3); n = 1; }
  for (int j = 0; j < n; j++) for (int i = 0; i < 8; i++) if (!rnO[i].on) { rnO[i].on = true; rnO[i].t = t; rnO[i].x = x + j * 10; break; }
}
static void stepRunner(float k, uint32_t now, uint8_t edge) {
  float sp = rnSpd * (now < rnSlow ? 0.55f : 1.0f); rnDist += sp * k; rnSpd = 1.6f + rnDist / 900.0f; if (rnSpd > 3.4f) rnSpd = 3.4f;
  rnDuck = (gKeys & 2) && rnY >= 54;
  if ((edge & 4) && rnY >= 54) rnVy = -3.7f;
  float g = (rnVy < 0 && (gKeys & 4)) ? 0.16f : 0.3f; if ((gKeys & 2) && rnY < 54) g += 0.5f;
  rnVy += g * k; rnY += rnVy * k; if (rnY >= 54) { rnY = 54; rnVy = 0; }
  rnSince += sp * k; if (rnSince > rnGap) { rnSince = 0; rnGap = random(50, 90) + sp * 10; rnSpawn(); }
  float ph = rnDuck ? 6 : 12, top = rnY - ph, bot = rnY;
  for (int i = 0; i < 8; i++) if (rnO[i].on) { rnO[i].x -= sp * k; float x = rnO[i].x; if (x < -12) { rnO[i].on = false; continue; }
    if (x > 30 || x < 8) continue; bool hit = false;   // player spans x 14..22
    switch (rnO[i].t) {
      case 0: hit = bot > 46 && x < 24 && x > 8; break;                                   // low spike: jump over
      case 1: hit = bot > 40 && x < 24 && x > 6; break;                                   // tall block: jump over
      case 2: hit = top < 47 && bot > 40 && x < 24 && x > 6; break;                       // flying bar: duck under
      default: { float cy = rnO[i].t == 3 ? 46 : 40; if (x < 24 && x > 10 && cy > top - 3 && cy < bot + 3) { rnO[i].on = false;
        if (rnO[i].t == 3) { gmScore += (now < rnX2) ? 10 : 5; } else if (rnO[i].t == 4) { rnShield = 1; } else if (rnO[i].t == 5) { rnSlow = now + 5000; } else { rnX2 = now + 8000; } } } }
    if (hit) { if (rnShield) { rnShield = 0; rnO[i].on = false; rnFlash = now + 400; } else { gmDie(now); return; } } }
  rnAcc += sp * k * 0.06f * (now < rnX2 ? 2 : 1); while (rnAcc >= 1) { rnAcc -= 1; gmScore++; }
}
static void drawRunner(uint32_t now) {
  int off = (int)rnDist; for (int i = 0; i < 7; i++) { int x = ((i * 31 - off / 3) % 217 + 217) % 217 - 20, h = 8 + (i * 7) % 14; d.drawRect(x, 54 - h - 4, 18, h, 1); for (int w = 0; w < 3; w++) d.drawPixel(x + 4 + w * 5, 54 - h - 1 + (w & 1) * 3, 1); }   // skyline
  d.drawFastHLine(0, 55, 128, 1); for (int x = -(off % 8); x < 128; x += 8) d.drawPixel(x, 58, 1); for (int x = -(off % 20); x < 128; x += 20) d.drawFastHLine(x, 61, 6, 1);
  for (int i = 0; i < 8; i++) if (rnO[i].on) { int x = (int)rnO[i].x;
    switch (rnO[i].t) { case 0: d.fillTriangle(x, 54, x + 3, 46, x + 6, 54, 1); break; case 1: d.fillRect(x, 40, 8, 14, 1); d.drawLine(x, 40, x + 7, 53, 0); break;
      case 2: d.fillRect(x, 41, 12, 4, 1); d.drawLine(x + 2, 41, x - 2, 38 + (int)((now / 120) & 1) * 2, 1); d.drawLine(x + 9, 41, x + 13, 38 + (int)((now / 120) & 1) * 2, 1); break;
      case 3: d.drawCircle(x, 46, 3, 1); d.drawPixel(x, 46, 1); break;
      default: d.drawCircle(x, 40, 5, 1); d.setCursor(x - 2, 37); d.print(rnO[i].t == 4 ? "S" : rnO[i].t == 5 ? "T" : "2"); } }
  int ph = rnDuck ? 6 : 12, top = (int)rnY - ph; d.fillRect(14, top + 4, 8, ph - 4, 1); d.fillRect(15, top, 6, 5, 1); d.drawPixel(19, top + 1, 0);
  if (rnY >= 54) { int lg = (int)((now / 90) & 1); d.drawPixel(15 + lg * 4, 55, 1); d.drawPixel(18 - lg * 3, 55, 1); }
  if (rnShield || now < rnFlash) d.drawCircle(18, top + ph / 2, 9, 1);
  d.setCursor(86, 10); if (now < rnSlow) d.print("T"); d.setCursor(98, 10); if (now < rnX2) d.print("x2"); d.setCursor(112, 10); if (rnShield) d.print("S");
}
// ---------- Tank Battle: UP / DOWN turn, hold OK = drive, tap OK = fire. Clear the waves ----------
static float tbX, tbY; static int tbDir, tbHP, tbWave; static uint32_t tbSelAt, tbTurnAt, tbShootAt;
static struct { float x, y; int dir, hp; bool on; uint32_t shoot, turn; } tbE[5];
static struct { float x, y, dx, dy; int life; bool mine; } tbB[10];
static struct { int x, y, w, h; } tbW[6];
static bool tbBlocked(float x, float y, float r) { if (x < 3 + r || x > 124 - r || y < 11 + r || y > 61 - r) return true; for (int i = 0; i < 6; i++) if (x + r > tbW[i].x && x - r < tbW[i].x + tbW[i].w && y + r > tbW[i].y && y - r < tbW[i].y + tbW[i].h) return true; return false; }
static void tbWave2() {
  int n = 1 + tbWave / 2; if (n > 5) n = 5;
  for (int i = 0; i < 5; i++) { tbE[i].on = false; if (i >= n) continue; float x, y; int tries = 0; do { x = random(10, 118); y = random(16, 56); tries++; } while ((tbBlocked(x, y, 5) || fabsf(x - tbX) + fabsf(y - tbY) < 50) && tries < 40);
    tbE[i].x = x; tbE[i].y = y; tbE[i].dir = random(0, 16); tbE[i].hp = 1 + (tbWave >= 4) + (tbWave >= 8); tbE[i].on = true; tbE[i].shoot = millis() + 1500 + random(0, 1200); tbE[i].turn = 0; }
}
static void tbBegin(uint32_t now) {
  for (int i = 0; i < 6; i++) { tbW[i].w = random(8, 20); tbW[i].h = random(6, 14); tbW[i].x = 24 + (i % 3) * 36 + random(-6, 6); tbW[i].y = 14 + (i / 3) * 26 + random(0, 8); }
  tbX = 10; tbY = 56; for (int i = 0; i < 6; i++) if (tbBlocked(tbX, tbY, 5)) { tbW[i].x = 60 + i * 5; tbW[i].y = 30; }
  tbDir = 0; tbHP = 5; tbWave = 1; tbSelAt = 0; tbTurnAt = 0; tbShootAt = 0; for (int i = 0; i < 10; i++) tbB[i].life = 0; (void)now; tbWave2();
}
static void tbFire(float x, float y, int dir, bool mine, uint32_t now) {
  for (int i = 0; i < 10; i++) if (tbB[i].life <= 0) { float sp = mine ? 2.6f : 1.7f; tbB[i].x = x + DXT[dir] * 7; tbB[i].y = y + DYT[dir] * 7; tbB[i].dx = DXT[dir] * sp; tbB[i].dy = DYT[dir] * sp; tbB[i].life = 60; tbB[i].mine = mine; return; }
  (void)now;
}
static void stepTank(float k, uint32_t now, uint8_t edge, uint8_t rel) {
  if (edge & 4) tbSelAt = now;
  bool go = (gKeys & 4) && now - tbSelAt > 170;
  if ((rel & 4) && now - tbSelAt <= 170 && now > tbShootAt) { int mine = 0; for (int i = 0; i < 10; i++) if (tbB[i].life > 0 && tbB[i].mine) mine++; if (mine < 3) { tbFire(tbX, tbY, tbDir, true, now); tbShootAt = now + 300; } }
  if ((gKeys & 3) && now - tbTurnAt > 75) { if (gKeys & 1) tbDir = (tbDir + 15) & 15; if (gKeys & 2) tbDir = (tbDir + 1) & 15; tbTurnAt = now; }
  if (go) { float nx = tbX + DXT[tbDir] * 0.8f * k, ny = tbY + DYT[tbDir] * 0.8f * k; if (!tbBlocked(nx, tbY, 4)) tbX = nx; if (!tbBlocked(tbX, ny, 4)) tbY = ny; }
  int alive = 0;
  for (int i = 0; i < 5; i++) if (tbE[i].on) { alive++; float dx = tbX - tbE[i].x, dy = tbY - tbE[i].y; int want = ((int)(atan2f(dy, dx) * 2.5465f + 16.5f)) & 15;   // 16 directions
    if (now - tbE[i].turn > 240) { tbE[i].turn = now; int df = (want - tbE[i].dir + 16) & 15; if (random(0, 6) == 0) tbE[i].dir = (tbE[i].dir + random(0, 3) + 15) & 15; else if (df) tbE[i].dir = (tbE[i].dir + (df < 8 ? 1 : 15)) & 15; }
    float sp = 0.3f + 0.03f * tbWave, nx = tbE[i].x + DXT[tbE[i].dir] * sp * k, ny = tbE[i].y + DYT[tbE[i].dir] * sp * k;
    if (!tbBlocked(nx, ny, 4) && fabsf(nx - tbX) + fabsf(ny - tbY) > 11) { tbE[i].x = nx; tbE[i].y = ny; } else tbE[i].dir = (tbE[i].dir + random(1, 15)) & 15;
    int df = (want - tbE[i].dir + 16) & 15; if (now > tbE[i].shoot && (df <= 1 || df >= 15)) { tbFire(tbE[i].x, tbE[i].y, tbE[i].dir, false, now); tbE[i].shoot = now + 1700 - (tbWave > 12 ? 12 : tbWave) * 70 + random(0, 600); } }
  for (int i = 0; i < 10; i++) if (tbB[i].life > 0) { tbB[i].life--; tbB[i].x += tbB[i].dx * k; tbB[i].y += tbB[i].dy * k; if (tbBlocked(tbB[i].x, tbB[i].y, 0)) { tbB[i].life = 0; continue; }
    if (tbB[i].mine) { for (int e = 0; e < 5; e++) if (tbE[e].on && fabsf(tbB[i].x - tbE[e].x) < 5 && fabsf(tbB[i].y - tbE[e].y) < 5) { tbB[i].life = 0; if (--tbE[e].hp <= 0) { tbE[e].on = false; gmScore += 10; } break; } }
    else if (fabsf(tbB[i].x - tbX) < 5 && fabsf(tbB[i].y - tbY) < 5) { tbB[i].life = 0; if (--tbHP <= 0) { gmDie(now); return; } } }
  if (!alive) { gmScore += 25 * tbWave; tbWave++; if (tbHP < 5) tbHP++; tbWave2(); }
}
static void drawTank(uint32_t now) {
  (void)now; d.drawRect(1, 10, 126, 53, 1);
  for (int i = 0; i < 6; i++) { d.drawRect(tbW[i].x, tbW[i].y, tbW[i].w, tbW[i].h, 1); for (int x = tbW[i].x + 1; x < tbW[i].x + tbW[i].w; x += 2) for (int y = tbW[i].y + 1; y < tbW[i].y + tbW[i].h; y += 2) d.drawPixel(x, y, 1); }
  cBody((int)tbX, (int)tbY, tbDir, 8, 6, true); d.drawLine((int)tbX, (int)tbY, (int)(tbX + DXT[tbDir] * 8), (int)(tbY + DYT[tbDir] * 8), 0); d.drawLine((int)tbX + 0, (int)tbY + 1, (int)(tbX + DXT[tbDir] * 8), (int)(tbY + DYT[tbDir] * 8) + 1, 1);
  for (int i = 0; i < 5; i++) if (tbE[i].on) { cBody((int)tbE[i].x, (int)tbE[i].y, tbE[i].dir, 8, 6, false); d.drawLine((int)tbE[i].x, (int)tbE[i].y, (int)(tbE[i].x + DXT[tbE[i].dir] * 8), (int)(tbE[i].y + DYT[tbE[i].dir] * 8), 1); if (tbE[i].hp > 1) d.drawPixel((int)tbE[i].x, (int)tbE[i].y, 1); }
  for (int i = 0; i < 10; i++) if (tbB[i].life > 0) d.fillRect((int)tbB[i].x, (int)tbB[i].y, 2, 2, 1);
  for (int i = 0; i < tbHP; i++) d.fillRect(3 + i * 5, 12, 4, 3, 1);
  d.setCursor(104, 12); d.printf("W%d", tbWave);
}

static void gmShiftNew(uint32_t dl) {   // timers of the newer games
  cWantT += dl; cShootAt += dl; cHitAt += dl; cMEnd += dl; cNextM += dl; cWepT += dl; cMsgT += dl; cSelAt += dl; cTurnAt += dl; cTap2 += dl;
  tnNext += dl; mqEnd += dl; skNext += dl; skFire += dl; skLast += dl; ttAt += dl; ttRep += dl; ttOk += dl; smAt += dl; rnSlow += dl; rnX2 += dl; rnFlash += dl; tbSelAt += dl; tbTurnAt += dl; tbShootAt += dl;
  for (int i = 0; i < 5; i++) { tbE[i].shoot += dl; tbE[i].turn += dl; }
}
static void stepBG(float k, uint32_t now) {
  uint8_t edge = gKeys & ~gKeysPrev, rel = gKeysPrev & ~gKeys; gKeysPrev = gKeys;
  if (gmId == 26) { stepCity(k, now, edge, rel); return; } if (gmId == 27) { stepSoul(k, now, edge); return; }
  if (gmId == 28) { stepTunnel(k, now, edge); return; } if (gmId == 29) { stepMaze(k, now); return; } if (gmId == 30) { stepSky(k, now, edge); return; } if (gmId == 31) { stepTetris(k, now, edge); return; } if (gmId == 32) { stepSimon(k, now, edge); return; }
  if (gmId == 33) { stepCannon(k, now, edge, rel); return; } if (gmId == 34) { stepRunner(k, now, edge); return; } if (gmId == 35) { stepTank(k, now, edge, rel); return; } if (gmId == 36) { stepBunker(k, now); return; }
  if (gmId == 23) {   // Pong Pro: UP / DOWN move the paddle, OK = smash
    if (gKeys & 1) pgY -= 2.4f * k; if (gKeys & 2) pgY += 2.4f * k; if (pgY < 18) pgY = 18; if (pgY > 55) pgY = 55;
    float sp = 1.0f + gmScore * 0.03f; if (sp > 1.9f) sp = 1.9f; if (pgAI < pgBy - 2) pgAI += sp * k; else if (pgAI > pgBy + 2) pgAI -= sp * k; if (pgAI < 17) pgAI = 17; if (pgAI > 56) pgAI = 56;
    if (now < pgGo) return;
    if (pgVx == 0) { pgVx = (random(0, 2) ? 1.5f : -1.5f); pgVy = (random(0, 9) - 4) * 0.25f; }
    pgBx += pgVx * k; pgBy += pgVy * k;
    if (pgBy < 11) { pgBy = 11; pgVy = fabsf(pgVy); } if (pgBy > 61) { pgBy = 61; pgVy = -fabsf(pgVy); }
    if (pgVx < 0 && pgBx <= 8 && pgBx > 2 && fabsf(pgBy - pgY) < 10) { pgVx = fabsf(pgVx) * 1.06f; pgVy += (pgBy - pgY) * 0.14f; pgSmash = false; if (gKeys & 4) { pgVx *= 1.35f; pgSmash = true; } if (pgVx > 3.8f) pgVx = 3.8f; gmScore++; }
    if (pgVx > 0 && pgBx >= 120 && pgBx < 126 && fabsf(pgBy - pgAI) < 9) { pgVx = -fabsf(pgVx); pgVy += (pgBy - pgAI) * 0.1f; }
    if (pgVy > 2.6f) pgVy = 2.6f; if (pgVy < -2.6f) pgVy = -2.6f;
    if (pgBx > 127) { gmScore += 3; pgBx = 64; pgBy = 36; pgVx = 0; pgGo = now + 700; }
    if (pgBx < 1) { pgLv--; pgBx = 64; pgBy = 36; pgVx = 0; pgGo = now + 700; if (pgLv <= 0) gmDie(now); }
  } else if (gmId == 24) {   // Snake Pro: UP = turn left, DOWN = turn right, OK = speed up
    if (edge & 1) snDir = (snDir + 3) & 3; if (edge & 2) snDir = (snDir + 1) & 3;
    uint32_t gap = (gKeys & 4) ? 70 : 150; if (now < snAt) return; snAt = now + gap;
    int nx = snx[0] + PDX[snDir], ny = sny[0] + PDY[snDir];
    if (nx < 0 || nx > 31 || ny < 0 || ny > 12) { gmDie(now); return; }
    for (int i = 0; i < snLen - 1; i++) if (snx[i] == nx && sny[i] == ny) { gmDie(now); return; }
    bool eat = (nx == fdX && ny == fdY); if (eat && snLen < 128) snLen++;
    for (int i = snLen - 1; i > 0; i--) { snx[i] = snx[i - 1]; sny[i] = sny[i - 1]; } snx[0] = nx; sny[0] = ny;
    if (eat) { gmScore++; snFood(); }
  } else {   // Road Racer 3D: UP = steer left, DOWN = steer right, OK = turbo
    float sp = 1.2f + gmScore * 0.012f; if (sp > 2.4f) sp = 2.4f; if (gKeys & 4) sp *= 1.5f; if (fabsf(rcX) > 1.0f) sp *= 0.5f;
    rcPos += sp * 2.2f * k; rcCurve = sinf(rcPos * 0.0032f) * sinf(rcPos * 0.0011f + 1.0f) * (rcPos < 500 ? rcPos / 500.0f : 1.0f);
    rcX += rcCurve * sp * 0.0025f * k; float st = 0.03f * k * (0.6f + sp * 0.4f); if (gKeys & 1) rcX -= st; if (gKeys & 2) rcX += st;
    if (rcX < -1.4f) rcX = -1.4f; if (rcX > 1.4f) rcX = 1.4f;
    gmScore = (uint32_t)(rcPos / 25);
    for (int i = 0; i < 3; i++) {
      float rel = gox[i] - rcPos;
      if (rel < -8) { gox[i] = rcPos + 230 + random(0, 120); goy[i] = random(-70, 71) / 100.0f; }
      else if (rel < 4 && rel > -3 && fabsf(goy[i] - rcX) < 0.24f) gmDie(now);
    }
  }
}
static void drawBG(uint32_t now) {
  if (gmId == 23) {
    for (int y = 12; y < 62; y += 6) d.drawFastVLine(64, y, 3, 1); d.drawFastHLine(0, 10, 128, 1); d.drawFastHLine(0, 63, 128, 1);
    d.fillRect(3, (int)pgY - 8, 3, 16, 1); d.fillRect(122, (int)pgAI - 7, 3, 14, 1); d.fillCircle((int)pgBx, (int)pgBy, 2, 1);
    if (pgSmash && now / 100 % 2) d.drawCircle((int)pgBx, (int)pgBy, 4, 1);
    for (int i = 0; i < pgLv; i++) d.fillCircle(100 + i * 7, 4, 2, 1);
  } else if (gmId == 24) { drawSnakeG(now); }
  else if (gmId == 26) drawCity(now);
  else if (gmId == 27) drawSoul(now);
  else if (gmId == 28) drawTunnel(now); else if (gmId == 29) drawMaze(now); else if (gmId == 30) drawSky(now); else if (gmId == 31) drawTetris(now); else if (gmId == 32) drawSimon(now); else if (gmId == 33) drawCannon(now); else if (gmId == 34) drawRunner(now); else if (gmId == 35) drawTank(now); else if (gmId == 36) drawBunker(now);
  else {
    static float zt[46]; static bool zi = false; if (!zi) { zi = true; for (int r = 1; r < 46; r++) zt[r] = 40.0f / r; }
    d.drawFastHLine(0, 19, 128, 1);
    int mo = (int)(rcCurve * -12); d.drawLine(10 + mo, 19, 24 + mo, 11, 1); d.drawLine(24 + mo, 11, 38 + mo, 19, 1); d.drawLine(70 + mo, 19, 88 + mo, 9, 1); d.drawLine(88 + mo, 9, 106 + mo, 19, 1);
    for (int y = 20; y < 64; y++) {
      int r = y - 19, dy = 63 - y; float w = r * 1.5f; float cx = 64 - rcX * w * 0.9f + rcCurve * dy * dy * 0.015f;
      bool st = ((int)(zt[r] * 0.9f + rcPos * 0.08f) & 1);
      int L = (int)(cx - w), R = (int)(cx + w); d.drawPixel(L, y, 1); d.drawPixel(R, y, 1); if (st) { d.drawPixel(L - 1, y, 1); d.drawPixel(R + 1, y, 1); d.drawPixel(L + 1, y, 1); d.drawPixel(R - 1, y, 1); }
      if (st && r > 2) d.drawPixel((int)cx, y, 1);
    }
    for (int i = 0; i < 3; i++) {
      float rel = gox[i] - rcPos; if (rel < -2 || rel > 260) continue;
      float s = 1.0f / (1.0f + rel * 0.045f); int y = 19 + (int)(44 * s); if (y > 62) y = 62; int r = y - 19, dy = 63 - y; float w = r * 1.5f;
      int x = (int)(64 + (goy[i] - rcX) * w * 0.9f + rcCurve * dy * dy * 0.015f); int cw = 2 + (int)(11 * s), ch = 1 + (int)(7 * s);
      d.fillRect(x - cw / 2, y - ch, cw, ch, 1); if (cw > 5) d.fillRect(x - cw / 2 + 1, y - ch + 1, cw - 2, ch / 3 + 1, 0);
    }
    if (gmSt != 2 || (now / 120) & 1) { d.fillRect(58, 57, 12, 5, 1); d.fillRect(60, 53, 8, 5, 1); d.fillRect(61, 54, 6, 2, 0); d.fillRect(56, 59, 3, 4, 1); d.fillRect(69, 59, 3, 4, 1); }
    if (gKeys & 4) { d.drawLine(60, 63, 58, 63 - (int)(now / 40 % 4), 1); d.drawLine(67, 63, 69, 63 - (int)(now / 40 % 3), 1); }
  }
}
static void gmHud2(uint32_t now) {
  if (gmId == 26) { d.fillRect(0, 0, 128, 9, 0); d.setTextColor(1); char b[24]; snprintf(b, sizeof b, "$%lu M%d", (unsigned long)gmScore, cMi + 1); d.setCursor(2, 0); d.print(b); d.setCursor(78, 0); for (int i = 0; i < cWanted; i++) d.write('*'); d.setCursor(100, 0); d.print(cWep == 0 ? "PST" : cWep == 1 ? "SHG" : "SMG"); return; }
  if (gmId >= 27) return;   // extra per-game HUD bits (drawn on top of the HUD strip)
  (void)now;
  if (gmId == 10) { d.drawRect(90, 1, 36, 6, 1); d.fillRect(91, 2, (int)(shE * 34 / 100), 4, 1); }
  else if (gmId == 11) { for (int i = 0; i < pLives; i++) { d.fillCircle(106 + i * 8, 4, 2, 1); } }
  else if (gmId == 13) { for (int i = 0; i < soulHp; i++) { d.fillCircle(92 + i * 7, 3, 1, 1); d.fillCircle(94 + i * 7, 3, 1, 1); d.drawPixel(93 + i * 7, 5, 1); } }
  else if (gmId == 15) { for (int i = 0; i < wmLives; i++) d.fillRect(96 + i * 6, 2, 4, 5, 1); }
  else if (gmId == 17) { for (int i = 0; i < fcLives; i++) d.fillCircle(98 + i * 7, 4, 2, 1); }
  else if (gmId == 21) { for (int i = 0; i < rhLv; i++) d.fillRect(100 + i * 7, 2, 5, 5, 1); }
  else if (gmId == 7) { char b[8]; snprintf(b, sizeof b, "%ds", 45 - (int)gT); d.setCursor(110, 1); d.print(b); }
}
static bool holdGame() { switch (gmId) { case 1: case 2: case 4: case 5: case 7: case 8: case 10: case 13: case 17: case 18: case 19: case 20: case 22: return true; default: return false; } }
static void gmIntro() {
  d.fillRect(0, 0, 128, 11, 1); d.setTextColor(0); d.setTextSize(1); d.setCursor(64 - (int)strlen(GAME_NAMES[gmId + 2]) * 3, 2); d.print(GAME_NAMES[gmId + 2]); d.setTextColor(1);
  d.drawRect(2, 15, 20, 20, 1); gmIcon(4, 17, gmId + 2, 2, 1);
  for (int i = 0; i < 3; i++) { d.setCursor(25, 15 + i * 10); d.print(GM_HOW[gmId][i]); }
  char b[24]; snprintf(b, sizeof b, "Best %lu", (unsigned long)gmHi[gmId]); d.setCursor(2, 43); d.print(b);
  d.setCursor(54, 43); d.print(gmId >= 23 ? "\x18\x19=pause" : (holdGame() ? "Hold3s=pause" : "Hold1s=pause"));
  d.drawFastHLine(0, 53, 128, 1); d.setCursor(2, 56); d.print("\x18 start"); d.setCursor(128 - 7 * 6 - 2, 56); d.print("\x19 menu");
}
static void gmDraw(uint32_t now) {
  if (gmSt == 0) { gmIntro(); gmLast = now; return; }
  float k = (now - gmLast) / 16.7f; if (k > 2) k = 2; gmLast = now;
  if (gmSt == 1 && gmId >= 23) stepBG(k, now); else if (gmSt == 1) switch (gmId) { case 0: stepFlappy(k, now); break; case 1: stepGeo(k, now); break; case 2: stepJet(k, now); break; case 3: stepCana(k, now); break; case 4: stepSubway(k, now); break; case 5: stepHeli(k, now); break; case 6: stepInvaders(k, now); break;
    case 7: stepTiny(k, now); break; case 8: stepSki(k, now); break; case 9: stepMissile(k, now); break; case 10: stepLaser(k, now); break; case 11: stepPac(k, now); break; case 12: stepKnife(k, now); break; case 13: stepSoul(k, now); break; case 14: stepSnake(k, now); break; case 15: stepWhack(k, now); break; case 16: stepStack(k, now); break; case 17: stepFruit(k, now); break; case 18: stepBrick(k, now); break; case 19: stepPong(k, now); break; case 20: stepDoodle(k, now); break; case 21: stepHopper(k, now); break; default: stepLander(k, now); break; }
  if (gmId >= 23) drawBG(now); else switch (gmId) { case 0: drawFlappyG(now); break; case 1: drawGeoG(now); break; case 2: drawJetG(now); break; case 3: drawCanaG(now); break; case 4: drawSubwayG(now); break; case 5: drawHeliG(now); break; case 6: drawInvadersG(now); break;
    case 7: drawTinyG(now); break; case 8: drawSkiG(now); break; case 9: drawMissileG(now); break; case 10: drawLaserG(now); break; case 11: drawPacG(now); break; case 12: drawKnifeG(now); break; case 13: drawSoulG(now); break; case 14: drawSnakeG(now); break; case 15: drawWhackG(now); break; case 16: drawStackG(now); break; case 17: drawFruitG(now); break; case 18: drawBrickG(now); break; case 19: drawPongG(now); break; case 20: drawDoodleG(now); break; case 21: drawHopperG(now); break; default: drawLanderG(now); break; }
  d.fillRect(0, 0, 128, 9, 0); gmHud(); gmHud2(now);
  if (gmSt == 3) {
    d.fillRect(10, 14, 108, 38, 0); d.drawRect(10, 14, 108, 38, 1); d.drawRect(12, 16, 104, 34, 1);
    d.setCursor(46, 19); d.print("PAUSED"); d.setCursor(cx6("\x18 continue"), 30); d.print("\x18 continue"); d.setCursor(cx6("\x19 quit"), 40); d.print("\x19 quit");
  }
  if (gmSt == 2 && now - gmDeadAt > 450) {
    d.fillRect(6, 14, 116, 38, 0); d.drawRect(6, 14, 116, 38, 1); d.drawRect(8, 16, 112, 34, 1);
    d.setCursor(40, 19); d.print("GAME OVER"); char b[26]; snprintf(b, sizeof b, "Score %lu Best %lu", (unsigned long)gmScore, (unsigned long)gmHi[gmId]); d.setCursor(64 - (int)strlen(b) * 3, 30); d.print(b);
    d.setCursor(cx6("\x18 retry   \x19 menu"), 40); d.print("\x18 retry   \x19 menu");
  }
}
#define MENU_N (NG)   // Dino + Coin + games, minus Snake and Snake Pro (removed as duplicates of each other)
static int menuEnt(int i) {   // the 3D games (Road Racer 3D, GTA - NEW YORK) come first; Snake (e=16) and Snake Pro (e=26) are skipped entirely
  static const uint8_t F[7] = {28, 27, 30, 31, 32, 0, 1};
  if (i < 7) return F[i];
  static const uint8_t MID[23] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17, 18, 19, 20, 21, 22, 23, 24, 25};
  if (i <= 29) return MID[i - 7];
  if (i == 30) return 29;
  return i + 2;
}
static const char* menuName(int i) { return GAME_NAMES[i]; }
static void drawMenu(uint32_t now) {
  d.fillRect(0, 0, 128, 10, 1); d.setTextColor(0); d.setTextSize(1); d.setCursor(3, 1); d.print("GAMES"); char n[10]; snprintf(n, sizeof n, "%d/%d", menuSel + 1, MENU_N); d.setCursor(125 - (int)strlen(n) * 6, 1); d.print(n);
  int top = menuSel - 1; if (top < 0) top = 0; if (top > MENU_N - 4) top = MENU_N - 4;
  for (int r = 0; r < 4; r++) { int idx = top + r; int y = 12 + r * 10; bool sel = idx == menuSel;
    if (sel) { d.fillRoundRect(0, y - 1, 120, 10, 2, 1); gmIcon(3, y, menuEnt(idx), 1, 0); d.setTextColor(0); d.setCursor(15 + ((now / 300) % 2), y + 1); }
    else { gmIcon(3, y, menuEnt(idx), 1, 1); d.setTextColor(1); d.setCursor(15, y + 1); }
    d.print(menuName(menuEnt(idx))); }
  d.setTextColor(1); int sh = 40 * 4 / (MENU_N); if (sh < 5) sh = 5; int sy = 11 + (40 - sh) * top / (MENU_N - 4); d.drawFastVLine(125, 11, 40, 1); d.fillRect(124, sy, 3, sh, 1);
  d.drawFastHLine(0, 53, 128, 1); d.setCursor(2, 56); d.print("\x18\x19 move  OK pick");
}

// =====================================================================================
//  v2.1 additions: pause box, phone battery icon, incoming call, interactive manual
// =====================================================================================
static bool gPaused = false;
static void drawPauseBox() {
  d.fillRect(14, 14, 100, 38, 0); d.drawRect(14, 14, 100, 38, 1); d.drawRect(16, 16, 96, 34, 1);
  d.fillRect(52, 19, 3, 9, 1); d.fillRect(58, 19, 3, 9, 1); d.setTextColor(1); d.setTextSize(1); d.setCursor(66, 20); d.print("PAUSED");
  d.setCursor(cx6("\x18 continue"), 32); d.print("\x18 continue"); d.setCursor(cx6("\x19 quit"), 41); d.print("\x19 quit");
}
static void drawBattIcon(int x, int y, int pct, bool chg, uint16_t c = 1) {
  d.drawRect(x, y, 14, 7, c); d.fillRect(x + 14, y + 2, 2, 3, c);
  int w = pct * 10 / 100; if (w < 1 && pct > 0) w = 1; if (w > 10) w = 10; d.fillRect(x + 2, y + 2, w, 3, c);
  if (chg) { d.drawPixel(x + 6, y + 1, c ? 0 : 1); d.drawPixel(x + 7, y + 3, c ? 0 : 1); d.drawPixel(x + 6, y + 5, c ? 0 : 1); }
}
static void drawCall(const char *name, uint32_t el, uint32_t now) {
  d.fillRect(0, 0, 128, 10, 1); d.setTextColor(0); d.setTextSize(1); d.setCursor(cx6("INCOMING CALL"), 1); d.print("INCOMING CALL"); d.setTextColor(1);
  int sh = (int)(sinf(now / 55.0f) * 2.0f);
  d.drawRoundRect(9 + sh, 15, 15, 28, 3, 1); d.drawRect(11 + sh, 18, 11, 17, 1); d.fillCircle(16 + sh, 39, 1, 1); d.drawFastHLine(14 + sh, 16, 4, 1);
  int w = (now / 250) % 3; for (int i = 0; i <= w; i++) { arcP(16, 29, 14 + i * 3, 150, 210); arcP(16, 29, 14 + i * 3, 330, 360); arcP(16, 29, 14 + i * 3, 0, 30); }
  int n = strlen(name);
  if (n <= 7) { d.setTextSize(2); d.setCursor(36, 22); d.print(name); d.setTextSize(1); }
  else marquee(36, 26, 90, name, now);
  d.setCursor(36, 14); d.print("Calling...");
  if ((now / 500) % 2) { d.setCursor(cx6("tap to dismiss"), 55); d.print("tap to dismiss"); }
  (void)el;
}
// ---------- main menu (4 / 7 taps) + settings ----------
#define MM_N 14
static const uint8_t MM_ICON[MM_N][8] = {
  {0x08, 0x2A, 0x49, 0x49, 0x41, 0x22, 0x1C, 0x00}, {0x3C, 0x42, 0xA5, 0x81, 0xA5, 0x99, 0x42, 0x3C}, {0x00, 0x1C, 0x3E, 0x7F, 0xFF, 0xFF, 0x7E, 0x00}, {0x3C, 0x42, 0x89, 0x8D, 0x81, 0x81, 0x42, 0x3C},
  {0x18, 0x1C, 0x16, 0x12, 0x12, 0x72, 0xF2, 0x60}, {0x00, 0x7E, 0xFF, 0xDB, 0xFF, 0xE7, 0x7E, 0x00}, {0x3C, 0x42, 0x99, 0xBD, 0xBD, 0x99, 0x42, 0x3C},
  {0x3C, 0x24, 0x24, 0x24, 0x24, 0x3C, 0x3C, 0x18}, {0x18, 0x00, 0x38, 0x18, 0x18, 0x18, 0x3C, 0x00}, {0x3C, 0x42, 0x99, 0x99, 0x99, 0x99, 0x42, 0x3C},
  {0x7E, 0x81, 0xBD, 0x81, 0xFF, 0xAA, 0xAA, 0xFF}, {0x1C, 0x14, 0x7F, 0x41, 0x7F, 0x08, 0x08, 0x08}, {0x18, 0x5A, 0x3C, 0xE7, 0xE7, 0x3C, 0x5A, 0x18},
  {0x18, 0x24, 0x40, 0x4F, 0x49, 0x02, 0x24, 0x18}};
static const char* const MM_TXT[MM_N] = {"Shutdown", "Faces", "Weather", "Time", "Music", "Games", "Coin Flip", "Find Phone", "System Info", "Web Setup", "Storage", "Tools", "Settings", "Reboot"};
static bool menuStyle = false;
static void drawMainMenuList(uint8_t sel, uint32_t now) {
  d.fillRect(0, 0, 128, 10, 1); d.setTextColor(0); d.setTextSize(1); d.setCursor(3, 1); d.print("MENU"); char n[10]; snprintf(n, sizeof n, "%d/%d", sel + 1, MM_N); d.setCursor(125 - (int)strlen(n) * 6, 1); d.print(n);
  int top = sel - 1; if (top < 0) top = 0; if (top > MM_N - 4) top = MM_N - 4;
  for (int r = 0; r < 4; r++) { int idx = top + r, y = 12 + r * 10; bool s = idx == sel;
    if (s) d.fillRoundRect(0, y - 1, 120, 10, 2, 1);
    uint16_t col = s ? 0 : 1; for (int rr = 0; rr < 8; rr++) for (int cc = 0; cc < 8; cc++) if (MM_ICON[idx][rr] & (0x80 >> cc)) d.drawPixel(3 + cc, y + rr, col);
    d.setTextColor(col); d.setCursor(15 + (s ? (int)((now / 300) % 2) : 0), y + 1); d.print(MM_TXT[idx]); }
  d.setTextColor(1); int sh = 5, sy = 11 + (40 - sh) * top / (MM_N - 4); d.drawFastVLine(125, 11, 40, 1); d.fillRect(124, sy, 3, sh, 1);
  d.drawFastHLine(0, 53, 128, 1); d.setCursor(2, 56); d.print("\x18\x19 move  OK pick");
}
static void drawMainMenuGrid(uint8_t sel, uint32_t now) {   // 3x2 tiles per page, big icons
  d.fillRect(0, 0, 128, 10, 1); d.setTextColor(0); d.setTextSize(1); d.setCursor(3, 1); d.print("MENU"); char n[10]; snprintf(n, sizeof n, "%d/%d", sel + 1, MM_N); d.setCursor(125 - (int)strlen(n) * 6, 1); d.print(n);
  int page = sel / 3, start = page * 3;   // one row of 3 big tiles per page: no label ever collides with the footer
  for (int i = 0; i < 3 && start + i < MM_N; i++) {
    int idx = start + i, cx = 21 + i * 43, y = 13; bool s = idx == sel;
    if (s) { d.drawRoundRect(cx - 17, y - 1, 35, 36, 3, 1); d.drawRoundRect(cx - 18, y - 2, 37, 38, 3, (now / 300) % 2); }
    for (int rr = 0; rr < 8; rr++) for (int cc = 0; cc < 8; cc++) if (MM_ICON[idx][rr] & (0x80 >> cc)) d.fillRect(cx - 8 + cc * 2, y + 1 + rr * 2, 2, 2, 1);
    char t[7]; strlcpy(t, MM_TXT[idx], sizeof t); int tx = cx - (int)strlen(t) * 3; if (tx < 0) tx = 0; if (tx > 128 - (int)strlen(t) * 6) tx = 128 - (int)strlen(t) * 6;
    d.setTextColor(1); d.setCursor(tx, y + 20); d.print(t);
  }
  d.drawFastHLine(0, 53, 128, 1); d.setCursor(2, 56); d.print("\x18\x19 move  OK pick");
}
static void drawMainMenu(uint8_t sel, uint32_t now) { if (menuStyle) drawMainMenuGrid(sel, now); else drawMainMenuList(sel, now); }
#define ST_N 16
#define BOOT_N 7
static const char* const ST_TXT[ST_N] = {"Boot Animation", "Brightness", "Auto Bright", "Night Mode", "Sleep Timer", "Feedback", "Time Format", "Temperature", "Menu Style", "Flip Screen", "Notifications", "WiFi", "Bluetooth", "Privacy Lock", "General Mgmt", "About"};
static const char* const BOOT_TXT[BOOT_N] = {"The Bird", "Transformer", "Glitch", "LIB", "Ultra", "Arno Pulse", "My GIF"};
static const char* const PL_TXT[3] = {"Set / Change Pass", "Remove Password", "Lock Now"};
static const char* const GEN_TXT[3] = {"Reset Settings", "Reset Game Scores", "Factory Reset"};
static void drawList(const char *title, const char* const* L, int n, int sel, int check, const char* const* vals, const char *msg) {
  headerBar(title); char c[10]; snprintf(c, sizeof c, "%d/%d", sel + 1, n); d.setTextColor(0); d.setCursor(125 - (int)strlen(c) * 6, 1); d.print(c);
  int top = sel - 1; if (top > n - 4) top = n - 4; if (top < 0) top = 0;
  for (int r = 0; r < 4 && top + r < n; r++) { int idx = top + r, y = 12 + r * 10; bool s = idx == sel;
    if (s) d.fillRoundRect(0, y - 1, 122, 10, 2, 1);
    d.setTextColor(s ? 0 : 1); d.setCursor(4, y + 1); d.print(L[idx]);
    if (vals) { const char *v = vals[idx]; if (!v[0]) { d.setCursor(112, y + 1); d.print("\x10"); } else { d.setCursor(118 - (int)strlen(v) * 6, y + 1); d.print(v); } }
    else if (check == idx) { uint16_t cc = s ? 0 : 1; d.drawLine(108, y + 4, 111, y + 7, cc); d.drawLine(111, y + 7, 117, y + 1, cc); d.drawLine(108, y + 5, 111, y + 8, cc); d.drawLine(111, y + 8, 117, y + 2, cc); } }
  d.setTextColor(1); d.drawFastHLine(0, 53, 128, 1); d.setCursor(2, 56); d.print(msg[0] ? msg : "\x18\x19 move  OK pick");
}
static void drawSettings(int page, int sel, int confirm, int bootAnim, const char* const* vals, const char *msg) {
  if (confirm) {
    static const char* const T[6] = {"", "RESET SETTINGS", "FACTORY RESET", "RESET SCORES", "SHUT DOWN", "REBOOT"};
    headerBar(T[confirm]); d.setTextColor(1);
    if (confirm == 1) { d.setCursor(0, 14); d.print("Boot animation,"); d.setCursor(0, 24); d.print("brightness, sleep,"); d.setCursor(0, 34); d.print("WiFi, Bluetooth..."); }
    else if (confirm == 2) { d.setCursor(0, 14); d.print("Erases EVERYTHING:"); d.setCursor(0, 24); d.print("WiFi, user details,"); d.setCursor(0, 34); d.print("settings, scores."); }
    else if (confirm == 3) { d.setCursor(0, 14); d.print("Clears all game"); d.setCursor(0, 24); d.print("scores. The dino"); d.setCursor(0, 34); d.print("egg 1702 returns."); }
    else if (confirm == 4) { d.setCursor(0, 14); d.print("Turns the Buddy off."); d.setCursor(0, 24); d.print("Press any button"); d.setCursor(0, 34); d.print("to wake it up."); }
    else { d.setCursor(0, 14); d.print("Restarts right now."); d.setCursor(0, 24); d.print("Takes a few"); d.setCursor(0, 34); d.print("seconds."); }
    d.drawFastHLine(0, 52, 128, 1); d.setCursor(2, 55); d.print("OK YES    \x19 NO"); return;
  }
  if (page == 3) {
    headerBar("ABOUT"); d.setTextColor(1); d.setCursor(0, 14); d.print("Desk Buddy"); d.setCursor(0, 24); d.print(vals[16]); d.setCursor(0, 34); d.print("By- Arnod");
    d.setCursor(0, 44); d.print("UP DOWN OK BACK MENU"); d.drawFastHLine(0, 52, 128, 1); d.setCursor(2, 55); d.print("OK back"); return;
  }
  if (page == 0) { drawList("SETTINGS", ST_TXT, ST_N, sel, -1, vals, msg); return; }
  if (page == 1) { drawList("BOOT ANIMATION", BOOT_TXT, BOOT_N, sel, bootAnim, nullptr, msg); return; }
  if (page == 4) { drawList("PRIVACY LOCK", PL_TXT, 3, sel, -1, nullptr, msg); return; }
  drawList("GENERAL MGMT", GEN_TXT, 3, sel, -1, nullptr, msg);
}

// ---------- Tools: Pomodoro, Alarm, Wi-Fi scan, Oracle ----------
#define TL_N 12
static const char* const TL_TXT[TL_N] = {"Pomodoro", "Alarm Clock", "Stopwatch", "Timer", "Wi-Fi Scan", "Hi-Scores", "Oracle", "Set Date/Time", "Saved Wi-Fi", "Number Picker", "Dice Roller", "Flashlight"};
static void drawNumPicker(int n, int stage, int pick, uint32_t el) {
  headerBar("NUMBER PICKER");
  if (stage == 0) {
    d.setTextColor(1); char b[20]; snprintf(b, sizeof b, "Players: %d", n); d.setCursor(cx6(b), 20); d.print(b);
    d.drawTriangle(14, 30, 24, 30, 19, 23, 1); d.drawTriangle(14, 40, 24, 40, 19, 47, 1);
    d.drawFastHLine(0, 53, 128, 1); d.setCursor(2, 56); d.print("\x18\x19 players  OK spin");
    return;
  }
  bool spinning = stage == 1;
  int show; if (spinning) { float t = el / 1800.0f; float ease = 1 - (1 - t) * (1 - t) * (1 - t); uint32_t step = 60 + (uint32_t)(ease * 260); show = 1 + ((el / step) % n); }
  else show = pick;
  d.drawCircle(64, 31, 20, 1); if (spinning) d.drawCircle(64, 31, 23, (el / 120) % 2);
  char b[6]; snprintf(b, sizeof b, "%d", show); d.setTextSize(2); d.setCursor(64 - (int)strlen(b) * 6, 22); d.print(b); d.setTextSize(1);
  if (!spinning) { const char *t = "PICKED!"; d.setCursor(cx6(t), 48); d.print(t); }
  d.drawFastHLine(0, 53, 128, 1); d.setCursor(2, 56); d.print(spinning ? "Spinning..." : "OK again  \x18\x19 players");
}
static void drawDice(int a, int b) {
  headerBar("DICE ROLLER");
  static const uint8_t PIP[6][7] = {{0,0,1,0,0,0,0},{1,0,0,0,0,0,1},{1,0,1,0,0,0,1},{1,0,1,0,1,0,1},{1,1,1,0,1,1,1},{1,1,1,1,1,1,1}};   // 7 pip slots per face, center/corners/mid-sides
  static const int8_t PX[7] = {-9,9,-9,0,9,-9,9}, PY[7] = {-9,-9,0,0,0,9,9};
  for (int k = 0; k < 2; k++) { int cx = k ? 83 : 35, v = (k ? b : a) - 1;
    d.drawRoundRect(cx - 15, 17, 30, 30, 5, 1);
    for (int p = 0; p < 7; p++) if (PIP[v][p]) d.fillCircle(cx + PX[p], 32 + PY[p], 2, 1);
  }
  char s[6]; snprintf(s, sizeof s, "= %d", a + b); d.setTextColor(1); d.setCursor(cx6(s), 50); d.print(s);
  d.drawFastHLine(0, 53, 128, 1); d.setCursor(2, 56); d.print("OK/UP/DN roll");
}
static void drawPomo(bool work, bool run, uint32_t remMs, uint32_t totMs, int cycles) {
  headerBar(work ? "POMODORO  FOCUS" : "POMODORO  BREAK");
  uint32_t t = (remMs + 999) / 1000; char b[8]; snprintf(b, sizeof b, "%02u:%02u", (unsigned)(t / 60), (unsigned)(t % 60));
  d.setTextColor(1); d.setTextSize(3); d.setCursor(19, 14); d.print(b); d.setTextSize(1);
  d.drawRect(8, 40, 112, 8, 1); d.fillRect(10, 42, (int)(108.0f * (totMs - remMs) / (totMs ? totMs : 1)), 4, 1);
  for (int i = 0; i < 4; i++) { if (i < cycles % 4 || (cycles && cycles % 4 == 0 && !work)) d.fillCircle(6 + i * 9, 54, 3, 1); else d.drawCircle(6 + i * 9, 54, 3, 1); }
  d.setCursor(44, 52); d.print(run ? "\x18 pause OK skip" : "\x18 start OK skip");
}
static void drawWifiSaved(int sel, const char *const *names, int cur, bool roam) {   // 4 saved networks + auto-switch + reconnect
  headerBar("SAVED WI-FI"); d.setTextColor(1);
  for (int r = 0; r < 6; r++) {
    int y = 11 + r * 8; if (r == sel) d.fillRect(0, y - 1, 128, 9, 1); d.setTextColor(r == sel ? 0 : 1); d.setCursor(2, y);
    if (r < 4) { d.print(r + 1); d.print(' '); if (names[r][0]) { char nb[16]; strlcpy(nb, names[r], sizeof nb); d.print(nb); if (r == cur) { d.setCursor(116, y); d.print('*'); } } else d.print("(empty)"); }
    else if (r == 4) { d.print("Auto-switch: "); d.print(roam ? "ON" : "OFF"); } else d.print("Reconnect now");
  }
  d.setTextColor(1);
}
// ---------- Privacy lock screens ----------
static void drawLockIcon(int x, int y, int s, int lift) {   // padlock; lift > 0 opens the shackle
  int w = 8 * s, h = 6 * s;
  for (int t = 0; t < s; t++) d.drawRoundRect(x + 2 * s + t, y - lift + t, 4 * s - 2 * t, 4 * s + 2 - t, 2 * s, 1);   // shackle
  d.fillRoundRect(x, y + 4 * s + 1, w, h, 1, 1); d.fillRect(x + 4 * s - 1, y + 5 * s + 2, s > 1 ? 3 : 1, 2 * s - 1, 0);                                     // body + keyhole
}
static void drawLockSet(int stage, int len, const char *msg) {
  headerBar(stage ? "REPEAT PASSWORD" : "NEW PASSWORD"); d.setTextColor(1);
  drawLockIcon(56, 12, 2, 0);
  for (int i = 0; i < len && i < 8; i++) d.fillCircle(34 + i * 8, 40, 2, 1);
  d.setCursor(cx6(msg[0] ? msg : (stage ? "Press it again" : "Press 4-8 buttons")), 46); d.print(msg[0] ? msg : (stage ? "Press it again" : "Press 4-8 buttons"));
  d.drawFastHLine(0, 54, 128, 1); d.setCursor(4, 56); d.print("HOLD btn/touch = save");
}
static void drawUnlock(uint32_t ms) {   // click -> shackle springs open with a shake -> rings burst -> icon floats up & fades -> UNLOCKED pops in
  int cx = 64, cy = 28;
  float ease = ms < 420 ? 1 - (1 - (ms / 420.0f)) * (1 - (ms / 420.0f)) : 1;   // ease-out
  int lift = ms < 120 ? 0 : (int)(ease * 11);
  int shake = (ms > 120 && ms < 260) ? ((int)(ms / 25) % 2 ? 1 : -1) : 0;
  if (ms < 160) for (int i = 0; i < 4; i++) d.drawPixel(cx - 11 + random(0, 22), cy - 16 + random(0, 22), 1);   // click sparks
  if (ms >= 300) { float rp = (ms - 300) * 0.1f; for (int k = 0; k < 3; k++) { int r = (int)(rp - k * 7); if (r > 1 && r < 34) d.drawCircle(cx, cy, r, 1); } }
  int fy = ms > 650 ? -(int)((ms - 650) * 0.02f) : 0; if (fy < -9) fy = -9;   // icon drifts up after the rings
  if (ms < 1300) drawLockIcon(cx - 8 + shake, cy - 16 + fy, 2, lift);
  if (ms >= 420) {
    const char *t = "UNLOCKED"; int y = ms < 560 ? 63 - (int)((ms - 420) * 0.07f) : 53; d.setTextColor(1); d.setCursor(cx6(t), y); d.print(t);
    if (ms >= 560) { d.drawLine(cx - 18, 53 + 4, cx - 14, 53 + 8, 1); d.drawLine(cx - 14, 53 + 8, cx - 6, 53 - 2, 1); }   // little check mark beside it fades in
  }
}
static void drawClockSet(const int *v, int f) {   // v = year, month, day, hour, minute; f = field being edited
  headerBar("SET DATE / TIME"); d.setTextColor(1); char b[12]; d.setTextSize(2);
  snprintf(b, sizeof b, "%04d-%02d-%02d", v[0], v[1], v[2]); d.setCursor(4, 13); d.print(b);
  snprintf(b, sizeof b, "%02d:%02d", v[3], v[4]); d.setCursor(34, 33); d.print(b); d.setTextSize(1);
  static const uint8_t X[5] = {4, 64, 100, 34, 70}, W[5] = {48, 24, 24, 24, 24}, Y[5] = {29, 29, 29, 49, 49};
  d.fillRect(X[f], Y[f], W[f], 2, 1);
  d.drawFastHLine(0, 54, 128, 1); d.setCursor(2, 56); d.print(f == 4 ? "\x18 + \x19 -  OK save" : "\x18 + \x19 -  OK next");
}
static void drawAlarmSet(int h24, int m, bool on, int field) {
  headerBar("ALARM CLOCK"); d.setTextColor(1);
  int h = cfg24h ? h24 : (h24 % 12 == 0 ? 12 : h24 % 12); char b[8]; snprintf(b, sizeof b, "%02d:%02d", h, m);
  d.setTextSize(3); d.setCursor(19, 13); d.print(b); d.setTextSize(1);
  if (!cfg24h) { d.setCursor(104, 36); d.print(h24 >= 12 ? "PM" : "AM"); }
  if (field == 0) d.fillRect(19, 37, 34, 2, 1); else if (field == 1) d.fillRect(73, 37, 34, 2, 1);
  if (field == 2) { d.fillRoundRect(2, 42, 62, 10, 2, 1); d.setTextColor(0); } d.setCursor(6, 44); d.print(on ? "Alarm: ON" : "Alarm: OFF"); d.setTextColor(1);
  if (field == 3) { d.fillRoundRect(70, 42, 56, 10, 2, 1); d.setTextColor(0); } d.setCursor(74, 44); d.print("Save"); d.setTextColor(1);
  d.drawFastHLine(0, 54, 128, 1); d.setCursor(2, 56); d.print("\x18 + \x19 -  OK next");
}
static const char* const OR_ANS[12] = {"YES", "NO", "MAYBE", "ASK\nAGAIN", "FOR\nSURE", "NOT\nREALLY", "LIKELY", "UNLIKELY", "GO FOR\nIT", "WAIT", "TRY\nLATER", "NO WAY"};
static void dicePips(int x, int y, int v) {
  d.drawRoundRect(x, y, 36, 36, 5, 1); static const int8_t P[7][6][2] = {{}, {{18, 18}}, {{9, 9}, {27, 27}}, {{9, 9}, {18, 18}, {27, 27}}, {{9, 9}, {27, 9}, {9, 27}, {27, 27}}, {{9, 9}, {27, 9}, {18, 18}, {9, 27}, {27, 27}}, {{9, 9}, {27, 9}, {9, 18}, {27, 18}, {9, 27}, {27, 27}}};
  static const uint8_t N[7] = {0, 1, 2, 3, 4, 5, 6}; for (int i = 0; i < N[v]; i++) d.fillCircle(x + P[v][i][0], y + P[v][i][1], 3, 1);
}
static void drawOracle(int mode, bool rolling, uint32_t el, int d1, int d2, int ans, uint32_t now) {
  headerBar(mode == 0 ? "ORACLE  DICE" : "ORACLE  8-BALL"); d.setTextColor(1);
  int sx = rolling ? (int)((now / 40) % 5) - 2 : 0, sy = rolling ? (int)((now / 55) % 5) - 2 : 0;
  if (mode == 0) { dicePips(18 + sx, 12 + sy, d1); dicePips(74 - sx, 12 - sy, d2); char b[10]; snprintf(b, sizeof b, "= %d", d1 + d2); if (!rolling) { d.setCursor(cx6(b), 50); d.print(b); } }
  else { d.drawCircle(64 + sx, 32 + sy, 21, 1); d.drawCircle(64 + sx, 32 + sy, 20, 1);
    if (rolling) { d.setCursor(58 + sx, 29 + sy); d.print("?"); }
    else { char b[24]; strlcpy(b, OR_ANS[ans % 12], sizeof b); char *nl = strchr(b, '\n'); if (nl) { *nl = 0; d.setCursor(64 - (int)strlen(b) * 3, 25); d.print(b); d.setCursor(64 - (int)strlen(nl + 1) * 3, 35); d.print(nl + 1); } else { d.setCursor(64 - (int)strlen(b) * 3, 29); d.print(b); } } }
  d.drawFastHLine(0, 54, 128, 1); d.setCursor(2, 56); d.print("\x18 roll   \x19 dice/ball");
}
