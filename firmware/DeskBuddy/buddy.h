#include <math.h>
#include "personality.h"
#include "capabilities.h"
#include "gestures.h"
#include "lighting.h"
#include "picker.h"
#include "reaction_checks.h"
Personality brain;
Reaction shownReaction = Reaction::Normal;
int shownMood;
Preferences prefs;
WebServer web(80);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
NimBLECharacteristic *media;
bool screen, online, dirty;  // screen follows panelHealth.ready()
using Hardware::board;
Hardware::Health panelHealth;
Hardware::State gauge = Hardware::State::Disabled;
struct BoardGpio {
  // Set the level first so an active-low light doesn't flash at boot.
  static void output(int pin, bool level) {
    gpio_set_level(gpio_num_t(pin), level);
    pinMode(pin, OUTPUT);
    digitalWrite(pin, level);
  }
  static void write(int pin, bool level) { digitalWrite(pin, level); }
};
Hardware::LightBank<BoardGpio> lights(board);
uint8_t lightsExtra;  // saved switches beyond the original heart and colour
String password, msg[40], cloudToken;
const char *firmwareVersion = "0.8";
// 80 MHz keeps the ESP32-C3's Wi-Fi and BLE clock requirements intact.
// Restore the original speed for TLS setup and flash verification.
class BurstClock {
  uint32_t prior = getCpuFrequencyMhz();
 public:
  BurstClock() { if (prior < 160) setCpuFrequencyMhz(160); }
  ~BurstClock() { if (prior < 160) setCpuFrequencyMhz(prior); }
};
// Visual order is independent of the saved and Blynk page IDs.
const uint8_t pageOrder[] = {0,1,6,2,3,4,5,7};
int pageIndex(int id) {
  for (int i = 0; i < 8; ++i) if (pageOrder[i] == id) return i;
  return 0;
}
uint32_t laptopSeen, phoneSeen;
bool laptopActive, laptopBluetooth;
bool privateFrame;
int visiblePage;
int picker = -1;
uint32_t pickedAt;
String location, pairing;
uint32_t pairStart, weatherTime;
int tries, focusLength, previousPage;
bool pausedBreak;
bool hour12;
int v[40] = {1, 0, 0,  0, 128, 1, 2, 0, 0, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0, 25,
             0, 0, 60, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};
const int maximum[] = {1, 1, 1,    23, 255, 1,     3,     1,   0,    7,
                       1, 4, 9,    10, 20,  1,     1,     4,   1,    120,
                       3, 0, 1440, 60, 0,   1,     5,     100, 7200, 3,
                       0, 0, 0,    2,  0,   86400, 86400, 0,   4,    1};
uint32_t changed, reminder, notice, tick, lastFace;
uint32_t idleSeconds = 60;
int nextMood = 0;
// Start with curiosity, boredom and a nap. Visit every face once per cycle.
const uint8_t idleFaces[] = {8, 10, 5,  18, 3,  1, 16, 17, 13, 11, 7,  0,
                             9, 21, 23, 15, 14, 6, 12, 19, 20, 2,  22, 4};
int mood = 0;
void respond(int expression) {
  mood = expression;
  lastFace = millis();
  nextMood = 0;
}
void updateMood(uint32_t now) {
  if (v[10] || !v[39] || v[9] != 0) return;
  if (now - lastFace < idleSeconds * 1000UL) return;
  lastFace = now;
  do {
    int candidate = idleFaces[nextMood];
    nextMood = (nextMood + 1) % 24;
    if (candidate != mood) {
      mood = candidate;
      break;
    }
  } while (true);
}
int batteryMv = -1, batteryPct = -1;
int gaugeRegister(uint8_t reg) {
  Wire.beginTransmission(0x36);
  Wire.write(reg);
  if (Wire.endTransmission(false) ||
      Wire.requestFrom(uint8_t(0x36), size_t(2)) != 2)
    return -1;
  int high = Wire.read();
  return high * 256 + Wire.read();
}
void checkBattery(uint32_t now) {
  static uint32_t checked, published;
  static int previous = -1;
  if (!board.batteryGauge) return;
  if (checked && now - checked < 30000) return;
  checked = now;
  batteryMv = batteryPct = -1;
  using Hardware::State;
  Wire.beginTransmission(0x36);
  if (Wire.endTransmission()) {
    gauge = State::Unavailable;
    return;
  }
  int version = gaugeRegister(8);
  gauge = version < 0                   ? State::Faulted
          : (version & 0xfff0) != 0x10 ? State::Unsupported
                                       : State::Detected;
  if (gauge != State::Detected) return;
  int raw = gaugeRegister(2), soc = gaugeRegister(4);
  // MAX17048 VCELL is 78.125 microvolts/LSB. SOC is in 1/256 percent.
  int mv = (raw * 5 + 32) / 64;
  if (mv < 2000 || mv > 4500 || soc < 0 || soc > 110 * 256) return;
  gauge = State::Available;
  batteryMv = mv;
  batteryPct = min(100, (soc + 128) / 256);
  if (Blynk.connected() &&
      (previous != batteryPct || now - published >= 900000)) {
    Blynk.virtualWrite(27, batteryPct);
    previous = batteryPct;
    published = now;
  }
}
uint8_t frames[8][128];
uint8_t cover[128];
bool hasCover = false;
int countFrames;
#include "connections.h"
void updatePersonality(uint32_t now) {
  bool awake = !v[10] && v[39] && !pairing.length() && picker < 0;
  brain.update(now, awake, v[9] == 0 && !v[29], v[33] == 1);
  static uint32_t check;
  if (!awake || v[29] || bannerCount || int32_t(notice-now)>0 ||
      now - check < 3000) return;
  check = now;
  time_t stamp = time(nullptr);
  if (stamp < 1700000000) return;
  tm localTime;
  localtime_r(&stamp, &localTime);
  int date = (localTime.tm_mon+1)*100 + localTime.tm_mday;
  int day = (localTime.tm_year+1900)*10000 + date;
  brain.calendar(day, date, localTime.tm_hour, now);
}
void startBLE() {
  peerResults = xQueueCreate(2, sizeof(PeerName));
  NimBLEDevice::init("Desk Buddy");
  NimBLEDevice::setSecurityAuth(true, false, true);
  auto server = NimBLEDevice::createServer();
  server->advertiseOnDisconnect(true);
  auto hid = new NimBLEHIDDevice(server);
  media = hid->getInputReport(1);
  uint8_t descriptor[] = {0x05, 0x0c, 0x09, 1,    0xa1, 1,    0x85, 1,    0x15,
                          0,    0x25, 1,    0x75, 1,    0x95, 5,    0x09, 0xcd,
                          0x09, 0xb5, 0x09, 0xb6, 0x09, 0xe9, 0x09, 0xea, 0x81,
                          2,    0x95, 3,    0x81, 3,    0xc0};
  hid->setManufacturer("Desk Buddy");
  hid->setHidInfo(0, 2);
  hid->setReportMap(descriptor, sizeof descriptor);
  server->start();
  auto adv = NimBLEDevice::getAdvertising();
  adv->setName("Desk Buddy");
  adv->setAppearance(0x03c0);
  adv->addServiceUUID(hid->getHidService()->getUUID());
  adv->start();
}
void command(int n) {
  if (!media || n < 1 || n > 5 ||
      !NimBLEDevice::getServer()->getConnectedCount())
    return;
  uint8_t b = 1 << (n - 1);
  media->notify(&b, 1);
  delay(24);
  b = 0;
  media->notify(&b, 1);
}
void configureScreen() {
  if (!screen) return;
  oled.setRotation(v[6]);
  oled.invertDisplay(v[7]);
  oled.ssd1306_command(0x81);
  oled.ssd1306_command(v[4]);
  oled.ssd1306_command(v[39] ? SSD1306_DISPLAYON : SSD1306_DISPLAYOFF);
}
bool persistent(int p) {
  return p <= 16 || p == 19 || p == 21 || p == 22 || p == 38 || p == 39;
}
void syncMusicMode() {
  int enabled = v[9] == 6;
  if (v[16] == enabled) return;
  v[16] = enabled;
  if (Blynk.connected()) Blynk.virtualWrite(16, enabled);
}
void change(int p, String value) {
  if (p < 0 || p >= 40 || p == 18 || p == 25 || p == 26 || p == 27 || p == 28 ||
      p == 29)
    return;
  if ((p == 1 || p == 2) && v[38]) {
    v[1] = (v[38] & 2) != 0;
    v[2] = (v[38] & 1) != 0;
  }
  if (!maximum[p] || p == 23) {
    size_t end = min(size_t(96), size_t(value.length()));
    while (end && end < value.length() && (value[end] & 0xc0) == 0x80) end--;
    msg[p] = value.substring(0, end);
  } else {
    int low = p == 19 ? 5 : p == 4 || p == 13 || p == 22 ? 1 : 0;
    int n = value.toInt();
    v[p] = constrain(n, low, maximum[p]);
  }
  if (p == 39 && !hasDisplay(board)) v[p] = 1;  // nothing to switch off
  if (p == 4 || p == 6 || p == 7 || p == 39) configureScreen();
  if (p == 0 || p == 15) v[p] = 1;
  if (p == 3) return;  // retired manual control
  if (p == 24) {
    weatherTime = time(nullptr);
    prefs.putString("temp", msg[23]);
    prefs.putString("sky", msg[24]);
    prefs.putUInt("observed", weatherTime);
  }
  if (p == 8 && msg[8].length()) {
    v[9] = 2;
    if (Blynk.connected()) Blynk.virtualWrite(9, 2);
  }
  if (p == 0 || p == 10 || p == 15 || p == 39 || (p == 9 && !v[9])) respond(0);
  if (p == 16) {
    v[9] = v[16] ? 6 : 0;
    respond(3);
    if (Blynk.connected()) Blynk.virtualWrite(9, v[9]);
  }
  if (p == 30) hasCover = false;
  if (p == 17) {
    command(v[p]);
    v[p] = 0;
  }
  if (p == 20) {
    if (v[p]) respond(v[p] == 1 ? 9 : 0);
    if (v[p] == 1 && (v[29] == 0 || v[29] == 2)) {
      if (!v[29]) {
        previousPage = v[9] == 5 ? 0 : v[9];
        focusLength = v[28] = v[19] * 60;
        pausedBreak = false;
      }
      v[29] = pausedBreak ? 3 : 1;
      tick = millis();
      v[9] = 5;
      v[10] = 0;
      v[39] = 1;
      configureScreen();
      notice = 0;
      bannerCount = 0;
    }
    if (v[p] == 2 && (v[29] == 1 || v[29] == 3)) {
      pausedBreak = v[29] == 3;
      v[29] = 2;
    }
    if (v[p] == 3) {
      if (v[9] == 5 && v[29]) v[9] = previousPage;
      v[28] = v[29] = 0;
    }
    if (Blynk.connected()) {
      Blynk.virtualWrite(9, v[9]);
      Blynk.virtualWrite(20, 0);
    }
    v[p] = 0;
  }
  if (p == 8 || p == 9 || p == 16 || p == 20) syncMusicMode();
  if (p == 21 || p == 22) reminder = millis();
  if (p == 37) {
    notice = millis() + 8000;
    respond(11);
  }
  if (p == 1 || p == 2) v[38] = 0;
  if (p == 38 && v[38]) {
    v[1] = (v[38] & 2) != 0;
    v[2] = (v[38] & 1) != 0;
    if (Blynk.connected()) {
      Blynk.virtualWrite(1, v[1]);
      Blynk.virtualWrite(2, v[2]);
    }
  }
  if (persistent(p)) {
    changed = millis();
    dirty = true;
  }
}
int syncIndex = 40;
#if BUDDY_BLYNK
BLYNK_WRITE_DEFAULT() { change(request.pin, param.asStr()); }
BLYNK_CONNECTED() {
  syncIndex = 0;
  announce("Cloud", "Blynk");
}
#endif
void sendValue(int p) {
  if (!Blynk.connected()) return;
  if (!maximum[p] || p == 23)
    Blynk.virtualWrite(p, msg[p]);
  else
    Blynk.virtualWrite(p, v[p]);
}
void cloud(uint32_t now) {
  static uint32_t attempt, send;
  if (!WiFi.isConnected() || !cloudToken.length()) return;
  if (!Blynk.connected()) {
    if (time(nullptr) > 1700000000 && (!attempt || now - attempt >= 20000)) {
      attempt = now;
      BurstClock fullSpeed;
      Blynk.connect(1500);
    }
    return;
  }
  Blynk.run();
  if (now - send > 250 && syncIndex < 40) {
    send = now;
    int p = syncIndex++;
    if ((persistent(p) && p < 37) || p == 18 || p == 25) sendValue(p);
  }
}
void local(int p, int n) {
  change(p, String(n));
  if (p < 37 && p != 17 && p != 20) sendValue(p);
}
Hardware::LightState lightState() { return {v[38], v[1], v[2], lightsExtra}; }
void applyLights(const Hardware::LightState &next) {
  if (next.preset != v[38]) local(38, next.preset);
  if (next.extra == lightsExtra) return;
  lightsExtra = next.extra;
  changed = millis();
  dirty = true;
}
// The code goes to USB on request, or when no OLED can show it.
void startPairing(bool usb = false) {
  picker = -1;
  pairing = String(100000 + esp_random() % 900000);
  pairStart = millis();
  tries = 0;
  v[39] = 1;
  configureScreen();
  if (usb || !screen)
    Serial.printf("Pairing code %s, valid for 60 seconds\n", pairing.c_str());
}
void choose(const Hardware::PickerItem &item) {
  using enum Hardware::Pick;
  auto now = lightState();
  switch (item.action) {
    case Page: local(9, item.value); break;
    case Sleep: local(10, 1); break;
    case DisplayOff: local(39, 0); break;
    case LightsOn: applyLights(withAll(board, now, true)); break;
    case LightsOff: applyLights(withAll(board, now, false)); break;
    case Light:
      applyLights(withLight(board, now, item.value,
                            !(enabledMask(board, now) >> item.value & 1)));
  }
}
void gesture(int taps, int duration) {
  lastFace = millis();
  brain.attention(lastFace);
  if (taps == 5) {
    startPairing();
    return;
  }
  if (taps == 6 && !pairing.length() && picker < 0 && v[39] && !v[10])
    brain.show(Reaction::Dizzy, lastFace, 3600);
  if (taps > 5) return;
  if (pairing.length()) {
    pairing = "";
    return;
  }
  if (v[10] || !v[39]) {
    local(10, 0);
    local(39, 1);
    return;
  }
  notice = 0;
  bannerCount = 0;
  if (picker >= 0) {
    pickedAt = millis();
    if (duration >= 1000) picker = -1;
      else if (taps == 1) picker = (picker + 1) % pickerCount(board);
      else if (taps == 3) picker = (picker + pickerCount(board) - 1) % pickerCount(board);
    else if (taps == 2) {
      int choice = picker;
      picker = -1;
      choose(pickerItem(board, choice));
    }
    return;
  }
  if (duration >= 3000) {
    if (!screen) return;  // no menu without something to show it on
    pickedAt = millis();
    picker = pageIndex(v[9]);
    return;
  }
  if (duration >= 1000) {
    if (v[16])
      command(duration >= 2000 ? 5 : 4);
    else if (duration >= 2000)
      local(9, 0);
    else
      local(10, 1);
  } else if (taps >= 4)
    local(16, !v[16]);
  else if (v[9] == 5 && taps <= 2)
    local(20, taps == 2 ? 3 : (v[29] == 1 || v[29] == 3) ? 2 : 1);
  else if (v[16])
    command(taps);
  else if (taps == 1) {
    local(9, 0);
    respond(1);
    brain.pet(lastFace);
  }
  else if (taps == 2) {
    local(9, 0);
    respond(7);
  } else
    local(9, pageOrder[(pageIndex(v[9]) + 1) % 8]);
}
void touch(uint32_t now) {
  if (picker >= 0 && now - pickedAt >= 15000) picker = -1;
  if (!hasTouch(board)) return;  // never read a pin with nothing attached
  static TapDecoder decoder;
  bool pressed = digitalRead(board.touch.pin) == int(board.touch.activeHigh);
  if (auto g = decoder.update(pressed, now)) gesture(g.taps, g.duration);
}
#include "display.h"
#include "panel.h"
void setup() {
  setCpuFrequencyMhz(80);
  Serial.begin(115200);
  if (hasTouch(board))
    pinMode(board.touch.pin, board.touch.pull == Hardware::Pull::Up     ? INPUT_PULLUP
                             : board.touch.pull == Hardware::Pull::Down ? INPUT_PULLDOWN
                                                                        : INPUT);
  lights.begin();
  if (board.batteryGauge) gauge = Hardware::State::Unavailable;
  v[6] = board.display.rotation;
  prefs.begin("deskbuddy");
  brain.birthday = prefs.getInt("birthday", 0);
  hour12 = prefs.getBool("hour12", false);
  // Seed private settings on USB installation. OTA packages omit credentials.
  if (strlen(WIFI_SSID) && !prefs.isKey("ssid")) {
    prefs.putString("ssid", WIFI_SSID);
    prefs.putString("pass", WIFI_PASS);
  }
  if (strlen(BLYNK_AUTH_TOKEN)) prefs.putString("cloud", BLYNK_AUTH_TOKEN);
  cloudToken = prefs.getString("cloud", "");
  location = prefs.getString("city", "");
  msg[23] = prefs.getString("temp", "");
  msg[24] = prefs.getString("sky", "");
  weatherTime = prefs.getUInt("observed", 0);
  idleSeconds = prefs.getUInt("idleSecs", 60);
  msg[8] = prefs.getString("message", "Hello!");
  msg[21] = prefs.getString("remind", "");
  if (prefs.getBytesLength("cfg") == sizeof v) {
    int saved[40];
    prefs.getBytes("cfg", saved, sizeof saved);
    for (int i = 0; i < 40; i++)
      if (persistent(i)) v[i] = saved[i];
  }
  lightsExtra = prefs.getUChar("lights", 0);
  v[0] = v[15] = 1;
  if (!hasDisplay(board)) v[39] = 1;
  if (v[9] == 5) v[9] = 0;
  v[16] = v[9] == 6;
  countFrames = prefs.getBytesLength("frames") / 128;
  if (countFrames) prefs.getBytes("frames", frames, sizeof frames);
  if (usesI2c(board)) Wire.begin(board.i2c.sda, board.i2c.scl);
  if (hasDisplay(board)) probeDisplay(millis());
  Refresh::revision = esp_random();
  render(0);
  startBLE();
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  String ssid = prefs.getString("ssid", WIFI_SSID);
  if (ssid.length())
    WiFi.begin(ssid.c_str(), prefs.getString("pass", WIFI_PASS).c_str());
  configTime(19800, 0, "pool.ntp.org", "time.google.com");
  Blynk.config(cloudToken.c_str());
  panel();
}
void loop() {
  uint32_t now = millis();
  static uint32_t draw, report, retry;
  touch(now);
  now = millis();
  v[18] = NimBLEDevice::getServer()->getConnectedCount() > 0;
  if (laptopActive && ((laptopBluetooth && !v[18]) || now - laptopSeen > 15000)) {
    laptopActive = false;
    for (int i = 30; i <= 36; ++i) change(i, "");
  }
  if (peerResults) monitorBluetooth(now);
  v[25] = WiFi.isConnected();
  if (v[25] != online) {
    online = v[25];
    if (online) {
      web.begin();
      if (MDNS.begin("deskbuddy")) MDNS.addService("http", "tcp", 80);
    } else {
      MDNS.end();
      web.stop();
    }
  }
  if (!online && now - retry > 25000) {
    WiFi.reconnect();
    retry = now;
  }
  updateMood(now);
  if (pairing.length() && now - pairStart >= 60000) pairing = "";
  updatePersonality(now);
  checkBattery(now);
  if (panelHealth.due(now)) probeDisplay(now);
  if (v[29] == 1 || v[29] == 3) {
    while (now - tick >= 1000 && v[28] > 0) {
      tick += 1000;
      if (--v[28] == 0) {
        if (v[29] == 1) {
          v[29] = 3;
          v[28] = 300;
          change(37, "Time for a break");
          brain.show(Reaction::Win, millis(), 5000);
        } else {
          v[29] = 0;
          if (v[9] == 5) {
            v[9] = previousPage;
            syncMusicMode();
            sendValue(9);
          }
          pausedBreak = false;
          change(37, "Break finished");
        }
      }
    }
  }
  if (msg[21].length() && now - reminder >= v[22] * 60000UL) {
    change(37, msg[21]);
    reminder = now;
  }
  if (now - draw >= 65) {
    draw = now;
    render(now);
  }
  if (dirty && now - changed > 2000) {
    prefs.putBytes("cfg", v, sizeof v);
    prefs.putUChar("lights", lightsExtra);
    prefs.putString("message", msg[8]);
    prefs.putString("remind", msg[21]);
    dirty = false;
  }
  if (now - report > 10000) {
    report = now;
    Serial.printf(
        "Desk Buddy oled=%d wifi=%d cloud=%d ble=%d heap=%u page=%d ip=%s\n",
        screen, v[25], Blynk.connected(), v[18], ESP.getFreeHeap(), v[9],
        WiFi.localIP().toString().c_str());
    static int lastBLE = -1;
    if (lastBLE != v[18]) {
      lastBLE = v[18];
      sendValue(18);
    }
  }
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line == "key") Serial.println(password);
    if (line == "pair") startPairing(true);
    if (line.startsWith("wifi ")) {
      int sep = line.indexOf('|', 5);
      if (sep > 5) {
        prefs.putString("ssid", line.substring(5, sep));
        prefs.putString("pass", line.substring(sep + 1));
        ESP.restart();
      }
    }
  }
  if (online) {
    web.handleClient();
    cloud(millis());
  }
  // The sensor debounce window is 30 ms. Keep sampling throughout each press.
  delay(5);
}
