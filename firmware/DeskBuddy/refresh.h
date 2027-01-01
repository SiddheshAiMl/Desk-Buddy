#pragma once

// SSD1306 RAM is arranged as eight pages of 128 columns, even in portrait.
// Compare the actual rendered bytes so custom eyes, text and overlays all work.
namespace Refresh {
uint8_t previous[1024];
uint32_t revision, lastFull, renders, sentBytes, skipped, errors;
bool valid;

// The Adafruit driver initializes horizontal addressing. Limit each write to
// a single page and a small payload so even a 32-byte Wire buffer can send it.
bool sendSpan(uint8_t page, uint8_t first, uint8_t last, const uint8_t *src) {
  const uint8_t commands[] = {0, SSD1306_COLUMNADDR, first, last,
                              SSD1306_PAGEADDR, page, page};
  Wire.beginTransmission(board.display.address);
  Wire.write(commands, sizeof commands);
  if (Wire.endTransmission()) return false;
  for (int col = first; col <= last;) {
    int n = min(31, last - col + 1);
    Wire.beginTransmission(board.display.address);
    Wire.write(uint8_t(0x40));
    size_t count = Wire.write(src + col, n);
    if (Wire.endTransmission() || count != size_t(n)) return false;
    sentBytes += n;
    col += n;
  }
  return true;
}

void present(uint32_t now) {
  ++renders;
  const uint8_t *pixels = oled.getBuffer();
  bool full = !valid || now - lastFull >= 60000;
  if (!full && !memcmp(previous, pixels, sizeof previous)) {
    ++skipped;
    return;
  }
  ++revision;
  uint32_t speed = Wire.getClock();
  Wire.setClock(400000);
  bool ok = true;
  for (int page = 0; page < 8 && ok; ++page) {
    const uint8_t *old = previous + page * 128, *src = pixels + page * 128;
    if (full) {
      ok = sendSpan(page, 0, 127, src);
      continue;
    }
    // Group changes across short gaps that cost less than a new I2C command.
    int start = -1, last = -1;
    for (int x = 0; x < 128; ++x) {
      if (old[x] == src[x]) continue;
      if (start >= 0 && x - last > 10) {
        ok = sendSpan(page, start, last, src);
        if (!ok) break;
        start = -1;
      }
      if (start < 0) start = x;
      last = x;
    }
    if (ok && start >= 0) ok = sendSpan(page, start, last, src);
  }
  Wire.setClock(speed);
  valid = ok;
  screen = panelHealth.transferred(ok, now);
  if (ok) {
    memcpy(previous, pixels, sizeof previous);
    if (full) lastFull = now;
  } else {
    ++errors;  // retry every page on the next render
  }
}
}  // namespace Refresh
