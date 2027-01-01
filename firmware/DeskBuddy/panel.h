#include "page.h"
#include <base64.h>
#include <esp_mac.h>
String quoted(String value) {
  value.replace("\\", "\\\\");
  value.replace("\"", "\\\"");
  for (unsigned i = 0; i < value.length(); i++)
    if ((uint8_t)value[i] < 32) value.setCharAt(i, ' ');
  return "\"" + value + "\"";
}
bool signedIn() {
  String cookies = "; " + web.header("Cookie") + ";";
  return cookies.indexOf("; desk=" + password + ";") >= 0 ||
         web.authenticate("buddy", password.c_str());
}
bool authorized() {
  if (!signedIn()) {
    web.send(401, "text/plain", "Pair again");
    return false;
  }
  if (web.method() == HTTP_POST && !web.hasHeader("X-Buddy")) {
    web.send(403);
    return false;
  }
  return true;
}
#include "ota.h"
Hardware::DeviceStatus deviceStatus() {
  static char id[16];
  if (!id[0]) {
    uint8_t mac[6] = {};
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    snprintf(id, sizeof id, "buddy-%02x%02x%02x", mac[3], mac[4], mac[5]);
  }
  Hardware::DeviceStatus s;
  s.firmware = firmwareVersion;
  s.deviceId = id;
  s.display = panelHealth.state;
  s.battery = gauge;
  s.percent = batteryPct;
  s.millivolts = batteryMv;
  s.enabled = enabledMask(board, lightState());
  s.lit = lights.lit;
  s.cloud = BUDDY_BLYNK;
  return s;
}
bool lightLit(Hardware::Role role) {
  int ch = firstLight(board, role);
  return ch >= 0 && (lights.lit >> ch & 1);
}
// Returns false for a field that names no channel or isn't exactly 0 or 1.
bool lightFieldValid(const String &name, const String &value) {
  if (name != "lights" && !name.startsWith("light.")) return true;
  return (value == "0" || value == "1") &&
         (name == "lights" || lightIndex(board, name.c_str() + 6) >= 0);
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
  const char* headers[] = {"X-Buddy", "User-Agent", "Cookie"};
  web.collectHeaders(headers, 3);
  web.on("/update", HTTP_POST, Firmware::finish, Firmware::upload);
  web.on("/pair", HTTP_POST, [] {
    if (!web.hasHeader("X-Buddy") || !pairing.length() ||
        millis() - pairStart >= 60000 || tries >= 5) {
      web.send(403, "text/plain", "Tap five times or send pair over USB");
      return;
    }
    if (web.arg("code") != pairing) {
      if (++tries >= 5) pairing = "";
      web.send(403, "text/plain", "Check code");
      return;
    }
    pairing = "";
    web.sendHeader("Cache-Control", "no-store");
    if (web.arg("app") != "1")
      web.sendHeader(
          "Set-Cookie",
          "desk=" + password +
              "; Path=/; HttpOnly; SameSite=Strict; Max-Age=2592000");
    web.send(200, "text/plain", web.arg("app") == "1" ? password : "OK");
  });
  web.on("/hello", HTTP_POST, [] {
    if (!authorized()) return;
    String label = cleanLabel(web.arg("name"));
    if (!label.length()) {
      String agent = web.header("User-Agent");
      label = agent.indexOf("Android") >= 0     ? "Android"
              : agent.indexOf("iPhone") >= 0    ? "iPhone"
              : agent.indexOf("iPad") >= 0      ? "iPad"
              : agent.indexOf("Windows") >= 0   ? "Windows PC"
              : agent.indexOf("Macintosh") >= 0 ? "Mac"
                                                : "Web browser";
    }
    announce("Dashboard", label);
    web.send(200, "text/plain", "OK");
  });
  web.on("/", HTTP_GET, [] {
    web.sendHeader("Cache-Control", "no-store");
    if (signedIn())
      web.send_P(200, "text/html; charset=utf-8", pageHtml);
    else
      web.send(
          200, "text/html",
          R"PAIR(<meta name=viewport content="width=device-width,initial-scale=1"><style>body{background:#09111d;color:#edf6ff;font:18px system-ui;max-width:360px;margin:15vh auto;padding:24px}input,button{padding:15px;border-radius:18px;border:0;font:inherit;width:100%;margin:6px 0}button{background:#155956;color:white}</style><h1>Desk Buddy</h1><p>Tap the touch pad five times quickly. Enter the six digits on the OLED within a minute. Without a touch pad or OLED, send <b>pair</b> over USB serial to see the code.</p><form><input required inputmode=numeric maxlength=6 pattern="[0-9]{6}" placeholder="Pairing code"><button>Pair this browser</button></form><small>Use only on trusted Wi-Fi. Local traffic is unencrypted.</small><script>document.querySelector('form').onsubmit=async e=>{e.preventDefault();let r=await fetch('/pair',{method:'POST',headers:{'X-Buddy':'1'},body:new URLSearchParams({code:document.querySelector('input').value})});if(r.ok)location.reload();else alert(await r.text())}</script>)PAIR");
  });
  web.on("/personality", HTTP_GET, [] {
    if (!authorized()) return;
    String json =
        String("{\"seconds\":") + idleSeconds + ",\"face\":" + shownMood +
        ",\"birthday\":" + brain.birthday +
        ",\"reaction\":" + quoted(sceneName(shownReaction)) +
        ",\"elapsed\":" + ((millis() - lastFace) / 1000UL) +
        ",\"millivolts\":" + batteryMv + ",\"percent\":" + batteryPct +
        ",\"city\":" + quoted(location) + ",\"temp\":" + quoted(msg[23]) +
        ",\"sky\":" + quoted(msg[24]) + ",\"observed\":" + weatherTime +
        ",\"note\":" + quoted(msg[8]) + ",\"reminder\":" + quoted(msg[21]) +
        ",\"song\":" + quoted(msg[30]) + ",\"artist\":" + quoted(msg[31]) +
        ",\"hour12\":" + int(hour12) +
        ",\"mirror\":2,\"firmware\":" + quoted(firmwareVersion) +
        ",\"api\":1,\"hw\":" + deviceStatus().revision() +
        ",\"ota\":" + int(Firmware::enabled()) +
        ",\"cloud\":" + int(Blynk.connected()) + "}";
    web.send(200, "application/json", json);
  });
  web.on("/api/v1/capabilities", HTTP_GET, [] {
    if (!authorized()) return;
    web.sendHeader("Cache-Control", "no-store");
    web.send(200, "application/json", Hardware::describe<String>(board, deviceStatus()));
  });
  // Diagnostic work counters, not a current or battery meter.
  web.on("/power", HTTP_GET, [] {
    if (!authorized()) return;
    String stats = String("{\"ms\":") + millis() +
        ",\"cpuMHz\":" + getCpuFrequencyMhz() +
        ",\"wifiSleep\":" + int(WiFi.getSleep()) +
        ",\"renders\":" + Refresh::renders +
        ",\"skipped\":" + Refresh::skipped +
        ",\"oledBytes\":" + Refresh::sentBytes +
        ",\"errors\":" + Refresh::errors + "}";
    web.send(200, "application/json", stats);
  });
  web.on("/live", HTTP_GET, [] {
    if (!authorized()) return;
    // Never expose the pairing code, including between dismissal and redraw.
    bool hidden = privateFrame || pairing.length();
    bool mirror = screen && v[39] && !hidden;
    String frame = "[";
    bool same = mirror && web.arg("since") == String(Refresh::revision);
    frame.reserve(same || !mirror ? 100 : 1460);
    for (int n : {visiblePage, v[6], v[7], int(lightLit(Hardware::Role::Heart)),
                  int(lightLit(Hardware::Role::Ambient)),
                  int(hidden), v[9], shownMood, v[38], v[1], v[2]})
      frame += String(n) + ",";
    if (same) {
      frame += "null";
    } else {
      frame += "\"";
      if (mirror) frame += base64::encode(oled.getBuffer(), 1024);
      frame += "\"";
    }
    // A blank or private screen invalidates the client's cached pixels.
    frame += ",";
    frame += mirror ? String(Refresh::revision) : String("null");
    frame += "," + quoted(sceneName(shownReaction));
    frame += "," + String(lights.lit) + "," + String(enabledMask(board, lightState()));
    frame += "]";
    web.sendHeader("Cache-Control", "no-store");
    web.send(200, "application/json", frame);
  });
  web.on("/windows", HTTP_POST, [] {
    if (!authorized()) return;
    if (web.arg("away") == "0" || web.arg("away") == "1") {
      brain.report(web.arg("away") == "1", web.arg("low") == "1", millis());
      if (!web.hasArg("30")) {
        web.send(200, "text/plain", "OK");
        return;
      }
    }
    bool bluetooth = web.arg("wifi") != "1";
    if ((bluetooth && !v[18]) || !web.arg("30").length() ||
        (web.arg("33") != "1" && web.arg("33") != "2")) {
      web.send(409, "text/plain", "Check Bluetooth or session");
      return;
    }
    // Keep an active Android player ahead of a Wi-Fi-only Windows session.
    if (!bluetooth && !laptopActive && v[33] == 1 && millis() - phoneSeen < 15000) {
      web.send(200, "text/plain", "Phone");
      return;
    }
    laptopBluetooth = bluetooth;
    // Keep the laptop's session out of the cloud.
    laptopSeen = millis();
    laptopActive = true;
    for (int p = 30; p <= 36; ++p) change(p, web.arg(String(p)));
    web.send(200, "text/plain", "OK");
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
    for (int i = 0; i < web.args(); i++)
      if (!lightFieldValid(web.argName(i), web.arg(i))) {
        web.send(400, "text/plain", "Unknown light or value");
        return;
      }
    uint32_t now = millis();
    if (web.hasArg("9") || web.hasArg("16") || web.hasArg("20") ||
        web.hasArg("10") || web.hasArg("39") || web.hasArg("8")) {
      brain.attention(now);
      brain.cancel(); // explicit commands have priority
    }
    if (laptopActive && !laptopBluetooth && web.arg("33") == "1" &&
        web.hasArg("30")) laptopActive = false;
    if (!laptopActive && web.hasArg("35")) phoneSeen = millis();
    for (int i = 0; i < web.args(); i++) {
      String name = web.argName(i);
      if (name == "lights" || name.startsWith("light.")) {
        bool on = web.arg(i) == "1";
        applyLights(name == "lights"
                        ? withAll(board, lightState(), on)
                        : withLight(board, lightState(),
                                    lightIndex(board, name.c_str() + 6), on));
        continue;
      }
      if (name == "birthday") {
        int date = web.arg(i).toInt();
        if (web.arg(i) != String(date) || !birthdayValid(date)) {
          web.send(400, "text/plain", "Invalid month or day");
          return;
        }
        if (brain.birthday != date) {
          if (!prefs.putInt("birthday", date)) {
            web.send(500, "text/plain", "Could not save birthday");
            return;
          }
          brain.birthday = date;
          brain.birthdayDay = 0;
        }
        continue;
      }
      if (name == "shake") {
        brain.attention(now);
        brain.show(Reaction::Dizzy, now, 3600);
        continue;
      }
      if (name == "notify") {
        String kind = web.arg(i);
        Reaction event = kind == "chat" ? Reaction::Chat
                       : kind == "mail" ? Reaction::Mail
                       : kind == "social" ? Reaction::Social
                       : kind == "calendar" ? Reaction::Calendar
                       : kind == "game" ? Reaction::Game : Reaction::Ping;
        if (brain.effect != Reaction::Win && brain.effect != Reaction::Birthday)
          brain.show(event, now, 2600);
        continue;
      }
      if (laptopActive && (name == "cover" ||
          (name.toInt() >= 30 && name.toInt() <= 36))) continue;
      if (name == "hour12") {
        hour12 = web.arg(i) == "1";
        prefs.putBool("hour12", hour12);
        continue;
      }
      if (name == "city") {
        location = web.arg(i).substring(0, 80);
        prefs.putString("city", location);
        msg[23] = msg[24] = "";
        weatherTime = 0;
        prefs.remove("temp");
        prefs.remove("sky");
        prefs.remove("observed");
        continue;
      }
      if (name == "bleName") {
        if (!v[18]) {
          web.send(409, "text/plain", "Connect Bluetooth first");
          return;
        }
        labelPeer(web.arg(i));
        continue;
      }
      if (name == "idle") {
        int seconds = web.arg(i).toInt();
        if (seconds < 15 || seconds > 900) {
          web.send(400);
          return;
        }
        idleSeconds = seconds;
        prefs.putUInt("idleSecs", idleSeconds);
        respond(0);
        continue;
      }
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
      if (p == 9 || p == 16) {
        picker = -1;
        notice = 0;
        bannerCount = 0;
      }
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
