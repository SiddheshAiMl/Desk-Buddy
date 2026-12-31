#include "page.h"
bool authorized() {
  if (!web.authenticate("buddy", password.c_str())) {
    web.requestAuthentication();
    return false;
  }
  if (web.method() == HTTP_POST && !web.hasHeader("X-Buddy")) {
    web.send(403);
    return false;
  }
  return true;
}
void panel() {
  password = prefs.getString("key", "");
  if (!password.length()) {
    char buf[25];
    snprintf(buf, sizeof buf, "%08lx%08lx%08lx", (unsigned long)esp_random(),
             (unsigned long)esp_random(), (unsigned long)esp_random());
    password = buf;
    prefs.putString("key", password);
  }
  const char* headers[] = {"X-Buddy"};
  web.collectHeaders(headers, 1);
  web.on("/", HTTP_GET, [] {
    if (authorized()) web.send_P(200, "text/html", pageHtml);
  });
  web.on("/state", HTTP_GET, [] {
    if (!authorized()) return;
    String data = "[";
    for (int i = 0; i < 40; i++) {
      if (i) data += ",";
      data += String(v[i]);
    }
    web.send(200, "application/json", data + "]");
  });
  web.on("/set", HTTP_POST, [] {
    if (!authorized()) return;
    for (int i = 0; i < web.args(); i++) {
      String name = web.argName(i);
      int p = name.toInt();
      if (name == "cover") {
        String hex = web.arg(i);
        if (hex.length() != 256) {
          web.send(400);
          return;
        }
        for (char c : hex)
          if (!isxdigit(c)) {
            web.send(400);
            return;
          }
        for (int j = 0; j < 128; j++)
          cover[j] =
              strtol(hex.substring(j * 2, j * 2 + 2).c_str(), nullptr, 16);
        hasCover = true;
        continue;
      }
      if (name != String(p) || p < 0 || p > 39 || p == 18 ||
          (p >= 25 && p <= 29))
        continue;
      change(p, web.arg(i));
      if (p < 37 && p != 17 && p != 20 && p != 35) sendValue(p);
    }
    web.send(200, "text/plain", "OK");
  });
  web.on("/frames", HTTP_POST, [] {
    if (!authorized()) return;
    String data = web.arg("plain");
    if (!data.length() || data.length() > 2048 || data.length() % 256) {
      web.send(400);
      return;
    }
    for (char c : data)
      if (!isxdigit(c)) {
        web.send(400);
        return;
      }
    for (int i = 0; i < data.length() / 2; i++)
      frames[i / 128][i % 128] =
          strtol(data.substring(2 * i, 2 * i + 2).c_str(), nullptr, 16);
    countFrames = data.length() / 256;
    prefs.putBytes("frames", frames, countFrames * 128);
    local(11, 4);
    web.send(200, "text/plain", "Saved");
  });
}
