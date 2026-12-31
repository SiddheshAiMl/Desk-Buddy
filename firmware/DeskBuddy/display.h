// Every layout uses the logical width after rotation.
void lineAt(String s, int y, int size = 1, int left = 0) {
  int chars = (oled.width() - left) / (6 * size);
  if (s.length() > chars) {
    int offset = v[5] ? (millis() / 340) % (s.length() - chars + 4) : 0;
    offset = min(offset, int(s.length()) - chars);
    s = s.substring(offset, offset + chars);
  }
  oled.setTextSize(size);
  oled.setCursor(left + (oled.width() - left - s.length() * 6 * size) / 2, y);
  oled.print(s);
}
String durationText(int seconds) {
  char out[16];
  snprintf(out, sizeof out, "%02d:%02d", seconds / 60, seconds % 60);
  return out;
}
void face(int f, uint32_t now) {
  int w = oled.width(), h = oled.height(), r = w / 8;
  float t = v[5] ? now * .0004f * v[13] : 0;
  int wave = roundf(sinf(t * (1 + v[14] * .08f)) * r * .27f);
  int cy = h / 2 - 5 + (v[14] % 3 == 1 ? wave : 0);
  bool blink = v[5] && int(t * 100) % 790 > 764;
  if (v[12] == 1) oled.drawRoundRect(1, 1, w - 2, h - 2, 8, 1);
  if (v[12] == 2)
    for (int x = 0; x < w; x += 6) oled.drawPixel(x, 2, 1);
  if (v[12] == 3) oled.drawLine(5, h - 2, w - 6, h - 2, 1);
  if (v[12] == 4) lineAt("o   o   o", 2);
  if (v[12] == 5) lineAt(" *     * ", 2);
  if (v[12] == 6) lineAt(" +     + ", 2);
  if (v[12] == 7) lineAt("<  BOT  >", 2);
  if (v[12] == 8) lineAt("[       ]", 2);
  if (v[12] == 9) lineAt("~ ~ ~ ~ ~", 2);
  for (int side : {-1, 1}) {
    int x = w / 2 + side * (w / 4 - 3) + (v[14] % 3 == 2 ? wave : 0);
    int y = cy + (f == 8 ? side * r / 3 : 0);
    int a = r, b = r;
    if (blink || f == 5 || (f == 3 && side == 1)) {
      oled.fillRoundRect(x - r, y, 2 * r, 3, 1, 1);
      continue;
    }
    if (v[11] == 4 && countFrames && f != 5) {
      oled.drawBitmap(x - 16, y - 16, frames[int(t * 3) % countFrames], 32, 32,
                      1);
      continue;
    }
    if (f == 1 || f == 2) {
      int dir = f == 1 ? 1 : -1;
      oled.drawLine(x - r, y + dir * 5, x, y - dir * 5, 1);
      oled.drawLine(x, y - dir * 5, x + r, y + dir * 5, 1);
      continue;
    }
    if (f == 6) {
      oled.drawLine(x - r, y - r, x + r, y + r, 1);
      oled.drawLine(x - r, y + r, x + r, y - r, 1);
      continue;
    }
    if (f == 7) {
      oled.fillCircle(x - r / 2, y - r / 3, r / 2, 1);
      oled.fillCircle(x + r / 2, y - r / 3, r / 2, 1);
      oled.fillTriangle(x - r, y - r / 4, x + r, y - r / 4, x, y + r, 1);
      continue;
    }
    if (f == 9 || f == 10) b = r / 2;
    if (f == 11) a = r / 2;
    if (f == 12) a = b = r / 3;
    if (f == 13 && side < 0) a = b = r / 2;
    if (f == 14) {
      oled.drawCircle(x, y, r, 1);
      oled.drawCircle(x, y, r / 2, 1);
      continue;
    }
    if (f == 15) {
      oled.drawFastHLine(x - r, y, 2 * r, 1);
      oled.drawFastVLine(x, y - r, 2 * r, 1);
      continue;
    }
    if (v[11] == 3) b = max(3, b / 2);
    int radius = v[11] == 1 ? min(a, b) : v[11] == 2 ? 1 : min(a, b) / 2;
    oled.fillRoundRect(x - a, y - b, a * 2, b * 2, radius, 1);
    int dx = f == 16 ? -a / 2 : f == 17 ? a / 2 : wave;
    int dy = f == 18 ? -b / 2 : f == 19 ? b / 2 : 0;
    oled.fillCircle(x + dx, y + dy, max(1, min(a, b) / 3), 0);
    if (f == 4 || f == 20) {
      int slope = (f == 4 ? 1 : -1) * side * 5;
      oled.drawLine(x - a, y - b - 4 + slope, x + a, y - b - 4 - slope, 1);
    }
    if (f == 21) oled.drawCircle(x, y, r + 3, 1);
    if (f == 22) oled.fillCircle(x, y + b + 4, 2, 1);
    if (f == 23) oled.drawLine(x - a, y, x + a, y, 0);
  }
  int x = w / 2, y = cy + r + 6;
  if (f == 5)
    lineAt("z Z", 4);
  else if (f == 11 || f == 18)
    oled.drawCircle(x, y, 3, 1);
  else if (f == 9 || f == 4)
    oled.drawFastHLine(x - 6, y, 12, 1);
  else {
    int d = f == 2 || f == 10 || f == 22 ? -3 : 3;
    oled.drawLine(x - 6, y, x, y + d, 1);
    oled.drawLine(x, y + d, x + 6, y, 1);
  }
}
void render(uint32_t now) {
  int f = v[10] ? 5 : v[0] ? mood : v[3];
  int lights = v[38];
  bool heart = lights ? lights == 1 || lights == 3
                      : v[2] && (!v[0] || f != 7 || now % 900 < 600);
  bool rgb = lights ? lights == 2 || lights == 3
                    : v[1] && (!v[0] || f != 1 || now % 1200 < 900);
  digitalWrite(3, !v[10] && heart);
  digitalWrite(6, !v[10] && rgb);
  if (!screen || !v[39]) return;
  oled.clearDisplay();
  oled.setTextWrap(false);
  oled.setTextColor(1);
  int w = oled.width(), mid = oled.height() / 2;
  if (showingBanner(now)) {
    auto& b = banners[firstBanner];
    oled.drawRoundRect(0, mid - 31, w, 62, 7, 1);
    lineAt(b.kind, mid - 23);
    lineAt("Connected", mid - 9);
    int capacity = w / 6 - 1;
    lineAt(b.device.substring(0, capacity), mid + 5);
    if (b.device.length() > capacity)
      lineAt(b.device.substring(capacity, 2 * capacity), mid + 16);
    oled.display();
    return;
  }
  int page = v[10] ? 0 : int32_t(notice - now) > 0 ? 7 : v[9];
  const char* titles[] = {"",        "CLOCK", "MESSAGE", "STATUS",
                          "WEATHER", "FOCUS", "MUSIC",   "ALERT"};
  if (page) lineAt(page == 5 && v[29] == 3 ? "BREAK" : titles[page], mid - 29);
  switch (page) {
    case 0:
      face(f, now);
      break;
    case 1: {
      time_t stamp = time(nullptr);
      tm tmNow;
      localtime_r(&stamp, &tmNow);
      if (stamp < 1700000000) {
        lineAt("Syncing...", mid);
        break;
      }
      char buf[22];
      strftime(buf, sizeof buf, "%H:%M", &tmNow);
      lineAt(buf, mid - 9, w > 64 ? 3 : 2);
      strftime(buf, sizeof buf, "%d %b %Y", &tmNow);
      lineAt(buf, mid + 20);
      break;
    }
    case 2:
    case 7:
      lineAt(msg[page == 2 ? 8 : 37], mid - 5, w > 64 ? 2 : 1);
      break;
    case 3:
      lineAt(online ? WiFi.localIP().toString() : "Offline", mid - 10);
      lineAt(Blynk.connected() ? "Blynk OK" : "No cloud", mid + 3);
      lineAt(batteryPct >= 0 ? String(batteryPct) + "% " +
                                   String(batteryMv / 1000.0, 2) + "V"
                             : String(v[18] ? "BLE ready" : "No phone"),
             mid + 16);
      break;
    case 4:
      lineAt(msg[23].length() ? msg[23] + " C" : "-- C", mid - 10, 2);
      lineAt(msg[24], mid + 14);
      break;
    case 5:
      lineAt(durationText(v[29] ? v[28] : v[19] * 60), mid - 9, 2);
      lineAt(v[29] == 2 ? "Paused" : v[29] ? "Running" : "Ready", mid + 14);
      break;
    case 6: {
      int left = hasCover && w == 128 ? 35 : 0;
      if (left) oled.drawBitmap(0, mid - 18, cover, 32, 32, 1);
      if (hasCover && w == 64) oled.drawBitmap(16, 0, cover, 32, 32, 1);
      lineAt(msg[30].length() ? msg[30] : "No track", mid - 17, 1, left);
      lineAt(msg[31], mid - 6, 1, left);
      String detail = (now / 5000) % 2 && msg[32].length() ? msg[32] : msg[34];
      lineAt(v[33] == 1   ? detail
             : v[33] == 2 ? "Paused"
                          : "Stopped",
             mid + 5, 1, left);
      lineAt(durationText(v[35]) + "/" + durationText(v[36]), mid + 16);
      if (v[36])
        oled.fillRect(0, mid + 27, w * min(v[35], v[36]) / v[36], 2, 1);
      break;
    }
  }
  oled.display();
}
