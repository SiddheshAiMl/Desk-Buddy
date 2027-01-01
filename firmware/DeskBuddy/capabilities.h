#pragma once
#include <stdio.h>
#include "hardware.h"
#include "peripheral.h"
// Builds GET /api/v1/capabilities. Schema in docs/api/capabilities.md.
namespace Hardware {
struct DeviceStatus {
  const char *firmware = "", *deviceId = "";
  State display = State::Disabled, battery = State::Disabled;
  int percent = -1, millivolts = -1;
  uint8_t enabled = 0, lit = 0;
  bool cloud = false;
  // Changes whenever a client should read the capabilities again.
  constexpr int revision() const { return int(display) * 8 + int(battery); }
};
// Profile text is validated at compile time and needs no escaping.
template <class Text>
Text describe(const Profile &p, const DeviceStatus &s) {
  Text out;
  out.reserve(640 + 130 * lightCount(p));
  auto flag = [](bool b) { return b ? "true" : "false"; };
  auto number = [&](bool known, int n) {
    char buf[12];
    snprintf(buf, sizeof buf, "%d", n);
    out += known ? buf : "null";
  };
  auto text = [&](const char *key, const char *value) {
    out += "\"";
    out += key;
    out += "\":\"";
    out += value;
    out += "\"";
  };
  out += "{\"api_version\":1,";
  text("firmware", s.firmware);
  out += ",";
  text("device_id", s.deviceId);
  out += ",";
  text("hardware_profile", p.id);
  out += ",";
  text("board", p.board);
  out += ",\"capabilities\":{\"display\":{";
  text("state", name(s.display));
  out += ",\"available\":";
  out += flag(s.display == State::Available);
  out += hasDisplay(p) ? ",\"driver\":\"ssd1306\",\"width\":128,\"height\":64}"
                       : ",\"driver\":null,\"width\":0,\"height\":0}";
  out += ",\"touch\":{";
  text("state", name(hasTouch(p) ? State::Configured : State::Disabled));
  out += ",\"configured\":";
  out += flag(hasTouch(p));
  out += "},\"lighting\":{\"channels\":[";
  for (int i = 0; i < lightCount(p); ++i) {
    out += i ? ",{" : "{";
    text("id", p.lights[i].id);
    out += ",";
    text("name", p.lights[i].name);
    out += ",";
    text("role", name(p.lights[i].role));
    out += ",\"output\":\"switch\",\"state\":\"configured\",\"enabled\":";
    out += flag(s.enabled >> i & 1);
    out += ",\"lit\":";
    out += flag(s.lit >> i & 1);
    out += "}";
  }
  bool gauge = s.battery == State::Available;
  out += "]},\"battery_monitor\":{";
  text("state", name(s.battery));
  out += ",\"available\":";
  out += flag(gauge);
  out += ",\"percent\":";
  number(gauge, s.percent);
  out += ",\"millivolts\":";
  number(gauge, s.millivolts);
  out += "},\"media_keys\":{\"available\":true},\"cloud\":{\"compiled\":";
  out += flag(s.cloud);
  out += "}}}";
  return out;
}
}  // namespace Hardware
