#pragma once
// Seven rows per glyph. Codes 1..12 are private to the OLED renderer.
struct Emoji {
  const char *utf8;
  uint8_t rows[7];
};
const Emoji emoji[] = {
    {"😎", {62,65,127,54,65,93,62}},
    {"😄", {62,65,85,65,127,93,62}},
    {"🤖", {8,62,65,85,65,93,62}},
    {"🔥", {8,12,29,63,119,99,54}},
    {"⚡", {6,12,24,62,12,24,16}},
    {"🎯", {62,65,93,85,93,65,62}},
    {"❤", {54,127,127,127,62,28,8}},
    {"⭐", {8,28,127,62,62,54,34}},
    {"🎵", {15,9,9,9,57,59,3}},
    {"☕", {20,10,0,126,75,78,60}},
    {"🌙", {28,48,96,97,99,62,28}},
    {"🚀", {7,13,31,62,124,20,36}},
};

String oledText(const String &source) {
  String out;
  out.reserve(source.length());
  for (size_t i = 0; i < source.length();) {
    uint8_t b = source[i];
    if (b < 128) {
      out += char(b < 32 ? ' ' : b);
      i++;
      continue;
    }
    if (source.startsWith("\xef\xb8\x8f", i)) {
      i += 3;  // emoji variation selector
      continue;
    }
    char code = '?';
    for (size_t n = 0; n < sizeof emoji / sizeof emoji[0]; n++)
      if (source.startsWith(emoji[n].utf8, i)) {
        code = n + 1;
        break;
      }
    out += code;
    do { i++; } while (i < source.length() && (source[i] & 0xc0) == 0x80);
  }
  return out;
}

void noteLine(const String &source, int mid) {
  String text = oledText(source);
  if (!text.length()) text = "No alerts";
  int scale = oled.width() > 64 ? 2 : 1;
  if (text.length() == 1 && text[0] < 32) scale = 5;
  int width = 0;
  for (char c : text) width += (c < 32 ? 8 : 6) * scale;
  int x = (oled.width() - width) / 2;
  if (width > oled.width())
    x = v[5] ? -constrain(int((millis() / 55) % (width - oled.width() + 45)) - 20,
                          0, width - oled.width()) : 0;
  int y = mid + 6 - 7 * scale / 2;
  for (char c : text) {
    if (c >= 32) {
      oled.drawChar(x, y, c, 1, 1, scale);
      x += 6 * scale;
    } else {
      for (int row = 0; row < 7; row++)
        for (int col = 0; col < 7; col++)
          if (emoji[c - 1].rows[row] & (64 >> col))
            oled.fillRect(x + col * scale, y + row * scale, scale, scale, 1);
      x += 8 * scale;
    }
  }
}
