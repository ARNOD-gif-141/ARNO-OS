/*
  ARNO OS v2.8 - Desk Buddy firmware
  Board : ESP32-C3 SuperMini
  OLED  : SSD1306 0.96" I2C 0x3C  (SDA=GPIO8, SCL=GPIO9)
  Touch : Pad 1 (GPIO2) = RIGHT pad      Pad 2 (GPIO3) = LEFT pad
  BOOT button (GPIO9): hold 7 s = erase saved settings (firmware stays)
  Bluetooth name: ARNO-OS  (Arno Link phone app)   USB serial: Arno Link Desktop
*/
#include <Arduino.h>
#include <Wire.h>
int faceIdx = 0; uint8_t bootAnim = 0;   // 0 The Bird (default), 1 Transformer, 2 Glitch, 3 LIB, 4 Ultra, 5 Arno Pulse (Settings > Boot Animation)
uint8_t cfgFb = 0, cfgNight = 0, cfgAuto = 0, alH = 7, alM = 0, alField = 0, toolSel = 0, orMode = 0, orD1 = 1, orD2 = 1, orAns = 0, sysPage = 0, cdPreset = 1, diceA = 1, diceB = 1;
void rollDice() { diceA = random(1, 7); diceB = random(1, 7); }
// Number Picker: set how many players (2-20), then spin to fairly choose one of them
#define NP_DUR 1800UL
uint8_t npN = 2, npStage = 0, npPick = 1; uint32_t npSpinAt = 0;
void npSpin() { npPick = random(1, npN + 1); npSpinAt = millis(); npStage = 1; }
bool cfgFlip = false, cfgNotif = true, alOn = false, poRun = false, poWork = true, swFromTools = false, orRoll = false;
uint32_t poEnd = 0, poRemain = 1500000UL, orAt = 0, fbOff = 0, lastAlertBeep = 0; int poCycles = 0, alDay = -1, wsSel = 0, scN = 0, scSel = 0;
char alertA[12] = "Timer", alertB[12] = "Completed"; const char *scName[40]; const char *scVal[40]; char scBuf[40][10];
bool locked = false, lkOn = false, cfgRoam = true, cfgWifiOn = true, cfgBtOn = true, eggFound = false, mainConf = false; uint8_t cfgBr = 2, cfgSl = 1, mainConfId = 4; uint32_t sleepMs() { static const uint32_t T[5] = {60000UL, 180000UL, 300000UL, 600000UL, 0}; return T[cfgSl % 5]; }
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <NimBLEDevice.h>
#include <time.h>
#include <Update.h>
#include <LittleFS.h>
#include <nvs_flash.h>
#include <esp_sleep.h>
#include <esp_sntp.h>
#include <sys/time.h>
#include <driver/gpio.h>

#define PIN_SDA 8
#define PIN_SCL 9
#define PIN_T1  2      // RIGHT pad
#define PIN_T2  3      // LEFT pad
#define PIN_BOOT 9

#define RESET_HOLD_MS   7000UL
#define WIFI_BUDGET_MS  24000UL
#define OS_NAME  "ARNO OS " OS_VER
#define FW_NAME  "build 2.5"
#define BLE_NAME "ARNO-OS"
#define AP_SSID  "Arno OS-Setup"
#define AP_PASS  "Arnod1702"
#define NSLOT 4
#define EGG_SCORE 1702
#define DEFAULT_GKEY "AQ.Ab8RN6KZbcrdVunWuRSd7TVi_fByQsMsNGyul4XcItkUd0RHtg"   // change it any time on the web page

Adafruit_SSD1306 d(128, 64, &Wire, -1);
#include "types.h"
#include "faces.h"
#include "screens.h"
#include "webui.h"

#if __has_include("bootlogo.h")
#include "bootlogo.h"
#define HAS_BOOT0 1
#endif
#if __has_include("bootlogo2.h")
#include "bootlogo2.h"
#define HAS_BOOT1 1
#endif
#if __has_include("bootlogo3.h")
#include "bootlogo3.h"
#define HAS_BOOT2 1
#endif
#if __has_include("bootlogo4.h")
#include "bootlogo4.h"
#define HAS_BOOT3 1
#endif
#if __has_include("bootlogo5.h")
#include "bootlogo5.h"
#define HAS_BOOT4 1
#endif

// ---------------- settings ----------------
Preferences prefs;
String cfgUser, cfgDev, cfgKey, cfgModel, evs;
String wS[NSLOT], wP[NSLOT];
int cfgTz = 330;
bool cfgDone = false;
uint32_t dHi = 0;
bool bleOk = false, bleCrashed = false;

void loadCfg() {
  prefs.begin("arno", true);
  cfgUser = prefs.getString("user", "Arnod");
  cfgDev  = prefs.getString("dev", "Node");
  for (int i = 0; i < NSLOT; i++) { wS[i] = prefs.getString(("w" + String(i)).c_str(), ""); wP[i] = prefs.getString(("q" + String(i)).c_str(), ""); }
  if (!wS[0].length() && !wS[1].length()) {   // settings saved by older builds
    wS[0] = prefs.getString("s1", ""); wP[0] = prefs.getString("p1", "");
    wS[1] = prefs.getString("s2", ""); wP[1] = prefs.getString("p2", "");
  }
  cfgKey = prefs.getString("gkey", DEFAULT_GKEY); cfgModel = prefs.getString("gmod", "gemini-2.5-flash");
  evs = prefs.getString("evs", "");
  cfgTz = prefs.getInt("tz", 330);
  cfgDone = prefs.getBool("done", false);
  dHi = prefs.getUInt("dhi", 0);
  for (int i = 0; i < NG; i++) { char k[5]; snprintf(k, sizeof k, "g%d", i); gmHi[i] = prefs.getUInt(k, 0); }
  cfaceSet = prefs.getBytes("cface", cface, sizeof cface) == sizeof cface;
  bootAnim = prefs.getUChar("boot2", 0) % BOOT_N; cfgFb = prefs.getUChar("fb", 0) % 3; cfgRoam = prefs.getBool("roam", true); cfgNight = prefs.getUChar("night", 0) % 2; cfgAuto = prefs.getUChar("auto", 0) % 2; cfgFlip = prefs.getBool("flip", false); cfgNotif = prefs.getBool("notif", true); alH = prefs.getUChar("alh", 7) % 24; alM = prefs.getUChar("alm", 0) % 60; alOn = prefs.getBool("alon", false);
  cfgWifiOn = prefs.getBool("wifi", true); cfgBtOn = prefs.getBool("bt", true); eggFound = prefs.getBool("egg", false);
  cfgBr = prefs.getUChar("br", 2) % 4; cfgSl = prefs.getUChar("slp", 1) % 5; cfg24h = prefs.getBool("f24", false); cfgUnitF = prefs.getBool("tf", false);
  faceIdx = 0; menuStyle = prefs.getBool("mstyle", false);
  prefs.end();
}
void putS(const char *k, const String &v) { prefs.begin("arno", false); prefs.putString(k, v); prefs.end(); }
void putSlots() {
  prefs.begin("arno", false);
  for (int i = 0; i < NSLOT; i++) { prefs.putString(("w" + String(i)).c_str(), wS[i]); prefs.putString(("q" + String(i)).c_str(), wP[i]); }
  prefs.end();
}
void markDone() { if (!cfgDone) { cfgDone = true; prefs.begin("arno", false); prefs.putBool("done", true); prefs.end(); } }
bool anySlot() { for (int i = 0; i < NSLOT; i++) if (wS[i].length()) return true; return false; }

// ---------------- state ----------------
Mode mode = M_FACE, prevMode = M_FACE;
uint32_t faceSince = 0, modeSince = 0, lastActivity = 0, lastWifiTry = 0, ovUntil = 0, ovStart = 0;
bool setupActive = false, swallow = false, wasConn = false, dimmed = false, everOnline = false, timeSynced = false;
uint8_t sleepKind = 0;   // 0 = clock with closed eyes, 1 = sleepy face
uint8_t wifiIdx = 0; bool wifiForce = false; int wifiPick = -1; int wsvSel = 0;

void setMode(Mode m) { mode = m; modeSince = millis(); }
bool isOverlay(Mode m) { return m == M_NOTIF || m == M_TOAST || m == M_EVENT || m == M_CHAT || m == M_CALL; }
// phone info sent by the Arno Link app: battery, incoming call, today's calendar events
char callName[40] = "";
TaskHandle_t btnTaskH = nullptr;
uint8_t mainSel = 0, setPage = 0, setSel = 0, setConfirm = 0; char setMsg[24] = ""; uint32_t setMsgAt = 0;
bool dPaused = false, eggMenu = false, gHoldPaused = false;

// weather / forecast / location cache (written by the network task, read by the screen)
volatile bool wxValid = false, fcValid = false, locValid = false;
float wxTemp = 0, wxWind = 0; int wxHum = 0, wxCode = 0;
char wxCity[24] = "", locReg[24] = "", locCty[24] = "";
float wxLat = 999, wxLon = 999;
volatile uint32_t wxAt = 0, wxTry = 0, locAt = 0;
int fcCode[3] = {0, 0, 0}; float fcHi[3] = {0, 0, 0}, fcLo[3] = {0, 0, 0}; char fcDay[3][4] = {"", "", ""};
volatile uint8_t netReq = 0; volatile bool netBusy = false;   // 1 = location, 2 = weather, 4 = event greeting
char gUser[20] = "", gTitle[44] = "", gKeyC[96] = "", gModC[40] = "";
char gErr[110] = ""; char gMsg[130] = ""; volatile bool gReady = false;
char gQ[130] = "", gA[260] = "", gUserQ[20] = ""; volatile uint8_t aiState = 0; volatile bool aiDone = false;   // Buddy AI: 0 idle, 1 thinking, 2 answered

// stopwatch + countdown
bool swRun = false; uint32_t swStart = 0, swAccum = 0;
bool cdRun = false; uint32_t cdEnd = 0, cdTotal = 0;

// dino
#define DINO_JV (-4.5f)   // Chrome-dino style jump: floaty arc, ~37 px high, ~0.55 s in the air
#define DINO_G 0.27f
bool dDead = false, dStarted = false, dEggDone = false; float dY = 0, dVy = 0, dSpeed = 1.6f, dScoreF = 0; uint32_t dLast = 0, eggAt = 0;
float obX[3] = {150, 212, 274}; int obH[3] = {30, 30, 30};   // Dino game: cactus x, cactus height
inline uint32_t dScore() { return ((uint32_t)dScoreF) * 2; }   // score goes up by 2

// music (now playing on the phone)
int muState = 2; char muApp[24] = "", muTitle[64] = "", muArtist[40] = "";

// notifications / toasts queue
struct NQ { String app, title, text; };
NQ nq[4]; uint8_t nqN = 0;
NQ cur; uint32_t curMs = 0;
uint8_t tKind[3]; char tName[3][26]; uint8_t tN = 0; uint8_t curKind = 0; char curName[26] = "";
char evTitle[44] = "", evMsg[130] = ""; bool evDone = false;

// ---------------- touch ----------------
Pad pad1(PIN_T1);   // the ONE touch pad (GPIO2)

// returns: tap count (1..n) after the tap window, 100 = hold (>= holdMs), 101 = long hold (>= longMs). p.pressed = one-shot "touched now".
// ---- 3 tactile buttons (2 pins each: one leg to the GPIO, the other leg to GND): UP = GPIO0, DOWN = GPIO1, SELECT = GPIO3 ----
#define PIN_BTN_UP 0
#define PIN_BTN_DN 1
#define PIN_BTN_SEL 3
#define PIN_BUZ 21        // optional buzzer (+) or vibration motor driver
#define PIN_BTN_BACK 10   // optional extra buttons (leave unwired = nothing happens)
#define PIN_BTN_MENU 20
Btn bUp = {PIN_BTN_UP, false, false, 0}, bDn = {PIN_BTN_DN, false, false, 0}, bSel = {PIN_BTN_SEL, false, false, 0}, bBack = {PIN_BTN_BACK, false, false, 0}, bMenu = {PIN_BTN_MENU, false, false, 0};
bool btnEdge(Btn &b, uint32_t) { if (b.ev) { b.ev = false; return true; } return false; }   // true once per press (latched by the button task)
void btnTask(void *) {   // samples all buttons every 1 ms: no press is ever missed while the screen is being drawn
  Btn *L[5] = {&bUp, &bDn, &bSel, &bBack, &bMenu};
  for (;;) {
    uint32_t n = millis();
    for (int i = 0; i < 5; i++) { Btn &b = *L[i]; bool r = digitalRead(b.pin) == LOW; if (r != b.raw) { b.raw = r; b.chg = n; }
      if (n - b.chg >= 8 && r != b.st) { b.st = r; if (r) b.ev = true; } }
    vTaskDelay(1);
  }
}
int readPad(Pad &p, uint32_t holdMs, uint32_t longMs) {
  bool r = digitalRead(p.pin); uint32_t now = millis();
  p.pressed = false;
  if (!p.armed) {   // only counts after it was seen released: ignores a stuck-high or latched pad
    p.st = false; p.raw = false; p.taps = 0;
    if (!r) { p.armed = true; p.chg = now; }
    return 0;
  }
  if (r != p.raw) { p.raw = r; p.chg = now; }
  if (p.st && now - p.downAt > 15000UL) { p.armed = false; p.st = false; p.raw = false; p.taps = 0; return 0; }   // stuck pad
  if (now - p.chg > 15 && r != p.st) {
    p.st = r;
    if (r) { p.downAt = now; p.pressed = true; }
    else {
      uint32_t h = now - p.downAt;
      if (h >= longMs) { p.taps = 0; return 101; }
      if (h >= 3000) { p.taps = 0; return 102; }   // hold 3-5 s = flappy
      if (h >= holdMs) { p.taps = 0; return 100; }
      if (h >= 20 && h <= 800) { p.taps++; p.lastRel = now; }   // shorter than 20 ms = electrical noise, ignored
    }
  }
  if (!p.st && p.taps && now - p.lastRel > 340) { int n = p.taps; p.taps = 0; return n; }
  return 0;
}

// ---------------- helpers ----------------
bool wifiUp() { return WiFi.status() == WL_CONNECTED; }
String ipStr() { if (wifiUp()) return WiFi.localIP().toString(); return WiFi.softAPIP().toString(); }
String esc(String s) { s.replace("&", "&amp;"); s.replace("\"", "&quot;"); s.replace("<", "&lt;"); return s; }
void showMsg(const char *m) { d.clearDisplay(); d.setTextColor(1); d.setTextSize(1); d.setCursor(cx6(m), 28); d.print(m); d.display(); }
bool getTm(struct tm &t) { return getLocalTime(&t, 0); }

extern volatile bool bleConnected;
void drawBtIcon(int x, int y, uint16_t c) {   // little Bluetooth rune, 5x8
  d.drawFastVLine(x + 2, y, 8, c); d.drawLine(x, y + 2, x + 4, y + 5, c); d.drawLine(x, y + 5, x + 4, y + 2, c); d.drawLine(x + 2, y, x + 4, y + 2, c); d.drawLine(x + 2, y + 7, x + 4, y + 5, c);
}
void drawSignalIcon(int x, int y, uint16_t c) {
  if (bleConnected) drawBtIcon(x - 8, y, c);
  bool up = wifiUp(); int bars = 0;
  if (up) { int r = WiFi.RSSI(); bars = r > -55 ? 4 : r > -65 ? 3 : r > -75 ? 2 : 1; }
  drawSignal(x, y, bars, up, c);
}

void drawCantKill() {
  d.setTextColor(1);
  d.setTextSize(2); d.setCursor(10, 3); d.print("You can't");
  d.setCursor(16, 21); d.print("kill me!");
  d.setTextSize(1); d.setCursor(25, 43); d.print("- Frank Woods");
  d.setCursor(25, 54); d.print("COD Black Ops");
}

// ---------------- Bluetooth / Serial output ----------------
#define SVC_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define RX_UUID  "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define TX_UUID  "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"
#define QN 16
#define QL 200
char cmdQ[QN][QL]; volatile uint8_t qHead = 0, qTail = 0;
volatile bool bleConnected = false, advWanted = false;
volatile uint16_t bleHandle = 0;
uint32_t btConnAt = 0, greetAt = 0; bool btToastPending = false, greetPending = false;
NimBLECharacteristic *txChar = nullptr;
char rxBuf[QL]; uint16_t rxLen = 0;
bool serialActive = false; uint32_t serialLast = 0; uint8_t curSrc = 0;   // 0 = Bluetooth, 1 = USB serial

void qPushC(const char *s) { uint8_t n = (qHead + 1) % QN; if (n == qTail) return; strlcpy(cmdQ[qHead], s, QL); qHead = n; }
bool qPopC(char *out) { if (qTail == qHead) return false; strlcpy(out, cmdQ[qTail], QL); qTail = (qTail + 1) % QN; return true; }

class RxCb : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic *c) override {
    std::string v = c->getValue(); bool sawNl = false;
    for (size_t i = 0; i < v.size(); i++) {
      char ch = v[i];
      if (ch == '\n' || ch == '\r') { if (rxLen) { rxBuf[rxLen] = 0; qPushC(rxBuf); rxLen = 0; } sawNl = true; }
      else if (rxLen < QL - 1) rxBuf[rxLen++] = ch;
    }
    if (!sawNl && rxLen && v.size() < 20) { rxBuf[rxLen] = 0; qPushC(rxBuf); rxLen = 0; }   // plain writes without newline (nRF Connect)
  }
};
class SrvCb : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer *s, ble_gap_conn_desc *desc) override {
    bleConnected = true; bleHandle = desc->conn_handle; btConnAt = millis(); btToastPending = true; greetPending = true; greetAt = btConnAt + 2600; rxLen = 0;
    s->updateConnParams(desc->conn_handle, 24, 48, 0, 400);
  }
  void onDisconnect(NimBLEServer *s) override { bleConnected = false; advWanted = true; btToastPending = false; greetPending = false; rxLen = 0; }
};
RxCb rxCb; SrvCb srvCb;

void bleStartAdv() {
  NimBLEAdvertising *a = NimBLEDevice::getAdvertising();
  if (!a->isAdvertising()) a->start();
}
void bleInit() {
  NimBLEDevice::init(BLE_NAME);
  NimBLEDevice::setMTU(247);
  NimBLEDevice::setSecurityAuth(false, false, false);   // no pairing/bonding -> reconnect always works
  NimBLEDevice::deleteAllBonds();
  NimBLEServer *srv = NimBLEDevice::createServer();
  srv->setCallbacks(&srvCb);
  NimBLEService *svc = srv->createService(SVC_UUID);
  NimBLECharacteristic *rx = svc->createCharacteristic(RX_UUID, NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR);
  rx->setCallbacks(&rxCb);
  txChar = svc->createCharacteristic(TX_UUID, NIMBLE_PROPERTY::NOTIFY);
  svc->start();
  NimBLEAdvertising *adv = NimBLEDevice::getAdvertising();
  adv->addServiceUUID(SVC_UUID); adv->setScanResponse(true); adv->start();
}

// every message is one text line; long lines are split into BLE-sized pieces (the app joins them at the newline)
void sendOut(const String &line) {
  String s = line; s += '\n';
  if (bleConnected && txChar) {
    int mtu = 23; NimBLEServer *sv = NimBLEDevice::getServer(); if (sv) mtu = sv->getPeerMTU(bleHandle);
    int chunk = mtu - 3; if (chunk < 20) chunk = 20; if (chunk > 180) chunk = 180;
    for (unsigned i = 0; i < s.length(); i += chunk) {
      if (!bleConnected) break;
      txChar->setValue((const uint8_t *)s.c_str() + i, min((unsigned)chunk, (unsigned)(s.length() - i)));
      txChar->notify(); delay(12);
    }
  }
  if (serialActive) Serial.print(s);
}

void sendInfo() {
  sendOut("I|dev|" + cfgDev); sendOut("I|user|" + cfgUser); sendOut(String("I|os|") + OS_NAME); sendOut("I|by|Arnod");
  sendOut("I|ip|" + ipStr()); sendOut("I|ram|" + String(ESP.getFreeHeap() / 1024) + " KB");
  sendOut("I|wifi|" + (wifiUp() ? WiFi.SSID() : String("offline")));
  sendOut("I|rssi|" + (wifiUp() ? String(WiFi.RSSI()) + " dBm" : String("-")));
  for (int i = 0; i < NSLOT; i++) sendOut("I|w" + String(i) + "|" + (wS[i].length() ? wS[i] : String("-")));
  sendOut(String("I|gk|") + (cfgKey.length() ? "set" : "not set")); sendOut("I|gm|" + cfgModel);
  sendOut(String("I|fw|") + FW_NAME); sendOut("I|tz|" + String(cfgTz));
  sendOut("S|" + String(faceIdx)); sendOut("I|end|1");
}
void sendEvents() {
  int p = 0; while (p < (int)evs.length()) {
    int e = evs.indexOf('\n', p); if (e < 0) e = evs.length();
    String ln = evs.substring(p, e); if (ln.length()) sendOut("E|" + ln); p = e + 1;
  }
  sendOut("E|end");
}

// ---------------- boot animation + smooth % bar ----------------
float bootDisp = 0, bootTarget = 0; uint32_t bootFrame = 0, bootLast = 0, bootT0 = 0;

// a boot animation the phone app uploaded (Settings/app -> "My GIF"): plain file /bootgif.bin = [count][delayLo][delayHi][count * 1024-byte 128x64 1bpp frames]
uint8_t bgBuf[1024]; uint8_t bgTotal = 0; uint16_t bgDelay = 150; bool bgHdrOk = false;
bool bgLoadHdr() {
  if (!LittleFS.exists("/bootgif.bin")) return false;
  File f = LittleFS.open("/bootgif.bin", "r"); if (!f) return false;
  uint8_t h[3]; if (f.read(h, 3) != 3) { f.close(); return false; }
  f.close(); bgTotal = h[0]; bgDelay = h[1] | (h[2] << 8);
  return bgTotal > 0 && bgTotal <= 16 && bgDelay > 10;
}
bool bgFrame(int fi) {
  if (!bgTotal) return false;
  File f = LittleFS.open("/bootgif.bin", "r"); if (!f) return false;
  f.seek(3 + (uint32_t)(fi % bgTotal) * 1024, SeekSet); bool ok = f.read(bgBuf, 1024) == 1024; f.close(); return ok;
}

bool bootTaskOn = false, bootTaskDone = true; TaskHandle_t bootTaskH = nullptr;
bool bootSrc(int slot, BootSrc &b) {
  switch (slot) {
#ifdef HAS_BOOT0
    case 0: b.f = bootFrames0; b.dur = bootDur0; b.n = BOOT0_N; b.tot = BOOT0_TOTAL; return true;
#endif
#ifdef HAS_BOOT1
    case 1: b.f = bootFrames1; b.dur = bootDur1; b.n = BOOT1_N; b.tot = BOOT1_TOTAL; return true;
#endif
#ifdef HAS_BOOT2
    case 2: b.f = bootFrames2; b.dur = bootDur2; b.n = BOOT2_N; b.tot = BOOT2_TOTAL; return true;
#endif
#ifdef HAS_BOOT3
    case 3: b.f = bootFrames3; b.dur = bootDur3; b.n = BOOT3_N; b.tot = BOOT3_TOTAL; return true;
#endif
#ifdef HAS_BOOT4
    case 4: b.f = bootFrames4; b.dur = bootDur4; b.n = BOOT4_N; b.tot = BOOT4_TOTAL; return true;
#endif
    default: return false;
  }
}
void bootTick() {
  if (bootTaskOn && xTaskGetCurrentTaskHandle() != bootTaskH) { delay(8); return; }   // the animation task owns the screen
  uint32_t now = millis();
  if (now - bootLast < 16) { delay(1); return; }
  float dt = (now - bootLast) / 33.0f; if (dt > 4) dt = 4; bootLast = now;
  float diff = bootTarget - bootDisp;
  if (diff > 0) { float st = diff * 0.09f * dt; if (st < 0.12f * dt) st = 0.12f * dt; if (st > diff) st = diff; bootDisp += st; }
  d.clearDisplay(); d.setTextColor(1);
  static const int8_t SLOT[BOOT_N] = {1, 0, 2, 3, 4, -1, -2};   // menu order -> GIF slot (-1 = built-in "Arno Pulse", -2 = "My GIF" uploaded from the app)
  int slot = SLOT[bootAnim % BOOT_N]; BootSrc bs;
  if (slot == -2 && bgHdrOk) {
    uint32_t tt = (now - bootT0); int fi = (int)((tt / bgDelay) % bgTotal);
    if (bgFrame(fi)) d.drawBitmap(0, 0, bgBuf, 128, 64, 1);
    int w = (int)(126.0f * bootDisp / 100.0f); d.fillRect(0, 61, 128, 3, 0); d.drawFastHLine(1, 62, w, 1);
  } else if (slot >= 0 && bootSrc(slot, bs)) {
    uint32_t tt = (now - bootT0) % bs.tot, acc = 0, fi = 0;                 // every frame is shown for its own GIF time = true speed
    while (fi + 1 < bs.n && acc + bs.dur[fi] <= tt) { acc += bs.dur[fi]; fi++; }
    d.drawBitmap(0, 0, bs.f[fi], 128, 64, 1);
    if (slot <= 1) { d.fillRect(60, 0, 68, 55, 0); drawBootText(bootDisp, now); }   // Bird / Transformer: picture left, text + bar right
    else { int w = (int)(126.0f * bootDisp / 100.0f); d.fillRect(0, 61, 128, 3, 0); d.drawFastHLine(1, 62, w, 1); }   // full-screen GIFs: just a thin progress line
  } else drawBootCustom(now - bootT0);   // Arno Pulse: only its own ARNO OS text
  bootFrame++;
  d.display();
}
void bootTaskFn(void *) { while (bootTaskOn) bootTick(); bootTaskDone = true; vTaskDelete(nullptr); }
void bootTaskStart() { bootTaskDone = false; bootTaskOn = true; xTaskCreate(bootTaskFn, "boot", 4096, nullptr, 2, &bootTaskH); }
void bootTaskStop() { bootTaskOn = false; uint32_t t0 = millis(); while (!bootTaskDone && millis() - t0 < 500) delay(5); }
void bootTo(float target, uint32_t maxMs) {
  bootTarget = target; uint32_t t0 = millis();
  while (bootDisp < target - 0.3f && millis() - t0 < maxMs) bootTick();
}
void bootHold(uint32_t ms) { uint32_t t0 = millis(); while (millis() - t0 < ms) bootTick(); }

// ---------------- weather + forecast + location (background task, never blocks the screen) ----------------
const char *wxDesc(int c) {
  if (c == 0) return "Clear sky"; if (c <= 2) return "Partly cloudy"; if (c == 3) return "Overcast";
  if (c == 45 || c == 48) return "Fog"; if (c >= 51 && c <= 57) return "Drizzle";
  if ((c >= 61 && c <= 67) || (c >= 80 && c <= 82)) return "Rain";
  if ((c >= 71 && c <= 77) || c == 85 || c == 86) return "Snow"; if (c >= 95) return "Thunderstorm";
  return "Cloudy";
}
void drawWxIcon(int code, int cx, int cy) {
  bool sun = code <= 1, cloud = code >= 2;
  if (sun) { d.fillCircle(cx, cy, 7, 1); for (int k = 0; k < 8; k++) { float a = k * 0.785f; d.drawLine(cx + 10 * cosf(a), cy + 10 * sinf(a), cx + 14 * cosf(a), cy + 14 * sinf(a), 1); } }
  if (cloud) { d.fillCircle(cx - 7, cy + 2, 6, 1); d.fillCircle(cx + 2, cy - 3, 8, 1); d.fillCircle(cx + 9, cy + 3, 6, 1); d.fillRect(cx - 7, cy + 3, 16, 6, 1); }
  if ((code >= 51 && code <= 67) || (code >= 80 && code <= 82)) for (int i = 0; i < 4; i++) d.drawLine(cx - 8 + i * 5, cy + 12, cx - 10 + i * 5, cy + 16, 1);
  if ((code >= 71 && code <= 77) || code == 85 || code == 86) for (int i = 0; i < 4; i++) d.fillCircle(cx - 8 + i * 5, cy + 14, 1, 1);
  if (code >= 95) { d.drawLine(cx + 2, cy + 8, cx - 2, cy + 14, 1); d.drawLine(cx - 2, cy + 14, cx + 4, cy + 14, 1); d.drawLine(cx + 4, cy + 14, cx, cy + 20, 1); }
  if (code == 45 || code == 48) for (int i = 0; i < 3; i++) d.drawFastHLine(cx - 10, cy + 12 + i * 3, 20, 1);
}

void pushNotif(const String &app, const String &title, const String &text);
bool wxFixed = false; char geoQ[40] = "";
void setPlace(float la, float lo, const char *nm, bool save) {   // fixed weather place (phone location, city search or preset)
  wxLat = la; wxLon = lo; strlcpy(wxCity, nm, sizeof wxCity); locReg[0] = 0; locCty[0] = 0; wxFixed = true; locValid = true; locAt = millis() ? millis() : 1;
  wxValid = false; fcValid = false; wxTry = 0;
  if (save) { char b[80]; snprintf(b, sizeof b, "%.4f|%.4f|%s", la, lo, nm); putS("wloc", String(b)); }
}
void clearPlace() { wxFixed = false; wxLat = 999; wxLon = 999; wxCity[0] = 0; locValid = false; wxValid = false; fcValid = false; wxTry = 0; prefs.begin("arno", false); prefs.remove("wloc"); prefs.end(); }
void loadPlace() {
  prefs.begin("arno", true); String w = prefs.getString("wloc", ""); prefs.end();
  int a = w.indexOf('|'), b = (a >= 0) ? w.indexOf('|', a + 1) : -1;
  if (a > 0 && b > a) setPlace(w.substring(0, a).toFloat(), w.substring(a + 1, b).toFloat(), w.substring(b + 1).c_str(), false);
}
String urlEnc(const String &s) { String o; const char *h = "0123456789ABCDEF"; for (size_t i = 0; i < s.length(); i++) { uint8_t c = s[i]; if (isalnum(c)) o += (char)c; else { o += '%'; o += h[c >> 4]; o += h[c & 15]; } } return o; }
bool doGeocode() {   // city name -> coordinates (Open-Meteo geocoding)
  HTTPClient http; http.setTimeout(8000); WiFiClientSecure sc; sc.setInsecure(); bool ok = false;
  if (http.begin(sc, "https://geocoding-api.open-meteo.com/v1/search?count=1&language=en&name=" + urlEnc(String(geoQ)))) {
    if (http.GET() == 200) {
      JsonDocument doc;
      if (!deserializeJson(doc, http.getString()) && doc["results"][0]["latitude"].is<float>()) {
        setPlace(doc["results"][0]["latitude"], doc["results"][0]["longitude"], (doc["results"][0]["name"] | "City"), true); ok = true;
      }
    }
    http.end();
  }
  if (!ok) pushNotif("Weather", "", "City not found");
  return ok;
}
bool doLocate() {
  if (wxFixed) { locValid = true; locAt = millis() ? millis() : 1; return true; }
  HTTPClient http; http.setTimeout(6000); WiFiClient pc; bool ok = false;
  if (http.begin(pc, "http://ip-api.com/json/?fields=status,city,regionName,country,lat,lon")) {
    if (http.GET() == 200) {
      JsonDocument doc;
      if (!deserializeJson(doc, http.getString()) && String(doc["status"] | "") == "success") {
        wxLat = doc["lat"]; wxLon = doc["lon"];
        strlcpy(wxCity, doc["city"] | "", sizeof wxCity); strlcpy(locReg, doc["regionName"] | "", sizeof locReg); strlcpy(locCty, doc["country"] | "", sizeof locCty);
        locValid = true; locAt = millis() ? millis() : 1; ok = true;
      }
    }
    http.end();
  }
  return ok;
}
bool doWeather() {
  wxTry = millis(); if (wxTry == 0) wxTry = 1;
  if (wxLat > 900 && !doLocate()) return false;
  HTTPClient http; http.setTimeout(7000); WiFiClientSecure sc; sc.setInsecure(); bool ok = false;
  String url = "https://api.open-meteo.com/v1/forecast?latitude=" + String(wxLat, 4) + "&longitude=" + String(wxLon, 4) +
               "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m"
               "&daily=weather_code,temperature_2m_max,temperature_2m_min&forecast_days=3&timezone=auto";
  if (http.begin(sc, url)) {
    if (http.GET() == 200) {
      JsonDocument doc;
      if (!deserializeJson(doc, http.getString())) {
        JsonObject c = doc["current"];
        if (!c.isNull()) {
          wxTemp = c["temperature_2m"] | 0.0f; wxHum = c["relative_humidity_2m"] | 0; wxCode = c["weather_code"] | 0; wxWind = c["wind_speed_10m"] | 0.0f;
          wxValid = true; wxAt = millis() ? millis() : 1; ok = true;
        }
        JsonObject dly = doc["daily"];
        if (!dly.isNull()) {
          for (int i = 0; i < 3; i++) {
            fcCode[i] = dly["weather_code"][i] | 0; fcHi[i] = dly["temperature_2m_max"][i] | 0.0f; fcLo[i] = dly["temperature_2m_min"][i] | 0.0f;
            const char *ds = dly["time"][i] | ""; int yy = 0, mm = 0, dd = 0; sscanf(ds, "%d-%d-%d", &yy, &mm, &dd);
            struct tm tt; memset(&tt, 0, sizeof tt); tt.tm_year = yy - 1900; tt.tm_mon = mm - 1; tt.tm_mday = dd; tt.tm_hour = 12;
            mktime(&tt); strftime(fcDay[i], 4, "%a", &tt);
          }
          fcValid = true;
        }
      }
    }
    http.end();
  }
  return ok;
}

// Gemini greeting for today's event (AQ.* keys use the Vertex AI Express endpoint, AIza* keys the Generative Language API)
bool geminiCall(const char *prompt, char *out, size_t outLen) {
  if (!gKeyC[0]) return false;
  bool express = strncmp(gKeyC, "AQ.", 3) == 0;
  for (int attempt = 0; attempt < 3; attempt++) {
    WiFiClientSecure sc; sc.setInsecure(); HTTPClient http; http.setTimeout(20000); http.setConnectTimeout(10000); http.useHTTP10(true);
    String url = express ? String("https://aiplatform.googleapis.com/v1/publishers/google/models/") + gModC + ":generateContent"
                         : String("https://generativelanguage.googleapis.com/v1beta/models/") + gModC + ":generateContent?key=" + gKeyC;
    if (!http.begin(sc, url)) return false;
    http.addHeader("Content-Type", "application/json"); if (express) http.addHeader("x-goog-api-key", gKeyC);
    JsonDocument req; req["contents"][0]["role"] = "user"; req["contents"][0]["parts"][0]["text"] = prompt;
    req["generationConfig"]["maxOutputTokens"] = 400;
    if (attempt != 1) req["generationConfig"]["thinkingConfig"]["thinkingBudget"] = 0;
    String body; serializeJson(req, body);
    int code = http.POST(body); bool ok = false;
    if (code != 200) {
      if (code < 0) snprintf(gErr, sizeof gErr, "AI error: %s", HTTPClient::errorToString(code).c_str());
      else { JsonDocument ed; String eb = http.getString(); if (!deserializeJson(ed, eb)) snprintf(gErr, sizeof gErr, "AI error %d: %.80s", code, (const char *)(ed["error"]["message"] | "")); else snprintf(gErr, sizeof gErr, "AI error %d", code); }
    }
    if (code == 200) {
      JsonDocument doc;
      if (!deserializeJson(doc, http.getString())) {
        String all; JsonArray parts = doc["candidates"][0]["content"]["parts"];
        for (JsonObject pt : parts) { const char *t = pt["text"] | ""; all += t; }
        if (all.length()) { strlcpy(out, all.c_str(), outLen); ok = true; } else strlcpy(gErr, "AI gave an empty answer", sizeof gErr);
      }
    }
    http.end();
    if (ok) return true;
    if (express && (code == 401 || code == 403 || code == 404)) { express = false; attempt = 0; strlcpy(gErr, "AI key refused. Get a free key at aistudio.google.com/apikey and paste it in Arno Link > Settings", sizeof gErr); continue; }
    if (code != 400 && code >= 0) return false;   // retry (without thinkingConfig) on a 400 or a connection error
    delay(400);
  }
  return false;
}
void doGreet() {
  char prompt[300]; snprintf(prompt, sizeof prompt, "Write one short warm greeting (max 90 characters, plain text, no emoji, no quotes) for %s because today is: %s.", gUser, gTitle);
  char out[130] = "";
  if (!geminiCall(prompt, out, sizeof out)) snprintf(out, sizeof out, "Happy %s, %s!", gTitle, gUser);
  for (char *p = out; *p; p++) if (*p == '\n' || *p == '\r') *p = ' ';
  strlcpy(gMsg, out, sizeof gMsg); gMsg[100] = 0; gReady = true;
}
void doAsk() {
  char prompt[400]; snprintf(prompt, sizeof prompt, "You are Buddy AI, a friendly assistant living on a tiny desk gadget. Answer in under 200 characters, plain text, no markdown, no emoji.\nUser (%s) says: %s", gUserQ, gQ);
  char out[260] = "";
  gErr[0] = 0;
  if (!geminiCall(prompt, out, sizeof out)) strlcpy(out, gErr[0] ? gErr : "Sorry, I could not reach my brain. Check WiFi and the Gemini key.", sizeof out);
  for (char *p = out; *p; p++) if (*p == '\n' || *p == '\r') *p = ' ';
  strlcpy(gA, out, sizeof gA); aiState = 2; aiDone = true;
}
void netTask(void *) {
  for (;;) {
    if (netReq && WiFi.status() == WL_CONNECTED) {
      netBusy = true;
      if (netReq & 1) { netReq &= ~1; doLocate(); }
      if (netReq & 2) { netReq &= ~2; doWeather(); }
      if (netReq & 16) { netReq &= ~16; if (doGeocode()) netReq |= 2; }
      if (netReq & 4) { netReq &= ~4; doGreet(); }
      if (netReq & 8) { netReq &= ~8; doAsk(); }
      netBusy = false;
    }
    vTaskDelay(150 / portTICK_PERIOD_MS);
  }
}
void needWeather() { if (wifiUp() && (!wxValid || millis() - wxAt > 600000UL || !fcValid)) netReq |= 2; }
void needLocation() { if (wifiUp() && (!locValid || millis() - locAt > 600000UL)) netReq |= 1; }

// ---------------- setup portal (web page) ----------------
WebServer server(80);
DNSServer dns;
void handleCmd(String s);
void handleRoot() { server.send_P(200, "text/html", WEB_PAGE); }
void handleScan() {
  int n = WiFi.scanNetworks(); String j = "[";
  for (int i = 0; i < n; i++) { String s = WiFi.SSID(i); s.replace("\\", "\\\\"); s.replace("\"", "\\\""); if (i) j += ","; j += "\"" + s + "\""; }
  j += "]"; WiFi.scanDelete(); server.send(200, "application/json", j);
}
void handleState() {
  JsonDocument doc;
  doc["dev"] = cfgDev; doc["user"] = cfgUser; doc["os"] = OS_NAME; doc["fw"] = FW_NAME; doc["ip"] = ipStr(); doc["ap"] = WiFi.softAPIP().toString();
  doc["wifi"] = wifiUp() ? WiFi.SSID() : String("offline"); doc["rssi"] = wifiUp() ? String(WiFi.RSSI()) + " dBm" : String("-");
  doc["ram"] = String(ESP.getFreeHeap() / 1024) + " KB"; doc["face"] = faceIdx; doc["tz"] = cfgTz; doc["gm"] = cfgModel; doc["gk"] = cfgKey.length() > 0;
  doc["bt"] = (bool)bleConnected; doc["done"] = cfgDone; doc["place"] = String(wxCity[0] ? wxCity : "-") + (wxFixed ? " (set by you)" : " (auto from IP)");
  for (int i = 0; i < NSLOT; i++) doc["w"][i] = wS[i];
  JsonArray ev = doc["ev"].to<JsonArray>();
  int p = 0; while (p < (int)evs.length()) { int e = evs.indexOf('\n', p); if (e < 0) e = evs.length(); String ln = evs.substring(p, e); p = e + 1; if (ln.length() > 6) { JsonArray a = ev.add<JsonArray>(); a.add(ln.substring(0, 5)); a.add(ln.substring(6)); } }
  String out; serializeJson(doc, out); server.send(200, "application/json", out);
}
void handleCmdHttp() { handleCmd(server.arg("c")); server.send(200, "application/json", "{\"ok\":1}"); }
void handleAi() {
  JsonDocument doc; doc["s"] = (int)aiState; doc["q"] = gQ; doc["a"] = gA;
  String out; serializeJson(doc, out); server.send(200, "application/json", out);
}

// ---- WiFi OTA update. The phone app sends "OTA": the Desk Buddy opens WiFi "OTA-UPDATE" (pass OTA1234), shows the OTA screen,
// receives the file at http://192.168.4.1/update, then restarts (the OTA network disappears).
bool otaOk = false, otaMode = false;
uint8_t otaState = 0, otaPct = 0; uint32_t otaAt = 0, otaDraw = 0;
void otaShow(bool force) {
  if (!force && millis() - otaDraw < 70) return;
  otaDraw = millis(); d.clearDisplay(); drawOta(otaState, otaPct, millis()); d.display();
}
void otaRoutes() {
  server.on("/update", HTTP_GET, []() {
    if (!server.authenticate("arno", AP_PASS)) { server.requestAuthentication(); return; }
    server.send(200, "text/html", "<body style='font-family:sans-serif;background:#101418;color:#e8f1f2;padding:20px'><h2>ARNO OS update</h2><form method=POST enctype='multipart/form-data'><input type=file name=fw accept='.bin'><br><br><button>Update</button></form></body>");
  });
  server.on("/update", HTTP_POST, []() {
    bool ok = otaOk && !Update.hasError();
    server.send(200, "text/plain", ok ? "Update OK - restarting" : "Update FAILED");
    otaState = ok ? 2 : 3; otaPct = ok ? 100 : otaPct; otaShow(true);
    delay(1200);
    WiFi.softAPdisconnect(true); WiFi.mode(WIFI_OFF); delay(200);   // the update network closes
    ESP.restart();
  }, []() {
    HTTPUpload &u = server.upload();
    static uint32_t got = 0, total = 0;
    if (u.status == UPLOAD_FILE_START) {
      got = 0; total = server.arg("size").toInt(); if (total < 100000) total = 1100000;
      otaOk = server.authenticate("arno", AP_PASS); otaMode = true; otaState = 1; otaPct = 0; setMode(M_OTA);
      if (otaOk) otaOk = Update.begin(UPDATE_SIZE_UNKNOWN);
      otaShow(true);
    }
    else if (u.status == UPLOAD_FILE_WRITE) {
      if (otaOk && Update.write(u.buf, u.currentSize) != u.currentSize) otaOk = false;
      got += u.currentSize; uint32_t p = (uint64_t)got * 100 / total; otaPct = p > 99 ? 99 : p; otaShow(false);
    }
    else if (u.status == UPLOAD_FILE_END) { if (otaOk) otaOk = Update.end(true); otaPct = 100; }
  });
}
bool bgUploadOk = false; File bgUpFile;
void bootgifRoute() {   // the Arno Link app POSTs a converted GIF here: see /bootgif.bin format above
  server.on("/bootgif", HTTP_POST, []() {
    server.send(200, "text/plain", bgUploadOk ? "OK" : "FAIL");
    if (bgUploadOk) { bgHdrOk = bgLoadHdr(); }
  }, []() {
    HTTPUpload &u = server.upload();
    if (u.status == UPLOAD_FILE_START) { bgUpFile = LittleFS.open("/bootgif.bin.tmp", "w"); bgUploadOk = (bool)bgUpFile; }
    else if (u.status == UPLOAD_FILE_WRITE) { if (bgUploadOk && bgUpFile) bgUploadOk = bgUpFile.write(u.buf, u.currentSize) == u.currentSize; }
    else if (u.status == UPLOAD_FILE_END) { bgUpFile.close(); if (bgUploadOk) { LittleFS.remove("/bootgif.bin"); bgUploadOk = LittleFS.rename("/bootgif.bin.tmp", "/bootgif.bin"); } }
  });
}
void startOta() {
  otaMode = true; otaState = 0; otaPct = 0; otaAt = millis(); setMode(M_OTA);
  WiFi.softAP("OTA-UPDATE", "OTA1234", 6, 0, 2);
}
bool webOn = false;
bool routesDone = false, apOk = false;
// The Desk Buddy ALWAYS runs its own WiFi "Arno OS-Setup" (web setup + control at 192.168.4.1) next to the home WiFi.
void startAP() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.persistent(false); WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN); WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL); WiFi.setTxPower(WIFI_POWER_8_5dBm);   // higher power / no modem sleep can brown out the SuperMini -> reboot loop
  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));
  apOk = false;
  for (int i = 0; i < 4 && !apOk; i++) { apOk = WiFi.softAP(AP_SSID, AP_PASS, 6, 0, 4); delay(250); }
  dns.start(53, "*", WiFi.softAPIP());   // captive portal: phones open the page by themselves
  if (!routesDone) {
    server.on("/", handleRoot); server.on("/scan", handleScan); server.on("/api/state", handleState);
    server.on("/ping", []() { server.send(200, "text/plain", "ARNO OS ok"); });
    server.on("/generate_204", []() { server.send(204, "text/plain", ""); });
    server.on("/gen_204", []() { server.send(204, "text/plain", ""); });
    server.on("/hotspot-detect.html", []() { server.send(200, "text/html", "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>"); });
    server.on("/library/test/success.html", []() { server.send(200, "text/html", "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>"); });
    server.on("/ncsi.txt", []() { server.send(200, "text/plain", "Microsoft NCSI"); });
    server.on("/connecttest.txt", []() { server.send(200, "text/plain", "Microsoft Connect Test"); });
    server.on("/api/cmd", handleCmdHttp); server.on("/api/ai", handleAi); otaRoutes(); bootgifRoute();
    server.onNotFound([]() { server.sendHeader("Location", "http://192.168.4.1/"); server.send(302, "text/plain", ""); });
    routesDone = true;
  }
  server.begin(); webOn = true;
}

// ---------------- WiFi ----------------
// Boot: quick scan, try the strongest saved network (max WIFI_BUDGET_MS in total); the rest continues in the background.
void bootConnect() {
  uint32_t start = millis();
  WiFi.setAutoReconnect(true);
  if (!anySlot()) { bootTo(90, 900); return; }
  int order[NSLOT], on = 0; int rs[NSLOT];
  WiFi.scanNetworks(true);
  int n = WIFI_SCAN_RUNNING;
  while (millis() - start < 5000) { n = WiFi.scanComplete(); if (n != WIFI_SCAN_RUNNING) break; bootTarget = 40 + 20.0f * (millis() - start) / 5000.0f; bootTick(); }
  if (n >= 0) {
    for (int k = 0; k < NSLOT; k++) {
      if (!wS[k].length()) continue; int best = -200;
      for (int i = 0; i < n; i++) if (WiFi.SSID(i) == wS[k] && WiFi.RSSI(i) > best) best = WiFi.RSSI(i);
      if (best > -200) { int p = on++; order[p] = k; rs[p] = best; for (int q = p; q > 0 && rs[q] > rs[q - 1]; q--) { int t = rs[q]; rs[q] = rs[q - 1]; rs[q - 1] = t; t = order[q]; order[q] = order[q - 1]; order[q - 1] = t; } }
    }
    WiFi.scanDelete();
  } else { for (int k = 0; k < NSLOT; k++) if (wS[k].length()) order[on++] = k; }
  if (!on) { bootTo(90, 700); return; }   // nothing in range -> offline mode
  for (int j = 0; j < on && j < 3; j++) {
    uint32_t used = millis() - start; if (used + 2000 > WIFI_BUDGET_MS) break;
    uint32_t to = min((uint32_t)10000, (uint32_t)(WIFI_BUDGET_MS - used));
    int k = order[j]; wifiIdx = k;
    WiFi.disconnect(); WiFi.begin(wS[k].c_str(), wP[k].c_str());
    uint32_t t0 = millis();
    while (millis() - t0 < to) {
      if (wifiUp()) { bootTo(92, 1200); return; }
      float f = 60 + 28.0f * (millis() - start) / WIFI_BUDGET_MS; bootTarget = f > 88 ? 88 : f; bootTick();
    }
  }
}
void wifiTick(uint32_t now) {
  if (!cfgWifiOn && cfgDone) return;   // WiFi switched off in Settings
  bool c = wifiUp();
  if (c && !wasConn) {
    configTime((long)cfgTz * 60, 0, "pool.ntp.org", "time.google.com", "time.nist.gov"); wxTry = 0; everOnline = true;
    char nm[26]; strlcpy(nm, WiFi.SSID().c_str(), sizeof nm);
    if (tN < 3) { tKind[tN] = 0; strlcpy(tName[tN], nm, 26); tN++; }
  }
  wasConn = c;
  // saved-network manager: connect the strongest saved network in range, and (Auto-switch) move to a clearly stronger one when the signal is weak
  static bool wsScan = false, wsRoam = false; static uint32_t wsT = 0, lastRoam = 0;
  if (wifiPick >= 0) { int k = wifiPick; wifiPick = -1; wifiForce = false; wsScan = false; lastWifiTry = now; wifiIdx = k; WiFi.disconnect(); WiFi.begin(wS[k].c_str(), wP[k].c_str()); }
  else if (wsScan) {
    int n = WiFi.scanComplete();
    if (n != WIFI_SCAN_RUNNING) {
      wsScan = false; int best = -1, br = -200, cur = -1, cr = -200;
      if (n > 0) for (int k = 0; k < NSLOT; k++) { if (!wS[k].length()) continue; for (int i = 0; i < n; i++) if (WiFi.SSID(i) == wS[k]) { int r = WiFi.RSSI(i); if (r > br) { br = r; best = k; } if (c && WiFi.SSID() == wS[k]) { cur = k; cr = r; } } }
      if (n >= 0) WiFi.scanDelete();
      if (wsRoam) { if (c && best >= 0 && best != cur && br > cr + 10) { wifiIdx = best; WiFi.disconnect(); WiFi.begin(wS[best].c_str(), wP[best].c_str()); } }
      else if (!c) {
        if (best < 0) { for (int i = 0; i < NSLOT; i++) { wifiIdx = (wifiIdx + 1) % NSLOT; if (wS[wifiIdx].length()) break; } best = wifiIdx; }
        wifiIdx = best; WiFi.disconnect(); WiFi.begin(wS[best].c_str(), wP[best].c_str());
      }
    } else if (now - wsT > 12000) { wsScan = false; WiFi.scanDelete(); }
  }
  else if (!c && anySlot() && (wifiForce || (WiFi.softAPgetStationNum() == 0 && now - lastWifiTry > 60000UL))) { lastWifiTry = now; wifiForce = false; wsRoam = false; wsScan = true; wsT = now; WiFi.scanNetworks(true); }
  else if (c && cfgRoam && now - lastRoam > 90000UL && WiFi.RSSI() < -75 && WiFi.softAPgetStationNum() == 0) { lastRoam = now; wsRoam = true; wsScan = true; wsT = now; WiFi.scanNetworks(true); }
}

// ---------------- screens that need firmware data ----------------
void drawTime() {
  struct tm t; if (!getTm(t)) { if (wifiUp()) { d.setCursor(cx6("Syncing time..."), 28); d.print("Syncing time..."); } else drawCantKill(); return; }
  int h = cfg24h ? t.tm_hour : (t.tm_hour % 12 == 0 ? 12 : t.tm_hour % 12);
  char b[8]; snprintf(b, sizeof b, cfg24h ? "%02d:%02d" : "%d:%02d", h, t.tm_min);
  d.setTextColor(1); d.setTextSize(3); d.setCursor(cfg24h ? 8 : (h >= 10 ? 2 : 20), 12); d.print(b);
  d.setTextSize(1); if (!cfg24h) { d.setCursor(102, 30); d.print(t.tm_hour >= 12 ? "PM" : "AM"); }
  d.setTextSize(1); d.setCursor(cfg24h ? 106 : 104, cfg24h ? 30 : 14); d.printf(":%02d", t.tm_sec);
  char ds[24]; strftime(ds, sizeof ds, "%a, %d %b %Y", &t);
  d.setCursor(cx6(ds), 44); d.print(ds);
  if (!wifiUp()) { d.setCursor(40, 56); d.print("offline"); }
}
void drawAnalog() {
  struct tm t; if (!getTm(t)) { if (wifiUp()) { d.setCursor(cx6("Syncing time..."), 28); d.print("Syncing time..."); } else drawCantKill(); return; }
  int cx = 64, cy = 32, R = 30;
  d.drawCircle(cx, cy, R, 1);
  for (int i = 0; i < 12; i++) { float a = rad(i * 30 - 90); int r1 = (i % 3 == 0) ? R - 6 : R - 3; d.drawLine(cx + r1 * cosf(a), cy + r1 * sinf(a), cx + (R - 1) * cosf(a), cy + (R - 1) * sinf(a), 1); }
  float sa = rad(t.tm_sec * 6 - 90), ma = rad(t.tm_min * 6 + t.tm_sec * 0.1f - 90), ha = rad((t.tm_hour % 12) * 30 + t.tm_min * 0.5f - 90);
  d.drawLine(cx, cy, cx + 15 * cosf(ha), cy + 15 * sinf(ha), 1); d.drawLine(cx + 1, cy, cx + 1 + 15 * cosf(ha), cy + 15 * sinf(ha), 1);
  d.drawLine(cx, cy, cx + 24 * cosf(ma), cy + 24 * sinf(ma), 1);
  d.drawLine(cx, cy, cx + 27 * cosf(sa), cy + 27 * sinf(sa), 1);
  d.fillCircle(cx, cy, 2, 1);
}
void drawWeather(uint32_t now) {
  if (!wxValid) { if (wifiUp()) { d.setCursor(cx6("Loading weather"), 28); d.print("Loading weather"); int n = (now / 300) % 4; for (int i = 0; i < n; i++) d.print('.'); } else drawCantKill(); return; }
  d.setTextColor(1);
  drawWxIcon(wxCode, 24, 28);
  char b[8]; snprintf(b, sizeof b, "%d", (int)roundf(cfgUnitF ? wxTemp * 1.8f + 32.0f : wxTemp)); int w = strlen(b) * 18;
  d.setTextSize(3); d.setCursor(54, 8); d.print(b);
  d.drawCircle(54 + w + 3, 11, 2, 1); d.setTextSize(2); d.setCursor(54 + w + 8, 8); d.print(cfgUnitF ? "F" : "C");
  d.setTextSize(1); d.setCursor(54, 34); d.print(wxDesc(wxCode));
  char cb[22]; strlcpy(cb, wxCity, sizeof cb); d.setCursor(2, 47); d.print(cb);
  d.setCursor(2, 56); d.printf("H:%d%% W:%dkm/h%s", wxHum, (int)wxWind, wifiUp() ? "" : " old");
}
void drawSys() {
  headerBar(sysPage == 1 ? "Storage" : (sysPage == 2 ? "Device" : "System Info"));
  if (sysPage == 2) {   // live device facts
    uint32_t s = millis() / 1000; float tc = temperatureRead();
    d.setCursor(0, 11); d.printf("Uptime: %ud %02u:%02u:%02u", (unsigned)(s / 86400), (unsigned)(s / 3600 % 24), (unsigned)(s / 60 % 60), (unsigned)(s % 60));
    d.setCursor(0, 20); d.printf("CPU: %u MHz  %.0fC", (unsigned)getCpuFrequencyMhz(), tc);
    d.setCursor(0, 29); if (WiFi.status() == WL_CONNECTED) d.printf("WiFi: %ddBm", (int)WiFi.RSSI()); else d.print("WiFi: not connected");
    d.setCursor(0, 38); d.printf("Phone: %s", bleConnected ? "linked" : "not linked");
    d.setCursor(0, 47); d.printf("Lock: %s  Pass: %s", locked ? "ON" : "off", lkOn ? "set" : "none");
    d.setCursor(0, 56); d.print("\x18\x19 page  OK exit");
  } else if (sysPage == 0) {
    d.setCursor(0, 11); d.print("Device: " + cfgDev.substring(0, 12));
    d.setCursor(0, 20); d.print("OS: " OS_NAME);
    d.setCursor(0, 29); d.print("User: " + cfgUser.substring(0, 14));
    d.setCursor(0, 38); d.printf("RAM: %u KB free", (unsigned)(ESP.getFreeHeap() / 1024));
    d.setCursor(0, 47); d.print("IP: " + ipStr());
    d.setCursor(0, 56); d.print("By-Arnod  BTN:"); d.print(bUp.st ? 'U' : '-'); d.print(bDn.st ? 'D' : '-'); d.print(bSel.st ? 'S' : '-'); d.print(bBack.st ? 'B' : '-'); d.print(bMenu.st ? 'M' : '-');   // live button test
  } else {   // Storage: how much of the chip is used / available
    uint32_t chip = ESP.getFlashChipSize(), used = ESP.getSketchSize(), freeS = ESP.getFreeSketchSpace(), tot = used + freeS; if (!tot) tot = 1;
    nvs_stats_t st; bool nv = nvs_get_stats(NULL, &st) == ESP_OK;
    d.setCursor(0, 11); d.printf("Total flash: %.1f MB", chip / 1048576.0f);
    d.setCursor(0, 20); d.printf("Used: %.2f MB (%u%%)", used / 1048576.0f, (unsigned)(used * 100UL / tot));
    d.setCursor(0, 29); d.printf("Available: %.2f MB", freeS / 1048576.0f);
    d.drawRect(0, 39, 128, 8, 1); d.fillRect(2, 41, (int)(124UL * used / tot), 4, 1);
    d.setCursor(0, 49); if (nv) d.printf("Saved data: %u/%u", (unsigned)st.used_entries, (unsigned)st.total_entries); else d.print("Saved data: ?");
    d.setCursor(0, 57); d.printf("RAM free: %u KB", (unsigned)(ESP.getFreeHeap() / 1024));
  }
}
void drawWxMini(int code, int cx, int cy) {
  if (code <= 1) { d.fillCircle(cx, cy, 4, 1); for (int k = 0; k < 8; k++) { float a = k * 0.785f; d.drawLine(cx + 6 * cosf(a), cy + 6 * sinf(a), cx + 8 * cosf(a), cy + 8 * sinf(a), 1); } return; }
  d.fillCircle(cx - 4, cy + 1, 3, 1); d.fillCircle(cx + 1, cy - 2, 4, 1); d.fillCircle(cx + 5, cy + 1, 3, 1); d.fillRect(cx - 4, cy + 1, 10, 3, 1);
  if ((code >= 51 && code <= 67) || (code >= 80 && code <= 82)) for (int i = 0; i < 3; i++) d.drawLine(cx - 4 + i * 4, cy + 7, cx - 5 + i * 4, cy + 10, 1);
  if ((code >= 71 && code <= 77) || code == 85 || code == 86) for (int i = 0; i < 3; i++) d.drawPixel(cx - 4 + i * 4, cy + 8, 1);
  if (code >= 95) { d.drawLine(cx + 1, cy + 6, cx - 1, cy + 9, 1); d.drawLine(cx - 1, cy + 9, cx + 2, cy + 9, 1); d.drawLine(cx + 2, cy + 9, cx, cy + 12, 1); }
  if (code == 45 || code == 48) for (int i = 0; i < 2; i++) d.drawFastHLine(cx - 5, cy + 7 + i * 3, 11, 1);
}
void drawForecast(uint32_t now) {
  if (!fcValid) { if (wifiUp()) { d.setCursor(cx6("Loading forecast"), 28); d.print("Loading forecast"); int n = (now / 300) % 4; for (int i = 0; i < n; i++) d.print('.'); } else drawCantKill(); return; }
  float fh[3], fl[3]; for (int i = 0; i < 3; i++) { fh[i] = cfgUnitF ? fcHi[i] * 1.8f + 32.0f : fcHi[i]; fl[i] = cfgUnitF ? fcLo[i] * 1.8f + 32.0f : fcLo[i]; }
  drawForecastScr(fcCode, fh, fl, fcDay, wxCity, wifiUp(), now);
}
void drawSetup() {
  headerBar("WEB SETUP / CONTROL");
  d.setCursor(0, 12); d.print("WiFi: " AP_SSID);
  d.setCursor(0, 22); d.print("Pass: " AP_PASS);
  d.setCursor(0, 32); d.print("Open: 192.168.4.1");
  d.setCursor(0, 43); d.print("Home IP: " + (wifiUp() ? WiFi.localIP().toString() : String("--")));
  d.setCursor(0, 54); d.printf("AP:%s  Phones:%d", apOk ? "ON" : "FAIL", (int)WiFi.softAPgetStationNum());
}
// notification / AI answer: long text is shown in pages of 5 lines
void drawNotif(uint32_t el) {
  d.setTextColor(0); d.fillRect(0, 0, 128, 10, 1); d.setCursor(2, 1); d.print(cur.app.substring(0, 18)); d.setTextColor(1);
  int y0 = 12, lines = 5, cap;
  if (cur.title.length()) { d.setCursor(0, 12); d.print(cur.title.substring(0, 21)); y0 = 22; lines = 4; }
  cap = lines * 21; int pages = (cur.text.length() + cap - 1) / cap; if (pages < 1) pages = 1;
  int pg = (el / 3500) % pages;
  String part = cur.text.substring(pg * cap, min((int)cur.text.length(), (pg + 1) * cap));
  wrapText(part.c_str(), 0, y0, 21, lines);
  if (pages > 1) { char b[8]; snprintf(b, sizeof b, "%d/%d", pg + 1, pages); d.fillRect(100, 56, 28, 8, 0); d.setCursor(104, 56); d.print(b); }
}
uint32_t swMs() { return swAccum + (swRun ? (millis() - swStart) : 0); }
void drawStopwatch() {
  headerBar("STOPWATCH");
  uint32_t ms = swMs(), tot = ms / 1000; int h = tot / 3600, m = (tot / 60) % 60, s = tot % 60, dsec = (ms / 100) % 10; char b[12];
  if (h > 0) { snprintf(b, sizeof b, "%d:%02d:%02d", h, m, s); d.setTextSize(2); d.setCursor((128 - strlen(b) * 12) / 2, 24); d.print(b); }
  else { snprintf(b, sizeof b, "%02d:%02d", m, s); d.setTextSize(3); d.setCursor(4, 20); d.print(b); d.setTextSize(2); d.setCursor(98, 28); d.printf(".%d", dsec); }
  d.setTextSize(1); d.setCursor(40, 47); d.print(swRun ? "RUNNING" : (ms ? "STOPPED" : "READY"));
  d.setCursor(2, 56); d.print("\x18 go/stop  \x19 reset");
}
void drawCountdown(uint32_t now) {
  headerBar("COUNTDOWN");
  if (cdRun) {
    uint32_t rem = (cdEnd > now) ? (cdEnd - now) : 0; uint32_t tot = (rem + 999) / 1000;
    char b[12]; snprintf(b, sizeof b, "%02u:%02u", (unsigned)(tot / 60), (unsigned)(tot % 60));
    d.setTextSize(3); d.setCursor(19, 16); d.print(b); d.setTextSize(1);
    d.drawRect(8, 48, 112, 9, 1); d.fillRect(10, 50, (int)(108.0f * rem / (cdTotal ? cdTotal : 1)), 5, 1);
  } else { static const uint8_t P[5] = {1, 5, 10, 15, 30}; char b[20]; snprintf(b, sizeof b, "Set: %d min", P[cdPreset % 5]); d.setTextSize(2); d.setCursor(cx6(b) - (int)strlen(b) * 3, 22); d.print(b); d.setTextSize(1); d.setCursor(2, 56); d.print("\x18 change  OK start"); }
}

// ---------------- Dino game (hold 3 s opens; 2 taps start; 1 tap jump; 3 taps quit)  - score +2, HI saved, text at 1702 ----------------
#define GROUND 54
uint32_t jumpReq = 0;   // a tap just before landing
void dinoReset(uint32_t now) {
  dPaused = false; dDead = false; dStarted = true; dEggDone = false; dY = GROUND; dVy = 0; dSpeed = 1.0f; dScoreF = 0; dLast = now; jumpReq = 0;
  for (int i = 0; i < 3; i++) { obX[i] = 170 + i * 100; obH[i] = 6 + random(0, 6); }
}
void dinoPress(uint32_t now) { if (!dStarted || dDead) return; if (dY >= GROUND - 0.5f) dVy = DINO_JV; else jumpReq = now; }   // jump (a tap just before landing is remembered)
void dinoStep(uint32_t now) {
  if (!dStarted || dDead || dPaused) { dLast = now; return; }
  float k = (now - dLast) / 16.7f; if (k > 2) k = 2; dLast = now;
  { int n = (int)(k * 2 + 0.99f); if (n < 1) n = 1; float h = k / n; for (int i = 0; i < n; i++) { dVy += DINO_G * h; dY += dVy * h; if (dY >= GROUND) break; } }
  if (dY >= GROUND) { dY = GROUND; dVy = 0; if (jumpReq && now - jumpReq < 200) dVy = DINO_JV; jumpReq = 0; }
  dScoreF += 0.8f * k; dSpeed = 1.0f + dScore() / 3000.0f; if (dSpeed > 1.8f) dSpeed = 1.8f;
  bool hit = false;
  for (int i = 0; i < 3; i++) {
    obX[i] -= dSpeed * k;
    if (obX[i] < -12) { float far = max(max(obX[0], obX[1]), obX[2]); obX[i] = far + 100 + random(0, 70); obH[i] = 6 + random(0, 6); }
    if (obX[i] - 1 < 28 && obX[i] + 4 > 21 && dY > 55 - obH[i] + 1) hit = true;
  }
  if (hit) { dDead = true; if (dScore() > dHi) { dHi = dScore(); prefs.begin("arno", false); prefs.putUInt("dhi", dHi); prefs.end(); } }
  if (!dDead && !dEggDone && dScore() >= EGG_SCORE) { dEggDone = true; if (!eggFound) { eggFound = true; prefs.begin("arno", false); prefs.putBool("egg", true); prefs.end(); eggAt = now; setMode(M_EGG); } }
}
void drawDinoSprite(int f, uint32_t now, bool air, bool dead) {
  d.fillRect(18, f - 11, 9, 8, 1);            // body
  d.fillRect(22, f - 15, 9, 6, 1);            // head
  d.fillRect(15, f - 9, 3, 3, 1);             // tail
  d.fillRect(25, f - 9, 3, 1, 1);             // arm
  d.drawPixel(dead ? 27 : 28, f - 14, 0); if (dead) d.drawPixel(28, f - 13, 0);   // eye
  d.fillRect(27, f - 11, 4, 1, 0);            // mouth
  int ph = (now / 90) % 2;
  d.fillRect(19, f - 3, 2, (air || ph) ? 3 : 1, 1); d.fillRect(24, f - 3, 2, (air || !ph) ? 3 : 1, 1);
}
void drawDino(uint32_t now) {
  dinoStep(now);
  d.setTextColor(1); d.setTextSize(1);
  char b[24]; snprintf(b, sizeof b, "HI %04u  %04u", (unsigned)dHi, (unsigned)dScore()); d.setCursor(34, 0); d.print(b);
  d.drawFastHLine(0, 55, 128, 1);
  for (int i = 0; i < 12; i++) { int x = (((i * 29 - (int)(now / 12)) % 128) + 128) % 128; d.drawPixel(x, 58 + (i % 3), 1); }
  if (dStarted) for (int i = 0; i < 3; i++) {
    int ox = (int)obX[i]; if (ox > 127 || ox < -8) continue; int h = obH[i], top = 55 - h;
    d.fillRect(ox, top, 3, h, 1);
    d.fillRect(ox - 2, top + 3, 2, 1, 1); d.fillRect(ox - 2, top + 1, 1, 3, 1);
    d.fillRect(ox + 3, top + 4, 2, 1, 1); d.fillRect(ox + 4, top + 2, 1, 3, 1);
  }
  int f = dStarted ? (int)dY : GROUND;
  drawDinoSprite(f, now, dStarted && dY < GROUND - 1, dDead);
  if (!dStarted) { d.setTextSize(2); d.setCursor(44, 12); d.print("DINO"); d.setTextSize(1); d.setCursor(42, 30); d.print("\x18 = start"); d.setCursor(42, 39); d.print("\x18 = jump"); d.setCursor(42, 47); d.print("\x19 = quit"); }
  if (dPaused) drawPauseBox();
  else if (dDead) { d.setTextSize(2); d.setCursor(10, 12); d.print("GAME OVER"); d.setTextSize(1); d.setCursor(22, 32); d.print("\x18 = retry"); d.setCursor(22, 42); d.print("\x19 = quit"); }
}

// ---------------- mode helpers ----------------
bool sleepWasSetup = false;
uint8_t effBr() {   // Auto Bright / Night Mode follow the clock (night = 19:00-06:00 - about after sunset)
  struct tm t; if ((cfgAuto || cfgNight) && getLocalTime(&t, 0)) { int h = t.tm_hour;
    if (cfgNight && (h >= 19 || h < 6)) return 0;
    if (cfgAuto) { if (h >= 22 || h < 6) return 0; if (h >= 18) return cfgBr > 1 ? cfgBr - 1 : 0; if (h >= 7) return cfgBr < 2 ? 2 : cfgBr; return cfgBr > 0 ? cfgBr - 1 : 0; } }
  return cfgBr;
}
void applyBright() { static const uint8_t L[4] = {5, 60, 150, 255}; d.ssd1306_command(SSD1306_SETCONTRAST); d.ssd1306_command(L[effBr() % 4]); }
void fbBeep(uint32_t ms) { if (!cfgFb) return; ledcWriteTone(0, cfgFb == 1 ? 2200 : 150); fbOff = millis() + ms; }
void sleepNow(uint8_t kind) { sleepWasSetup = (mode == M_SETUP); sleepKind = kind; setMode(M_SLEEP); applyBright(); dimmed = false; }   // screen stays ON (dim(true) can turn some panels fully black)
void wakeUp() { applyBright(); dimmed = false; lastActivity = millis(); setMode(locked ? M_LOCK : (sleepWasSetup ? M_SETUP : M_FACE)); faceSince = millis(); }
void goFace() { setMode(M_FACE); faceSince = millis(); }

void factoryReset() {   // erases saved settings only - the firmware stays
  prefs.begin("arno", false); prefs.clear(); prefs.end();
  WiFi.mode(WIFI_STA); WiFi.disconnect(true, true);
  uint32_t ok = 0;
  while (ok < 15) { if (digitalRead(PIN_BOOT)) ok++; else ok = 0; delay(20); }
  Wire.end(); delay(50); Wire.begin(PIN_SDA, PIN_SCL); Wire.setClock(800000);
  d.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  d.clearDisplay(); d.setTextColor(1); d.setTextSize(2); d.setCursor(16, 14); d.print("ERASED!");
  d.setTextSize(1); d.setCursor(14, 40); d.print("Restarting to setup"); d.display();
  delay(1800); ESP.restart();
}

bool canOverlay() {
  if (mode == M_SETUP && !cfgDone) return false;
  if (mode == M_DINO && dStarted && !dDead) return false;
  if (mode == M_GAME && gmSt == 1) return false;
  if (mode == M_EGG || mode == M_TIMERDONE || mode == M_OTA) return false;
  return !isOverlay(mode);
}
void startOverlay(Mode m, uint32_t ms) {
  if (!isOverlay(mode)) prevMode = mode;
  applyBright(); dimmed = false;
  setMode(m); ovStart = millis(); ovUntil = millis() + ms;
}
void pushNotif(const String &app, const String &title, const String &text) {
  if (!cfgNotif) return;
  if (nqN >= 4) { for (int i = 1; i < 4; i++) nq[i - 1] = nq[i]; nqN = 3; }
  nq[nqN].app = app; nq[nqN].title = title; nq[nqN].text = text; nqN++;
}
void pushToast(uint8_t kind, const char *name) { if (tN >= 3) return; tKind[tN] = kind; strlcpy(tName[tN], name, 26); tN++; }

void enterMusic() {
  muState = 2; muTitle[0] = muArtist[0] = muApp[0] = 0; setMode(M_MUSIC); sendOut("C|MUSIC1");
}
void exitMusic() { sendOut("C|MUSIC0"); goFace(); }

const char *timeGreet() { struct tm t; if (!getTm(t)) return "Hello"; return t.tm_hour < 12 ? "Good morning" : t.tm_hour < 17 ? "Good afternoon" : "Good evening"; }
void sendMsgToPhone() {
  static uint8_t i = 0; char b[100];
  switch (i % 6) {
    case 0: snprintf(b, sizeof b, "%s, %s! - your Desk Buddy", timeGreet(), cfgUser.c_str()); break;
    case 1: snprintf(b, sizeof b, "Hi %s! Time for some water?", cfgUser.c_str()); break;
    case 2: snprintf(b, sizeof b, "Stretch a little, %s :)", cfgUser.c_str()); break;
    case 3: snprintf(b, sizeof b, "You are doing great, %s!", cfgUser.c_str()); break;
    case 4: snprintf(b, sizeof b, "Desk Buddy says hi!"); break;
    default: snprintf(b, sizeof b, "Take a short break, %s.", cfgUser.c_str()); break;
  }
  i++;
  if (bleConnected) { sendOut(String("M|") + b); pushNotif("Desk Buddy", "", "Message sent to your phone"); }
  /* no phone connected: nothing to send, stay silent */
}

// ---------------- pad actions ----------------
uint8_t coinState = 0, coinRes = 0; uint32_t coinAt = 0;
void enterCoin() { coinState = 0; coinAt = millis(); setMode(M_COIN); }
void coinFlip() { if (coinState == 1) return; coinRes = esp_random() & 1; coinState = 1; coinAt = millis(); }
void startCall(const char *nm) { strlcpy(callName, nm, sizeof callName); startOverlay(M_CALL, 60000); }
bool instantMode() { return mode == M_DINO || mode == M_TIMERDONE || mode == M_EGG || mode == M_OTA; }
void enterMenu() { eggMenu = false; dPaused = false; dStarted = false; dDead = false; dScoreF = 0; gHeld = false; gmSt = 0; pad1.taps = 0; setMode(M_MENU); }
void eggTap(int e, uint32_t now) {   // from the dino: 1 continue / 2 quit. From the games menu (#21): any tap goes back
  if (e == 1 && now - eggAt > 6500) dinoContinue(now); else if (e == 2) quitDino();
}
// ---------------- Tools: Pomodoro, Alarm, Stopwatch, Timer, Wi-Fi scan, Hi-Scores, Oracle, Flashlight ----------------
void alertScreen(const char *a, const char *b, uint32_t now) { strlcpy(alertA, a, sizeof alertA); strlcpy(alertB, b, sizeof alertB); applyBright(); dimmed = false; lastActivity = now; setMode(M_TIMERDONE); modeSince = now; swallow = true; fbBeep(300); }
uint32_t poTotal() { return poWork ? 1500000UL : ((poCycles % 4 == 0 && poCycles) ? 900000UL : 300000UL); }
uint32_t poLeft(uint32_t now) { return poRun ? (poEnd > now ? poEnd - now : 0) : poRemain; }
void poToggle(uint32_t now) { if (poRun) { poRemain = poLeft(now); poRun = false; } else { if (!poRemain) poRemain = poTotal(); poEnd = now + poRemain; poRun = true; } }
void poNext(uint32_t now, bool announce) {   // work -> break -> work ...
  if (poWork) { poCycles++; poWork = false; } else poWork = true;
  poRemain = poTotal(); poEnd = now + poRemain; poRun = true;
  if (announce) { if (poWork) alertScreen("Break", "Over!", now); else alertScreen("Focus", "Done!", now); }
}
void alSave() { prefs.begin("arno", false); prefs.putUChar("alh", alH); prefs.putUChar("alm", alM); prefs.putBool("alon", alOn); prefs.end(); }
void alAdjust(int dir) { if (alField == 0) alH = (alH + 24 + dir) % 24; else if (alField == 1) alM = (alM + 60 + dir) % 60; else if (alField == 2) alOn = !alOn; }
void wsStart() { if (!cfgWifiOn) return; WiFi.scanDelete(); WiFi.scanNetworks(true); wsSel = 0; }
void drawWscan(uint32_t now) {
  int n = cfgWifiOn ? WiFi.scanComplete() : -3; if (n == -2) { WiFi.scanNetworks(true); n = -1; } char h[24];
  snprintf(h, sizeof h, n > 0 ? "WIFI SCAN  %d found" : "WIFI SCAN", n > 0 ? n : 0); headerBar(h); d.setTextColor(1);
  if (n == -3) { d.setCursor(cx6("WiFi is OFF"), 24); d.print("WiFi is OFF"); d.setCursor(cx6("Settings > WiFi"), 36); d.print("Settings > WiFi"); }
  else if (n < 0) { d.setCursor(cx6("SCANNING..."), 22); d.print("SCANNING..."); d.drawRect(14, 36, 100, 7, 1); int x = (int)((now / 6) % 100); d.fillRect(14 + (x > 80 ? 80 : x), 38, 20, 3, 1); }
  else if (n == 0) { d.setCursor(cx6("No networks"), 28); d.print("No networks"); }
  else { if (wsSel >= n) wsSel = n - 1; int top = wsSel - 1; if (top > n - 4) top = n - 4; if (top < 0) top = 0;
    for (int r = 0; r < 4 && top + r < n; r++) { int i = top + r, y = 11 + r * 10; bool s = i == wsSel; if (s) d.fillRect(0, y - 1, 128, 10, 1); d.setTextColor(s ? 0 : 1);
      String nm = WiFi.SSID(i); if (!nm.length()) nm = "(hidden)"; d.setCursor(3, y + 1); d.print(nm.substring(0, 12)); if (WiFi.encryptionType(i) != WIFI_AUTH_OPEN) d.print('*');
      int rs = WiFi.RSSI(i), bars = rs > -55 ? 4 : rs > -67 ? 3 : rs > -78 ? 2 : 1; for (int b = 0; b < 4; b++) { int bh = 2 + b * 2; if (b < bars) d.fillRect(106 + b * 5, y + 8 - bh, 3, bh, s ? 0 : 1); else d.drawPixel(107 + b * 5, y + 7, s ? 0 : 1); }
      char rb[8]; snprintf(rb, sizeof rb, "%d", rs); d.setCursor(80, y + 1); d.print(rb); }
    d.setTextColor(1); }
  d.drawFastHLine(0, 54, 128, 1); d.setCursor(2, 56); d.print("\x18\x19 scroll  OK rescan");
}
void scoresBuild() {
  scN = 0; if (dHi > 0) { scName[scN] = "Dino"; snprintf(scBuf[scN], 10, "%lu", (unsigned long)dHi); scVal[scN] = scBuf[scN]; scN++; }
  for (int i = 0; i < NG && scN < 38; i++) if (i != 14 && i != 24 && gmHi[i] > 0) { scName[scN] = GAME_NAMES[i + 2]; snprintf(scBuf[scN], 10, "%lu", (unsigned long)gmHi[i]); scVal[scN] = scBuf[scN]; scN++; }
  scSel = 0;
}
void drawScores() {
  if (!scN) { headerBar("HI-SCORES"); d.setTextColor(1); d.setCursor(cx6("No scores yet"), 24); d.print("No scores yet"); d.setCursor(cx6("Play some games!"), 36); d.print("Play some games!"); return; }
  drawList("HI-SCORES", scName, scN, scSel, -1, scVal, "");
}
void orRollNow(uint32_t now) { orRoll = true; orAt = now; }
// ---- clock: NTP when online, own clock when offline, manual set, and the last time is remembered over power-off ----
int ckF = 0, ckV[5] = {2026, 1, 1, 12, 0};
void applyTz() { char tz[16]; int m = cfgTz; snprintf(tz, sizeof tz, "UTC%c%d:%02d", m >= 0 ? '-' : '+', abs(m) / 60, abs(m) % 60); setenv("TZ", tz, 1); tzset(); }
bool ntpOk() { return sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED; }
bool timeValid() { return time(nullptr) > 1700000000L; }
void clkStore() { if (!timeValid()) return; prefs.begin("arno", false); prefs.putUInt("ts", (uint32_t)time(nullptr)); prefs.end(); }
void clkRestore() {   // after a cold boot, start from the last saved time (an RTC module would be needed to count the hours it was off)
  applyTz(); if (esp_sleep_get_wakeup_cause() != ESP_SLEEP_WAKEUP_UNDEFINED || timeValid()) return;
  prefs.begin("arno", true); uint32_t ts = prefs.getUInt("ts", 0); prefs.end();
  if (ts > 1700000000UL) { struct timeval tv = {(time_t)ts, 0}; settimeofday(&tv, nullptr); }
}
int dim31(int y, int m) { static const uint8_t D[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; return (m == 2 && (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0))) ? 29 : D[(m - 1) % 12]; }
void clkOpen() { struct tm t; if (getLocalTime(&t, 0) && timeValid()) { ckV[0] = t.tm_year + 1900; ckV[1] = t.tm_mon + 1; ckV[2] = t.tm_mday; ckV[3] = t.tm_hour; ckV[4] = t.tm_min; } ckF = 0; setMode(M_SETCLK); }
void clkAdjust(int dir) {
  switch (ckF) { case 0: ckV[0] += dir; if (ckV[0] < 2024) ckV[0] = 2099; if (ckV[0] > 2099) ckV[0] = 2024; break;
    case 1: ckV[1] = (ckV[1] - 1 + dir + 12) % 12 + 1; break; case 2: ckV[2] = (ckV[2] - 1 + dir + 31) % 31 + 1; break;
    case 3: ckV[3] = (ckV[3] + dir + 24) % 24; break; default: ckV[4] = (ckV[4] + dir + 60) % 60; break; }
  int dm = dim31(ckV[0], ckV[1]); if (ckV[2] > dm) ckV[2] = dm;
}
void clkSave() { applyTz(); struct tm t = {}; t.tm_year = ckV[0] - 1900; t.tm_mon = ckV[1] - 1; t.tm_mday = ckV[2]; t.tm_hour = ckV[3]; t.tm_min = ckV[4]; t.tm_isdst = 0;
  struct timeval tv = {mktime(&t), 0}; settimeofday(&tv, nullptr); clkStore(); }
void enterTools() { setMode(M_TOOLS); }
void toolsSelect(uint32_t now) {
  switch (toolSel) {
    case 0: setMode(M_POMO); break;
    case 1: alField = 0; setMode(M_ALARM); break;
    case 2: swFromTools = true; setMode(M_STOPWATCH); break;
    case 3: setMode(M_COUNTDOWN); break;
    case 4: wsStart(); setMode(M_WSCAN); break;
    case 5: scoresBuild(); setMode(M_SCORES); break;
    case 6: orRollNow(now); setMode(M_ORACLE); break;
    case 7: clkOpen(); break;
    case 8: wsvSel = 0; setMode(M_WSAVED); break;
    case 9: npStage = 0; setMode(M_NUMPICK); break;
    case 10: rollDice(); setMode(M_DICE); break;
    default: d.ssd1306_command(SSD1306_SETCONTRAST); d.ssd1306_command(255); setMode(M_TORCH); break;
  }
}
void toolBack() { if (mode == M_ALARM) alSave(); if (mode == M_TORCH) applyBright(); if (mode == M_STOPWATCH && !swFromTools) goFace(); else if (mode == M_TOOLS) goFace(); else enterTools(); }
void cdPick(uint32_t now) { static const uint8_t P[5] = {1, 5, 10, 15, 30}; cdPreset = (cdPreset + 1) % 5; (void)now; (void)P; }
void cdStart(uint32_t now) { static const uint8_t P[5] = {1, 5, 10, 15, 30}; cdTotal = P[cdPreset % 5] * 60000UL; cdEnd = now + cdTotal; cdRun = true; }
// one entry point for button presses and touch taps inside the tool screens (act = UP or OK, dn = DOWN, ok = OK)
void toolInput(bool up, bool dn, bool ok, uint32_t now) {
  switch (mode) {
    case M_TOOLS: if (ok) toolsSelect(now); else toolSel = (toolSel + (dn ? 1 : TL_N - 1)) % TL_N; break;
    case M_POMO: if (up) poToggle(now); else if (ok) poNext(now, false); else toolBack(); break;
    case M_ALARM: if (up) alAdjust(1); else if (dn) alAdjust(-1); else if (ok) { if (alField == 3) { alSave(); enterTools(); } else alField++; } break;
    case M_STOPWATCH: if (up || ok) { if (swRun) { swAccum += millis() - swStart; swRun = false; } else { swStart = millis(); swRun = true; } } else if (!swRun && swMs() > 0) { swAccum = 0; } else toolBack(); break;
    case M_COUNTDOWN: if (cdRun) { if (dn) toolBack(); else cdRun = false; } else if (up) cdPick(now); else if (ok) cdStart(now); else toolBack(); break;
    case M_WSCAN: if (up) wsSel = wsSel > 0 ? wsSel - 1 : 0; else if (dn) wsSel++; else if (ok) wsStart(); break;
    case M_SCORES: if (ok) enterTools(); else if (scN) scSel = (scSel + (dn ? 1 : scN - 1)) % scN; break;
    case M_ORACLE: if (up || ok) orRollNow(now); else orMode ^= 1; break;
    case M_DICE: rollDice(); break;
    case M_NUMPICK:
      if (npStage == 0) { if (up && npN > 2) npN--; else if (dn && npN < 20) npN++; else if (ok) npSpin(); }
      else { if (ok) npSpin(); else npStage = 0; }   // up/dn while showing a result: go back and change the player count
      break;
    case M_WSAVED:
      if (ok) { if (wsvSel < 4) { if (wS[wsvSel].length()) { wifiPick = wsvSel; WiFi.disconnect(); } }
                else if (wsvSel == 4) { cfgRoam = !cfgRoam; prefs.begin("arno", false); prefs.putBool("roam", cfgRoam); prefs.end(); }
                else { wifiForce = true; WiFi.disconnect(); } }
      else if (up) wsvSel = (wsvSel + 5) % 6; else if (dn) wsvSel = (wsvSel + 1) % 6; break;
    case M_SETCLK: if (up) clkAdjust(1); else if (dn) clkAdjust(-1); else if (ok) { if (ckF == 4) { clkSave(); enterTools(); } else ckF++; } break;
    default: toolBack(); break;   // flashlight: any button
  }
}
void toolPad(int e, uint32_t now) {   // touch pad in the tools: 1 = act, 2 = next / ok, 3 or hold = back
  if (e == 1) toolInput(true, false, false, now);
  else if (e == 2) toolInput(false, true, mode == M_TOOLS || mode == M_ALARM || mode == M_POMO || mode == M_COUNTDOWN || mode == M_WSAVED || mode == M_SETCLK, now);
  else toolBack();
}
void menuSelect(uint32_t now) {
  int e = menuEnt(menuSel);   // the list is re-ordered for display, so always map the row to the real game
  if (e == 0) { dStarted = false; dDead = false; setMode(M_DINO); }
  else if (e == 1) enterCoin();
  else { gmEnter(e - 2); setMode(M_GAME); }
}
void saveGm() { if (!gmDirty) return; gmDirty = false; prefs.begin("arno", false); for (int i = 0; i < NG; i++) { char k[5]; snprintf(k, sizeof k, "g%d", i); prefs.putUInt(k, gmHi[i]); } prefs.end(); }
void gameTaps(int e, uint32_t now) {   // 1 = start/retry, 3 = back to menu
  if (e == 3) { saveGm(); enterMenu(); }
  else if (e == 1 && gmSt != 1) { if (gmSt == 0) gmBegin(now); else if (now - gmDeadAt > 500) gmBegin(now); }
}
void saveHi() { if (dScore() > dHi) { dHi = dScore(); prefs.begin("arno", false); prefs.putUInt("dhi", dHi); prefs.end(); } }
void quitDino() { saveHi(); enterMenu(); }   // quitting resets the score
void dinoContinue(uint32_t now) {   // continue after the 1702 screen = keep playing from the same score
  dPaused = false; dLast = now; dY = GROUND; dVy = 0; jumpReq = 0; for (int i = 0; i < 3; i++) obX[i] = 170 + i * 100; setMode(M_DINO);
}
// Dino: 2 taps start/retry, 1 tap jump, 3 taps quit
void dinoTaps(int e, uint32_t now) {
  bool playing = dStarted && !dDead;
  if (e == 3) quitDino();
  else if (e == 2 && !playing) dinoReset(now);
}
void instantPress(uint32_t now) {
  switch (mode) {
    case M_DINO: dinoPress(now); break;
    case M_TIMERDONE: goFace(); break;
    case M_EGG: break;
    default: break;
  }
}
bool findOn = false;
void findPhone(bool on) {
  if (on && !bleConnected) { pushNotif("Desk Buddy", "", "Phone not connected"); return; }
  findOn = on; sendOut(on ? "FIND|1" : "FIND|0"); pushNotif("Desk Buddy", "", on ? "Ringing your phone..." : "Stopped ringing");
}
void enterVideo();
void enterMain() { mainSel = 1; mainConf = false; setMode(M_MAIN); }
void shutdownNow() {
  clkStore();   // deep sleep: screen off, radios off, any button wakes it up again
  d.clearDisplay(); d.setTextColor(1); d.setTextSize(1); const char *m = "Shutting down..."; d.setCursor(cx6(m), 28); d.print(m); d.display(); delay(900);
  d.clearDisplay(); d.display(); d.ssd1306_command(SSD1306_DISPLAYOFF);
  if (btnTaskH) { vTaskDelete(btnTaskH); btnTaskH = nullptr; }   // nothing may touch the pins while we go to sleep
  if (bleOk) NimBLEDevice::getAdvertising()->stop();            // no full BLE deinit: it can crash and that looked like a reboot
  WiFi.disconnect(true); WiFi.mode(WIFI_OFF);
  const uint8_t pins[3] = {PIN_BTN_UP, PIN_BTN_DN, PIN_BTN_SEL};
  for (int i = 0; i < 3; i++) pinMode(pins[i], INPUT_PULLUP);
  uint32_t t0 = millis(); while ((digitalRead(PIN_BTN_UP) == LOW || digitalRead(PIN_BTN_DN) == LOW || digitalRead(PIN_BTN_SEL) == LOW) && millis() - t0 < 6000) delay(10);
  delay(400);   // let the contacts settle so release bounce can't wake it
  for (int i = 0; i < 3; i++) { gpio_pullup_en((gpio_num_t)pins[i]); gpio_pulldown_dis((gpio_num_t)pins[i]); gpio_hold_en((gpio_num_t)pins[i]); }
  gpio_deep_sleep_hold_en();
  esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
  esp_deep_sleep_enable_gpio_wakeup((1ULL << PIN_BTN_UP) | (1ULL << PIN_BTN_DN) | (1ULL << PIN_BTN_SEL), ESP_GPIO_WAKEUP_GPIO_LOW);
  esp_deep_sleep_start();
}
void mainSelect(uint32_t now) {
  (void)now;
  switch (mainSel) {
    case 0: mainConf = true; mainConfId = 4; break;   // Shutdown: asks first
    case 1: goFace(); break;
    case 2: setMode(M_WEATHER); needWeather(); break;
    case 3: setMode(M_TIME); break;
    case 4: enterMusic(); break;
    case 5: enterMenu(); break;
    case 6: enterCoin(); break;
    case 7: findPhone(!findOn); goFace(); break;
    case 8: sysPage = 0; setMode(M_SYS); break;
    case 9: setMode(M_SETUP); break;
    case 10: sysPage = 1; setMode(M_SYS); break;   // Storage
    case 11: toolSel = 0; enterTools(); break;
    case 13: mainConf = true; mainConfId = 5; break;   // Reboot: asks first
    default: setPage = 0; setSel = 0; setConfirm = 0; setMsg[0] = 0; setMode(M_SETTINGS); break;
  }
}
void restartNow() { d.clearDisplay(); d.setTextColor(1); d.setTextSize(1); const char *m = "Restarting..."; d.setCursor(cx6(m), 28); d.print(m); d.display(); delay(700); ESP.restart(); }
void doResetSettings() {   // boot animation, brightness, sleep, clock, units, WiFi + Bluetooth switches
  bool radio = !cfgWifiOn || !cfgBtOn;
  prefs.begin("arno", false); const char *K[] = {"boot2", "br", "slp", "f24", "tf", "wifi", "bt", "auto", "night", "fb", "flip", "notif"}; for (auto k : K) prefs.remove(k); prefs.end();
  bootAnim = 0; cfgBr = 2; cfgSl = 1; cfg24h = false; cfgUnitF = false; cfgWifiOn = cfgBtOn = true; cfgAuto = cfgNight = cfgFb = 0; cfgFlip = false; cfgNotif = true; d.setRotation(0); applyBright();
  if (radio) restartNow();
}
void doResetScores() {   // all game + dino scores, and the 1702 egg can be found again
  prefs.begin("arno", false); prefs.remove("dhi"); prefs.remove("egg");
  for (int i = 0; i < NG; i++) { char k[5]; snprintf(k, sizeof k, "g%d", i); prefs.remove(k); gmHi[i] = 0; }
  prefs.end(); dHi = 0; eggFound = false; gmDirty = false;
}
void doFactory() {   // everything except the firmware: WiFi, user details, settings, scores, custom face
  d.clearDisplay(); d.setTextColor(1); d.setCursor(cx6("Factory reset..."), 28); d.print("Factory reset..."); d.display();
  prefs.end(); WiFi.disconnect(true, true); delay(100);
  nvs_flash_deinit(); nvs_flash_erase(); delay(300); ESP.restart();
}
void setSave(const char *k, uint8_t v) { prefs.begin("arno", false); prefs.putUChar(k, v); prefs.end(); }
// ---------------- Privacy lock: a password is a sequence of button presses (UP, DOWN, OK, BACK, MENU, touch) ----------------
uint32_t lkH = 0; uint8_t lkN = 0, lkStrikes = 0, lkLen = 0, lkStage = 0; char lkBuf[10] = "", lkTmp[10] = "", lkMsg[24] = ""; uint32_t lkMsgAt = 0, lkWrongAt = 0, lkHoldT[6] = {0}; bool lkHeld[6] = {false};
uint32_t lkHashOf(const char *s) { uint32_t h = 2166136261u ^ (uint32_t)ESP.getEfuseMac(); for (; *s; s++) { h ^= (uint8_t)*s; h *= 16777619u; } return h; }
void lkLoad() { prefs.begin("arno", true); lkH = prefs.getUInt("lkh", 0); lkN = prefs.getUChar("lkn", 0); lkStrikes = prefs.getUChar("lks", 0); prefs.end(); lkOn = (lkN >= 4 && lkN <= 8 && lkH != 0); }
void lkSay(const char *m, uint32_t now) { strlcpy(lkMsg, m, sizeof lkMsg); lkMsgAt = now; }
void lkClear() { lkLen = 0; lkBuf[0] = 0; }
void lkEngage() { if (!lkOn) return; locked = true; lkClear(); lkMsg[0] = 0; setMode(M_LOCK); }
void lkAdd(char c, uint32_t now) {
  if (lkLen < 8) { lkBuf[lkLen++] = c; lkBuf[lkLen] = 0; fbBeep(15); }
  if (mode != M_LOCK || lkLen < lkN) return;   // enough presses on the lock screen -> check them
  if (lkHashOf(lkBuf) == lkH) { locked = false; lkStrikes = 0; setSave("lks", 0); lkClear(); swallow = true; lastActivity = now; setMode(M_UNLOCK); fbBeep(60); return; }
  lkStrikes++; setSave("lks", lkStrikes); lkClear(); lkWrongAt = now; fbBeep(300);   // the strike is stored BEFORE anything else, so switching off does not reset it
  if (lkStrikes >= 10) { doFactory(); return; }   // 10 wrong passwords: erase everything
  char b[24]; if (lkStrikes >= 7) snprintf(b, sizeof b, "Wrong! %d left", 10 - lkStrikes); else snprintf(b, sizeof b, "Wrong %d/10", lkStrikes); lkSay(b, now);
}
void lkSubmit(uint32_t now, bool fromButton) {   // a button (or the touch pad) was held to save; a button's own press also counted as a symbol, so drop it - touch never did
  if (fromButton && lkLen) lkBuf[--lkLen] = 0;
  if (lkStage == 0) {
    if (!lkLen) { setMode(M_SETTINGS); return; }   // held with nothing typed = cancel
    if (lkLen < 4) { lkSay("Use 4-8 presses", now); lkClear(); return; }
    strlcpy(lkTmp, lkBuf, sizeof lkTmp); lkClear(); lkStage = 1; lkMsg[0] = 0; return;
  }
  if (!strcmp(lkTmp, lkBuf)) { lkH = lkHashOf(lkBuf); lkN = lkLen; prefs.begin("arno", false); prefs.putUInt("lkh", lkH); prefs.putUChar("lkn", lkN); prefs.putUChar("lks", 0); prefs.end(); lkOn = true; lkStrikes = 0;
    strlcpy(setMsg, "Password saved", sizeof setMsg); setMsgAt = now; setMode(M_SETTINGS); }
  else { lkSay("No match - again", now); lkStage = 0; lkClear(); }
}
void lockLoop(uint32_t now, bool upP, bool dnP, bool selP, bool bkP, bool mnP, bool tap) {   // all inputs of the lock screens go here
  if (mode == M_UNLOCK) { if (now - modeSince > 1400) goFace(); return; }
  (void)tap;   // touch pad is never one of the password's own symbols - only buttons are - but it can still hold-to-save below
  if (upP) lkAdd('U', now); if (dnP) lkAdd('D', now); if (selP) lkAdd('S', now); if (bkP) lkAdd('B', now); if (mnP) lkAdd('M', now);
  if (mode == M_LOCKSET) { Btn *L[5] = {&bUp, &bDn, &bSel, &bBack, &bMenu};
    for (int i = 0; i < 5; i++) { if (L[i]->st) { if (!lkHoldT[i]) lkHoldT[i] = now; else if (!lkHeld[i] && now - lkHoldT[i] > 900) { lkHeld[i] = true; lkSubmit(now, true); } } else { lkHoldT[i] = 0; lkHeld[i] = false; } }
    if (pad1.st) { if (!lkHoldT[5]) lkHoldT[5] = now; else if (!lkHeld[5] && now - lkHoldT[5] > 900) { lkHeld[5] = true; lkSubmit(now, false); } } else { lkHoldT[5] = 0; lkHeld[5] = false; } }
}
void drawLockScr(uint32_t now) {   // locked: lock icon on top, time, date, weather, signature
  d.setTextColor(1); d.setTextSize(1); drawLockIcon(3, 0, 1, 0);
  for (int i = 0; i < lkLen && i < 8; i++) d.fillCircle(24 + i * 7, 4, 2, 1);
  struct tm t; if (getTm(t)) {
    int h = cfg24h ? t.tm_hour : (t.tm_hour % 12 == 0 ? 12 : t.tm_hour % 12); char b[8]; snprintf(b, sizeof b, cfg24h ? "%02d:%02d" : "%d:%02d", h, t.tm_min);
    d.setTextSize(3); d.setCursor(64 - (int)strlen(b) * 9, 11); d.print(b); d.setTextSize(1);
    char ds[24]; strftime(ds, sizeof ds, "%a, %d %b %Y", &t); d.setCursor(cx6(ds), 37); d.print(ds);
  } else { d.setTextSize(3); d.setCursor(19, 11); d.print("--:--"); d.setTextSize(1); }
  char w[32]; if (now - lkMsgAt < 1800 && lkMsg[0]) strlcpy(w, lkMsg, sizeof w);
  else if (wxValid) snprintf(w, sizeof w, "%d%c %s", (int)roundf(cfgUnitF ? wxTemp * 9 / 5 + 32 : wxTemp), cfgUnitF ? 'F' : 'C', wxDesc(wxCode)); else strlcpy(w, "Weather --", sizeof w);
  d.setCursor(cx6(w), 47); d.print(w);
  const char *by = "Created by Arnod"; d.setCursor(cx6(by), 56); d.print(by);
  if (now - lkWrongAt < 350) d.fillRect(0, 0, 128, 64, SSD1306_INVERSE);   // wrong password: quick flash
}
void settingsTap(int e, uint32_t now) {   // 1 = pick, 2 = next, 3 = back, 4 = previous. Confirm screen: 1 = YES, anything else = NO
  if (setConfirm) {
    int c = setConfirm; setConfirm = 0;
    if (e == 1) {
      if (c == 1) { doResetSettings(); strlcpy(setMsg, "Settings reset", sizeof setMsg); setMsgAt = now; }
      else if (c == 3) { doResetScores(); strlcpy(setMsg, "Scores reset", sizeof setMsg); setMsgAt = now; }
      else doFactory();
    }
    return;
  }
  int n = setPage == 0 ? ST_N : (setPage == 1 ? BOOT_N : (setPage == 3 ? 1 : 3));   // page 4 = Privacy Lock (3 rows)
  if (e == 2) { setSel = (setSel + 1) % n; return; }
  if (e == 4) { setSel = (setSel + n - 1) % n; return; }
  if (e == 3 || (setPage == 3 && e == 1)) { if (setPage) { setSel = (setPage == 1) ? 0 : (setPage == 2 ? 14 : (setPage == 4 ? 13 : 15)); setPage = 0; } else enterMain(); return; }
  if (e != 1) return;
  if (setPage == 0) {
    switch (setSel) {
      case 0: setPage = 1; setSel = bootAnim; break;
      case 1: cfgBr = (cfgBr + 1) % 4; setSave("br", cfgBr); applyBright(); break;
      case 2: cfgAuto = !cfgAuto; setSave("auto", cfgAuto); applyBright(); break;
      case 3: cfgNight = !cfgNight; setSave("night", cfgNight); applyBright(); strlcpy(setMsg, "Dim 19:00-06:00", sizeof setMsg); setMsgAt = now; break;
      case 4: cfgSl = (cfgSl + 1) % 5; setSave("slp", cfgSl); lastActivity = now; break;
      case 5: cfgFb = (cfgFb + 1) % 3; setSave("fb", cfgFb); fbBeep(120); strlcpy(setMsg, cfgFb == 0 ? "Feedback off" : cfgFb == 1 ? "Buzzer on GPIO21" : "Motor on GPIO21", sizeof setMsg); setMsgAt = now; break;
      case 6: cfg24h = !cfg24h; prefs.begin("arno", false); prefs.putBool("f24", cfg24h); prefs.end(); break;
      case 7: cfgUnitF = !cfgUnitF; prefs.begin("arno", false); prefs.putBool("tf", cfgUnitF); prefs.end(); break;
      case 8: menuStyle = !menuStyle; setSave("mstyle", menuStyle); strlcpy(setMsg, menuStyle ? "Grid menu" : "List menu", sizeof setMsg); setMsgAt = now; break;
      case 9: cfgFlip = !cfgFlip; prefs.begin("arno", false); prefs.putBool("flip", cfgFlip); prefs.end(); d.setRotation(cfgFlip ? 2 : 0); break;
      case 10: cfgNotif = !cfgNotif; prefs.begin("arno", false); prefs.putBool("notif", cfgNotif); prefs.end(); break;
      case 11: if (!cfgDone) { strlcpy(setMsg, "Finish setup first", sizeof setMsg); setMsgAt = now; break; }
               prefs.begin("arno", false); prefs.putBool("wifi", !cfgWifiOn); prefs.end(); restartNow(); break;
      case 12: prefs.begin("arno", false); prefs.putBool("bt", !cfgBtOn); prefs.end(); restartNow(); break;
      case 13: setPage = 4; setSel = 0; break;
      case 14: setPage = 2; setSel = 0; break;
      default: setPage = 3; setSel = 0; break;
    }
  }
  else if (setPage == 1) { bootAnim = setSel; setSave("boot2", bootAnim); snprintf(setMsg, sizeof setMsg, "Boot: %s", BOOT_TXT[setSel]); setMsgAt = now; }
  else if (setPage == 2) { static const uint8_t CF[3] = {1, 3, 2}; setConfirm = CF[setSel]; }
  else if (setPage == 4) {
    if (setSel == 0) { lkStage = 0; lkClear(); lkMsg[0] = 0; setMode(M_LOCKSET); }
    else if (setSel == 1) { if (!lkOn) strlcpy(setMsg, "No password set", sizeof setMsg); else { prefs.begin("arno", false); prefs.remove("lkh"); prefs.remove("lkn"); prefs.remove("lks"); prefs.end(); lkOn = false; lkStrikes = 0; strlcpy(setMsg, "Password removed", sizeof setMsg); } setMsgAt = now; }
    else { if (!lkOn) { strlcpy(setMsg, "Set a password first", sizeof setMsg); setMsgAt = now; } else lkEngage(); }
  }
}
void faceStep(int dir) {   // +1 next / -1 previous face inside the current mode
  goFace();
  faceIdx = (faceIdx + dir + ARNO_FACES) % ARNO_FACES;
  faceSince = millis();
}
void padRight(int e) {   // the single pad: taps 1..7, 100 = hold 1 s, 101 = hold 5 s
  switch (e) {
    case 1: faceStep(1); break;
    case 2: setMode(mode == M_WEATHER ? M_FORECAST : M_WEATHER); needWeather(); break;
    case 3: setMode(M_TIME); break;
    case 4: enterMain(); break;   // 4 taps = the main menu
    case 5: enterMusic(); break;
    case 6: enterCoin(); break;
    case 7: enterMain(); break;   // 7 taps = the main menu (find my phone is in it)
    case 102: enterMenu(); break;
    case 100: sysPage = 0; setMode(M_SYS); break;
    case 101: setMode(M_SETUP); break;
    default: break;
  }
}
void padEvent(int e, uint32_t now) {
  if (mode == M_SETUP && cfgDone && e > 0) { goFace(); return; }
  if (mode == M_COIN) { if (e == 1) coinFlip(); else if (e == 3) enterMenu(); return; }
  if (mode == M_MAIN && mainConf) { mainConf = false; if (e == 1) { if (mainConfId == 5) restartNow(); else shutdownNow(); } return; }
  if (mode == M_MAIN) { if (e == 1) mainSelect(now); else if (e == 2) mainSel = (mainSel + 1) % MM_N; else if (e == 3) goFace(); return; }
  if (mode == M_SETTINGS) { if (e > 0 && e < 100) settingsTap(e, now); return; }
  if (mode >= M_TOOLS && mode <= M_TORCH && e > 0) { if (e >= 100) toolBack(); else toolPad(e, now); return; }
  if ((mode == M_STOPWATCH || mode == M_COUNTDOWN) && e > 0 && e < 100) { toolPad(e, now); return; }
  if (mode == M_SYS) { enterMain(); return; }
  if (mode == M_MENU) { if (e == 1) menuSelect(now); else if (e == 2) menuSel = (menuSel + 1) % MENU_N; else if (e == 3) goFace(); return; }
  if (mode == M_GAME) { gameTaps(e, now); return; }
  if (mode == M_MUSIC) { if (e == 1) exitMusic(); else if (e == 2) { sendOut("C|PP"); muState = (muState == 1) ? 0 : 1; } return; }
  if (mode == M_OTA) { if (e == 3) { delay(100); ESP.restart(); } return; }
  if (mode == M_DINO) { if (e == 1) dinoPress(now); else if (e == 2 || e == 3) dinoTaps(e, now); return; }
  if (mode == M_EGG) { eggTap(e, now); return; }
  if (instantMode()) { if (e > 0 && e < 100) instantPress(now); return; }
  padRight(e);
}

// ---------------- commands (Bluetooth from the phone, USB serial from the desktop app) ----------------
String part(const String &s, int n) {   // n-th '|' separated field
  int st = 0; for (int i = 0; i < n; i++) { int p = s.indexOf('|', st); if (p < 0) return ""; st = p + 1; }
  int e = s.indexOf('|', st); return e < 0 ? s.substring(st) : s.substring(st, e);
}
String restOf(const String &s, int n) {   // everything after the n-th '|'
  int st = 0; for (int i = 0; i < n; i++) { int p = s.indexOf('|', st); if (p < 0) return ""; st = p + 1; }
  return s.substring(st);
}

void askBuddy(String q) {
  q.trim(); if (!q.length()) return;
  String l = q; l.toLowerCase();
  if (l.startsWith("show ") || l.startsWith("open ") || l.startsWith("go to ") || l.startsWith("switch to ") || l == "weather" || l == "time") {
    const char *c = nullptr;
    if (l.indexOf("forecast") >= 0 || l.indexOf("3 day") >= 0 || l.indexOf("3-day") >= 0) c = "MFORECAST";
    else if (l.indexOf("weather") >= 0) c = "MWEATHER";
    else if (l.indexOf("time") >= 0 || l.indexOf("clock") >= 0) c = "MTIME";
    else if (l.indexOf("dino") >= 0 || l.indexOf("game") >= 0 || l.indexOf("flappy") >= 0) c = "MDINO";
    else if (l.indexOf("sleep") >= 0) c = "MSLEEP";
    else if (l.indexOf("info") >= 0) c = "MINFO";
    else if (l.indexOf("coin") >= 0 || l.indexOf("flip") >= 0) c = "MCOIN";
    else if (l.indexOf("music") >= 0) c = "MMUSIC";
    else if (l.indexOf("stopwatch") >= 0) c = "MSW";
    else if (l.indexOf("timer") >= 0 || l.indexOf("countdown") >= 0) c = "MCD";
    else if (l.indexOf("manual") >= 0) c = "MMAN1";
    if (c) { strlcpy(gA, "Done!", sizeof gA); strlcpy(gQ, q.c_str(), sizeof gQ); aiState = 2; handleCmd(String(c)); return; }
  }
  if (l.indexOf("find my phone") >= 0 || l.indexOf("ring my phone") >= 0 || l.indexOf("where is my phone") >= 0 || l.indexOf("where's my phone") >= 0) {
    strlcpy(gQ, q.c_str(), sizeof gQ); findPhone(true); strlcpy(gA, bleConnected ? "Ringing your phone now!" : "Connect the Arno Link app first.", sizeof gA); aiState = 2; aiDone = true; return;
  }
  if (l.startsWith("open ") || l.startsWith("launch ")) {   // "open youtube" -> the phone opens the app (needs Arno Link)
    String nm = q.substring(q.indexOf(' ') + 1); nm.trim(); nm.replace("|", " ");
    strlcpy(gQ, q.c_str(), sizeof gQ);
    if (nm.length() && bleConnected) { sendOut("OPEN|" + nm); snprintf(gA, sizeof gA, "Opening %s on your phone...", nm.substring(0, 24).c_str()); }
    else strlcpy(gA, "I can open apps only when the Arno Link app is connected.", sizeof gA);
    aiState = 2; aiDone = true; return;
  }
  strlcpy(gQ, q.c_str(), sizeof gQ); strlcpy(gUserQ, cfgUser.c_str(), sizeof gUserQ);
  strlcpy(gKeyC, cfgKey.c_str(), sizeof gKeyC); strlcpy(gModC, cfgModel.c_str(), sizeof gModC);
  gA[0] = 0;
  if (!wifiUp() || !cfgKey.length()) { strlcpy(gA, !cfgKey.length() ? "I need a Gemini key. Add it on the web page." : "I need WiFi to think. Connect me to a network.", sizeof gA); aiState = 2; aiDone = true; }
  else { aiState = 1; netReq |= 8; }
  if (mode == M_SLEEP) { setMode(M_FACE); }
  if (canOverlay() || mode == M_CHAT) startOverlay(M_CHAT, 45000);
}

void handleCmd(String s) {
  if (locked) return;   // privacy lock: the phone and the web page can not change anything while it is locked
  s.trim(); if (!s.length()) return;
  uint32_t now = millis();
  if (s == "PING") { sendOut(String("PONG|") + FW_NAME); return; }
  if (s == "I?") { sendInfo(); return; }
  if (s == "EV?") { sendEvents(); return; }
  if (s == "OTA") { startOta(); return; }
  if (s == "OTA|0") { showMsg("Restarting..."); delay(300); ESP.restart(); return; }
  if (s.startsWith("WL|")) {   // weather place: WL|lat|lon|name   (WL| or WL|auto = automatic from the internet address)
    String la = part(s, 1), lo = part(s, 2);
    if (!la.length() || la == "auto") clearPlace(); else { String nm = restOf(s, 3); nm.trim(); if (!nm.length()) nm = "My location"; setPlace(la.toFloat(), lo.toFloat(), nm.substring(0, 22).c_str(), true); }
    needWeather(); sendOut(String("I|place|") + (wxCity[0] ? wxCity : "auto")); return;
  }
  if (s.startsWith("WC|")) {   // weather place by city name (the Desk Buddy looks it up, needs home WiFi)
    if (!wifiUp()) { pushNotif("Weather", "", "City search needs home WiFi"); return; }
    strlcpy(geoQ, restOf(s, 1).c_str(), sizeof geoQ); netReq |= 16; return;
  }
  if (s == "RB") { showMsg("Restarting..."); delay(300); ESP.restart(); return; }
  if (s == "ERASE") { showMsg("Erasing..."); factoryReset(); return; }
  // ---- configuration (same things as the setup web page)
  if (s.startsWith("SU|")) { cfgUser = restOf(s, 1).substring(0, 16); if (!cfgUser.length()) cfgUser = "Arnod"; putS("user", cfgUser); markDone(); sendOut("I|user|" + cfgUser); return; }
  if (s.startsWith("SD|")) { cfgDev = restOf(s, 1).substring(0, 16); if (!cfgDev.length()) cfgDev = "Node"; putS("dev", cfgDev); markDone(); sendOut("I|dev|" + cfgDev); return; }
  if (s.startsWith("TZ|")) { cfgTz = restOf(s, 1).toInt(); prefs.begin("arno", false); prefs.putInt("tz", cfgTz); prefs.end(); configTime((long)cfgTz * 60, 0, "pool.ntp.org", "time.google.com"); applyTz(); return; }
  if (s.startsWith("WS|")) {
    int k = part(s, 1).toInt(); if (k < 0 || k >= NSLOT) return;
    { String npw = restOf(s, 3); wS[k] = part(s, 2); wS[k].trim(); if (npw != "\x01") wP[k] = npw; } putSlots(); markDone(); wifiForce = true; wifiIdx = k - 1 + NSLOT;
    if (wifiUp() && WiFi.SSID() != wS[k]) { /* keep current connection; new network is used when needed */ }
    sendOut("I|w" + String(k) + "|" + (wS[k].length() ? wS[k] : String("-"))); return;
  }
  if (s.startsWith("WD|")) {
    int k = part(s, 1).toInt(); if (k < 0 || k >= NSLOT) return;
    bool cur = wifiUp() && WiFi.SSID() == wS[k]; wS[k] = ""; wP[k] = ""; putSlots();
    if (cur) { WiFi.disconnect(); wifiForce = true; }
    sendOut("I|w" + String(k) + "|-"); return;
  }
  if (s.startsWith("GK|")) { cfgKey = restOf(s, 1); cfgKey.trim(); putS("gkey", cfgKey); sendOut(String("I|gk|") + (cfgKey.length() ? "set" : "not set")); return; }
  if (s.startsWith("GM|")) { cfgModel = restOf(s, 1); cfgModel.trim(); if (!cfgModel.length()) cfgModel = "gemini-2.5-flash"; putS("gmod", cfgModel); sendOut("I|gm|" + cfgModel); return; }
  if (s == "EV|CLR") { evs = ""; putS("evs", evs); return; }
  if (s.startsWith("EV|ADD|")) {
    String dt = part(s, 2), ti = restOf(s, 3); ti.replace("\n", " "); ti.replace("|", " ");
    if (dt.length() == 5 && evs.length() < 560) { evs += dt + "|" + ti.substring(0, 30) + "\n"; putS("evs", evs); evDone = false; }
    return;
  }
  // ---- phone info
  if (s.startsWith("PN|")) { String nm = restOf(s, 1); nm.trim(); if (!nm.length()) nm = "Phone"; pushToast(curSrc == 1 ? 2 : 1, nm.c_str()); btToastPending = false; return; }
  if (s.startsWith("MU|")) {   // now playing: MU|state|app|title|artist
    muState = part(s, 1).toInt(); strlcpy(muApp, part(s, 2).c_str(), sizeof muApp); strlcpy(muTitle, part(s, 3).c_str(), sizeof muTitle); strlcpy(muArtist, restOf(s, 4).c_str(), sizeof muArtist); return;
  }
  // ---- wake on any other command
  bool passive = s.startsWith("N|") || s.startsWith("T|") || s.startsWith("A|") || s == "PING" || s == "I?" || s == "EV?";
  if (!passive) { lastActivity = now; if (dimmed) { applyBright(); dimmed = false; } if (mode == M_SLEEP) { setMode(M_FACE); faceSince = now; } }
  if (s.startsWith("PAD|")) {   // virtual touch pads in the app: PAD|L|1..5, PAD|L|H (hold), PAD|R|1..4, PAD|R|H (1 s), PAD|R|L (5 s)
    String e = part(s, 2); int ev = (e == "H") ? 100 : (e == "L") ? 101 : (e == "F") ? 102 : e.toInt();
    padEvent(ev, now); return;
  }
  if (s == "MFIND") { findPhone(!findOn); return; }
  if (s.startsWith("CALL|")) {   // CALL|1|name = ringing, CALL|0 = ended
    if (part(s, 1) == "1") { String nm = restOf(s, 2); nm.trim(); if (!nm.length()) nm = "Unknown"; startCall(nm.substring(0, 38).c_str()); }
    else if (mode == M_CALL) ovUntil = millis();
    return;
  }
  if (s.startsWith("CF|")) {   // custom face from the app: CF|chunk(0-7)|64 hex chars (4 rows of 64 px)
    int ci = part(s, 1).toInt(); String h = part(s, 2);
    if (ci >= 0 && ci < 8 && h.length() >= 64) {
      for (int j = 0; j < 32; j++) { char a1 = h[j * 2], a2 = h[j * 2 + 1]; cface[ci * 32 + j] = (uint8_t)((((a1 <= '9') ? a1 - '0' : (a1 | 32) - 'a' + 10) << 4) | ((a2 <= '9') ? a2 - '0' : (a2 | 32) - 'a' + 10)); }
      if (ci == 7) { cfaceSet = true; prefs.begin("arno", false); prefs.putBytes("cface", cface, sizeof cface); prefs.end(); faceIdx = ARNO_FACES - 1; goFace(); }
    }
    return;
  }
  if (s.length() > 1 && s[0] == 'F' && isDigit(s[1])) { int n = s.substring(1).toInt(); if (n < 0) n = 0; if (n >= ARNO_FACES) n = ARNO_FACES - 1; faceIdx = n; goFace(); return; }
  if (s == "SW1") { if (!swRun) { swStart = millis(); swRun = true; } setMode(M_STOPWATCH); return; }
  if (s == "SW0") { if (swRun) { swAccum += millis() - swStart; swRun = false; } setMode(M_STOPWATCH); return; }
  if (s == "SWR") { swRun = false; swAccum = 0; setMode(M_STOPWATCH); return; }
  if (s.startsWith("CD")) {
    long sec = s.substring(2).toInt();
    if (sec > 0) { cdTotal = (uint32_t)sec * 1000UL; cdEnd = millis() + cdTotal; cdRun = true; } else cdRun = false;
    setMode(M_COUNTDOWN); return;
  }
  if (s[0] == 'M' && s.length() > 1 && s[1] != '|') {
    String m = s.substring(1);
    if (m == "TIME") setMode(M_TIME);
    else if (m == "WEATHER") { setMode(M_WEATHER); needWeather(); }
    else if (m == "FORECAST") { setMode(M_FORECAST); needWeather(); }
    else if (m == "CLOCK") setMode(M_TIME);
    else if (m == "INFO") { sysPage = 0; setMode(M_SYS); }
    else if (m == "SLEEP") sleepNow(0);
    else if (m == "SLEEPY") sleepNow(0);
    else if (m == "DINO") { dStarted = false; dDead = false; setMode(M_DINO); }
    else if (m == "MAN1" || m == "MAN2" || m == "MAIN") enterMain();
   
    else if (m == "SW") setMode(M_STOPWATCH);
    else if (m == "CD") setMode(M_COUNTDOWN);
    else if (m == "MUSIC") enterMusic();
    else if (m == "COIN") enterCoin();
    else if (m == "MENU") enterMenu();
    return;
  }
  if (s.startsWith("Q|")) { askBuddy(restOf(s, 1)); return; }
  if (s == "DONE") { markDone(); setupActive = false; if (mode == M_SETUP) goFace(); return; }
  if (s.startsWith("T|")) { pushNotif("Message", "", s.substring(2)); return; }
  if (s.startsWith("A|")) { pushNotif("Buddy AI", part(s, 1).substring(0, 40), restOf(s, 2)); return; }   // AI answer: A|question|answer
  if (s.startsWith("N|")) {
    String r = s.substring(2); int p1 = r.indexOf('|'); int p2 = (p1 >= 0) ? r.indexOf('|', p1 + 1) : -1;
    if (p1 < 0) pushNotif("Phone", "", r);
    else if (p2 < 0) pushNotif(r.substring(0, p1), "", r.substring(p1 + 1));
    else pushNotif(r.substring(0, p1), r.substring(p1 + 1, p2), r.substring(p2 + 1));
    return;
  }
  pushNotif("Phone", "", s);
}

void pollSerial() {
  static char ln[QL]; static uint16_t n = 0;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (n) { ln[n] = 0; n = 0; serialActive = true; serialLast = millis(); curSrc = 1; handleCmd(String(ln)); curSrc = 0; }
    } else if (n < QL - 1) ln[n++] = c;
  }
  if (serialActive && millis() - serialLast > 9000) serialActive = false;
}

// ---------------- arduino ----------------
void setup() {
  pinMode(PIN_T1, INPUT_PULLDOWN);   // pulled low: a loose/noisy pad can not float high
  Serial.begin(115200);
  LittleFS.begin(true);   // true = format if the filesystem isn't there yet (first boot on fresh flash); holds the app-uploaded boot GIF
  Wire.begin(PIN_SDA, PIN_SCL); Wire.setClock(800000); Wire.setTimeOut(20);   // faster I2C = the ~1KB screen push per frame costs half as long = smoother games
  pinMode(PIN_BTN_UP, INPUT_PULLUP); pinMode(PIN_BTN_DN, INPUT_PULLUP); pinMode(PIN_BTN_SEL, INPUT_PULLUP); pinMode(PIN_BTN_BACK, INPUT_PULLUP); pinMode(PIN_BTN_MENU, INPUT_PULLUP);
  xTaskCreate(btnTask, "btn", 2048, nullptr, 3, &btnTaskH);
  d.begin(SSD1306_SWITCHCAPVCC, 0x3C); d.setTextWrap(false);
  loadCfg(); clkRestore(); d.setRotation(cfgFlip ? 2 : 0); ledcSetup(0, 2000, 8); ledcAttachPin(PIN_BUZ, 0); ledcWrite(0, 0); applyBright(); loadPlace(); lastActivity = millis(); bootLast = millis(); bootT0 = bootLast; bgHdrOk = bgLoadHdr();

  // boot: animated helmet + "ARNO OS V2.0 Booting" + smooth % bar. Touch pads are not read here.
  bootTaskStart();
  bootTo(22, 1400);
  prefs.begin("arno", false);   // Bluetooth start-up guard: if it ever crashed the chip, BLE is skipped next time
  uint8_t bleTry = prefs.getUChar("bletry", 0);
  bleCrashed = bleTry >= 4;   // 4 starts in a row never finished -> skip Bluetooth (hold BOOT 7 s to reset)
  if (!bleCrashed && cfgBtOn) { prefs.putUChar("bletry", bleTry + 1); prefs.end(); bleInit(); bleOk = true; prefs.begin("arno", false); prefs.putUChar("bletry", 0); }
  else prefs.putUChar("bletry", 0);   // try again on the next power-up
  prefs.end();
  bootTo(38, 800);
  if (cfgWifiOn || !cfgDone) { WiFi.setAutoReconnect(true);
    startAP(); WiFi.setHostname(cfgDev.c_str());
    if (!cfgDone) bootTo(90, 900); else bootConnect(); } else bootTo(90, 700);
  xTaskCreate(netTask, "net", 20480, nullptr, 1, nullptr);
  if (cfgWifiOn || !cfgDone) WiFi.setTxPower(WIFI_POWER_13dBm);   // more range once the start-up current peaks are over (8.5 dBm during start-up avoids brown-outs)
  bootTo(100, 2500); bootHold(250); bootTaskStop();
  bUp.ev = bDn.ev = bSel.ev = bBack.ev = bMenu.ev = false;

  pad1.armed = false; pad1.st = pad1.raw = false; pad1.taps = 0;
  swallow = true;   // ignore anything touched during boot
  lastWifiTry = millis(); lastActivity = millis(); faceSince = millis(); wasConn = false;
  setupActive = !cfgDone; setMode(cfgDone ? M_FACE : M_SETUP);   // first power-on only: show Setup once; after that, only Menu > Web Setup opens it
  lkLoad(); if (cfgDone) lkEngage();   // lock never engages during the first-run Setup itself
  if (bleCrashed) pushNotif("Notice", "Bluetooth is OFF", "It failed to start. Power the Desk Buddy off and on to retry.");
}

// ---------------- video mirror (phone screen -> UDP 4210 -> OLED) ----------------
WiFiUDP vudp; bool vidOn = false; uint32_t vidAt = 0, vidDraw = 0;
void enterVideo() { vudp.begin(4210); vidOn = true; vidAt = 0; vidDraw = 0; setMode(M_VIDEO); }
void exitVideo() { if (vidOn) { vudp.stop(); vidOn = false; } goFace(); }
void videoTick(uint32_t now) {   // 1 packet = 1 frame = 1024 bytes in drawBitmap format; newest frame wins
  bool got = false; int n;
  while ((n = vudp.parsePacket()) > 0) {
    if (n == 1024) { vudp.read(d.getBuffer(), 1024); got = true; } else { uint8_t tmp[64]; while (vudp.available()) vudp.read(tmp, sizeof tmp); }
  }
  if (got) { vidAt = now; d.display(); return; }
  if (now - vidAt > 1500 && now - vidDraw > 400) {
    vidDraw = now; d.clearDisplay(); headerBar("VIDEO MIRROR"); d.setTextColor(1);
    d.setCursor(0, 14); d.print("Open Arno Link app"); d.setCursor(0, 24); d.print("> Mirror to Buddy");
    d.setCursor(0, 36); d.print("Then play YouTube"); d.setCursor(0, 46); d.print(ipStr()); d.setCursor(0, 56); d.print("Any button = exit"); d.display();
  }
}
void goBack(uint32_t now) {   // BACK button / UP+DOWN / hold SELECT
  switch (mode) {
    case M_SETTINGS: settingsTap(3, now); break;
    case M_MAIN: if (mainConf) mainConf = false; else goFace(); break;
    case M_MENU: case M_SYS: case M_SETUP: goFace(); break;
    case M_VIDEO: exitVideo(); break;
    case M_COIN: enterMenu(); break;
    case M_MUSIC: exitMusic(); break;
    case M_GAME: if (gmSt == 1) gmPause(now); else { saveGm(); enterMenu(); } break;
    case M_DINO: if (dStarted && !dDead && !dPaused) dPaused = true; else quitDino(); break;
    case M_TOOLS: case M_POMO: case M_ALARM: case M_WSCAN: case M_SCORES: case M_ORACLE: case M_SETCLK: case M_WSAVED: case M_DICE: case M_NUMPICK: case M_TORCH: case M_STOPWATCH: case M_COUNTDOWN: toolBack(); break;
    case M_FACE: break;
    default: goFace(); break;
  }
}
void handleButtons(uint32_t now, bool upP, bool dnP, bool selP) {   // UP / DOWN / SELECT: every press acts at once (no tap window, no hold)
  if (!upP && !dnP && !selP) return;
  lastActivity = now; if (dimmed) { applyBright(); dimmed = false; }
  fbBeep(cfgFb == 1 ? 25 : 45);
  if (!cfgDone) return;
  if (mode == M_SLEEP) { wakeUp(); return; }
  if (isOverlay(mode)) { ovUntil = now; return; }
  if (mode == M_MAIN && mainConf) { mainConf = false; if (selP || upP) { if (mainConfId == 5) restartNow(); else shutdownNow(); } return; }
  bool act = upP || selP;   // "yes / jump / start"
  switch (mode) {
    case M_FACE: if (selP) enterMain(); else faceStep(dnP ? 1 : -1); break;
    case M_MENU: if (selP) menuSelect(now); else menuSel = (menuSel + (dnP ? 1 : MENU_N - 1)) % MENU_N; break;
    case M_MAIN: if (selP) mainSelect(now); else mainSel = (mainSel + (dnP ? 1 : MM_N - 1)) % MM_N; break;
    case M_SETTINGS: if (selP) settingsTap(1, now); else if (setConfirm) settingsTap(upP ? 1 : 3, now); else settingsTap(upP ? 4 : 2, now); break;
    case M_VIDEO: exitVideo(); break;
    case M_TOOLS: case M_POMO: case M_ALARM: case M_WSCAN: case M_SCORES: case M_ORACLE: case M_SETCLK: case M_WSAVED: case M_DICE: case M_NUMPICK: case M_TORCH: case M_STOPWATCH: case M_COUNTDOWN: toolInput(upP, dnP, selP, now); break;
    case M_SYS: if (selP || sysPage == 1) enterMain(); else sysPage = sysPage ? 0 : 2; break;   // OK = leave, UP/DOWN = System Info <-> Device page
    case M_COIN: if (act) coinFlip(); else enterMenu(); break;
    case M_MUSIC: if (dnP) exitMusic(); else { sendOut("C|PP"); muState = (muState == 1) ? 0 : 1; } break;   // UP / OK = play-pause, DOWN = leave
    case M_GAME:
      if (gmSt == 3) { if (act) gmResume(now); else { saveGm(); enterMenu(); } }
      else if (gmSt == 1) { if (dnP && gmId < 23) gmPause(now); }          // UP / OK = the game's tap (handled in loop); button games read the keys themselves
      else gameTaps(act ? 1 : 3, now);                                      // intro / game over: UP or OK = start-retry, DOWN = menu
      break;
    case M_DINO:
      if (dPaused) { if (act) { dPaused = false; dLast = now; } else quitDino(); }
      else if (dStarted && !dDead) { if (act) dinoPress(now); else dPaused = true; }
      else { if (act) dinoReset(now); else quitDino(); }
      break;
    case M_EGG: eggTap(act ? 1 : 2, now); break;
    case M_TIMERDONE: goFace(); break;
    case M_OTA: break;
    case M_WEATHER: case M_FORECAST: if (upP) padRight(2); else if (selP) enterMain(); else goFace(); break;
    default: if (selP) enterMain(); else goFace(); break;
  }
}
void loop() {
  uint32_t now = millis();

  setupActive = !cfgDone;
  dns.processNextRequest();
  server.handleClient();
  wifiTick(now); pollSerial();

  // Bluetooth housekeeping: keep advertising so the phone can reconnect any number of times
  static uint32_t advChk = 0;
  if (bleOk && !bleConnected && (advWanted || now - advChk > 2000)) { advChk = now; advWanted = false; bleStartAdv(); }
  if (bleConnected && greetPending && now > greetAt) { greetPending = false; sendOut("G|Hello, " + cfgUser + "! Your Desk Buddy is connected."); }
  if (bleConnected && btToastPending && now - btConnAt > 3200) { btToastPending = false; pushToast(1, "Phone"); }   // app did not send its name

  // commands from the app
  char cmd[QL]; while (qPopC(cmd)) handleCmd(String(cmd));
  now = millis();   // commands set lastActivity/modeSince with a newer millis(): without this 'now - lastActivity' wraps and the sleep screen fires

  // today's event greeting (online only, once per boot)
  struct tm tn;
  if (!evDone && wifiUp() && !setupActive && now > 12000 && getTm(tn)) {
    evDone = true; char key[8]; snprintf(key, sizeof key, "%02d-%02d", tn.tm_mon + 1, tn.tm_mday);
    int p = 0; while (p < (int)evs.length()) {
      int e = evs.indexOf('\n', p); if (e < 0) e = evs.length(); String ln = evs.substring(p, e); p = e + 1;
      if (ln.startsWith(key)) { strlcpy(gTitle, ln.substring(6).c_str(), sizeof gTitle); strlcpy(gUser, cfgUser.c_str(), sizeof gUser); strlcpy(gKeyC, cfgKey.c_str(), sizeof gKeyC); strlcpy(gModC, cfgModel.c_str(), sizeof gModC); gReady = false; netReq |= 4; break; }
    }
  }
  if (gReady) { gReady = false; strlcpy(evMsg, gMsg, sizeof evMsg); strlcpy(evTitle, gTitle, sizeof evTitle); sendOut(String("G|") + evMsg); if (canOverlay() || mode == M_SLEEP) startOverlay(M_EVENT, 14000); }

  if (coinState == 1 && now - coinAt > 1500) coinState = 2;
  if (npStage == 1 && now - npSpinAt > NP_DUR) npStage = 2;
  if (aiDone) {
    aiDone = false; { String oneL = gA; oneL.replace("\n", " "); oneL.replace("\r", " "); sendOut("AI|" + oneL); } int pages = (strlen(gA) + 62) / 63; if (pages < 1) pages = 1;
    if (mode == M_CHAT) ovUntil = now + 3000 + pages * 3500UL;
  }
  // background weather refresh
  if (wifiUp() && mode != M_SLEEP && !setupActive && (!wxValid || now - wxAt > 1800000UL) && now - wxTry > 60000UL && !netReq) netReq |= 2;

  if (!bleConnected && mode == M_CALL) ovUntil = now;
  // overlays: toast / notification / event
  if (isOverlay(mode) && now > ovUntil) {
    if (prevMode == M_SLEEP) sleepNow(sleepKind); else { setMode(prevMode); if (mode == M_DINO) dLast = now; }
  }
  if ((canOverlay() || mode == M_SLEEP) && !isOverlay(mode)) {
    if (tN > 0) { curKind = tKind[0]; strlcpy(curName, tName[0], sizeof curName); for (int i = 1; i < tN; i++) { tKind[i - 1] = tKind[i]; strcpy(tName[i - 1], tName[i]); } tN--; startOverlay(M_TOAST, 4200); }
    else if (nqN > 0) { cur = nq[0]; for (int i = 1; i < nqN; i++) nq[i - 1] = nq[i]; nqN--; int pages = (cur.text.length() + 104) / 105; if (pages < 1) pages = 1; startOverlay(M_NOTIF, 3000 + pages * 3500UL); }
  }

  // tool timers: pomodoro phase end, alarm, oracle roll, feedback off, brightness follows the clock
  if (fbOff && now > fbOff) { ledcWrite(0, 0); fbOff = 0; }
  if (poRun && now >= poEnd) poNext(now, true);
  if (mode == M_TIMERDONE && cfgFb && now - lastAlertBeep > 900) { lastAlertBeep = now; fbBeep(250); }
  if (mode == M_TIMERDONE && alertA[0] == 'A' && now - modeSince > 90000) goFace();
  { static uint32_t chk = 0; if (now - chk > 1000) { chk = now; struct tm tq;
      if (alOn && getLocalTime(&tq, 0) && tq.tm_hour == alH && tq.tm_min == alM && alDay != tq.tm_yday) { alDay = tq.tm_yday; alertScreen("Alarm", "Wake up!", now); }
      static uint32_t cks = 0; if (now - cks > 1800000UL) { cks = now; clkStore(); }
      static uint32_t bchk = 0; if ((cfgAuto || cfgNight) && now - bchk > 30000) { bchk = now; if (mode != M_SLEEP && mode != M_TORCH) applyBright(); } } }
  if (orRoll) { if (now - orAt > 900) { orRoll = false; orD1 = random(1, 7); orD2 = random(1, 7); orAns = random(0, 12); } else { static uint32_t rr = 0; if (now - rr > 70) { rr = now; orD1 = random(1, 7); orD2 = random(1, 7); } } }
  // countdown finished -> "Timer Completed" screen + message to the phone
  if (cdRun && (int32_t)(now - cdEnd) >= 0) {
    cdRun = false; alertScreen("Timer", "Completed", now); sendOut("S|cd");
  }

  // touch: ONE pad (GPIO2)
  bool upP = btnEdge(bUp, now), dnP = btnEdge(bDn, now), bkP = btnEdge(bBack, now), mnP = btnEdge(bMenu, now); bool selP = btnEdge(bSel, now);
  int e1 = readPad(pad1, 1000, 5000);
  bool p1 = pad1.pressed;
  static Mode pressMode = M_FACE;
  if (p1 && pad1.taps == 0) pressMode = mode;                   // the screen this tap sequence started on
  if (e1 > 0 && e1 < 100 && pressMode != mode) e1 = 0;          // screen changed meanwhile (e.g. tap left a game) -> drop leftover taps
  if (e1 || (p1 && instantMode())) lastActivity = now;         // only real touches count as interaction
  if (mode == M_SLEEP && p1) { wakeUp(); swallow = true; }
  if (swallow) { if (!pad1.raw) { swallow = false; pad1.taps = 0; } e1 = 0; p1 = false; }
  if (!cfgDone) { e1 = 0; p1 = false; }   // first-time setup: touching does nothing
  if (p1 && isOverlay(mode)) { ovUntil = now; swallow = true; e1 = 0; p1 = false; }   // a tap closes pop-ups
  if (mode == M_LOCK || mode == M_LOCKSET || mode == M_UNLOCK) { lockLoop(now, upP, dnP, selP, bkP, mnP, p1); upP = dnP = selP = bkP = mnP = false; e1 = 0; p1 = false; }   // the lock screens eat every input
  bool both = (upP && bDn.st) || (dnP && bUp.st);
  if ((bkP || mnP || both) && cfgDone) {
    lastActivity = now; if (mode == M_SLEEP) wakeUp();
    else if (isOverlay(mode)) ovUntil = now;
    else if (mnP) { if (mode == M_MAIN) goFace(); else enterMain(); }
    else goBack(now);
    upP = dnP = selP = false;
  }
  gKeys = (bUp.st ? 1 : 0) | (bDn.st ? 2 : 0) | (bSel.st ? 4 : 0);
  if (!pad1.st) gHoldPaused = false;
  if (mode == M_DINO) {
    if (dPaused) { if (e1 == 1) { dPaused = false; dLast = now; } else if (e1 == 2 || e1 == 3) quitDino(); }
    else if (dStarted && !dDead && pad1.st && !gHoldPaused && now - pad1.downAt >= 1000) { dPaused = true; gHoldPaused = true; }   // hold 1 s = pause menu (opens while you hold)
    else { if (p1) dinoPress(now); if (e1 == 2 || e1 == 3) dinoTaps(e1, now); }
  }
  else if (mode == M_VIDEO) { if (e1 > 0) exitVideo(); }
  else if (mode == M_MENU || mode == M_COIN) { if (e1) padEvent(e1, now); }
  else if (mode == M_GAME) {
    gHeld = pad1.st || bUp.st || bSel.st;
    if (gmSt == 3) { gTap = false; if (e1 == 1) gmResume(now); else if (e1 == 2 || e1 == 3) { saveGm(); enterMenu(); } }
    else { if (p1 || ((upP || selP) && gmSt == 1)) gTap = true;
      if (gmSt == 1 && pad1.st && !gHoldPaused && now - pad1.downAt >= (holdGame() ? 3000UL : 1000UL)) { gmPause(now); gHoldPaused = true; }   // hold 1 s (3 s in hold-games) = pause menu
      else if (e1) gameTaps(e1, now); }
  }
  else if (mode == M_EGG) { if (e1) eggTap(e1, now); }
  else if (mode == M_OTA) { if (e1 == 3) { delay(100); ESP.restart(); } }
  else if (instantMode()) { if (p1) instantPress(now); }
  else if (e1) padEvent(e1, now);
  handleButtons(now, upP, dnP, selP);
  if (faceIdx < 0 || faceIdx >= ARNO_FACES) faceIdx = 0;   // safety net
  if (mode == M_OTA && !otaMode) goFace();
  if (otaMode && otaState == 0 && now - otaAt > 300000UL) ESP.restart();   // nobody sent a file in 5 min

  // sleep screen after 3 min with no touch
  bool busy = isOverlay(mode) || (mode >= M_POMO && mode <= M_TORCH) || mode == M_TIMERDONE || mode == M_VIDEO || mode == M_EGG || (mode == M_DINO && dStarted && !dDead) || (mode == M_GAME && gmSt == 1) || mode == M_SLEEP;
  if (!busy) {
    if (sleepMs() && (int32_t)(now - lastActivity) > (int32_t)sleepMs()) sleepNow(0);
  }

  static int lastFaceSent = -1;
  if ((bleConnected || serialActive) && faceIdx != lastFaceSent) { lastFaceSent = faceIdx; sendOut("S|" + String(faceIdx)); }

  if (mode == M_VIDEO) { videoTick(now); delay(1); return; }

  // draw
  static uint32_t lastDraw = 0;
  uint32_t gap = (mode == M_SLEEP) ? 400 : (mode == M_FACE || mode == M_ANALOG || mode == M_DINO || mode == M_MENU || mode == M_MAIN || mode == M_SETTINGS || mode == M_GAME || mode == M_CALL || mode == M_EGG || mode == M_TOAST || mode == M_TIMERDONE || mode == M_STOPWATCH || mode == M_COUNTDOWN || mode == M_MUSIC || mode == M_COIN || mode == M_OTA || mode == M_EVENT || mode == M_NOTIF || mode == M_CHAT) ? 30 : 150;
  if (now - lastDraw < gap) { delay(2); return; }
  lastDraw = now;

  d.clearDisplay(); d.setTextColor(1); d.setTextSize(1); d.setTextWrap(false);
  bool icon = false, iconDark = false;
  struct tm tt;
  switch (mode) {
    case M_FACE: {
      drawFace(faceIdx, now);
      if (now - faceSince < 1200) {
        char b[28]; snprintf(b, sizeof b, "%d/%d %s", faceIdx + 1, ARNO_FACES, FACE_NAMES[faceIdx]);
        d.fillRect(0, 55, strlen(b) * 6 + 3, 9, 0); d.setTextColor(1); d.setCursor(1, 56); d.print(b);
      }
      d.fillRect(104, 0, 24, 10, 0); drawSignalIcon(115, 1, 1);
    } break;
    case M_WEATHER:   drawWeather(now); icon = wxValid; break;
    case M_TIME:      drawTime(); { d.setTextColor(1); d.setTextSize(1); d.setCursor(105, 56); d.print(ntpOk() ? "NTP" : (timeValid() ? "OWN" : "---")); } icon = true; break;
    case M_ANALOG:    drawAnalog(); icon = true; break;
    case M_SYS:       drawSys(); icon = true; iconDark = true; break;
    case M_FORECAST:  drawForecast(now); icon = fcValid; iconDark = true; break;
    case M_STOPWATCH: drawStopwatch(); icon = true; iconDark = true; break;
    case M_COUNTDOWN: drawCountdown(now); icon = true; iconDark = true; break;
    case M_CALL:      drawCall(callName, now - ovStart, now); break;
    case M_CHAT:      drawChat(gUserQ[0] ? gUserQ : cfgUser.c_str(), gQ, gA, aiState, now - ovStart, now); break;
    case M_SETUP:     drawSetup(); break;
    case M_NOTIF:     drawNotif(now - ovStart); break;
    case M_TOAST:     drawToast(curKind, curName, now - ovStart, now); break;
    case M_EVENT:     drawEvent(evTitle, evMsg, now - ovStart, now); break;
    case M_SLEEP:
      if (sleepKind == 1) drawSleepyFace(now);
      else { bool ok = getTm(tt); char ds[24] = ""; if (ok) strftime(ds, sizeof ds, "%a, %d %b %Y", &tt); drawSleepClock(ok, tt.tm_hour, tt.tm_min, ds, now); }
      break;
    case M_DINO:      drawDino(now); break;
    case M_MENU:      drawMenu(now); break;
    case M_MAIN:      if (mainConf) drawSettings(0, 0, mainConfId, 0, nullptr, ""); else drawMainMenu(mainSel, now); break;
    case M_SETTINGS:  { static const char* const BR[4] = {"Low", "Med", "High", "Max"}, * const SL[5] = {"1 min", "3 min", "5 min", "10 min", "Never"};
      static const char* const FB[3] = {"Off", "Buzz", "Vibe"};
      const char *sv[17] = {"", BR[cfgBr % 4], cfgAuto ? "On" : "Off", cfgNight ? "On" : "Off", SL[cfgSl % 5], FB[cfgFb % 3], cfg24h ? "24h" : "12h", cfgUnitF ? "F" : "C", menuStyle ? "Grid" : "List", cfgFlip ? "On" : "Off", cfgNotif ? "On" : "Off", cfgWifiOn ? "On" : "Off", cfgBtOn ? "On" : "Off", lkOn ? "On" : "Off", "", "", OS_NAME};
      drawSettings(setPage, setSel, setConfirm, bootAnim, sv, (now - setMsgAt < 1800) ? setMsg : ""); } break;
    case M_GAME:      gmDraw(now); saveGm(); break;
    case M_EGG:       { bool ready = drawEgg(now - eggAt, now); (void)ready; } break;
    case M_TIMERDONE: drawTimerDone(now - modeSince, now, alertA, alertB); break;
    case M_TOOLS:     drawList("TOOLS", TL_TXT, TL_N, toolSel, -1, nullptr, ""); break;
    case M_POMO:      drawPomo(poWork, poRun, poLeft(now), poTotal(), poCycles); break;
    case M_ALARM:     drawAlarmSet(alH, alM, alOn, alField); break;
    case M_WSCAN:     drawWscan(now); break;
    case M_SCORES:    drawScores(); break;
    case M_ORACLE:    drawOracle(orMode, orRoll, now - orAt, orD1, orD2, orAns, now); break;
    case M_DICE:      drawDice(diceA, diceB); break;
    case M_NUMPICK:   drawNumPicker(npN, npStage, npPick, now - npSpinAt); break;
    case M_SETCLK:    drawClockSet(ckV, ckF); break;
    case M_LOCK:      drawLockScr(now); break;
    case M_LOCKSET:   drawLockSet(lkStage, lkLen, (now - lkMsgAt < 1800) ? lkMsg : ""); break;
    case M_UNLOCK:    drawUnlock(now - modeSince); break;
    case M_WSAVED:    { int cs = -1; if (wifiUp()) for (int k = 0; k < NSLOT; k++) if (wS[k] == WiFi.SSID()) cs = k; const char *nm[4]; for (int k = 0; k < 4; k++) nm[k] = wS[k].c_str(); drawWifiSaved(wsvSel, nm, cs, cfgRoam); } break;
    case M_TORCH:     d.fillRect(0, 0, 128, 64, 1); break;
    case M_LOCATION:  drawLocation(locValid, wifiUp(), netBusy, wxCity, locReg, locCty, wxLat, wxLon, now); icon = true; iconDark = true; break;
    case M_OTA:       drawOta(otaState, otaPct, now); break;
    case M_COIN:      drawCoin(coinState, coinRes, now - coinAt, now); break;
    case M_MUSIC: {
      static char lastT[64] = ""; static uint32_t accMs = 0, tickT = 0;
      if (strcmp(lastT, muTitle) != 0) { strlcpy(lastT, muTitle, sizeof lastT); accMs = 0; }
      if (muState == 1 && tickT) accMs += now - tickT; tickT = now;
      drawMusic(muState, muApp, muTitle, muArtist, now, bleConnected, accMs); icon = true; iconDark = true;
    } break;
    default: break;
  }
  if (icon) drawSignalIcon(115, 1, iconDark ? 0 : 1);

  // hold feedback
  if (!instantMode() && !(mode >= M_TOOLS && mode <= M_TORCH) && mode != M_GAME && mode != M_MENU && mode != M_MAIN && mode != M_SETTINGS && mode != M_SLEEP && mode != M_SETUP) {
    if (pad1.st && now - pad1.downAt >= 1000) {
      bool five = now - pad1.downAt >= 5000;
      d.fillRect(0, 52, 128, 12, 1); d.setTextColor(0); d.setCursor(4, 54); d.print(five ? "Release: SETUP PAGE" : (now - pad1.downAt >= 3000 ? "Release: games" : "Release: system info"));
    }
  }
  d.display();
}
