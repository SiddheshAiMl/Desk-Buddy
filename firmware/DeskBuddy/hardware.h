#pragma once
#include <stdint.h>
// Describes what is soldered to a board. No Arduino code, so it also runs in
// the host tests. See docs/hardware for wiring and limits.
namespace Hardware {
enum class Role : uint8_t { Heart, Ambient, Focus, Notification, Decorative };
enum class Pull : uint8_t { None, Up, Down };
enum class Driver : uint8_t { None, SSD1306 };
constexpr int8_t noPin = -1;
constexpr int maxLights = 8;

struct Bus { int8_t sda = noPin, scl = noPin; };
struct Display {
  Driver driver = Driver::None;
  uint8_t address = 0x3c;
  uint8_t rotation = 2;  // first boot only, later the saved setting wins
};
struct Touch {
  int8_t pin = noPin;
  bool activeHigh = true;
  Pull pull = Pull::None;
};
// On/off outputs only. Drive anything beyond a small LED through a transistor.
struct Light {
  const char *id = nullptr;
  const char *name = nullptr;
  int8_t pin = noPin;
  bool activeHigh = true;
  Role role = Role::Decorative;
};
struct Profile {
  const char *id;
  const char *board = "esp32c3-supermini";
  Bus i2c = {};
  Display display = {};
  Touch touch = {};
  bool batteryGauge = false;  // look for an optional MAX17048 on the I2C bus
  Light lights[maxLights] = {};
};

constexpr bool hasDisplay(const Profile &p) { return p.display.driver != Driver::None; }
constexpr bool hasTouch(const Profile &p) { return p.touch.pin != noPin; }
constexpr bool usesI2c(const Profile &p) { return hasDisplay(p) || p.batteryGauge; }
constexpr int lightCount(const Profile &p) {
  int n = 0;
  while (n < maxLights && p.lights[n].id) ++n;
  return n;
}
constexpr bool same(const char *a, const char *b) {
  while (*a && *a == *b) ++a, ++b;
  return *a == *b;
}
constexpr int lightIndex(const Profile &p, const char *id) {
  for (int i = 0; i < lightCount(p); ++i)
    if (same(p.lights[i].id, id)) return i;
  return -1;
}
constexpr int firstLight(const Profile &p, Role role) {
  for (int i = 0; i < lightCount(p); ++i)
    if (p.lights[i].role == role) return i;
  return -1;
}

// ESP32-C3: 2, 8, 9 select the boot mode, 11-17 belong to the flash supply and
// bus, 18-19 are the USB port that recovery depends on.
constexpr bool pinAllowed(int pin) {
  return pin == 0 || pin == 1 || (pin >= 3 && pin <= 7) || pin == 10 || pin == 20 || pin == 21;
}
constexpr int pinCount = 3 + maxLights;
constexpr int8_t pinAt(const Profile &p, int i) {
  return i == 0 ? p.i2c.sda : i == 1 ? p.i2c.scl : i == 2 ? p.touch.pin : p.lights[i - 3].pin;
}
constexpr bool pinsUsable(const Profile &p) {
  for (int i = 0; i < pinCount; ++i)
    if (pinAt(p, i) != noPin && !pinAllowed(pinAt(p, i))) return false;
  return true;
}
constexpr bool pinsUnique(const Profile &p) {
  for (int i = 0; i < pinCount; ++i)
    for (int j = 0; j < i; ++j)
      if (pinAt(p, i) != noPin && pinAt(p, i) == pinAt(p, j)) return false;
  return true;
}
constexpr bool busComplete(const Profile &p) {
  return !usesI2c(p) || (p.i2c.sda != noPin && p.i2c.scl != noPin);
}
constexpr bool displaySupported(const Profile &p) {
  return !hasDisplay(p) ||
         ((p.display.address == 0x3c || p.display.address == 0x3d) && p.display.rotation < 4);
}
// Text goes into JSON and HTTP field names unescaped, so keep it plain.
constexpr bool plainText(const char *s, int longest, bool identifier) {
  if (!s || !*s) return false;
  int n = 0;
  for (; s[n]; ++n) {
    char c = s[n];
    bool word = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
    if (identifier ? !word : (c < ' ' || c > '~' || c == '"' || c == '\\')) return false;
  }
  return n <= longest;
}
constexpr bool lightsNamed(const Profile &p) {
  int n = lightCount(p);
  for (int i = 0; i < maxLights; ++i) {
    const Light &a = p.lights[i];
    if (i >= n) {
      if (a.id || a.name || a.pin != noPin) return false;
      continue;
    }
    if (!plainText(a.id, 16, true) || !plainText(a.name, 20, false) || a.pin == noPin) return false;
    if (lightIndex(p, a.id) != i) return false;
  }
  return plainText(p.id, 24, true) && plainText(p.board, 32, true);
}
constexpr bool valid(const Profile &p) {
  return pinsUsable(p) && pinsUnique(p) && busComplete(p) && displaySupported(p) && lightsNamed(p);
}
constexpr const char *name(Role r) {
  switch (r) {
    case Role::Heart: return "heart";
    case Role::Ambient: return "ambient";
    case Role::Focus: return "focus";
    case Role::Notification: return "notification";
    default: return "decorative";
  }
}
}  // namespace Hardware
