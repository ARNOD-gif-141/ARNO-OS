#pragma once
// ARNO OS - 100 animated faces / icons for a 128x64 SSD1306
#include <Arduino.h>
#include <Adafruit_SSD1306.h>
extern Adafruit_SSD1306 d;

#define ARNO_FACES 187   // 0..186 = Arno Mode (140..145, 146..165, 166..185 = emo faces, 186 = My Face)
#define FACE_COUNT 187
static const char* const FACE_NAMES[FACE_COUNT] = {
  "Normal","Happy","Wink","Shy","Mustache","Bored","Laser Eyes","Hypnotic","Heartbeat","Pac-Man","Space Helmet","Lava Eyes","Panda","Bunny","Owl","Fox","Frog","Penguin","Unicorn","Octopus","Bat","Spider","Pumpkin","Snowman","Dragon","Bubble Gum","Rainbow Smile","Sound Wave","Wizard","Clown","Smiley Spin","Smirk","Winking Heart","Laughing","Crying","Enraged","Mind Blown","Starry Eyed","Thinking","Yawning","Skeptic","Sweating","In Love","Determined","Boo","Silly","Cool","Ninja","Robot","Cat","Nerd","Vampire","Ghost Panic","Angel","Devil","Money Eyes","Alien","Victorious","Teasing","Exhausted","Loading","Glitch","Pixel Heart","Cyber Shield","Matrix Code","Neon Spiral","Equalizer","Radar","Battery Low","Charging","WiFi Search","Bluetooth","Terminal","Skull","Crosshair","Gamepad","Rocket","Atom","Infinity","Biohazard","Radioactive","Fire","Water Drop","Lightning","Snowflake","Sun Rays","Crescent Moon","Cloud Rain","Wind Gust","Compass","Bullseye","Sleepy","Surprised","Kiss","Dizzy","Party Hat","Pirate","Sick","Coffee","Music Notes","Anime Sparkle","Puppy Eyes","Smug","Proud","Zen","Lovestruck","Nervous","Evil Grin","Dreamy","Wow","Cheeky","Shades Pro","Detective","Cyclops","Zombie","Retro TV","Tracker","Loading","Angry Puff","Sleepy Zzz","Robot", "Ghost", "Alien", "Pirate", "Vampire", "Nerd", "Dizzy", "Mustache", "Zombie", "Money", "Tongue", "LOL", "Sick", "Fire Angry", "Frozen", "Party", "Loading", "Headphones", "Pumpkin", "Cowboy", "Hamster","Snail","Ice Cream","Cactus","Jellyfish","Teddy","Kitsune","Robo Dog","Dino Egg","Astronaut","Samurai","Viking","Mummy","Snow Cat","Bee","Ladybug","Whale","Moon Face","Sun Face","Thunder","King","Diamond","Hacker","Gamer","Cyber Visor","Flame Skull","Emo Stare","Blushing Emo","Pout","Side Glance","Broken Heart","Dark Liner","Mood Swing","Quiet Emo","Love Note","Shy Blush","Heavy Liner","Flat Mood","Lonely Heart","Sleepy Emo","Smug Emo","Starstruck","Half Smile","Content Emo","Crying Heart","Deadpan","My Face"
};

// ---------- helpers ----------
static inline float rad(float a) { return a * 0.0174533f; }

static void arcP(int cx, int cy, int r, int a0, int a1, int th = 1) {
  for (int k = 0; k < th; k++) {
    int rr = r + k;
    for (int a = a0; a < a1; a += 8) {
      int b = a + 8; if (b > a1) b = a1;
      d.drawLine(cx + rr * cosf(rad(a)), cy + rr * sinf(rad(a)), cx + rr * cosf(rad(b)), cy + rr * sinf(rad(b)), 1);
    }
  }
}
static void ellA(int cx, int cy, int rx, int ry, int a0 = 0, int a1 = 360) {
  for (int a = a0; a < a1; a += 10) {
    int b = a + 10; if (b > a1) b = a1;
    d.drawLine(cx + rx * cosf(rad(a)), cy + ry * sinf(rad(a)), cx + rx * cosf(rad(b)), cy + ry * sinf(rad(b)), 1);
  }
}
static void tline(int x0, int y0, int x1, int y1) { d.drawLine(x0, y0, x1, y1, 1); d.drawLine(x0, y0 + 1, x1, y1 + 1, 1); }
static bool blk(uint32_t t) { return (t % 3300) < 130; }
static int lookX = 0, lookY = 0;   // "look-around" offset applied to eyes, updated every frame
static void eyeC(int x, int y, int r, uint32_t t) {
  x += lookX; y += lookY;
  uint32_t ph = t % 3300;
  if (ph < 130) {                                     // blink: eyelid closes in 3 steps, then opens
    if (ph >= 40 && ph < 90) { d.drawFastHLine(x - r, y, 2 * r + 1, 1); d.drawFastHLine(x - r + 1, y + 1, 2 * r - 1, 1); return; }
    d.fillCircle(x, y, r, 1); d.fillRect(x - r, y - r, 2 * r + 1, r + 1, 0); d.drawFastHLine(x - r, y, 2 * r + 1, 1); return;
  }
  d.fillCircle(x, y, r, 1);
  if (r >= 5) { d.fillRect(x + r / 3 - 1, y - r / 2 - 1, 2, 2, 0); d.drawPixel(x - r / 3, y + r / 2, 0); }   // glossy highlight
}
static void smile(int cx, int cy, int r, int th = 2) { arcP(cx, cy, r, 25, 155, th); }
static void heart(int cx, int cy, int s) {
  d.fillCircle(cx - s / 2, cy - s / 3, s / 2, 1);
  d.fillCircle(cx + s / 2, cy - s / 3, s / 2, 1);
  d.fillTriangle(cx - s, cy - s / 6, cx + s, cy - s / 6, cx, cy + s, 1);
}
static void star4(int cx, int cy, int r, float ang) {
  for (int i = 0; i < 4; i++) { float a = ang + i * 1.5708f; d.drawLine(cx, cy, cx + r * cosf(a), cy + r * sinf(a), 1); }
  for (int i = 0; i < 4; i++) { float a = ang + 0.785f + i * 1.5708f; d.drawLine(cx, cy, cx + (r / 2) * cosf(a), cy + (r / 2) * sinf(a), 1); }
  d.fillCircle(cx, cy, 2, 1);
}
static void dropShape(int x, int y) { d.fillCircle(x, y + 4, 3, 1); d.fillTriangle(x, y - 3, x - 3, y + 3, x + 3, y + 3, 1); }
static void txt(int x, int y, int s, const char* t) { d.setTextSize(s); d.setCursor(x, y); d.print(t); d.setTextSize(1); }

static void ghost(int cx, int cy, uint32_t t, bool panic) {
  arcP(cx, cy, 18, 180, 360, 2);
  d.drawFastVLine(cx - 18, cy, 22, 1); d.drawFastVLine(cx - 17, cy, 22, 1);
  d.drawFastVLine(cx + 18, cy, 22, 1); d.drawFastVLine(cx + 17, cy, 22, 1);
  for (int i = 0; i < 6; i++) {
    int x0 = cx - 18 + i * 6; int yb = cy + 27 + (int)(sinf(t / 120.0f + i) * 2);
    d.drawLine(x0, cy + 22, x0 + 3, yb, 1); d.drawLine(x0 + 3, yb, x0 + 6, cy + 22, 1);
  }
  if (panic) {
    d.drawCircle(cx - 7, cy - 2, 5, 1); d.drawCircle(cx + 7, cy - 2, 5, 1);
    d.fillCircle(cx - 7 + (int)(sinf(t / 60.0f) * 2), cy - 2, 2, 1);
    d.fillCircle(cx + 7 + (int)(sinf(t / 60.0f) * 2), cy - 2, 2, 1);
    d.drawRoundRect(cx - 5, cy + 6, 10, 11, 4, 1);
  } else {
    d.fillCircle(cx - 7, cy - 2, 4, 1); d.fillCircle(cx + 7, cy - 2, 4, 1);
    d.drawCircle(cx, cy + 9, 3, 1);
  }
}

static const char* const PIXHEART[10] = {
  "00110001100", "01111011110", "11111111111", "11111111111", "11111111111",
  "01111111110", "00111111100", "00011111000", "00001110000", "00000100000"
};

// ---------- faces 61-70 ----------
static void drawFace2(int idx, uint32_t t) {
  d.setTextColor(1); d.setTextSize(1); d.setTextWrap(false);
  lookX = (int)(sinf(t / 1300.0f) * sinf(t / 3100.0f) * 3.0f);
  lookY = (int)(sinf(t / 1700.0f + 1.0f) * 1.4f);
  switch (idx) {
    case 60: { // Sleepy: closed eyes, floating Z
      arcP(40, 24, 9, 20, 160, 2); arcP(88, 24, 9, 20, 160, 2);
      ellA(64, 48, 5, 4);
      for (int i = 0; i < 3; i++) { int ph = (int)((t / 18 + i * 40) % 120); int x = 100 + ph / 8, y = 22 - ph / 6; if (y > 0) txt(x, y, 1, "z"); }
    } break;
    case 61: { // Surprised
      int s = (t % 3000 < 200) ? 1 : 0;
      d.drawCircle(40 + lookX, 26, 10, 1); d.drawCircle(88 + lookX, 26, 10, 1);
      d.fillCircle(40 + lookX * 2, 26 + lookY, 3, 1); d.fillCircle(88 + lookX * 2, 26 + lookY, 3, 1);
      d.drawLine(30, 8 - s * 2, 50, 8 - s * 2, 1); d.drawLine(78, 8 - s * 2, 98, 8 - s * 2, 1);
      ellA(64, 50, 7 + (int)(sinf(t / 300.0f) * 1.5f), 8);
    } break;
    case 62: { // Kiss
      eyeC(40, 24, 5, t);
      d.drawLine(78, 20, 98, 24, 1); d.drawLine(78, 28, 98, 24, 1);
      d.drawCircle(64, 46, 4, 1); d.drawCircle(64, 46, 3, 1);
      int ph = (int)(t % 2000); if (ph < 1400) heart(76 + ph / 40, 44 - ph / 50, 4 + ph / 300);
    } break;
    case 63: { // Dizzy: spiral eyes
      for (int e = 0; e < 2; e++) {
        int cx = e ? 88 : 40, cy = 26; float a0 = t / 150.0f * (e ? -1 : 1);
        for (int k = 0; k < 40; k++) { float a = a0 + k * 0.45f, r = 1 + k * 0.3f; d.drawPixel(cx + r * cosf(a), cy + r * sinf(a), 1); d.drawPixel(cx + (r + 0.6f) * cosf(a), cy + (r + 0.6f) * sinf(a), 1); }
      }
      int w = (int)(sinf(t / 250.0f) * 3);
      for (int x = 44; x < 84; x += 2) d.drawPixel(x, 50 + ((x / 2) % 2 ? 2 : -2) + w / 3, 1);
      star4(112, 8, 4, t / 200.0f);
    } break;
    case 64: { // Party hat
      d.fillTriangle(64, 0, 48, 20, 80, 20, 1); d.fillCircle(64, 1, 2, 1);
      for (int i = 0; i < 3; i++) d.drawLine(52 + i * 8, 18 - i * 4, 60 + i * 8 - 4, 18 - i * 4 - 3, 0);
      eyeC(44, 32, 5, t); eyeC(84, 32, 5, t);
      smile(64, 44, 12, 2);
      for (int i = 0; i < 8; i++) { int ph = (int)((t / 20 + i * 37) % 80); int x = (i * 41 + 7) % 126; d.drawPixel(x, ph - 4 + (i % 2) * 40, 1); d.drawPixel(x + 1, ph - 3 + (i % 2) * 40, 1); }
    } break;
    case 65: { // Pirate: eye patch
      d.fillCircle(40, 26, 11, 1); d.drawLine(20, 10, 60, 40, 1); d.drawLine(20, 9, 60, 39, 1);
      eyeC(88, 26, 6, t);
      d.drawLine(70, 14, 104, 14, 1);
      arcP(64, 40, 14, 30, 150, 2);
      d.fillRect(70, 49, 3, 2, 1);
    } break;
    case 66: { // Sick: thermometer
      d.drawLine(30, 24, 50, 28, 1); d.drawLine(30, 25, 50, 29, 1); d.drawLine(78, 28, 98, 24, 1); d.drawLine(78, 29, 98, 25, 1);
      d.drawCircle(40, 28, 4, 1); d.drawCircle(88, 28, 4, 1);
      int w = (int)(sinf(t / 200.0f) * 1.5f);
      for (int x = 46; x < 82; x += 3) d.drawPixel(x, 48 + ((x / 3) % 2) * 2 + w, 1);
      d.drawRect(90, 38, 30, 6, 1); d.fillCircle(122, 41, 3, 1);
      d.fillRect(92, 40, 6 + (int)((t / 60) % 20), 2, 1);
    } break;
    case 67: { // Normal
      eyeC(42, 26, 7, t); eyeC(86, 26, 7, t);
      d.fillRect(40 + lookX / 2, 24 + lookY, 3, 3, 0); d.fillRect(84 + lookX / 2, 24 + lookY, 3, 3, 0);
      d.drawFastHLine(52, 50, 24, 1); d.drawFastHLine(52, 51, 24, 1);
    } break;
    case 68: { // Coffee with steam
      d.drawRect(34, 28, 40, 30, 1); d.drawRect(35, 29, 38, 28, 1); d.fillRect(36, 38, 36, 18, 1);
      d.drawCircle(80, 40, 8, 1); d.drawCircle(80, 40, 7, 1); d.fillRect(70, 36, 8, 12, 0); d.drawRect(34, 28, 40, 30, 1);
      for (int s = 0; s < 3; s++) for (int k = 0; k < 14; k++) {
        int y = 26 - k; int x = 44 + s * 10 + (int)(sinf((t / 200.0f) + k * 0.6f + s) * 2.5f);
        if (k % 4 != 3) d.drawPixel(x, y, 1);
      }
      txt(88, 10, 1, "Brew"); 
    } break;
    case 70: { // Happy
      int bob = (int)(sinf(t / 300.0f) * 2);
      arcP(40, 30 + bob, 10, 205, 335, 3); arcP(88, 30 + bob, 10, 205, 335, 3);
      smile(64, 36 + bob, 24, 3);
      d.drawLine(16, 44 + bob, 26, 44 + bob, 1); d.drawLine(102, 44 + bob, 112, 44 + bob, 1);
    } break;
    case 71: { // Wink
      eyeC(40, 26, 7, t); d.drawFastHLine(80, 26, 18, 1); d.drawFastHLine(80, 27, 18, 1);
      smile(64, 36, 22, 3);
      if ((t / 700) % 3 == 0) d.fillCircle(100, 44, 3, 1);
    } break;
    case 72: { // Shy
      eyeC(40, 30, 4, t); eyeC(88, 30, 4, t);
      for (int i = 0; i < 3; i++) { d.drawLine(18 + i * 5, 42, 22 + i * 5, 36, 1); d.drawLine(96 + i * 5, 42, 100 + i * 5, 36, 1); }
      smile(64, 48, 9, 2);
      d.drawLine(30, 14, 50, 18, 1); d.drawLine(78, 18, 98, 14, 1);
    } break;
    case 73: { // Mustache
      eyeC(40, 18, 6, t); eyeC(88, 18, 6, t);
      d.fillCircle(52, 42, 8, 1); d.fillCircle(76, 42, 8, 1); d.fillRect(52, 34, 24, 9, 1);
      d.fillTriangle(60, 34, 68, 34, 64, 40, 0); d.fillCircle(45, 38, 3, 0); d.fillCircle(83, 38, 3, 0);
      d.drawFastHLine(56, 56, 16, 1);
    } break;
    case 74: { // Bored
      eyeC(40, 30, 9, t); eyeC(88, 30, 9, t);
      d.fillRect(28, 18, 26, 12, 0); d.fillRect(76, 18, 26, 12, 0);
      d.drawFastHLine(28, 30, 26, 1); d.drawFastHLine(76, 30, 26, 1);
      d.drawFastHLine(50, 52, 28, 1);
      if ((t / 900) % 2) txt(100, 6, 1, "...");
    } break;
    case 69: default: { // Music notes
      for (int i = 0; i < 3; i++) {
        int bx = 20 + i * 38, by = 44 - (int)(sinf(t / 200.0f + i * 1.7f) * 8);
        d.fillCircle(bx, by, 4, 1); d.drawFastVLine(bx + 4, by - 20, 20, 1); d.drawLine(bx + 4, by - 20, bx + 12, by - 14, 1);
      }
      for (int x = 0; x < 128; x += 4) { int h = 2 + (int)((sinf(t / 130.0f + x * 0.3f) + 1) * 3); d.fillRect(x, 63 - h, 2, h, 1); }
    } break;
  }
}

// ---------- the first 60 faces ----------
static void drawFaceRaw(int idx, uint32_t t) {
  if (idx >= 60) { drawFace2(idx, t); return; }
  d.setTextColor(1); d.setTextSize(1); d.setTextWrap(false);
  lookX = (int)(sinf(t / 1300.0f) * sinf(t / 3100.0f) * 3.5f);
  lookY = (int)(sinf(t / 1700.0f + 1.0f) * 1.6f);
  switch (idx) {
    case 0: { // Smirk
      int bob = (int)(sinf(t / 350.0f) * 2);
      eyeC(40, 26, 6, t); eyeC(88, 26, 6, t);
      d.drawLine(30, 15, 50, 17, 1); d.drawLine(76, 12 + bob, 98, 8 + bob, 1);
      d.drawLine(46, 50, 76, 52, 1); d.drawLine(46, 51, 76, 53, 1);
      d.drawLine(76, 52, 92, 44, 1); d.drawLine(76, 53, 92, 45, 1);
    } break;
    case 1: { // Winking heart
      eyeC(40, 26, 6, t);
      if ((t % 2400) < 600) { d.drawLine(78, 24, 98, 28, 1); d.drawLine(78, 32, 98, 28, 1); }
      else d.fillCircle(88, 26, 6, 1);
      smile(64, 34, 22);
      int s = 5 + ((t / 150) % 2); int hy = 24 - (int)((t % 1600) / 90);
      heart(110, hy + 10, s);
    } break;
    case 2: { // Laughing
      int oy = (int)(sinf(t / 70.0f) * 2);
      d.drawLine(32, 28 + oy, 40, 20 + oy, 1); d.drawLine(40, 20 + oy, 48, 28 + oy, 1);
      d.drawLine(80, 28 + oy, 88, 20 + oy, 1); d.drawLine(88, 20 + oy, 96, 28 + oy, 1);
      d.drawRoundRect(38, 34 + oy, 52, 24, 10, 1); d.fillRect(42, 35 + oy, 44, 5, 1);
      d.fillRoundRect(54, 48 + oy, 20, 9, 4, 1);
      d.fillCircle(22, 30 + (int)((t / 60) % 12), 2, 1); d.fillCircle(106, 30 + (int)((t / 60 + 6) % 12), 2, 1);
    } break;
    case 3: { // Crying
      d.drawLine(30, 16, 50, 10, 1); d.drawLine(78, 10, 98, 16, 1);
      eyeC(40, 26, 5, t); eyeC(88, 26, 5, t);
      int y = 32 + (int)((t / 25) % 28);
      d.drawFastVLine(40, 32, y - 32, 1); d.drawFastVLine(88, 32, y - 32, 1);
      dropShape(40, y); dropShape(88, y);
      int w = (int)(sinf(t / 90.0f) * 2);
      arcP(64 + w, 66, 16, 210, 330, 2);
    } break;
    case 4: { // Enraged
      int ox = (int)random(-1, 2), oy = (int)random(-1, 2);
      tline(28 + ox, 10 + oy, 50 + ox, 19 + oy); tline(78 + ox, 19 + oy, 100 + ox, 10 + oy);
      d.fillCircle(42 + ox, 27 + oy, 5, 1); d.fillCircle(86 + ox, 27 + oy, 5, 1);
      d.drawRect(40 + ox, 40 + oy, 48, 16, 1); d.drawFastHLine(40 + ox, 48 + oy, 48, 1);
      for (int x = 48; x < 88; x += 8) d.drawFastVLine(x + ox, 40 + oy, 16, 1);
      arcP(12, 14 - (int)((t / 100) % 8), 4, 0, 270); arcP(116, 14 - (int)((t / 100 + 4) % 8), 4, 270, 540);
    } break;
    case 5: { // Mind blown
      d.drawCircle(40, 34, 9, 1); d.drawCircle(88, 34, 9, 1);
      int p = (int)(sinf(t / 300.0f) * 2);
      d.fillCircle(40 + p, 34, 3, 1); d.fillCircle(88 + p, 34, 3, 1);
      d.drawCircle(64, 54, 4 + (int)((t / 150) % 3), 1);
      for (int k = 0; k < 7; k++) {
        float a = rad(215 + k * 18); int l = (int)((t / 45 + k * 5) % 14);
        d.drawLine(64 + 10 * cosf(a), 22 + 10 * sinf(a), 64 + (10 + l) * cosf(a), 22 + (10 + l) * sinf(a), 1);
      }
    } break;
    case 6: { // Starry eyed
      int r = 8 + (int)(sinf(t / 200.0f) * 3);
      star4(40, 26, r, t / 300.0f); star4(88, 26, r, t / 300.0f);
      smile(64, 34, 22); d.drawFastHLine(46, 52, 36, 1);
      if ((t / 250) % 2) { d.drawLine(8, 10, 8, 16, 1); d.drawLine(5, 13, 11, 13, 1); d.drawLine(118, 48, 118, 54, 1); d.drawLine(115, 51, 121, 51, 1); }
    } break;
    case 7: { // Thinking
      d.drawCircle(40, 28, 7, 1); d.drawCircle(88, 28, 7, 1);
      int px = 3 + (int)(sinf(t / 500.0f) * 2);
      d.fillCircle(40 + px, 25, 3, 1); d.fillCircle(88 + px, 25, 3, 1);
      d.drawLine(30, 16, 50, 16, 1); d.drawLine(76, 12, 98, 7, 1);
      d.drawLine(52, 50, 76, 47, 1);
      int n = (int)((t / 500) % 4);
      if (n > 0) d.fillCircle(104, 22, 2, 1);
      if (n > 1) d.drawCircle(112, 14, 3, 1);
      if (n > 2) d.drawCircle(120, 5, 4, 1);
    } break;
    case 8: { // Yawning
      d.drawLine(32, 26, 48, 26, 1); d.drawLine(32, 27, 48, 27, 1);
      d.drawLine(80, 26, 96, 26, 1); d.drawLine(80, 27, 96, 27, 1);
      int h = 8 + (int)((sinf(t / 450.0f) + 1) * 8);
      d.drawRoundRect(52, 36, 24, h, h / 2, 1);
      d.setCursor(100, 26 - (int)((t / 200) % 16)); d.print("z");
      d.setCursor(110, 18 - (int)((t / 260) % 14)); d.print("Z");
    } break;
    case 9: { // Skeptic
      bool b = blk(t);
      d.fillCircle(40, 28, 7, 1); d.fillCircle(88, 28, 7, 1);
      d.fillRect(32, 20, 17, b ? 9 : 6, 0); d.fillRect(80, 20, 17, b ? 9 : 6, 0);
      d.drawFastHLine(32, 26, 17, 1); d.drawFastHLine(80, 26, 17, 1);
      int bob = (int)(sinf(t / 400.0f) * 2);
      d.drawLine(30, 17, 50, 17, 1); d.drawLine(76, 12 + bob, 98, 8 + bob, 1);
      d.drawLine(48, 52, 82, 48, 1);
    } break;
    case 10: { // Sweating
      d.drawCircle(40, 26, 7, 1); d.drawCircle(88, 26, 7, 1);
      d.fillCircle(40, 26, 2, 1); d.fillCircle(88, 26, 2, 1);
      for (int x = 42; x < 86; x += 4) { int y = 50 + (((x / 4) % 2) ? 2 : -2); d.drawLine(x, y, x + 4, 50 + (((x / 4) % 2) ? -2 : 2), 1); }
      dropShape(106, 8 + (int)((t / 40) % 38)); dropShape(22, 4 + (int)((t / 55 + 20) % 40));
    } break;
    case 11: { // In love (dual hearts)
      int s = 7 + (int)(sinf(t / 150.0f) * 2);
      heart(40, 24, s); heart(88, 24, s);
      smile(64, 34, 22);
      heart(14, 56 - (int)((t / 60) % 40), 2); heart(114, 60 - (int)((t / 70) % 44), 3);
    } break;
    case 12: { // Determined
      int p = (int)(sinf(t / 200.0f) * 1.5f);
      tline(28, 11 + p, 50, 19); tline(78, 19, 100, 11 + p);
      d.fillCircle(42, 28, 5, 1); d.fillCircle(86, 28, 5, 1);
      d.drawLine(46, 50, 82, 50, 1); d.drawLine(46, 51, 82, 51, 1); d.drawLine(46, 52, 82, 52, 1);
      for (int i = 0; i < 4; i++) { int x = (int)((t / 8 + i * 9) % 18); d.drawFastHLine(x, 4 + i * 16, 10, 1); d.drawFastHLine(118 - x - 10, 12 + i * 16, 10, 1); }
    } break;
    case 13: { // Ghostly / Boo
      ghost(64, 22 + (int)(sinf(t / 300.0f) * 3), t, false);
      if ((t % 1600) > 800) txt(92, 8, 1, "BOO!");
    } break;
    case 14: { // Silly
      d.fillCircle(40, 24, 8, 1); d.fillCircle(88, 26, 4, 1);
      d.fillCircle(40 + (int)(sinf(t / 200.0f) * 3), 24, 3, 0);
      smile(64, 32, 24);
      d.fillRoundRect(68 + (int)(sinf(t / 150.0f) * 3), 48, 14, 14, 5, 1);
      d.drawFastVLine(75 + (int)(sinf(t / 150.0f) * 3), 50, 8, 0);
    } break;
    case 15: { // Cool sunglasses
      d.fillRoundRect(22, 16, 38, 20, 5, 1); d.fillRoundRect(68, 16, 38, 20, 5, 1);
      d.drawFastHLine(60, 20, 8, 1); d.drawLine(22, 19, 12, 17, 1); d.drawLine(106, 19, 116, 17, 1);
      int gx = (int)((t / 18) % 70);
      if (gx < 30) { d.drawLine(26 + gx, 18, 20 + gx, 34, 0); d.drawLine(72 + gx, 18, 66 + gx, 34, 0); }
      smile(64, 36, 20 + (int)(sinf(t / 300.0f) * 2)); d.drawLine(88, 50, 94, 46, 1);
    } break;
    case 16: { // Masked / Ninja
      d.fillRoundRect(16, 12, 96, 28, 6, 1); d.fillRoundRect(24, 20, 80, 12, 5, 0);
      int ex = (int)(sinf(t / 400.0f) * 5);
      d.fillCircle(46 + ex, 26, 3, 1); d.fillCircle(82 + ex, 26, 3, 1);
      d.drawRoundRect(16, 40, 96, 20, 6, 1);
      for (int x = 24; x < 108; x += 12) d.drawLine(x, 44, x + 4, 56, 1);
      d.drawLine(112, 20, 124, 14 + (int)(sinf(t / 150.0f) * 4), 1); d.drawLine(112, 26, 126, 26 + (int)(sinf(t / 130.0f) * 4), 1);
    } break;
    case 17: { // Robot / Cyber
      d.drawRoundRect(20, 12, 88, 46, 6, 1); d.drawFastVLine(64, 4, 8, 1);
      if ((t / 300) % 2) d.fillCircle(64, 3, 2, 1); else d.drawCircle(64, 3, 2, 1);
      d.fillRect(32, 22, 24, 12, 1); d.fillRect(72, 22, 24, 12, 1);
      int sx = (int)((t / 30) % 22);
      d.fillRect(32 + sx, 22, 3, 12, 0); d.fillRect(72 + sx, 22, 3, 12, 0);
      for (int i = 0; i < 8; i++) { int h = 2 + (int)((sinf(t / 120.0f + i) + 1) * 2.5f); d.fillRect(40 + i * 6, 49 - h, 3, h * 2, 1); }
    } break;
    case 18: { // Cat
      d.drawTriangle(22, 24, 26, 4, 46, 14, 1); d.drawTriangle(106, 24, 102, 4, 82, 14, 1);
      d.drawRoundRect(20, 12, 88, 48, 20, 1);
      int w = 1 + (int)((sinf(t / 900.0f) + 1) * 1.5f);
      d.fillCircle(42, 32, 8, 1); d.fillCircle(86, 32, 8, 1);
      d.fillRect(42 - w / 2, 24, w, 16, 0); d.fillRect(86 - w / 2, 24, w, 16, 0);
      d.fillTriangle(60, 42, 68, 42, 64, 46, 1);
      arcP(60, 46, 4, 0, 180); arcP(68, 46, 4, 0, 180);
      int tw = (int)(sinf(t / 200.0f) * 2);
      d.drawLine(30, 44, 8, 40 + tw, 1); d.drawLine(30, 48, 8, 50, 1); d.drawLine(30, 52, 8, 60 - tw, 1);
      d.drawLine(98, 44, 120, 40 + tw, 1); d.drawLine(98, 48, 120, 50, 1); d.drawLine(98, 52, 120, 60 - tw, 1);
    } break;
    case 19: { // Smiley nerd
      int oy = ((t % 4200) < 200) ? -2 : 0;
      d.drawCircle(42, 26 + oy, 14, 1); d.drawCircle(86, 26 + oy, 14, 1); d.drawFastHLine(56, 24 + oy, 16, 1);
      eyeC(42 + (int)(sinf(t / 600.0f) * 3), 26 + oy, 3, t); eyeC(86 + (int)(sinf(t / 600.0f) * 3), 26 + oy, 3, t);
      smile(64, 34, 20); d.drawRect(58, 50, 5, 7, 1); d.drawRect(64, 50, 5, 7, 1);
    } break;
    case 20: { // Vampire
      tline(30, 12, 50, 18); tline(78, 18, 98, 12);
      d.fillCircle(42, 26, 5, 1); d.fillCircle(86, 26, 5, 1);
      smile(64, 30, 22);
      int l = 8 + (int)(sinf(t / 250.0f) * 3);
      d.fillTriangle(48, 44, 55, 44, 51, 44 + l, 1); d.fillTriangle(73, 44, 80, 44, 77, 44 + l, 1);
      dropShape(51, 44 + l + (int)((t / 60) % 10));
    } break;
    case 21: { // Ghostly panic
      int ox = (int)random(-2, 3);
      d.fillRect(0, 0, 0, 0, 0);
      ghost(64 + ox, 22, t, true);
      txt(104, 8, 2, "!!");
    } break;
    case 22: { // Angel
      int bob = (int)(sinf(t / 300.0f) * 2);
      ellA(64, 7 + bob, 18, 4);
      arcP(40, 30, 7, 200, 340, 2); arcP(88, 30, 7, 200, 340, 2);
      smile(64, 34, 20); d.fillCircle(26, 40, 2, 1); d.fillCircle(102, 40, 2, 1);
      int f = (int)(sinf(t / 180.0f) * 3);
      for (int k = 0; k < 4; k++) { d.drawLine(20, 42, 2, 26 + k * 6 + f, 1); d.drawLine(108, 42, 126, 26 + k * 6 + f, 1); }
    } break;
    case 23: { // Devil
      d.fillTriangle(30, 24, 26, 4, 48, 16, 1); d.fillTriangle(98, 24, 102, 4, 80, 16, 1);
      tline(30, 20, 50, 28); tline(78, 28, 98, 20);
      d.fillCircle(42 + lookX, 34 + lookY, 4, 1); d.fillCircle(86 + lookX, 34 + lookY, 4, 1);
      d.fillTriangle(8, 22, 14, 22, 11, 8 + (int)random(0, 6), 1); d.fillTriangle(114, 22, 120, 22, 117, 8 + (int)random(0, 6), 1);
      int r = 22 + (int)(sinf(t / 300.0f) * 2);
      arcP(64, 34, r, 20, 160, 2);
      for (int x = 46; x < 84; x += 8) d.drawLine(x, 52, x + 4, 58, 1);
    } break;
    case 24: { // Money eyes
      int s = ((t / 300) % 2) ? 3 : 2;
      txt(s == 3 ? 31 : 34, s == 3 ? 10 : 14, s, "$"); txt(s == 3 ? 79 : 82, s == 3 ? 10 : 14, s, "$");
      arcP(64, 36, 24, 20, 160, 2);
      for (int i = 0; i < 4; i++) d.drawCircle((i % 2) ? 116 : 8, (int)((t / 30 + i * 17) % 64), 3, 1);
    } break;
    case 25: { // Alien
      ellA(64, 26, 36, 22, 180, 360); d.drawLine(28, 26, 56, 60, 1); d.drawLine(100, 26, 72, 60, 1);
      d.drawLine(28, 26, 30, 36, 1); d.drawLine(100, 26, 98, 36, 1);
      d.fillTriangle(32, 20, 58, 32, 44, 42, 1); d.fillTriangle(96, 20, 70, 32, 84, 42, 1);
      int g = (int)(sinf(t / 400.0f) * 3);
      d.fillCircle(46 + g, 31, 2, 0); d.fillCircle(82 + g, 31, 2, 0);
      d.drawFastHLine(58, 52, 12, 1);
    } break;
    case 26: { // Victorious
      int b = (int)(sinf(t / 200.0f) * 3);
      d.drawLine(32, 26, 40, 18, 1); d.drawLine(40, 18, 48, 26, 1); d.drawLine(80, 26, 88, 18, 1); d.drawLine(88, 18, 96, 26, 1);
      arcP(56, 36, 20, 0, 180, 2); d.drawFastHLine(36, 36, 40, 1);
      d.drawLine(104, 58, 98, 38 + b, 1); d.drawLine(108, 58, 114, 38 + b, 1); d.drawLine(104, 58, 108, 58, 1);
      for (int i = 0; i < 10; i++) d.fillRect((i * 29 + (int)(t / 50)) % 128, (int)((t / 25 + i * 13) % 64), 2, 2, 1);
    } break;
    case 27: { // Teasing
      int w = (int)(sinf(t / 140.0f) * 3);
      d.drawLine(32, 22, 48, 27, 1); d.drawLine(32, 30, 48, 27, 1);
      d.fillCircle(88, 26, 6, 1); d.drawLine(78, 13 + w, 98, 13 + w, 1);
      smile(64, 32, 22); d.fillRoundRect(46 + w, 50, 12, 13, 5, 1);
    } break;
    case 28: { // Exhausted
      int oy = (int)(sinf(t / 700.0f) * 2);
      d.drawLine(30, 26 + oy, 50, 30 + oy, 1); d.drawLine(78, 30 + oy, 98, 26 + oy, 1);
      d.fillCircle(42, 33 + oy, 2, 1); d.fillCircle(88, 33 + oy, 2, 1);
      arcP(40, 36 + oy, 9, 20, 160); arcP(88, 36 + oy, 9, 20, 160);
      for (int x = 36; x < 92; x += 2) d.drawPixel(x, 52 + oy + (int)(sinf(x / 6.0f + t / 300.0f) * 2), 1);
      int p = (int)((t / 150) % 12); d.drawCircle(112, 50 - p, 2 + p / 4, 1);
    } break;
    case 29: { // Loading / processing
      int head = (int)((t / 100) % 8);
      for (int i = 0; i < 8; i++) {
        float a = rad(i * 45); int r = 3 - (((i - head + 8) % 8) / 3);
        if (r < 1) r = 1; d.fillCircle(64 + 18 * cosf(a), 24 + 18 * sinf(a), r, 1);
      }
      char b[16]; snprintf(b, sizeof b, "LOADING%.*s", (int)((t / 350) % 4), "...");
      txt(40, 52, 1, b);
    } break;
    case 30: { // Glitch face: broken eyes, error codes, scan-line tears, RGB-split style ghosting
      uint32_t ph = (t / 70) % 24; bool burst = ph < 6;
      int jx = burst ? (int)random(-4, 5) : 0;
      d.drawCircle(64 + jx, 32, 26, 1);
      d.fillRect(46 + jx, 20, 12, 10, 1); d.fillRect(70 + jx, 20, 12, 10, 1);
      if (burst) { d.fillRect(46 + jx + 3, 23, 5, 3, 0); d.fillRect(70 + jx - 2, 22, 8, 2, 0); d.drawFastHLine(40, 25 + (int)random(0, 4), 50, SSD1306_INVERSE); }
      else { d.fillRect(51, 23, 3, 4, 0); d.fillRect(75, 23, 3, 4, 0); }
      for (int x = 46; x < 82; x += 4) d.drawLine(x + jx, 42, x + 2 + jx, 42 + ((x / 4) % 2 ? 3 : -1), 1);
      d.drawFastHLine(0, (int)((t / 22) % 64), 128, SSD1306_INVERSE);
      txt(2, 1, 1, ph % 8 < 4 ? "SYS_ERR 0x1A" : "FATAL 0xDEAD");
      char bf[14]; snprintf(bf, sizeof bf, "%02X%02X", (int)((t / 40) & 255), (int)((t / 90) & 255)); txt(96, 56, 1, bf);
      txt(2, 56, 1, ((t / 300) % 2) ? "NO SIGNAL_" : "NO SIGNAL");
      if (burst) {
        for (int k = 0; k < 5; k++) d.fillRect((int)random(0, 100), (int)random(0, 60), (int)random(20, 90), (int)random(1, 5), SSD1306_INVERSE);
        for (int k = 0; k < 14; k++) d.drawPixel((int)random(0, 128), (int)random(0, 64), 1);
      }
    } break;
    case 31: { // Pixelated heart
      int sc = ((t % 1000) < 150) ? 5 : 4;
      int x0 = 64 - (11 * sc) / 2, y0 = 32 - (10 * sc) / 2;
      for (int r = 0; r < 10; r++) for (int c = 0; c < 11; c++) if (PIXHEART[r][c] == '1') d.fillRect(x0 + c * sc, y0 + r * sc, sc - 1, sc - 1, 1);
      d.fillRect(x0 + 2 * sc, y0 + 2 * sc, sc - 1, sc - 1, 0);
    } break;
    case 32: { // Cyber shield
      int P[7][2] = {{64,4},{100,12},{100,34},{64,60},{28,34},{28,12},{64,4}};
      for (int i = 0; i < 6; i++) { d.drawLine(P[i][0], P[i][1], P[i+1][0], P[i+1][1], 1); d.drawLine(P[i][0] + 1, P[i][1], P[i+1][0] + 1, P[i+1][1], 1); }
      tline(50, 30, 60, 40); tline(60, 40, 80, 20);
      int y = 8 + (int)((t / 20) % 50); int hw = (y < 34) ? 34 : 34 - (y - 34) * 34 / 26; if (hw < 0) hw = 0;
      d.fillRect(64 - hw, y, 2 * hw, 3, SSD1306_INVERSE);
    } break;
    case 33: { // Matrix code
      for (int c = 0; c < 21; c++) {
        int head = (int)(((t / 50) * (1 + c % 3) + c * 17) % 90) - 10;
        for (int k = 0; k < 5; k++) { int y = head - k * 8; if (y < -8 || y > 63) continue;
          char ch = 33 + (int)((t / 120 + c * 7 + k * 5) % 60); d.drawChar(c * 6 + 1, y, ch, 1, 0, 1); }
      }
    } break;
    case 34: { // Neon spiral
      for (int k = 0; k < 64; k++) {
        float a = k * 0.35f + t / 300.0f; float r = k * 0.48f;
        d.fillCircle(64 + r * 1.8f * cosf(a), 32 + r * sinf(a), (k > 40) ? 2 : 1, 1);
      }
    } break;
    case 35: { // Audio equalizer
      for (int i = 0; i < 16; i++) {
        int h = 4 + (int)((sinf(t / 200.0f + i * 0.7f) + 1) * 12 * (0.6f + 0.4f * sinf(t / 700.0f + i)));
        d.fillRect(4 + i * 7, 60 - h, 5, h, 1); d.drawFastHLine(4 + i * 7, 58 - h - 2, 5, 1);
      }
    } break;
    case 36: { // Radar sweep
      d.drawCircle(64, 32, 30, 1); d.drawCircle(64, 32, 20, 1); d.drawCircle(64, 32, 10, 1);
      d.drawFastHLine(34, 32, 60, 1); d.drawFastVLine(64, 2, 60, 1);
      int ang = (int)((t / 8) % 360);
      for (int k = 0; k < 5; k++) { float a = rad(ang - k * 5); d.drawLine(64, 32, 64 + 30 * cosf(a), 32 + 30 * sinf(a), 1); }
      int BA[3] = {40, 150, 260}; int BR[3] = {18, 25, 12};
      for (int i = 0; i < 3; i++) if (((ang - BA[i] + 360) % 360) < 70) d.fillCircle(64 + BR[i] * cosf(rad(BA[i])), 32 + BR[i] * sinf(rad(BA[i])), 2, 1);
    } break;
    case 37: { // Battery low
      d.drawRect(30, 16, 60, 32, 1); d.drawRect(31, 17, 58, 30, 1); d.fillRect(90, 26, 6, 12, 1);
      if ((t / 400) % 2) d.fillRect(34, 20, 9, 24, 1);
      txt(36, 54, 1, "LOW BATTERY");
      if ((t / 400) % 2) txt(104, 20, 2, "!");
    } break;
    case 38: { // Charging bolt
      d.drawRect(30, 16, 60, 32, 1); d.drawRect(31, 17, 58, 30, 1); d.fillRect(90, 26, 6, 12, 1);
      int n = (int)((t / 400) % 6);
      for (int i = 0; i < n && i < 5; i++) d.fillRect(34 + i * 11, 20, 9, 24, 1);
      d.fillTriangle(66, 14, 54, 34, 64, 34, SSD1306_INVERSE); d.fillTriangle(60, 30, 72, 30, 56, 52, SSD1306_INVERSE);
      txt(40, 54, 1, "CHARGING");
    } break;
    case 39: { // WiFi searching
      int n = (int)((t / 350) % 4);
      d.fillCircle(64, 50, 3, 1);
      for (int k = 0; k < n; k++) arcP(64, 50, 12 + k * 12, 225, 315, 3);
      txt(34, 56, 1, "SEARCHING WIFI");
    } break;
    case 40: { // Bluetooth link
      int P[6][2] = {{52,22},{78,42},{64,54},{64,10},{78,22},{52,42}};
      for (int i = 0; i < 5; i++) { d.drawLine(P[i][0], P[i][1], P[i+1][0], P[i+1][1], 1); d.drawLine(P[i][0] + 1, P[i][1], P[i+1][0] + 1, P[i+1][1], 1); }
      int w = (int)((t / 200) % 3) * 5;
      arcP(64, 32, 22 + w, 150, 210); arcP(64, 32, 22 + w, -30, 30);
    } break;
    case 41: { // Terminal prompt
      const char* L[5] = {"arno@node:~$ boot", "[ OK ] wifi", "[ OK ] ble", "[ OK ] oled", "arno@node:~$ "};
      int total = 0; for (int i = 0; i < 5; i++) total += strlen(L[i]);
      int cnt = (int)((t / 70) % (total + 25));
      for (int i = 0; i < 5; i++) {
        int n = strlen(L[i]); int show = cnt > n ? n : cnt; if (show < 0) show = 0;
        char buf[24]; strncpy(buf, L[i], show); buf[show] = 0;
        d.setCursor(2, 4 + i * 11); d.print(buf);
        if (cnt <= n) { if ((t / 250) % 2) d.fillRect(2 + show * 6, 4 + i * 11, 5, 8, 1); cnt = -1; break; }
        cnt -= n;
      }
      if (cnt > 0 && (t / 250) % 2) d.fillRect(2 + 13 * 6, 4 + 4 * 11, 5, 8, 1);
    } break;
    case 42: { // Skull
      int j = (sinf(t / 120.0f) > 0.3f) ? 3 : 0;
      d.fillCircle(64, 24, 20, 1); d.fillRoundRect(50, 38 + j, 28, 16, 3, 1);
      d.fillCircle(56, 26, 6, 0); d.fillCircle(72, 26, 6, 0); d.fillTriangle(64, 32, 60, 39, 68, 39, 0);
      for (int x = 56; x <= 72; x += 5) d.drawFastVLine(x, 42 + j, 12, 0);
      d.drawFastHLine(50, 38, 28, 0);
    } break;
    case 43: { // Crosshair
      int cx = 64 + (int)(sinf(t / 500.0f) * 24), cy = 32 + (int)(cosf(t / 400.0f) * 10);
      d.drawCircle(cx, cy, 14, 1); d.drawCircle(cx, cy, 2, 1);
      d.drawFastHLine(cx - 24, cy, 14, 1); d.drawFastHLine(cx + 10, cy, 14, 1); d.drawFastVLine(cx, cy - 24, 14, 1); d.drawFastVLine(cx, cy + 10, 14, 1);
      if ((t % 3000) > 2200) { d.fillCircle(cx, cy, 4, 1); txt(44, 56, 1, "TARGET LOCKED"); }
    } break;
    case 44: { // Gamepad
      d.drawRoundRect(24, 18, 80, 34, 12, 1); d.fillRect(30, 13, 16, 4, 1); d.fillRect(82, 13, 16, 4, 1);
      d.fillRect(36, 33, 12, 4, 1); d.fillRect(40, 29, 4, 12, 1);
      int h = (int)((t / 250) % 4); int BX[4] = {88, 80, 84, 84}, BY[4] = {35, 35, 30, 40};
      for (int i = 0; i < 4; i++) { if (i == h) d.fillCircle(BX[i], BY[i], 3, 1); else d.drawCircle(BX[i], BY[i], 3, 1); }
      d.drawFastHLine(58, 38, 4, 1); d.drawFastHLine(66, 38, 4, 1);
    } break;
    case 45: { // Rocket launch
      int ox = (int)random(-1, 2);
      for (int i = 0; i < 14; i++) d.drawPixel((i * 37) % 128, (int)((t / 20) * (1 + i % 3) + i * 23) % 64, 1);
      d.fillRoundRect(58 + ox, 12, 12, 28, 5, 1); d.fillTriangle(58 + ox, 32, 50 + ox, 44, 58 + ox, 40, 1); d.fillTriangle(70 + ox, 32, 78 + ox, 44, 70 + ox, 40, 1);
      d.fillCircle(64 + ox, 22, 3, 0);
      d.fillTriangle(60 + ox, 42, 68 + ox, 42, 64 + ox, 50 + (int)random(0, 10), 1);
    } break;
    case 46: { // Atom
      d.fillCircle(64, 32, 4, 1);
      for (int k = 0; k < 3; k++) {
        float ph = rad(k * 60); float ca = cosf(ph), sa = sinf(ph);
        int px = 0, py = 0;
        for (int a = 0; a <= 360; a += 15) {
          float u = rad(a); float x = 30 * cosf(u), y = 11 * sinf(u);
          int X = 64 + x * ca - y * sa, Y = 32 + x * sa + y * ca;
          if (a > 0) d.drawLine(px, py, X, Y, 1); px = X; py = Y;
        }
        float u = t / 250.0f + k * 2.1f; float x = 30 * cosf(u), y = 11 * sinf(u);
        d.fillCircle(64 + x * ca - y * sa, 32 + x * sa + y * ca, 2, 1);
      }
    } break;
    case 47: { // Infinity loop
      int px = 0, py = 0;
      for (int a = 0; a <= 360; a += 6) {
        float u = rad(a); float den = 1 + sinf(u) * sinf(u);
        int X = 64 + 46 * cosf(u) / den, Y = 32 + 44 * sinf(u) * cosf(u) / den;
        if (a > 0) d.drawLine(px, py, X, Y, 1); px = X; py = Y;
      }
      for (int k = 0; k < 8; k++) {
        float u = rad((int)((t / 6) % 360) - k * 8); float den = 1 + sinf(u) * sinf(u);
        d.fillCircle(64 + 46 * cosf(u) / den, 32 + 44 * sinf(u) * cosf(u) / den, 4 - k / 2, 1);
      }
    } break;
    case 48: { // Biohazard
      float rot = t / 25.0f;
      for (int k = 0; k < 3; k++) {
        float a = rad(rot + k * 120 - 90); int x = 64 + 13 * cosf(a), y = 32 + 13 * sinf(a);
        d.drawCircle(x, y, 11, 1); d.drawCircle(x, y, 10, 1); d.drawLine(64, 32, x, y, 1);
      }
      d.fillCircle(64, 32, 5, 1); d.drawCircle(64, 32, 29, 1);
    } break;
    case 49: { // Radioactive
      int rot = (int)((t / 12) % 360);
      for (int k = 0; k < 3; k++) {
        int a0 = rot + k * 120;
        for (int a = a0; a < a0 + 60; a += 4) d.fillTriangle(64, 32, 64 + 26 * cosf(rad(a)), 32 + 26 * sinf(rad(a)), 64 + 26 * cosf(rad(a + 5)), 32 + 26 * sinf(rad(a + 5)), 1);
      }
      d.fillCircle(64, 32, 7, 0); d.fillCircle(64, 32, 4, 1);
    } break;
    case 50: { // Fire
      for (int i = -2; i <= 2; i++) {
        int bx = 64 + i * 12; int h = 30 - abs(i) * 6 + (int)(sinf(t / 90.0f + i * 2) * 7);
        d.fillTriangle(bx - 9, 60, bx + 9, 60, bx + (int)(sinf(t / 70.0f + i) * 4), 60 - h, 1);
        d.fillTriangle(bx - 4, 60, bx + 4, 60, bx + (int)(sinf(t / 60.0f + i) * 2), 60 - h / 2, 0);
      }
      for (int i = 0; i < 6; i++) d.drawPixel(30 + (int)random(0, 68), (int)random(2, 30), 1);
    } break;
    case 51: { // Water drop
      int y = (int)((t / 12) % 70);
      if (y < 36) { int yy = 4 + y; d.fillTriangle(64, yy - 2, 57, yy + 12, 71, yy + 12, 1); d.fillCircle(64, yy + 13, 7, 1); }
      else { int r = (y - 36); ellA(64, 54, 4 + r, 2 + r / 4); if (r > 10) ellA(64, 54, r - 6, 2 + r / 6); }
      d.drawFastHLine(10, 58, 108, 1);
    } break;
    case 52: { // Lightning bolt
      int j = (int)(sinf(t / 70.0f) * 2);
      d.fillTriangle(74 + j, 2, 52 + j, 36, 66 + j, 36, 1); d.fillTriangle(62 + j, 28, 80 + j, 28, 54 + j, 62, 1);
      for (int i = 0; i < 3; i++) { int sx = 10 + (int)random(0, 108), sy = 4 + (int)random(0, 56); if (abs(sx - 64) > 18) d.drawPixel(sx, sy, 1); }
      if ((t % 2500) < 120) d.fillRect(0, 0, 128, 64, SSD1306_INVERSE);
      if ((t % 2500) > 300 && (t % 2500) < 400) { d.drawLine(8, 10, 20, 20, 1); d.drawLine(120, 50, 108, 40, 1); }
    } break;
    case 53: { // Snowflake
      for (int k = 0; k < 6; k++) {
        float a = t / 1500.0f + k * 1.0472f; float ca = cosf(a), sa = sinf(a);
        d.drawLine(64, 32, 64 + 26 * ca, 32 + 26 * sa, 1);
        for (int b = 1; b <= 2; b++) { float r = b * 8 + 4; float cx = 64 + r * ca, cy = 32 + r * sa;
          d.drawLine(cx, cy, cx + 7 * cosf(a + 0.8f), cy + 7 * sinf(a + 0.8f), 1); d.drawLine(cx, cy, cx + 7 * cosf(a - 0.8f), cy + 7 * sinf(a - 0.8f), 1); }
      }
      for (int i = 0; i < 6; i++) d.drawPixel((i * 23 + 6) % 128, (int)((t / 40 + i * 11) % 64), 1);
    } break;
    case 54: { // Sun rays
      int p = (int)(sinf(t / 250.0f) * 2);
      d.fillCircle(64, 32, 12, 1);
      for (int k = 0; k < 12; k++) { float a = t / 1000.0f + k * 0.5236f; d.drawLine(64 + (17 + p) * cosf(a), 32 + (17 + p) * sinf(a), 64 + (27 + p) * cosf(a), 32 + (27 + p) * sinf(a), 1); }
    } break;
    case 55: { // Crescent moon
      d.fillCircle(60, 32, 22, 1); d.fillCircle(72, 26, 18, 0);
      int SX[4] = {96, 108, 88, 112}, SY[4] = {12, 34, 50, 54};
      for (int i = 0; i < 4; i++) if (((t / 300 + i) % 3) != 0) { d.drawFastHLine(SX[i] - 3, SY[i], 7, 1); d.drawFastVLine(SX[i], SY[i] - 3, 7, 1); }
    } break;
    case 56: { // Cloud rain
      d.fillCircle(48, 24, 10, 1); d.fillCircle(64, 18, 13, 1); d.fillCircle(80, 24, 10, 1); d.fillRoundRect(40, 24, 50, 12, 5, 1);
      for (int i = 0; i < 10; i++) { int x = 42 + i * 5, y = 40 + (int)((t / 25 + i * 13) % 22); d.drawLine(x, y, x - 2, y + 4, 1); }
    } break;
    case 57: { // Wind gust
      for (int k = 0; k < 3; k++) {
        int y = 16 + k * 16; int x = (int)((t / 10 + k * 40) % 170) - 20;
        d.drawFastHLine(x - 50, y, 50, 1); arcP(x, y - 5, 5, -90, 180);
      }
    } break;
    case 58: { // Compass rose
      d.drawCircle(64, 32, 28, 1); d.drawCircle(64, 32, 26, 1);
      txt(61, 7, 1, "N"); txt(61, 49, 1, "S"); txt(33, 28, 1, "W"); txt(91, 28, 1, "E");
      float a = rad(-90 + sinf(t / 600.0f) * 40); float nx = cosf(a), ny = sinf(a), px = -ny, py = nx;
      d.fillTriangle(64 + nx * 18, 32 + ny * 18, 64 + px * 4, 32 + py * 4, 64 - px * 4, 32 - py * 4, 1);
      d.drawTriangle(64 - nx * 18, 32 - ny * 18, 64 + px * 4, 32 + py * 4, 64 - px * 4, 32 - py * 4, 1);
    } break;
    case 59: default: { // Bullseye
      d.drawCircle(64, 32, 28, 1); d.drawCircle(64, 32, 20, 1); d.drawCircle(64, 32, 12, 1); d.fillCircle(64, 32, 4, 1);
      int ph = (int)(t % 2600);
      if (ph < 500) { int dx = (500 - ph) / 4, dy = (500 - ph) / 14; d.drawLine(64 + dx, 32 - dy, 64 + dx + 24, 32 - dy - 5, 1); }
      else { int w = (ph < 800) ? (int)(sinf(ph / 25.0f) * 2) : 0; d.drawLine(64, 32, 90, 26 + w, 1); d.drawLine(90, 26 + w, 94, 23 + w, 1); d.drawLine(90, 26 + w, 94, 29 + w, 1);
        if (ph < 900) d.drawCircle(64, 32, 28 + (ph - 500) / 40, 1); }
    } break;
  }
}

// display order: face 1 = Normal, then the others (internal index 67 = Normal)
// ---------- 25 extra faces (internal 75..99), all animated ----------
static const int8_t ECGV[48] = {0,0,0,0,0,0,0,0,0,0,-1,-3,-4,-3,-1,0,0,0,0,2,-16,-24,10,16,2,0,0,0,0,0,-1,-2,-3,-4,-5,-5,-4,-3,-2,-1,0,0,0,0,0,0,0,0};
static void drawFace3(int i, uint32_t t) {
  int bob = (int)(sinf(t / 420.0f) * 2);
  switch (i) {
    case 75: { // Laser Eyes
      eyeC(40, 26, 6, t); eyeC(88, 26, 6, t);
      bool on = (t / 500) % 3 != 0; int len = 26 + (int)(sinf(t / 60.0f) * 6);
      if (on) { for (int k = -1; k <= 1; k++) { d.drawFastHLine(34 - len, 26 + k, len, 1); d.drawFastHLine(94, 26 + k, len, 1); }
        for (int s = 0; s < 6; s++) { d.drawPixel(34 - len - random(0, 4), 26 + random(-4, 5), 1); d.drawPixel(94 + len + random(0, 4), 26 + random(-4, 5), 1); } }
      arcP(64, 36, 15, 40, 140, 2); d.drawLine(50, 45, 46, 42, 1); d.drawLine(78, 45, 82, 42, 1);
    } break;
    case 76: { // Hypnotic
      for (int e = 0; e < 2; e++) { int cx = e ? 88 : 40; for (int r = 3; r <= 15; r += 4) { int a = (int)((t / 6) % 360) * ((r / 4) % 2 ? 1 : -1); arcP(cx, 28, r, a, a + 250, 1); } d.fillCircle(cx, 28, 2, 1); }
      for (int x = 0; x < 30; x++) d.drawPixel(49 + x, 52 + (int)(sinf((x + t / 50.0f) / 3.0f) * 2), 1);
    } break;
    case 77: { // Heartbeat ECG
      int py = 36;
      for (int x = 0; x < 128; x++) { int v = ECGV[((x + t / 14) % 48 + 48) % 48]; int y = 36 + v; if (x) { d.drawLine(x - 1, py, x, y, 1); } py = y; }
      heart(18, 12, 5 + ((t % 800) < 160 ? 2 : 0)); txt(34, 6, 2, "72"); txt(66, 13, 1, "BPM");
      d.drawFastHLine(0, 58, 128, 1); for (int x = 0; x < 128; x += 8) d.drawPixel(x, 56, 1);
    } break;
    case 78: { // Pac-Man
      int m = 4 + (int)((sinf(t / 90.0f) + 1) * 20); float am = rad(m);
      d.fillCircle(34, 32, 20, 1);
      d.fillTriangle(34, 32, 34 + (int)(34 * cosf(am)), 32 - (int)(34 * sinf(am)), 34 + (int)(34 * cosf(am)), 32 + (int)(34 * sinf(am)), 0);
      d.fillRect(54, 8, 2, 50, 0); d.fillCircle(36, 20, 2, 0);
      for (int k = 0; k < 6; k++) { int x = 62 + k * 16 - (int)((t / 9) % 16); if (x > 58) d.fillCircle(x, 32, 2, 1); }
    } break;
    case 79: { // Space Helmet
      d.drawCircle(64, 32, 30, 1); d.drawCircle(64, 32, 29, 1); d.drawCircle(64, 32, 26, 1);
      for (int s = 0; s < 8; s++) { int x = ((s * 37 + (int)(t / 35)) % 54) + 37, y = 12 + (s * 13) % 40; d.drawPixel(x, y, 1); }
      arcP(64, 32, 21, 205, 255, 2);
      eyeC(54, 32, 4, t); eyeC(74, 32, 4, t); arcP(64, 36, 8, 30, 150, 1);
      d.fillRect(60, 60, 8, 4, 1); d.fillRect(34, 58, 6, 4, 1); d.fillRect(88, 58, 6, 4, 1);
    } break;
    case 80: { // Lava Eyes
      for (int e = 0; e < 2; e++) { int cx = e ? 88 : 40; d.fillCircle(cx, 34, 10, 1); d.fillCircle(cx + lookX / 2, 34, 4, 0);
        for (int f = 0; f < 3; f++) { int h = 7 + (int)(sinf(t / 65.0f + f * 2 + e) * 4); int bx = cx - 7 + f * 7; d.fillTriangle(bx - 3, 25, bx + 3, 25, bx + (int)(sinf(t / 110.0f + f) * 2), 25 - h, 1); } }
      for (int x = 44; x < 84; x += 8) { d.drawLine(x, 52, x + 4, 57, 1); d.drawLine(x + 4, 57, x + 8, 52, 1); }
    } break;
    case 81: { // Panda
      d.fillCircle(36, 12, 9, 1); d.fillCircle(92, 12, 9, 1); ellA(64, 38, 32, 24); ellA(64, 38, 31, 23);
      d.fillCircle(48, 34, 9, 1); d.fillCircle(80, 34, 9, 1);
      if (blk(t)) { d.fillRect(42, 33, 13, 3, 1); d.fillRect(74, 33, 13, 3, 1); } else { d.fillCircle(48 + lookX / 2, 34 + lookY / 2, 3, 0); d.fillCircle(80 + lookX / 2, 34 + lookY / 2, 3, 0); d.drawPixel(47 + lookX / 2, 33, 1); d.drawPixel(79 + lookX / 2, 33, 1); }
      d.fillTriangle(60, 44, 68, 44, 64, 49, 1); arcP(60, 49, 4, 20, 160, 1); arcP(68, 49, 4, 20, 160, 1);
    } break;
    case 82: { // Bunny
      int w = (int)(sinf(t / 260.0f) * 3);
      ellA(44 + w, 12, 6, 13); ellA(44 + w, 12, 3, 9); ellA(84 - w, 12, 6, 13); ellA(84 - w, 12, 3, 9);
      ellA(64, 42, 30, 19); eyeC(50, 38, 3, t); eyeC(78, 38, 3, t);
      d.fillCircle(64, 45 + ((t / 180) % 2), 2, 1); d.drawRect(60, 50, 4, 5, 1); d.drawRect(65, 50, 4, 5, 1);
      arcP(60, 47, 4, 20, 160, 1); arcP(68, 47, 4, 20, 160, 1);
      d.drawLine(30, 44, 14, 42 + w, 1); d.drawLine(30, 48, 14, 50 - w, 1); d.drawLine(98, 44, 114, 42 + w, 1); d.drawLine(98, 48, 114, 50 - w, 1);
    } break;
    case 83: { // Owl
      for (int e = 0; e < 2; e++) { int cx = e ? 88 : 40; d.drawCircle(cx, 30, 15, 1); d.drawCircle(cx, 30, 14, 1);
        if (blk(t)) { d.fillCircle(cx, 30, 13, 0); d.drawFastHLine(cx - 13, 30, 27, 1); d.drawFastHLine(cx - 13, 31, 27, 1); }
        else { int px = (int)(cosf(t / 500.0f) * 4), py = (int)(sinf(t / 700.0f) * 3); d.fillCircle(cx + px, 30 + py, 6, 1); d.fillCircle(cx + px - 2, 28 + py, 2, 0); } }
      d.fillTriangle(59, 40, 69, 40, 64, 52, 1); d.drawLine(26, 8, 44, 14, 1); d.drawLine(102, 8, 84, 14, 1); d.drawLine(26, 8, 22, 20, 1); d.drawLine(102, 8, 106, 20, 1);
      for (int k = 0; k < 4; k++) { d.drawLine(50 + k * 9, 56, 54 + k * 9, 62, 1); }
    } break;
    case 84: { // Fox
      int tw = (t % 2200) < 160 ? 2 : 0;
      d.drawTriangle(20, 2 + tw, 46, 20, 18, 28, 1); d.drawTriangle(108, 2 + tw, 82, 20, 110, 28, 1);
      d.fillTriangle(24, 10, 38, 20, 24, 24, 1); d.fillTriangle(104, 10, 90, 20, 104, 24, 1);
      d.drawLine(18, 28, 64, 60, 1); d.drawLine(110, 28, 64, 60, 1); d.drawLine(19, 28, 64, 59, 1); d.drawLine(109, 28, 64, 59, 1);
      if (blk(t)) { d.drawLine(36, 34, 54, 34, 1); d.drawLine(74, 34, 92, 34, 1); } else { d.fillTriangle(36, 30, 54, 35, 38, 38, 1); d.fillTriangle(92, 30, 74, 35, 90, 38, 1); d.fillCircle(46 + lookX / 2, 34, 1, 0); d.fillCircle(82 + lookX / 2, 34, 1, 0); }
      d.fillCircle(64, 58, 3, 1); d.drawLine(64, 49, 64, 55, 1);
    } break;
    case 85: { // Frog
      for (int e = 0; e < 2; e++) { int cx = e ? 92 : 36; d.drawCircle(cx, 15, 11, 1); d.drawCircle(cx, 15, 10, 1);
        if (blk(t)) d.fillRect(cx - 10, 12, 21, 4, 1); else d.fillCircle(cx + lookX / 2, 15 + lookY / 2, 4, 1); }
      arcP(64, 20, 36, 22, 158, 2); d.drawPixel(58, 30, 1); d.drawPixel(70, 30, 1);
      int ph = t % 3200; if (ph < 420) { int L = (int)(sinf(ph / 420.0f * 3.1416f) * 22); d.fillRect(62, 40, 5, L, 1); d.fillCircle(64, 40 + L, 3, 1); }
      d.drawFastHLine(28, 36 + bob, 8, 1); d.drawFastHLine(92, 36 + bob, 8, 1);
    } break;
    case 86: { // Penguin
      ellA(64, 32, 36, 27); ellA(64, 32, 35, 26); d.drawCircle(54, 34, 11, 1); d.drawCircle(74, 34, 11, 1);
      eyeC(54, 31, 3, t); eyeC(74, 31, 3, t); d.fillTriangle(58, 42, 70, 42, 64, 50, 1);
      for (int s = 0; s < 7; s++) { int x = (s * 41) % 128, y = (int)((t / 28 + s * 19) % 64); d.drawPixel(x, y, 1); }
      d.fillCircle(46, 44, 2, 1); d.fillCircle(82, 44, 2, 1);
    } break;
    case 87: { // Unicorn
      d.fillTriangle(64, 0, 58, 18, 70, 18, 1); d.drawLine(59, 14, 69, 10, 0); d.drawLine(60, 9, 68, 6, 0);
      ellA(64, 40, 28, 20); d.drawTriangle(40, 22, 46, 14, 50, 24, 1); d.drawTriangle(88, 22, 82, 14, 78, 24, 1);
      arcP(52, 38, 5, 205, 335, 2); arcP(76, 38, 5, 205, 335, 2); arcP(64, 44, 7, 30, 150, 1);
      for (int k = 0; k < 4; k++) arcP(34 - k * 3, 28 + k * 8, 9, 150, 300, 1);
      for (int s = 0; s < 3; s++) { if (((t / 300) + s) % 3 != 0) star4(96 + s * 8, 10 + s * 18, 2 + ((t / 150 + s) % 3), t / 300.0f); }
      d.fillCircle(46, 46, 2, 1); d.fillCircle(82, 46, 2, 1);
    } break;
    case 88: { // Octopus
      arcP(64, 30, 28, 180, 360, 2); d.drawFastVLine(36, 30, 14, 1); d.drawFastVLine(92, 30, 14, 1); d.drawFastVLine(37, 30, 14, 1); d.drawFastVLine(93, 30, 14, 1);
      for (int k = 0; k < 6; k++) { int x0 = 40 + k * 9; for (int y = 44; y < 62; y++) { int x = x0 + (int)(sinf((y + t / 35.0f) / 4.0f + k) * 3); d.drawPixel(x, y, 1); d.drawPixel(x + 1, y, 1); } }
      eyeC(50, 32, 5, t); eyeC(78, 32, 5, t); d.fillCircle(50 + lookX / 2, 32, 2, 0); d.fillCircle(78 + lookX / 2, 32, 2, 0); arcP(64, 36, 6, 30, 150, 1);
      for (int b = 0; b < 3; b++) d.drawCircle(104 + b * 6, (int)(54 - ((t / 30 + b * 20) % 50)), 2, 1);
    } break;
    case 89: { // Bat
      int w = (int)(sinf(t / 110.0f) * 10);
      ellA(64, 36, 15, 14); d.fillTriangle(52, 26, 55, 14, 60, 24, 1); d.fillTriangle(76, 26, 73, 14, 68, 24, 1);
      d.fillTriangle(48, 34, 4, 22 + w, 14, 44 + w, 1); d.fillTriangle(80, 34, 124, 22 + w, 114, 44 + w, 1);
      d.fillTriangle(14, 44 + w, 28, 40, 24, 54, 0); d.fillTriangle(114, 44 + w, 100, 40, 104, 54, 0);
      d.fillCircle(58, 34, 2, 1); d.fillCircle(70, 34, 2, 1); d.fillCircle(58, 34, 1, 0); d.fillCircle(70, 34, 1, 0);
      arcP(64, 40, 6, 30, 150, 1); d.fillTriangle(59, 43, 62, 43, 60, 48, 1); d.fillTriangle(66, 43, 69, 43, 67, 48, 1);
    } break;
    case 90: { // Spider
      int sw = (int)(sinf(t / 500.0f) * 3); d.drawLine(64, 0, 64 + sw, 24, 1);
      d.fillCircle(64 + sw, 36, 10, 1); d.fillCircle(64 + sw, 26, 6, 1);
      for (int s = 0; s < 2; s++) for (int k = 0; k < 4; k++) { int dir = s ? 1 : -1; int sx = 64 + sw + dir * 7, sy = 30 + k * 4;
        int kx = sx + dir * (12 + k * 2), ky = 24 + k * 6 + (int)(sinf(t / 130.0f + k) * 3); int fx = kx + dir * (8 + k * 2), fy = ky + 14 - k * 2;
        d.drawLine(sx, sy, kx, ky, 1); d.drawLine(kx, ky, fx, fy, 1); }
      d.fillCircle(61 + sw, 25, 1, 0); d.fillCircle(67 + sw, 25, 1, 0); d.fillCircle(63 + sw, 28, 1, 0); d.fillCircle(66 + sw, 28, 1, 0);
    } break;
    case 91: { // Pumpkin
      d.fillCircle(64, 38, 22, 1); d.fillCircle(46, 38, 16, 1); d.fillCircle(82, 38, 16, 1); d.fillRect(62, 8, 5, 9, 1); d.fillTriangle(67, 10, 76, 6, 67, 16, 1);
      int f = (t % 360) < 110 ? 2 : 0;
      d.fillTriangle(46, 32, 56, 32, 51, 24 + f, 0); d.fillTriangle(72, 32, 82, 32, 77, 24 + f, 0); d.fillTriangle(61, 40, 67, 40, 64, 35, 0);
      d.fillRect(44, 44, 40, 9, 0); for (int k = 0; k < 5; k++) d.fillTriangle(46 + k * 8, 44, 52 + k * 8, 44, 49 + k * 8, 49, 1);
      d.drawFastVLine(64, 18, 6, 0); d.drawFastVLine(54, 18, 5, 0); d.drawFastVLine(74, 18, 5, 0);
    } break;
    case 92: { // Snowman
      d.drawCircle(64, 42, 20, 1); d.drawCircle(64, 42, 19, 1); d.fillRect(48, 20, 32, 3, 1); d.fillRect(54, 6, 20, 15, 1); d.fillRect(54, 16, 20, 3, 0);
      d.fillCircle(56, 36 + (blk(t) ? 1 : 0), 2, 1); d.fillCircle(72, 36 + (blk(t) ? 1 : 0), 2, 1); d.fillTriangle(64, 40, 64, 44, 82, 43 + bob / 2, 1);
      for (int k = 0; k < 5; k++) { float a = rad(30 + k * 30); d.fillCircle(64 + (int)(9 * cosf(a)), 50 + (int)(7 * sinf(a)), 1, 1); }
      for (int s = 0; s < 14; s++) { int x = (s * 47 + (int)(sinf(t / 600.0f + s) * 4)) % 128, y = (int)((t / 26 + s * 23) % 64); d.drawPixel(x, y, 1); }
    } break;
    case 93: { // Dragon
      d.fillTriangle(26, 0, 42, 18, 24, 16, 1); d.fillTriangle(102, 0, 86, 18, 104, 16, 1);
      for (int e = 0; e < 2; e++) { int cx = e ? 88 : 40; ellA(cx, 30, 10, 7); ellA(cx, 30, 9, 6); if (blk(t)) d.drawFastHLine(cx - 9, 30, 19, 1); else d.fillRect(cx - 1 + lookX / 2, 24, 3, 12, 1); }
      d.drawLine(52, 46, 76, 46, 1); for (int k = 0; k < 5; k++) d.fillTriangle(52 + k * 6, 46, 56 + k * 6, 46, 54 + k * 6, 51, 1);
      d.fillCircle(58, 40, 1, 1); d.fillCircle(70, 40, 1, 1);
      for (int p = 0; p < 3; p++) { int ph = (int)((t / 22 + p * 14) % 42); d.drawCircle(57 + (p * 7 - 7) + ph / 6, 38 - ph / 2 + 22 * 0, 1 + ph / 12, 1); }
    } break;
    case 94: { // Bubble Gum
      eyeC(44, 20, 5, t); eyeC(84, 20, 5, t); int ph = t % 3200; int r = 3 + ph / 90;
      if (ph < 2900) { d.drawCircle(64, 46 - r / 3, r, 1); if (r > 8) arcP(64, 46 - r / 3, r - 3, 200, 250, 1); d.fillCircle(64, 34, 3, 1); }
      else { for (int k = 0; k < 10; k++) { float a = k * 0.628f; d.drawLine(64 + (int)(18 * cosf(a)), 36 + (int)(18 * sinf(a)), 64 + (int)(28 * cosf(a)), 36 + (int)(28 * sinf(a)), 1); } d.drawCircle(64, 36, 4, 1); }
    } break;
    case 95: { // Rainbow Smile
      arcP(44, 20, 6, 205, 335, 2); arcP(84, 20, 6, 205, 335, 2);
      int ph = (int)((t / 18) % 24);
      for (int k = 0; k < 4; k++) arcP(64, 22, 24 + k * 4, 25 + ph, 155 - ph, 1);
      for (int k = 0; k < 4; k++) arcP(64, 22, 24 + k * 4, 25, 25 + ph / 3, 1);
      for (int s = 0; s < 3; s++) star4(14 + s * 50, 56 - (s % 2) * 6, 2 + (int)((t / 140 + s) % 3), t / 250.0f);
    } break;
    case 96: { // Sound Wave (kept light: ~170 trig calls per frame instead of ~1500, so the pad is always read in time)
      for (int w = 0; w < 2; w++) {
        float ph = t / (90.0f + w * 50) + w, ka = 1.0f / (5.0f + w * 3), am = 18.0f * (0.5f + 0.5f * sinf(t / 400.0f + w * 1.5f));
        int px = 0, py = 32;
        for (int x = 3; x <= 128; x += 3) { float env = sinf(x * 3.1416f / 128.0f); int y = 32 + (int)(sinf(x * ka + ph) * am * env); d.drawLine(px, py, x, y, 1); px = x; py = y; }
      }
      d.drawFastHLine(0, 32, 128, 1);
    } break;
    case 97: { // Wizard
      d.drawTriangle(64, 0, 36, 26, 92, 26, 1); d.fillRect(30, 26, 68, 3, 1); d.drawLine(50, 18, 78, 18, 1);
      star4(60, 12, 3, t / 200.0f); d.drawPixel(70, 20, 1);
      eyeC(52, 38, 4, t); eyeC(76, 38, 4, t); d.drawLine(46, 32, 56, 33, 1); d.drawLine(82, 32, 72, 33, 1);
      for (int k = 0; k < 6; k++) { int x = 38 + k * 10; d.drawLine(x, 46, x + 5, 62, 1); d.drawLine(x + 5, 62, x + 10, 46, 1); }
      for (int s = 0; s < 3; s++) star4(108, 10 + s * 18, 2 + (int)((t / 120 + s) % 3), t / 180.0f + s);
    } break;
    case 98: { // Clown
      d.drawCircle(26, 14, 10, 1); d.drawCircle(102, 14, 10, 1); d.drawCircle(18, 28, 7, 1); d.drawCircle(110, 28, 7, 1);
      eyeC(46, 24, 4, t); eyeC(82, 24, 4, t); d.drawLine(38, 14, 54, 16, 1); d.drawLine(90, 14, 74, 16, 1);
      d.fillCircle(64, 36 + bob / 2, 6, 1); d.drawPixel(62, 34 + bob / 2, 0);
      arcP(64, 30, 30, 28, 152, 2); d.drawCircle(40, 40, 3, 1); d.drawCircle(88, 40, 3, 1);
    } break;
    case 99: { // Smiley Spin
      float p = t / 700.0f; float c = cosf(p), sn = sinf(p); int rx = 4 + (int)(26 * fabsf(c));
      ellA(64, 32, rx, 27); ellA(64, 32, rx - 1 > 0 ? rx - 1 : 1, 26);
      if (c > 0) { int ex = (int)(11 * c), ox = (int)(12 * sn); d.fillCircle(64 + ox - ex, 24, 3, 1); d.fillCircle(64 + ox + ex, 24, 3, 1);
        for (int k = -8; k <= 8; k++) { int x = 64 + ox + (int)(k * c); int y = 38 + (int)((k * k) / 12); d.drawPixel(x, y, 1); d.drawPixel(x, y + 1, 1); } }
      else { for (int k = -6; k <= 6; k += 3) d.drawFastHLine(64 - 4 + k * 1, 30 + k, 8, 1); }
    } break;
    default: txt(40, 28, 1, "face?"); break;
  }
}


// ---------- 20 detailed faces (v2.1): glossy eyes with eyelids, highlights and small ambient animation ----------
static void gEye(int x, int y, int rx, int ry, int px, int py, uint32_t t, int pr = 0) {   // glossy anime-style eye
  uint32_t ph = t % 3300;
  if (ph < 130) { if (ph >= 40 && ph < 90) { d.drawFastHLine(x - rx, y, 2 * rx + 1, 1); d.drawFastHLine(x - rx + 2, y + 1, 2 * rx - 3, 1); } else { d.fillRect(x - rx, y - ry / 2, 2 * rx + 1, ry / 2 + 1, 1); } return; }
  ellA(x, y, rx, ry, 0, 360); d.fillCircle(x, y, rx > ry ? ry : rx, 1);
  if (pr == 0) pr = (rx > ry ? ry : rx) * 6 / 10; d.fillCircle(x + px, y + py, pr, 0); d.fillCircle(x + px, y + py, pr > 3 ? pr - 3 : 1, 1);
  d.fillCircle(x + px - pr / 3 - 1, y + py - pr / 3 - 1, pr / 3 + 1, 0); d.drawPixel(x + px + pr / 3, y + py + pr / 3, 0);
}
static void drawFace4(int i, uint32_t t) {
  float s = sinf(t / 600.0f), c = cosf(t / 700.0f); int ox = (int)(c * 3), oy = (int)(s * 2);
  switch (i) {
    case 0: gEye(34, 28, 14, 15, ox, oy, t, 8); gEye(94, 28, 14, 15, ox, oy, t, 8); star4(34 + 14, 12, 4 + (int)(s * 2), t / 400.0f); star4(94 - 14, 44, 3, t / 300.0f); smile(64, 46, 7, 1); break;
    case 1: gEye(34, 27, 15, 15, ox / 2, 3, t, 10); gEye(94, 27, 15, 15, ox / 2, 3, t, 10); arcP(64, 52, 6, 205, 335, 2); if ((t / 900) % 3 == 0) dropShape(24 + (int)(s * 1), 48); break;
    case 2: for (int e = 0; e < 2; e++) { int x = e ? 94 : 34; d.fillCircle(x, 31, 11, 1); d.fillRect(x - 12, 18, 25, 13, 0); d.drawFastHLine(x - 11, 30, 23, 1); d.fillCircle(x + 3 + ox / 2, 33, 3, 0); } tline(20, 18, 46, 24); tline(84, 14, 110, 14); arcP(72, 44, 14, 15, 85, 2); d.drawLine(84, 49, 90, 44, 1); break;
    case 3: arcP(34, 36, 13, 200, 340, 2); arcP(94, 36, 13, 200, 340, 2); d.drawFastHLine(12, 44, 6, 1); d.drawFastHLine(110, 44, 6, 1); d.drawFastHLine(14, 47, 6, 1); d.drawFastHLine(108, 47, 6, 1); arcP(64, 40, 12, 25, 155, 2); star4(64, 12, 3 + (int)(s * 2), t / 500.0f); break;
    case 4: arcP(34, 28, 12, 20, 160, 2); arcP(94, 28, 12, 20, 160, 2); smile(64, 44, 6, 1); ellA(64, 12, 5, 5, 40, 330); d.drawFastHLine(60, 60, 8, 1); break;
    case 5: { int hs = 9 + (int)(sinf(t / 180.0f) * 2); heart(34, 28, hs); heart(94, 28, hs); smile(64, 46, 8, 2); int hy = 56 - (int)((t / 40) % 40); heart(64 + (int)(s * 10), hy, 3); } break;
    case 6: { int j = (int)((t / 70) % 3) - 1; gEye(34, 28, 12, 12, j, 0, t, 3); gEye(94, 28, 12, 12, -j, 0, t, 3); for (int x = 40; x < 90; x += 8) { d.drawLine(x, 48, x + 4, 45, 1); d.drawLine(x + 4, 45, x + 8, 48, 1); } dropShape(112, 14 + (int)((t / 60) % 24)); } break;
    case 7: { tline(14, 8, 48, 22); tline(80, 22, 114, 8); d.fillRect(20, 22, 28, 10, 1); d.fillRect(80, 22, 28, 10, 1); d.fillCircle(36 + ox / 2, 30, 4, 0); d.fillCircle(96 + ox / 2, 30, 4, 0); arcP(64, 40, 20, 25, 155, 2); for (int x = 48; x <= 80; x += 8) d.drawLine(x, 46, x, 56, 1); d.drawFastHLine(46, 54, 36, 1); } break;
    case 8: { gEye(34, 32, 12, 10, ox, -3, t, 5); gEye(94, 32, 12, 10, ox, -3, t, 5); d.fillRect(20, 18, 30, 12, 0); d.drawFastHLine(20, 28, 28, 1); d.drawFastHLine(80, 28, 28, 1); int zy = 40 - (int)((t / 70) % 30); txt(100, zy + 4, 1, "z"); txt(108, zy - 4, 2, "Z"); ellA(64, 50, 10, 3); } break;
    case 9: gEye(34, 26, 14, 14, 0, 0, t, 5); gEye(94, 26, 14, 14, 0, 0, t, 5); ellA(64, 50, 7 + (int)(s * 1), 8 + (int)(s * 1)); star4(10, 10, 3, t / 300.0f); star4(118, 12, 3, t / 250.0f); break;
    case 10: arcP(34, 34, 12, 200, 340, 2); gEye(94, 28, 13, 13, ox / 2, 0, t, 7); smile(64, 38, 14, 2); d.fillRect(58, 50, 12, 4, 1); d.fillCircle(64, 54, 6, 1); d.drawFastVLine(64, 51, 6, 0); break;
    case 11: d.fillRoundRect(8, 16, 50, 24, 6, 1); d.fillRoundRect(70, 16, 50, 24, 6, 1); d.drawFastHLine(58, 22, 12, 1); { int g = (int)((t / 22) % 90); d.drawLine(14 + g / 3, 18, 22 + g / 3, 38, 0); d.drawLine(76 + g / 3, 18, 84 + g / 3, 38, 0); } arcP(64, 40, 14, 25, 155, 2); d.drawLine(78, 49, 83, 45, 1); break;
    case 12: eyeC(34, 28, 10, t); gEye(94, 28, 11, 11, ox / 2, 0, t, 5); d.drawCircle(94, 28, 17, 1); d.drawCircle(94, 28, 16, 1); d.drawLine(110, 40, 118, 58, 1); d.drawFastHLine(48, 48, 32, 1); d.drawFastHLine(48, 49, 32, 1); d.drawLine(60, 22, 84, 14, 1); break;
    case 13: { int bl = blk(t); d.fillCircle(64, 30, 22, 1); if (!bl) { d.fillCircle(64 + ox, 30 + oy, 11, 0); d.fillCircle(64 + ox, 30 + oy, 6, 1); d.fillCircle(64 + ox - 3, 30 + oy - 3, 2, 0); } else d.fillRect(40, 25, 50, 10, 0); d.drawFastHLine(56, 58, 16, 1); } break;
    case 14: d.drawLine(22, 18, 46, 40, 1); d.drawLine(46, 18, 22, 40, 1); d.drawLine(23, 18, 47, 40, 1); d.drawLine(47, 18, 23, 40, 1); gEye(94, 28, 13, 13, ox / 2 + 3, 2, t, 4); d.drawFastHLine(36, 50, 56, 1); for (int x = 40; x < 90; x += 8) d.drawFastVLine(x, 46, 9, 1); d.drawLine(100, 10, 112, 16, 1); d.drawLine(112, 10, 100, 16, 1); break;
    case 15: { d.drawRoundRect(10, 4, 108, 54, 8, 1); d.drawRoundRect(12, 6, 104, 50, 6, 1); eyeC(42, 26, 6, t); eyeC(86, 26, 6, t); smile(64, 38, 10, 2); int y = (int)((t / 30) % 50); d.drawFastHLine(14, 6 + y, 100, 1); for (int n = 0; n < 12; n++) d.drawPixel(14 + (int)((t * 7 + n * 37) % 100), 8 + (int)((t / 5 + n * 11) % 46), 1); d.drawFastHLine(46, 59, 36, 1); d.drawLine(50, 4, 40, 0, 1); d.drawLine(78, 4, 88, 0, 1); } break;
    case 16: { float a = t / 500.0f; int tx = 64 + (int)(sinf(a * 1.3f) * 50), ty = 30 + (int)(cosf(a) * 20); d.fillCircle(tx, ty, 2, 1); int px = (tx - 64) / 10, py = (ty - 30) / 7; for (int e = 0; e < 2; e++) { int x = e ? 94 : 34; d.drawCircle(x, 30, 14, 1); d.fillCircle(x + px, 30 + py, 6, 1); d.fillCircle(x + px - 2, 30 + py - 2, 1, 0); } } break;
    case 17: eyeC(34, 20, 8, t); eyeC(94, 20, 8, t); for (int n = 0; n < 3; n++) { int by = 46 - (int)(fabsf(sinf(t / 220.0f - n * 0.9f)) * 12); d.fillCircle(46 + n * 18, by, 4, 1); } arcP(64, 12, 0, 0, 1); break;
    case 18: { tline(16, 14, 46, 22); tline(82, 22, 112, 14); d.fillRect(20, 24, 24, 8, 1); d.fillRect(84, 24, 24, 8, 1); d.fillCircle(34 + ox / 2, 29, 3, 0); d.fillCircle(94 + ox / 2, 29, 3, 0); d.fillCircle(18, 46, 9, 1); d.fillCircle(110, 46, 9, 1); d.fillRect(54, 46, 20, 3, 1); for (int n = 0; n < 3; n++) { int sy = 14 - (int)((t / 50 + n * 7) % 14); d.drawPixel(8 + n * 4, 32 + sy, 1); d.drawPixel(116 - n * 4, 32 + sy, 1); } } break;
    default: d.drawFastHLine(24, 30, 22, 1); d.drawFastHLine(82, 30, 22, 1); d.drawFastHLine(26, 31, 18, 1); d.drawFastHLine(84, 31, 18, 1); { int r = 3 + (int)((t / 250) % 6); d.drawCircle(70, 42, r, 1); } txt(104, 4 + (int)((t / 90) % 10), 1, "z"); txt(112, 0 + (int)((t / 120) % 8), 1, "Z"); break;
  }
}
static uint8_t cface[256]; static bool cfaceSet = false;   // custom face drawn in the app: 64x32 bits, shown at 2x
static void drawCustomFace(uint32_t t) {
  if (!cfaceSet) { d.setTextColor(1); d.setTextSize(1); d.setCursor(16, 20); d.print("Draw your face in"); d.setCursor(16, 32); d.print("the Arno Link app"); return; }
  for (int y = 0; y < 32; y++) for (int x = 0; x < 64; x++) if (cface[y * 8 + (x >> 3)] & (0x80 >> (x & 7))) d.fillRect(x * 2, y * 2, 2, 2, 1);
  (void)t;
}

// ---------- Anime Mode: 20 original anime-style faces (bob hair, fringe, glossy eyes, blush) ----------
static void blushA(int x, int y) { for (int yy = 0; yy < 4; yy++) for (int xx = 0; xx < 12; xx++) if (((xx + yy) & 1) == 0) d.drawPixel(x + xx, y + yy, 1); }
static void noteA(int x, int y) { d.fillCircle(x, y, 2, 1); d.drawFastVLine(x + 2, y - 7, 8, 1); d.drawLine(x + 2, y - 7, x + 5, y - 4, 1); }
static void hairA(uint32_t t, int ears) {
  int sw = (int)(sinf(t / 800.0f) * 2);
  d.fillRect(0, 0, 128, 6, 1);
  for (int s = 0; s < 2; s++) { int m = s ? 127 : 0, g = s ? -1 : 1;   // left / right side locks
    d.fillTriangle(m, 0, m + g * 30, 0, m, 62, 1); d.fillTriangle(m + g * 30, 0, m + g * (12 + sw), 60, m, 62, 1);
    d.drawLine(m + g * 4, 4, m + g * (2 + sw), 52, 0); d.drawLine(m + g * 10, 4, m + g * (6 + sw), 46, 0); d.drawLine(m + g * 17, 6, m + g * (10 + sw / 2), 34, 0); }
  d.fillTriangle(22, 0, 66, 0, 40, 24, 1); d.fillTriangle(52, 0, 104, 0, 78, 22, 1); d.fillTriangle(58, 0, 74, 0, 66, 15, 1);
  d.drawLine(36, 4, 40, 20, 0); d.drawLine(48, 3, 46, 14, 0); d.drawLine(78, 3, 76, 18, 0); d.drawLine(90, 5, 86, 16, 0); d.drawLine(64, 3, 66, 12, 0);
  if (ears) { d.fillTriangle(22, 14, 34, 14, 27, 0, 0); d.fillTriangle(94, 14, 106, 14, 100, 0, 0); d.drawTriangle(22, 14, 34, 14, 27, 1, 1); d.drawTriangle(94, 14, 106, 14, 100, 1, 1); }
}
// eye kinds: 0 glossy, 1 sparkle, 2 happy ^ ^, 3 content u u, 4 half lid, 5 >< , 6 heart, 7 round (surprised)
static void eyeA(int x, int y, int kind, uint32_t t, int lx, int ly) {
  switch (kind) {
    case 0: case 1: case 4: case 7: {
      int rx = kind == 7 ? 10 : 9, ry = kind == 7 ? 11 : 10; gEye(x, y, rx, ry, lx, ly, t, kind == 7 ? 4 : 6);
      if (kind == 1) { d.fillCircle(x + lx, y + ly, 6, 0); star4(x + lx, y + ly, 5, t / 500.0f); }
      d.drawFastHLine(x - 10, y - 11, 21, 1); d.drawFastHLine(x - 10, y - 10, 21, 1); int o = x < 64 ? -1 : 1; d.drawLine(x + 10 * o, y - 10, x + 13 * o, y - 13, 1);
      if (kind == 4) { d.fillRect(x - 10, y - 9, 21, 10, 0); d.drawFastHLine(x - 10, y - 1, 21, 1); d.drawFastHLine(x - 10, y, 21, 1); d.fillCircle(x + lx, y + 4, 3, 1); }
    } break;
    case 2: arcP(x, y + 4, 9, 200, 340, 2); break;
    case 3: arcP(x, y - 3, 9, 25, 155, 2); break;
    case 5: d.drawLine(x - 8, y - 6, x + 6, y, 1); d.drawLine(x - 8, y + 6, x + 6, y, 1); d.drawLine(x - 8, y - 5, x + 6, y + 1, 1); d.drawLine(x - 8, y + 7, x + 6, y + 1, 1); if (x > 64) { } break;
    case 6: heart(x, y, 8 + (int)(sinf(t / 180.0f) * 2)); break;
  }
}
// mouth kinds: 0 open, 1 w, 2 smile, 3 small o, 4 flat, 5 wavy, 6 grin+fang, 7 big laugh, 8 frown
static void mouthA(int kind, int x, int y) {
  switch (kind) {
    case 0: ellA(x, y + 4, 7, 5); for (int yy = 0; yy < 5; yy++) for (int xx = -5; xx <= 5; xx++) if (((xx + yy) & 1) == 0) d.drawPixel(x + xx, y + 3 + yy, 1); break;
    case 1: arcP(x - 3, y, 3, 10, 170, 1); arcP(x + 3, y, 3, 10, 170, 1); break;
    case 2: arcP(x, y - 4, 9, 30, 150, 2); break;
    case 3: ellA(x, y + 2, 3, 3); break;
    case 4: d.drawFastHLine(x - 5, y, 10, 1); break;
    case 5: for (int i = -8; i < 8; i += 4) { d.drawLine(x + i, y + 1, x + i + 2, y - 1, 1); d.drawLine(x + i + 2, y - 1, x + i + 4, y + 1, 1); } break;
    case 6: arcP(x, y - 6, 12, 25, 155, 2); d.fillTriangle(x + 4, y + 3, x + 8, y + 3, x + 6, y + 8, 1); break;
    case 7: ellA(x, y + 4, 9, 6); d.drawFastHLine(x - 7, y + 1, 15, 1); for (int yy = 0; yy < 6; yy++) for (int xx = -7; xx <= 7; xx++) if (((xx + yy) & 1) == 0) d.drawPixel(x + xx, y + 4 + yy, 1); break;
    case 8: arcP(x, y + 6, 7, 205, 335, 2); break;
  }
}

// ---------- 20 more Arno faces (indices 120..139) ----------
static void drawFace5(int i, uint32_t t) {
  float s = sinf(t / 600.0f), c = cosf(t / 700.0f); int ox = (int)(c * 3), oy = (int)(s * 2); d.setTextColor(1);
  switch (i) {
    case 0: {   // Robot
      d.drawRoundRect(14, 10, 100, 48, 6, 1); d.drawFastVLine(64, 2, 8, 1); if ((t / 500) & 1) d.fillCircle(64, 3, 2, 1); else d.drawCircle(64, 3, 2, 1);
      d.fillRect(26, 20, 28, 18, 1); d.fillRect(74, 20, 28, 18, 1); int sx = (int)(fabsf(sinf(t / 700.0f)) * 22);
      d.fillRect(28 + sx, 22, 4, 14, 0); d.fillRect(76 + sx, 22, 4, 14, 0);
      for (int k = 0; k < 8; k++) d.fillRect(36 + k * 7, 46, 4, 3 + (int)((t / 130 + k * 2) % 5), 1);
    } break;
    case 1: {   // Ghost
      int b = (int)(s * 3); d.fillCircle(64, 26 + b, 24, 1); d.fillRect(40, 26 + b, 49, 30, 1);
      for (int x = 44; x < 88; x += 16) d.fillTriangle(x, 60 + b, x + 8, 60 + b, x + 4, 52 + b, 0);
      d.fillCircle(54, 26 + b, 5, 0); d.fillCircle(74, 26 + b, 5, 0); d.drawPixel(55, 24 + b, 1); d.drawPixel(75, 24 + b, 1);
      d.fillCircle(64, 40 + b, 4 + (int)(s * 1), 0);
    } break;
    case 2: {   // Alien
      ellA(64, 32, 34, 28); d.fillTriangle(28, 20, 58, 34, 34, 42, 1); d.fillTriangle(100, 20, 70, 34, 94, 42, 1);
      d.fillCircle(44 + ox / 2, 33, 2, 0); d.fillCircle(84 + ox / 2, 33, 2, 0); d.drawFastHLine(58, 50, 12, 1);
      d.drawLine(46, 8, 38, 1, 1); d.fillCircle(37, 2, 2, 1); d.drawLine(82, 8, 90, 1, 1); d.fillCircle(91, 2, 2, 1);
    } break;
    case 3: {   // Pirate
      d.fillRoundRect(18, 18, 32, 22, 4, 1); d.drawLine(18, 20, 2, 12, 1); d.drawLine(50, 22, 118, 10, 1); d.drawLine(50, 23, 118, 11, 1);
      gEye(94, 30, 13, 13, ox / 2, oy / 2, t, 6); tline(78, 14, 110, 18); arcP(64, 44, 16, 25, 155, 2); d.fillRect(76, 52, 3, 3, 1);
    } break;
    case 4: {   // Vampire
      eyeC(36, 26, 9, t); eyeC(92, 26, 9, t); tline(20, 8, 50, 16); tline(78, 16, 108, 8);
      arcP(64, 40, 18, 20, 160, 2); d.fillTriangle(51, 55, 57, 55, 54, 62, 1); d.fillTriangle(71, 55, 77, 55, 74, 62, 1);
    } break;
    case 5: {   // Nerd
      d.drawCircle(36, 28, 16, 1); d.drawCircle(36, 28, 15, 1); d.drawCircle(92, 28, 16, 1); d.drawCircle(92, 28, 15, 1); d.drawFastHLine(52, 26, 24, 1); d.drawFastHLine(52, 27, 24, 1);
      eyeC(36, 28, 6, t); eyeC(92, 28, 6, t); d.drawFastHLine(48, 50, 32, 1); d.fillRect(59, 50, 4, 7, 1); d.fillRect(65, 50, 4, 7, 1);
    } break;
    case 6: {   // Dizzy
      for (int e = 0; e < 2; e++) { int cx = e ? 94 : 34, cy = 28, px = cx, py = cy; for (int k = 1; k < 44; k++) { float an = k * 0.5f + (e ? -1.0f : 1.0f) * (float)t / 180.0f, r = k * 0.32f; int x = cx + (int)(cosf(an) * r), y = cy + (int)(sinf(an) * r); d.drawLine(px, py, x, y, 1); px = x; py = y; } }
      int py = 50, px = 40; for (int x = 44; x <= 84; x += 4) { int y = 50 + ((x / 4) & 1 ? 3 : -3); d.drawLine(px, py, x, y, 1); px = x; py = y; }
      star4(64, 8, 3, t / 200.0f);
    } break;
    case 7: {   // Mustache
      eyeC(40, 18, 8, t); eyeC(88, 18, 8, t); d.fillCircle(50, 44, 9, 1); d.fillCircle(78, 44, 9, 1); d.fillRect(50, 38, 29, 10, 1);
      d.fillTriangle(60, 51, 68, 51, 64, 42, 0); d.drawCircle(38, 46, 4, 1); d.drawCircle(90, 46, 4, 1); d.drawFastHLine(56, 58, 16, 1);
    } break;
    case 8: {   // Zombie
      tline(24, 16, 48, 40); tline(48, 16, 24, 40); d.fillCircle(94, 28, 14, 1); d.fillRect(78, 12, 34, 16, 0); d.fillCircle(94 + ox / 2, 33, 4, 0);
      d.drawFastHLine(36, 52, 56, 1); for (int x = 40; x < 92; x += 8) d.drawFastVLine(x, 48, 8, 1); d.drawLine(76, 4, 100, 10, 1);
    } break;
    case 9: {   // Money
      txt(22, 10 + oy, 4, "$"); txt(82, 10 - oy, 4, "$"); arcP(64, 38, 22, 25, 155, 2); d.drawFastHLine(46, 54, 36, 1);
    } break;
    case 10: {  // Tongue out
      gEye(34, 26, 12, 12, ox, oy, t, 6); arcP(94, 30, 12, 200, 340, 2); arcP(64, 36, 20, 20, 160, 2); int tw = (int)(sinf(t / 200.0f) * 2);
      d.fillRoundRect(57 + tw, 48, 14, 12, 5, 1); d.drawFastVLine(64 + tw, 49, 7, 0);
    } break;
    case 11: {  // LOL
      arcP(34, 30 + oy, 12, 200, 340, 2); arcP(94, 30 + oy, 12, 200, 340, 2); d.fillCircle(64, 42, 15, 1); d.fillRect(48, 24, 33, 18, 0); d.fillCircle(64, 53, 5, 0);
      for (int n = 0; n < 3; n++) { d.fillCircle(18, 34 + (int)((t / 60 + n * 8) % 24), 2, 1); d.fillCircle(110, 34 + (int)((t / 60 + n * 8 + 4) % 24), 2, 1); }
    } break;
    case 12: {  // Sick
      d.fillCircle(34, 30, 11, 1); d.fillRect(22, 16, 26, 14, 0); d.fillCircle(34, 34, 3, 0); d.fillCircle(94, 30, 11, 1); d.fillRect(82, 16, 26, 14, 0); d.fillCircle(94, 34, 3, 0);
      tline(20, 10, 46, 14); tline(82, 14, 108, 10); d.drawRoundRect(56, 46, 56, 7, 3, 1); d.fillRect(58, 48, (int)((t / 70) % 50), 3, 1); d.fillCircle(56, 49, 4, 1); dropShape(114, 24 + (int)((t / 120) % 6));
    } break;
    case 13: {  // Fire angry
      for (int k = 0; k < 7; k++) { int h = 6 + (int)((t / 90 + k * 3) % 6) * 2; d.fillTriangle(8 + k * 17, 16, 22 + k * 17, 16, 15 + k * 17, 16 - h, 1); }
      d.fillCircle(38, 34, 11, 1); d.fillTriangle(24, 20, 52, 20, 52, 32, 0); d.fillCircle(38 + ox / 2, 37, 3, 0);
      d.fillCircle(90, 34, 11, 1); d.fillTriangle(104, 20, 76, 20, 76, 32, 0); d.fillCircle(90 + ox / 2, 37, 3, 0);
      int px = 40, py = 54; for (int x = 48; x <= 88; x += 8) { int y = ((x / 8) & 1) ? 50 : 56; d.drawLine(px, py, x, y, 1); px = x; py = y; }
    } break;
    case 14: {  // Frozen
      for (int x = 0; x < 128; x += 18) d.fillTriangle(x, 0, x + 8, 0, x + 4, 6 + (x % 3) * 3, 1);
      eyeC(34, 28, 9, t); eyeC(94, 28, 9, t); int px = 44, py = 50; for (int x = 49; x <= 84; x += 5) { int y = 50 + (((x / 5) + (int)(t / 60)) & 1 ? 3 : -3); d.drawLine(px, py, x, y, 1); px = x; py = y; }
      for (int n = 0; n < 5; n++) { int x = 8 + n * 26, y = 12 + (int)((t / 30 + n * 11) % 50); d.drawFastHLine(x - 2, y, 5, 1); d.drawFastVLine(x, y - 2, 5, 1); }
    } break;
    case 15: {  // Party
      d.drawTriangle(44, 20, 84, 20, 64, 2, 1); d.drawLine(52, 12, 76, 12, 1); d.drawLine(48, 17, 80, 17, 1); d.fillCircle(64, 3, 2, 1);
      eyeC(30, 36, 9, t); eyeC(98, 36, 9, t); smile(64, 44, 12, 2);
      for (int n = 0; n < 10; n++) d.drawPixel((n * 37 + 5) % 128, (int)((t / 40 + n * 13) % 64), 1);
    } break;
    case 16: {  // Loading
      txt(34, 6, 1, "LOADING"); d.fillCircle(40, 28, 6, 1); d.fillCircle(88, 28, 6, 1);
      d.drawRoundRect(24, 42, 80, 10, 3, 1); d.fillRect(26, 44, (int)((t / 40) % 76), 6, 1); for (int k = 0; k < 3; k++) if (((t / 300) % 4) > k) d.fillCircle(108 + k * 6, 10, 1, 1);
    } break;
    case 17: {  // Headphones
      arcP(64, 34, 44, 190, 350, 3); d.fillRoundRect(10, 26, 12, 26, 4, 1); d.fillRoundRect(106, 26, 12, 26, 4, 1);
      arcP(44, 34, 9, 200, 340, 2); arcP(84, 34, 9, 200, 340, 2); smile(64, 44, 6, 2);
      for (int k = 0; k < 8; k++) { int h = 2 + (int)(fabsf(sinf(t / 170.0f + k)) * 8); d.fillRect(34 + k * 7, 62 - h, 5, h, 1); }
      noteA(100, 22 + (int)((t / 50) % 8)); noteA(26, 18 + (int)((t / 60) % 8));
    } break;
    case 18: {  // Pumpkin
      ellA(64, 36, 46, 26); ellA(64, 36, 30, 26); d.fillRect(61, 4, 6, 8, 1); int w = ((t / 150) % 7 == 0) ? 3 : 0;
      d.fillTriangle(30, 34, 50, 34, 40, 20 + w, 1); d.fillTriangle(78, 34, 98, 34, 88, 20 + w, 1); d.fillTriangle(64, 38, 60, 44, 68, 44, 1);
      int px = 36, py = 50; for (int x = 44; x <= 92; x += 8) { int y = ((x / 8) & 1) ? 56 : 50; d.drawLine(px, py, x, y, 1); px = x; py = y; }
    } break;
    default: {  // Cowboy
      d.fillRoundRect(42, 0, 44, 13, 3, 1); d.fillRoundRect(12, 12, 104, 5, 2, 1); d.drawFastHLine(46, 8, 36, 0);
      d.drawLine(32, 30, 48, 32, 1); d.drawLine(32, 31, 48, 33, 1); d.drawLine(80, 32, 96, 30, 1); d.drawLine(80, 33, 96, 31, 1); d.fillCircle(40 + ox / 2, 38, 3, 1); d.fillCircle(88 + ox / 2, 38, 3, 1);
      arcP(70, 44, 12, 30, 120, 2); d.drawLine(72, 54, 104, 46, 1);
    } break;
  }
}
static void ambient(uint32_t t) {   // tiny twinkles in the corners so no face is ever completely still
  for (int n = 0; n < 3; n++) { uint32_t p = (t / 380 + n * 7) % 11; if (p > 1) continue; static const int8_t AX[3] = {6, 8, 121}, AY[3] = {20, 56, 57};
    d.drawPixel(AX[n], AY[n], 1); if (p == 0) { d.drawPixel(AX[n] - 1, AY[n], 1); d.drawPixel(AX[n] + 1, AY[n], 1); d.drawPixel(AX[n], AY[n] - 1, 1); d.drawPixel(AX[n], AY[n] + 1, 1); } }
}
static void drawFace6(int i, uint32_t t) {   // the 6 newest Arno faces (idx 140..145)
  float s = sinf(t / 600.0f); int bob = (int)(s * 2); bool bl = (t % 3000) < 140; d.setTextColor(1);
  switch (i) {
    case 0: {   // Hamster
      ellA(64, 34, 38, 26); d.drawCircle(30, 12, 7, 1); d.drawCircle(98, 12, 7, 1); d.drawCircle(30, 12, 3, 1); d.drawCircle(98, 12, 3, 1);
      if (!bl) { d.fillCircle(46, 28, 3, 1); d.fillCircle(82, 28, 3, 1); d.drawPixel(45, 27, 0); d.drawPixel(81, 27, 0); } else { d.drawFastHLine(43, 28, 7, 1); d.drawFastHLine(79, 28, 7, 1); }
      d.fillTriangle(61, 35, 67, 35, 64, 39, 1); d.drawLine(64, 39, 64, 42, 1); d.drawLine(64, 42, 58, 45, 1); d.drawLine(64, 42, 70, 45, 1);
      d.drawRect(61, 46, 3, 5 + (int)(s * 1), 1); d.drawRect(64, 46, 3, 5 + (int)(s * 1), 1);
      d.drawCircle(24, 42, 7, 1); d.drawCircle(104, 42, 7, 1); d.drawLine(8, 36 + bob, 20, 40, 1); d.drawLine(8, 46 - bob, 20, 44, 1); d.drawLine(120, 36 + bob, 108, 40, 1); d.drawLine(120, 46 - bob, 108, 44, 1);
    } break;
    case 1: {   // Snail
      int sw = (int)(sinf(t / 500.0f) * 2); d.drawFastHLine(2, 56, 124, 1);
      d.fillRoundRect(16, 46, 70, 10, 5, 1); d.fillCircle(88, 46, 8, 1); d.drawCircle(48, 32, 18, 1); d.drawCircle(48, 32, 12, 1); d.drawCircle(48, 32, 6, 1); d.fillCircle(48, 32, 2, 1);
      d.drawLine(88, 40, 84 + sw, 22, 1); d.drawLine(94, 42, 100 - sw, 24, 1); d.drawCircle(84 + sw, 20, 3, 1); d.drawCircle(100 - sw, 22, 3, 1); d.drawPixel(85 + sw, 20, 1); d.drawPixel(101 - sw, 22, 1);
      d.drawLine(86, 49, 92, 51, 0); for (int k = 0; k < 8; k++) d.drawPixel(10 + k * 6 - (int)((t / 90) % 6), 58, 1);
    } break;
    case 2: {   // Ice Cream
      d.drawTriangle(44, 38, 84, 38, 64, 63, 1); for (int k = 0; k < 4; k++) { d.drawLine(50 + k * 5, 38, 60 + k * 2, 56, 1); d.drawLine(78 - k * 5, 38, 68 - k * 2, 56, 1); }
      d.drawCircle(64, 24 + bob / 2, 18, 1); d.drawLine(46, 34, 46, 40, 1); d.drawLine(60, 40, 60, 44, 1); d.drawLine(82, 34, 82, 41, 1);
      if (!bl) { d.fillCircle(57, 22 + bob / 2, 2, 1); d.fillCircle(71, 22 + bob / 2, 2, 1); } else { d.drawFastHLine(55, 22, 5, 1); d.drawFastHLine(69, 22, 5, 1); }
      arcP(64, 25 + bob / 2, 6, 25, 155, 1); d.fillCircle(64, 2 + bob / 2, 3, 1); d.drawLine(64, 0, 70, 0, 1);
      star4(30, 12, 4, t / 400.0f); star4(100, 40, 3, -t / 400.0f);
    } break;
    case 3: {   // Cactus
      d.drawRoundRect(52, 8, 24, 52, 10, 1); d.drawRoundRect(30, 28, 22, 10, 5, 1); d.drawRoundRect(30, 18, 8, 20, 4, 1); d.drawRoundRect(76, 22, 22, 10, 5, 1); d.drawRoundRect(90, 12, 8, 20, 4, 1);
      if (!bl) { d.fillCircle(58, 26, 2, 1); d.fillCircle(70, 26, 2, 1); } else { d.drawFastHLine(56, 26, 5, 1); d.drawFastHLine(68, 26, 5, 1); }
      arcP(64, 31 + bob / 2, 5, 25, 155, 1); for (int k = 0; k < 5; k++) { d.drawPixel(55, 14 + k * 9, 1); d.drawPixel(73, 18 + k * 9, 1); }
      star4(64, 4, 4, t / 500.0f); d.drawRect(46, 58, 36, 6, 1); d.drawFastHLine(2, 63, 124, 1);
    } break;
    case 4: {   // Jellyfish
      arcP(64, 30, 26, 185, 355, 2); d.drawFastHLine(38, 30, 52, 1);
      for (int k = 0; k < 5; k++) { int x0 = 42 + k * 11; int px = x0; for (int y = 2; y <= 22; y += 2) { int x = x0 + (int)(sinf(t / 220.0f + y * 0.45f + k) * 3); d.drawLine(px, 30 + y - 2, x, 30 + y, 1); px = x; } }
      d.fillCircle(54, 22, 2, 1); d.fillCircle(74, 22, 2, 1); arcP(64, 22, 5, 25, 155, 1);
      for (int k = 0; k < 3; k++) { int y = 60 - (int)((t / 50 + k * 17) % 56); d.drawCircle(12 + k * 52, y, 2, 1); }
    } break;
    case 5: {   // Teddy
      d.drawCircle(30, 14, 10, 1); d.drawCircle(98, 14, 10, 1); d.drawCircle(30, 14, 4, 1); d.drawCircle(98, 14, 4, 1); ellA(64, 34, 36, 26);
      if (!bl) { d.fillCircle(48, 28, 3, 1); d.fillCircle(80, 28, 3, 1); } else { d.drawFastHLine(45, 28, 7, 1); d.drawFastHLine(77, 28, 7, 1); }
      d.drawCircle(64, 42, 10, 1); d.fillCircle(64, 38, 3, 1); d.drawLine(64, 41, 64, 44, 1); arcP(64, 44, 5, 25, 155, 1);
      d.drawLine(50, 60, 58, 56, 1); d.drawLine(78, 60, 70, 56, 1); d.fillTriangle(58, 56, 70, 56, 64, 60, 1);
    } break;
  }
}
static void drawFace7(int i, uint32_t t) {   // 20 more Arno faces (idx 146..165)
  float s = sinf(t / 600.0f); int bob = (int)(s * 2); bool bl = (t % 3000) < 140; d.setTextColor(1);
  auto eyes2 = [&](int y, int dx, int r) { if (!bl) { d.fillCircle(64 - dx, y + bob / 2, r, 1); d.fillCircle(64 + dx, y + bob / 2, r, 1); d.drawPixel(64 - dx + 1, y - 1, 0); d.drawPixel(64 + dx + 1, y - 1, 0); } else { d.drawFastHLine(64 - dx - r, y, 2 * r + 1, 1); d.drawFastHLine(64 + dx - r, y, 2 * r + 1, 1); } };
  switch (i) {
    case 0: {   // Kitsune
      ellA(64, 36, 34, 24); d.fillTriangle(30, 24, 36, 2, 50, 16, 1); d.fillTriangle(98, 24, 92, 2, 78, 16, 1);
      d.drawLine(40, 26, 56, 32, 1); d.drawLine(88, 26, 72, 32, 1); eyes2(30, 14, 2);
      for (int k = 0; k < 3; k++) { d.drawLine(34, 40 + k * 4, 46, 42 + k * 3, 1); d.drawLine(94, 40 + k * 4, 82, 42 + k * 3, 1); }
      d.fillTriangle(60, 38, 68, 38, 64, 43, 1); arcP(64, 44, 6, 25, 155, 1);
    } break;
    case 1: {   // Robo Dog
      d.drawRoundRect(30, 14, 68, 40, 6, 1); d.drawRect(20, 10, 9, 20, 1); d.drawRect(99, 10, 9, 20, 1);
      if (!bl) { d.fillRect(40, 24, 10, 8, 1); d.fillRect(78, 24, 10, 8, 1); } else { d.drawFastHLine(40, 28, 10, 1); d.drawFastHLine(78, 28, 10, 1); }
      d.fillRect(56, 36, 16, 7, 1); for (int k = 0; k < 6; k++) d.drawFastVLine(46 + k * 7, 46, 5, 1); d.drawFastHLine(46, 46, 36, 1);
      d.drawFastVLine(64, 4, 8, 1); d.fillCircle(64, 3, 2 + (int)((t / 300) & 1), 1);
    } break;
    case 2: {   // Dino Egg
      ellA(64, 34 + bob / 2, 26, 28); for (int k = 0; k < 6; k++) { int x = 40 + k * 9; d.drawLine(x, 24 + (k & 1) * 6, x + 9, 24 + ((k + 1) & 1) * 6, 1); }
      d.drawPixel(48, 44, 1); d.drawPixel(80, 46, 1); d.drawCircle(52, 40, 2, 1); d.drawCircle(76, 42, 3, 1);
      if (!bl) { d.fillCircle(56, 31, 2, 1); d.fillCircle(72, 31, 2, 1); } d.drawLine(60, 36, 68, 36, 1);
    } break;
    case 3: {   // Astronaut
      d.drawCircle(64, 34, 28, 1); d.drawCircle(64, 34, 27, 1); ellA(64, 34, 20, 15); arcP(64, 34, 12, 200, 250, 1);
      eyes2(34, 8, 2); arcP(64, 36, 5, 25, 155, 1); d.drawFastVLine(64, 2, 5, 1); d.fillCircle(64, 2, 2, 1); star4(104, 14, 4, t / 400.0f); d.fillRect(6, 44, 8, 8, 1);
    } break;
    case 4: {   // Samurai
      ellA(64, 36, 28, 26); d.fillRect(36, 18, 56, 6, 1); d.drawCircle(64, 21, 2, 0); d.drawLine(38, 16, 28, 6, 1); d.drawLine(90, 16, 100, 6, 1);
      d.drawLine(44, 28, 58, 32, 1); d.drawLine(84, 28, 70, 32, 1); if (!bl) { d.fillRect(48, 34, 8, 3, 1); d.fillRect(72, 34, 8, 3, 1); }
      d.drawLine(42, 48, 58, 44, 1); d.drawLine(86, 48, 70, 44, 1); d.drawFastHLine(58, 44, 12, 1); d.drawLine(60, 52, 68, 52, 1);
    } break;
    case 5: {   // Viking
      arcP(64, 26, 24, 180, 360, 3); d.drawFastHLine(40, 26, 48, 1); d.drawLine(40, 26, 26, 12, 1); d.drawLine(26, 12, 22, 4, 1); d.drawLine(88, 26, 102, 12, 1); d.drawLine(102, 12, 106, 4, 1);
      eyes2(34, 12, 2); d.drawLine(46, 44, 56, 54, 1); d.drawLine(82, 44, 72, 54, 1); d.drawRect(50, 44, 28, 16, 1); for (int k = 0; k < 4; k++) d.drawFastVLine(54 + k * 6, 46, 12, 1); d.drawLine(60, 42, 68, 42, 1);
    } break;
    case 6: {   // Mummy
      d.drawRoundRect(34, 6, 60, 52, 12, 1); for (int k = 0; k < 6; k++) d.drawLine(36, 12 + k * 8, 92, 8 + k * 8 + ((k & 1) ? 4 : -2), 1);
      d.fillRect(44, 26, 40, 11, 0); d.drawRect(44, 26, 40, 11, 1); if (!bl) { d.fillCircle(54, 31, 3, 1); d.fillCircle(74, 31, 3, 1); } else { d.drawFastHLine(50, 31, 8, 1); d.drawFastHLine(70, 31, 8, 1); }
    } break;
    case 7: {   // Snow Cat
      ellA(64, 38, 32, 22); d.fillTriangle(34, 30, 34, 6, 52, 20, 1); d.fillTriangle(94, 30, 94, 6, 76, 20, 1); eyes2(34, 12, 3); d.fillTriangle(61, 40, 67, 40, 64, 44, 1);
      for (int k = 0; k < 3; k++) { d.drawLine(26, 42 + k * 4, 46, 44 + k * 2, 1); d.drawLine(102, 42 + k * 4, 82, 44 + k * 2, 1); }
      for (int k = 0; k < 5; k++) d.drawPixel(10 + k * 24, (int)((t / 40 + k * 13) % 60), 1); star4(64, 12, 4, t / 500.0f);
    } break;
    case 8: {   // Bee
      ellA(64, 36, 22, 16); for (int k = 0; k < 3; k++) d.fillRect(52 + k * 10, 22, 4, 28, 1); int fl = (int)((t / 70) & 1) * 4; ellA(46, 16 - fl, 12, 7); ellA(82, 16 - fl, 12, 7);
      d.fillCircle(40, 34, 5, 1); d.drawPixel(39, 33, 0); d.drawLine(36, 30, 30, 22, 1); d.drawLine(42, 29, 42, 20, 1); d.drawLine(86, 36, 98, 36 + bob / 2, 1); d.drawFastHLine(2, 60, 124, 1);
    } break;
    case 9: {   // Ladybug
      d.drawCircle(64, 38, 22, 1); d.drawFastVLine(64, 16, 44, 1); d.fillCircle(54, 32, 3, 1); d.fillCircle(76, 32, 3, 1); d.fillCircle(52, 46, 3, 1); d.fillCircle(78, 46, 3, 1);
      d.fillCircle(64, 12, 7, 1); d.drawLine(60, 6, 52, 0, 1); d.drawLine(68, 6, 76, 0, 1); d.drawPixel(61, 11, 0); d.drawPixel(67, 11, 0);
    } break;
    case 10: {   // Whale
      arcP(60, 40, 34, 180, 360, 2); d.drawFastHLine(26, 40, 78, 1); arcP(60, 40, 34, 0, 180, 1); d.drawLine(94, 44, 112, 34, 1); d.drawLine(112, 34, 114, 46, 1); d.drawLine(114, 46, 96, 48, 1);
      d.fillCircle(44, 36, 2, 1); arcP(48, 44, 8, 25, 155, 1); for (int k = 0; k < 3; k++) { int y = 14 - (int)((t / 60 + k * 5) % 14); d.drawCircle(60 + (k - 1) * 4, y + 2, 1 + k % 2, 1); } d.drawLine(60, 6, 60, 12, 1);
      d.drawFastHLine(0, 56, 128, 1); for (int x = 0; x < 128; x += 8) d.drawPixel(x + (int)(t / 100 % 8), 60, 1);
    } break;
    case 11: {   // Moon face
      d.fillCircle(64, 32, 24, 1); d.fillCircle(78, 28, 22, 0); d.drawCircle(46, 30, 2, 0); d.drawLine(40, 38, 46, 42, 0); d.drawLine(46, 42, 54, 40, 0);
      star4(96, 14, 5, t / 400.0f); star4(108, 44, 3, -t / 300.0f); d.drawPixel(84, 8, 1); d.drawPixel(100, 30, 1); d.drawPixel(20, 12, 1);
    } break;
    case 12: {   // Sun face
      d.drawCircle(64, 34, 18, 1); for (int k = 0; k < 12; k++) { float a = t / 900.0f + k * 0.5236f; d.drawLine(64 + 22 * cosf(a), 34 + 22 * sinf(a), 64 + 30 * cosf(a), 34 + 30 * sinf(a), 1); }
      eyes2(30, 7, 2); arcP(64, 36, 8, 25, 155, 2);
    } break;
    case 13: {   // Thunder cloud
      d.fillCircle(46, 26, 12, 1); d.fillCircle(66, 20, 14, 1); d.fillCircle(84, 28, 11, 1); d.fillRect(46, 28, 40, 10, 1); d.drawLine(48, 24, 58, 28, 0); d.drawLine(80, 26, 70, 29, 0);
      d.fillRect(52, 30, 5, 3, 0); d.fillRect(72, 30, 5, 3, 0);
      if ((t / 160) % 4 < 2) { d.fillTriangle(66, 38, 54, 54, 64, 52, 1); d.fillTriangle(64, 52, 76, 36, 70, 56, 1); d.drawLine(66, 38, 76, 36, 1); }
    } break;
    case 14: {   // King
      d.fillRect(40, 8, 48, 8, 1); for (int k = 0; k < 4; k++) d.fillTriangle(40 + k * 16, 8, 48 + k * 16, 8, 44 + k * 16, 0 + (k & 1) * 2, 1); d.drawCircle(64, 12, 2, 0);
      ellA(64, 38, 26, 22); eyes2(34, 11, 2); d.drawLine(48, 46, 58, 44, 1); d.drawLine(80, 46, 70, 44, 1); d.drawFastHLine(58, 44, 12, 1); arcP(64, 46, 5, 25, 155, 1);
    } break;
    case 15: {   // Diamond
      d.drawLine(36, 22, 50, 8, 1); d.drawLine(50, 8, 78, 8, 1); d.drawLine(78, 8, 92, 22, 1); d.drawLine(92, 22, 64, 58, 1); d.drawLine(64, 58, 36, 22, 1); d.drawFastHLine(36, 22, 56, 1);
      d.drawLine(50, 8, 56, 22, 1); d.drawLine(56, 22, 64, 58, 1); d.drawLine(78, 8, 72, 22, 1); d.drawLine(72, 22, 64, 58, 1); d.drawLine(50, 8, 44, 22, 1); d.drawLine(78, 8, 84, 22, 1);
      star4(100 - (int)(s * 3), 14, 6, t / 300.0f); star4(26, 44, 3, -t / 300.0f);
    } break;
    case 16: {   // Hacker mask
      ellA(64, 34, 26, 26); d.drawLine(44, 24, 56, 28, 1); d.drawLine(84, 24, 72, 28, 1); d.drawFastHLine(50, 30, 10, 1); d.drawFastHLine(68, 30, 10, 1);
      d.drawCircle(46, 40, 4, 1); d.drawCircle(82, 40, 4, 1); arcP(64, 40, 12, 20, 160, 1); d.drawLine(48, 46, 56, 42, 1); d.drawLine(80, 46, 72, 42, 1); d.fillRect(60, 52, 8, 6, 1);
      for (int k = 0; k < 3; k++) d.drawPixel(8, (int)((t / 30 + k * 20) % 64), 1);
    } break;
    case 17: {   // Gamer headset
      ellA(64, 36, 28, 24); eyes2(32, 12, 3); arcP(64, 28, 32, 190, 350, 2); d.fillRoundRect(26, 24, 8, 16, 3, 1); d.fillRoundRect(94, 24, 8, 16, 3, 1); d.drawLine(30, 40, 46, 52, 1); d.drawCircle(48, 53, 3, 1);
      arcP(64, 44, 8, 25, 155, 1); d.setCursor(100, 2); d.print((t / 250) & 1 ? "GG" : "gg");
    } break;
    case 18: {   // Cyber visor
      ellA(64, 36, 28, 26); d.fillRoundRect(36, 24, 56, 12, 3, 1); int px = 40 + (int)((t / 20) % 48); d.drawFastVLine(px, 25, 10, 0); d.drawFastVLine(px + 1, 25, 10, 0);
      d.drawRect(44, 46, 40, 10, 1); for (int k = 0; k < 7; k++) d.drawFastVLine(48 + k * 5, 47, 8, 1); d.drawLine(36, 30, 26, 24, 1); d.drawLine(92, 30, 102, 24, 1);
    } break;
    default: {   // Flame skull
      for (int k = 0; k < 5; k++) { int h = 8 + (int)(sinf(t / 120.0f + k * 1.7f) * 4); d.fillTriangle(42 + k * 11, 14, 52 + k * 11, 14, 47 + k * 11, 14 - h, 1); }
      d.drawRoundRect(36, 14, 56, 34, 14, 1); d.fillCircle(52, 30, 7, 1); d.fillCircle(76, 30, 7, 1); d.fillCircle(52, 30, 2, 0); d.fillCircle(76, 30, 2, 0);
      d.fillTriangle(61, 38, 67, 38, 64, 43, 1); d.drawRect(46, 48, 36, 10, 1); for (int k = 0; k < 5; k++) d.drawFastVLine(52 + k * 6, 48, 10, 1);
    } break;
  }
}
static void emoOverlay(uint32_t t) {   // one signature side-swept fringe over every face, so the whole line reads as one emo-styled character
  float sw = sinf(t / 1400.0f) * 2; int bx = 40 + (int)sw;
  for (int k = 0; k < 6; k++) { int w = 16 - k * 2; d.drawFastHLine(bx - w / 2, 10 + k, w, 1); }   // dark wedge of hair swept down over the forehead
  d.drawLine(bx + 5, 15, bx + 13, 21, 1);   // one long strand crossing further down past the brow
}
static void drawFaceBase(int idx, uint32_t t) {
  if (idx == ARNO_FACES - 1) { drawCustomFace(t); return; }
  if (idx >= 146) { drawFace7(idx - 146, t); ambient(t); return; }
  if (idx >= 140) { drawFace6(idx - 140, t); ambient(t); return; }
  if (idx >= 120) { drawFace5(idx - 120, t); ambient(t); return; }
  if (idx >= 100) { drawFace4(idx - 100, t); ambient(t); return; }
  int i = (idx == 0) ? 67 : (idx <= 30 ? 69 + idx : (idx <= 97 ? idx - 31 : (idx == 98 ? 68 : 69))); if (i >= 75) drawFace3(i, t); else drawFaceRaw(i, t);
  ambient(t);
}
// ---------- 20 emo-style faces (indices 166..185) ----------
static void botEye(int cx, int cy, int w, int h) { d.fillRoundRect(cx - w / 2, cy - h / 2, w, h, min(w, h) / 2, 1); }   // one big glowing rounded-square eye, like a minimal bot screen
static void drawFace8(int i, uint32_t t) {   // minimal "bot screen" look: two big rounded-square glowing eyes + a small mouth + one side-swept emo fringe lock
  float s = sinf(t / 700.0f); int lx = (int)(s * 2), ly = (int)(cosf(t / 900.0f) * 1.5f); bool bl = (t % 3400) < 150; d.setTextColor(1);
  static const uint8_t EH[20] = {18, 18, 6, 18, 22, 10, 18, 18, 24, 6, 18, 14, 22, 10, 18, 18, 24, 18, 18, 10};   // eye height per face: shorter = squinting/sleepy, taller = wide/surprised
  static const uint8_t MK[20] = {4, 2, 8, 1, 3, 2, 8, 4, 5, 8, 2, 4, 3, 8, 2, 1, 4, 2, 8, 0};
  int eh = bl ? 3 : EH[i], ew = eh > 16 ? 15 : 17;
  botEye(46 + lx, 29 + ly, ew, eh); botEye(82 + lx, 29 + ly, ew, eh);
  mouthA(MK[i], 64, 50);
  int bx = 48 + (int)(s * 2); for (int k = 0; k < 4; k++) { int w = 13 - k * 2; d.drawFastHLine(bx - w / 2, 11 + k, w, 1); }   // one side-swept fringe lock
  switch (i) {
    case 1: case 9: case 14: blushA(38, 40); blushA(78, 40); break;
    case 4: case 12: case 19: heart(64, 58, 5); break;
    case 8: noteA(102, 12); break;
    case 2: case 6: case 10: d.fillRect(38, 20, 8, 2, 0); d.fillRect(78, 20, 8, 2, 0); break;   // a thin dark lash line cut into the top of the eye
    default: break;
  }
  if (i == 16) star4(106, 16, 3, t / 300.0f);
}
static void drawFace(int idx, uint32_t t) {
  if (idx >= 166 && idx < 186) { drawFace8(idx - 166, t); ambient(t); return; }
  drawFaceBase(idx, t); if (idx != ARNO_FACES - 1) emoOverlay(t);   // every other face gets the emo fringe too, except the user's own custom face
}
