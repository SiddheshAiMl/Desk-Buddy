#include "emoji.h"
#include "refresh.h"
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
void face(int f, uint32_t now, int bounce = 0) {
  int w = oled.width(), h = oled.height(), r = w / 8;
  float t = v[5] ? now * .0004f * v[13] : 0;
  int wave = roundf(sinf(t * (1 + v[14] * .08f)) * r * .27f);
  int cy = h / 2 - 5 + (v[14] % 3 == 1 ? wave : 0) + bounce;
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
    if (v[11] == 4 && countFrames && f != 5 && shownReaction == Reaction::Normal) {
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
    int pupil = max(1, min(a, b) * 2 / 5);
    oled.fillCircle(x + dx, y + dy, pupil, 0);
    if (pupil >= 3) oled.fillCircle(x + dx - 1, y + dy - 1, 1, 1);
    if (w > 64 && f != 22)
      for (int j = -3; j <= 3; j += 3)
        oled.drawLine(x + side * 16 + j, y + b + 2, x + side * 16 + j - 2,
                      y + b + 5, 1);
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
#include "scenes.h"
// Also brings back a panel that was missing at boot or stopped answering.
void probeDisplay(uint32_t now) {
  Wire.beginTransmission(board.display.address);
  bool found = Wire.endTransmission() == 0 &&
               oled.begin(SSD1306_SWITCHCAPVCC, board.display.address, false, false);
  panelHealth.probed(found, now);
  screen = panelHealth.ready();
  Refresh::valid = false;
  configureScreen();
}
void render(uint32_t now) {
  int f = v[10] ? 5 : v[0] ? mood : v[3];
  shownReaction = Reaction::Normal;
  shownMood = f;
  bool noticing = int32_t(notice - now) > 0;
  bool alerting = noticing || (brain.duration && brain.effect >= Reaction::Chat &&
                               brain.effect <= Reaction::Ping);
  lights.apply(litMask(board, lightState(),
                       {v[10] != 0, f, now, v[29] == 1, alerting}));
  if (!v[39]) return;
  if (!screen) {
    // Nothing to draw on. Keep the mood, page and notices moving for the apps.
    showingBanner(now);
    picker = -1;  // no choosing from a menu nobody can see
    privateFrame = false;
    visiblePage = v[10] ? 0 : noticing ? 7 : v[9];
    shownReaction = brain.current(!v[10], visiblePage == 0 && !v[29], v[33] == 1);
    if (shownReaction != Reaction::Normal) {
      visiblePage = 0;
      shownMood = sceneFace(shownReaction, (now - brain.start) / 100);
    }
    return;
  }
  oled.clearDisplay();
  oled.setTextWrap(false);
  oled.setTextColor(1);
  int w = oled.width(), mid = oled.height() / 2;
  privateFrame = pairing.length() > 0;
  visiblePage = -1;
  if (privateFrame) {
    lineAt("PAIR", mid - 26);
    lineAt(pairing, mid - 8, w == 128 ? 2 : 1);
    lineAt(String(60 - (now - pairStart) / 1000UL) + "s", mid + 17);
    Refresh::present(now);
    return;
  }
  if (picker >= 0) {
    lineAt(String(picker + 1) + " / " + pickerCount(board), mid - 29);
    lineAt(pickerItem(board, picker).label, mid - 14, w == 128 ? 2 : 1);
    lineAt("1x Next", mid + 8);
    lineAt("2x Open", mid + 20);
    Refresh::present(now);
    return;
  }
  if (showingBanner(now)) {
    auto& b = banners[firstBanner];
    oled.drawRoundRect(0, mid - 31, w, 62, 7, 1);
    lineAt(b.kind, mid - 23);
    lineAt("Connected", mid - 9);
    int capacity = w / 6 - 1;
    lineAt(b.device.substring(0, capacity), mid + 5);
    if (b.device.length() > capacity)
      lineAt(b.device.substring(capacity, 2 * capacity), mid + 16);
    Refresh::present(now);
    return;
  }
  int page = v[10] ? 0 : noticing ? 7 : v[9];
  shownReaction = brain.current(!v[10], page == 0 && !v[29], v[33] == 1);
  if (shownReaction != Reaction::Normal) {
    visiblePage = 0;
    drawScene(shownReaction, now);
    Refresh::present(now);
    return;
  }
  visiblePage = page;
  const char* titles[] = {"",        "CLOCK", "MESSAGE", "STATUS",
                          "WEATHER", "FOCUS", "MUSIC",   "ALERT"};
  if (page) {
    String title = page == 5 && (v[29] == 3 || (v[29] == 2 && pausedBreak))
                       ? "BREAK"
                       : titles[page];
    int width = min(w, int(title.length() * 6 + 12));
    oled.fillRoundRect((w - width) / 2, mid - 32, width, 13, 6, 1);
    oled.setTextColor(0);
    lineAt(title, mid - 29);
    oled.setTextColor(1);
    if (w > 64)
      for (int x : {11, 116}) {
        oled.drawFastHLine(x - 3, mid - 26, 7, 1);
        oled.drawFastVLine(x, mid - 29, 7, 1);
      }
  }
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
      strftime(buf, sizeof buf, hour12 ? "%I:%M %p" : "%H:%M", &tmNow);
      lineAt(buf, mid - 9, (w > 64 ? 3 : 2) - int(hour12));
      strftime(buf, sizeof buf, "%d %b %Y", &tmNow);
      lineAt(buf, mid + 20);
      break;
    }
    case 2:
    case 7:
      noteLine(msg[page == 2 ? 8 : 37], mid);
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
      if (msg[23].length()) {
        if (w > 64) {
          if (msg[24] == "Clear") {
            oled.fillCircle(20, mid - 3, 7, 1);
            for (int j = 0; j < 8; j++) {
              float a = j * PI / 4;
              oled.drawLine(20 + 10 * cos(a), mid - 3 + 10 * sin(a),
                            20 + 13 * cos(a), mid - 3 + 13 * sin(a), 1);
            }
          } else {
            oled.fillCircle(19, mid - 6, 8, 1);
            oled.fillRoundRect(5, mid - 6, 30, 11, 5, 1);
            if (msg[24] != "Cloudy")
              for (int x = 11; x < 35; x += 8)
                oled.drawLine(x, mid + 7, x - 2, mid + 10, 1);
          }
        }
        lineAt(msg[23] + " C", mid - 10, w > 64 ? 2 : 1, w > 64 ? 36 : 0);
        bool old = !weatherTime || time(nullptr) - weatherTime > 5400;
        lineAt((old ? String("Last: ") : String("")) + msg[24], mid + 16);
      } else {
        lineAt("Sync from", mid - 7);
        lineAt("phone", mid + 7);
      }
      break;
    case 5:
      lineAt(durationText(v[29] ? v[28] : v[19] * 60), mid - 14,
             w > 64 ? 3 : 2);
      oled.drawRoundRect(5, mid + 11, w - 10, 6, 3, 1);
      if (v[29]) {
        int total = (v[29] == 3 || pausedBreak) ? 300 : focusLength;
        if (total)
          oled.fillRect(7, mid + 13, (w - 14) * (total - v[28]) / total, 2, 1);
      }
      if (hasTouch(board))
        lineAt(v[29] == 2 ? "Tap resume"
               : v[29]    ? "Tap pause"
                          : "Tap start",
               mid + 22);
      else
        lineAt(v[29] == 2 ? "Paused" : v[29] ? "Running" : "Ready", mid + 22);
      break;
    case 6: {
      if (v[33] == 1 && v[5] && w > 64) {
        for (int i = 0; i < 5; ++i) {
          int bars = 2 + ((now/130 + i*3) % 9);
          oled.fillRect(91 + i*3, mid-20-bars, 2, bars, 1);
        }
      }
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
  Refresh::present(now);
}
