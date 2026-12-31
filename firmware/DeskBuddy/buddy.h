#include <math.h>
Preferences prefs;
WebServer web(80);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
NimBLECharacteristic *media;
bool screen, online, dirty;
String password, msg[40];
int v[40] = {1, 0, 0,  0, 128, 1, 2, 0, 0, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0, 25,
             0, 0, 60, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};
const int maximum[] = {1, 1, 1,    23, 255, 1,     3,     1,   0,    7,
                       1, 4, 9,    10, 20,  1,     1,     4,   1,    120,
                       3, 0, 1440, 60, 0,   1,     5,     100, 7200, 3,
                       0, 0, 0,    2,  0,   86400, 86400, 0,   4,    1};
uint32_t changed, reminder, reaction, notice, tick, lastFace;
int mood = 0;
uint8_t frames[8][128];
uint8_t cover[128];
bool hasCover = false;
int countFrames;
void startBLE() {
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
void change(int p, String value) {
  if (p < 0 || p >= 40 || p == 18 || p == 25 || p == 26 || p == 27 || p == 28 ||
      p == 29)
    return;
  if (!maximum[p] || p == 23)
    msg[p] = value.substring(0, 96);
  else {
    int low = p == 19 ? 5 : p == 4 || p == 13 || p == 22 ? 1 : 0;
    int n = value.toInt();
    v[p] = constrain(n, low, maximum[p]);
  }
  if (p == 4 || p == 6 || p == 7 || p == 39) configureScreen();
  if (p == 3 && v[0]) {
    v[0] = 0;
    if (Blynk.connected()) Blynk.virtualWrite(0, 0);
  }
  if (p == 16) {
    v[9] = v[16] ? 6 : 0;
    if (Blynk.connected()) Blynk.virtualWrite(9, v[9]);
  }
  if (p == 30) hasCover = false;
  if (p == 17) {
    command(v[p]);
    v[p] = 0;
  }
  if (p == 20) {
    if (v[p] == 1) {
      if (v[29] != 2) v[28] = v[19] * 60;
      v[29] = 1;
      tick = millis();
    }
    if (v[p] == 2 && v[29] == 1) v[29] = 2;
    if (v[p] == 3) v[28] = v[29] = 0;
    v[p] = 0;
  }
  if (p == 21 || p == 22) reminder = millis();
  if (p == 37) notice = millis() + 8000;
  if (p == 1 || p == 2) v[38] = 0;
  if (persistent(p)) {
    changed = millis();
    dirty = true;
  }
}
BLYNK_WRITE_DEFAULT() { change(request.pin, param.asStr()); }
int syncIndex = 40;
BLYNK_CONNECTED() { syncIndex = 0; }
void sendValue(int p) {
  if (!Blynk.connected()) return;
  if (!maximum[p] || p == 23)
    Blynk.virtualWrite(p, msg[p]);
  else
    Blynk.virtualWrite(p, v[p]);
}
void cloud(uint32_t now) {
  static uint32_t attempt, send;
  if (!WiFi.isConnected() || !strlen(BLYNK_AUTH_TOKEN)) return;
  if (!Blynk.connected()) {
    if (time(nullptr) > 1700000000 && (!attempt || now - attempt >= 20000)) {
      attempt = now;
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
void gesture(int taps, int duration) {
  if (v[10] || !v[39]) {
    local(10, 0);
    local(39, 1);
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
  else if (v[16])
    command(taps);
  else if (taps == 1)
    reaction = millis() + 2000;
  else if (taps == 2) {
    local(0, 0);
    local(3, (v[3] + 1) % 24);
    local(9, 0);
  } else
    local(9, (v[9] + 1) % 8);
  notice = 0;
}
void touch(uint32_t now) {
  static bool raw, down;
  static uint32_t edge, start, end;
  static int taps;
  bool sample = digitalRead(7);
  if (raw != sample) {
    raw = sample;
    edge = now;
  }
  if (raw != down && now - edge > 30) {
    down = raw;
    if (down)
      start = now;
    else if (now - start >= 1000) {
      gesture(0, now - start);
      taps = 0;
    } else {
      end = now;
      taps++;
    }
  }
  if (!raw && !down && taps && now - end > 330) {
    gesture(taps, 0);
    taps = 0;
  }
}
#include "display.h"
#include "panel.h"
void setup() {
  Serial.begin(115200);
  pinMode(7, INPUT);
  pinMode(6, OUTPUT);
  pinMode(3, OUTPUT);
  digitalWrite(6, LOW);
  digitalWrite(3, LOW);
  prefs.begin("deskbuddy");
  msg[8] = prefs.getString("message", "Hello!");
  msg[21] = prefs.getString("remind", "");
  if (prefs.getBytesLength("cfg") == sizeof v) {
    int saved[40];
    prefs.getBytes("cfg", saved, sizeof saved);
    for (int i = 0; i < 40; i++)
      if (persistent(i)) v[i] = saved[i];
  }
  countFrames = prefs.getBytesLength("frames") / 128;
  if (countFrames) prefs.getBytes("frames", frames, sizeof frames);
  Wire.begin(4, 5);
  Wire.beginTransmission(0x3c);
  screen = Wire.endTransmission() == 0 &&
           oled.begin(SSD1306_SWITCHCAPVCC, 0x3c, false, false);
  configureScreen();
  render(0);
  startBLE();
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  String ssid = prefs.getString("ssid", WIFI_SSID);
  if (ssid.length())
    WiFi.begin(ssid.c_str(), prefs.getString("pass", WIFI_PASS).c_str());
  configTime(19800, 0, "pool.ntp.org", "time.google.com");
  Blynk.config(BLYNK_AUTH_TOKEN);
  panel();
}
void loop() {
  uint32_t now = millis();
  static uint32_t draw, report, retry;
  touch(now);
  v[18] = NimBLEDevice::getServer()->getConnectedCount() > 0;
  v[25] = WiFi.isConnected();
  if (v[25] != online) {
    online = v[25];
    if (online)
      web.begin();
    else
      web.stop();
  }
  if (!online && now - retry > 25000) {
    WiFi.reconnect();
    retry = now;
  }
  if (v[0] && v[15] && now - lastFace > 9500) {
    mood = random(24);
    lastFace = now;
  }
  if (v[29] == 1 || v[29] == 3) {
    while (now - tick >= 1000 && v[28] > 0) {
      tick += 1000;
      if (--v[28] == 0) {
        if (v[29] == 1) {
          v[29] = 3;
          v[28] = 300;
          change(37, "Time for a break");
        } else {
          v[29] = 0;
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
  delay(2);
}
