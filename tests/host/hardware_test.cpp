#include "check.h"
#include "../../firmware/DeskBuddy/profiles.h"
using namespace Hardware;

static Profile withPins(int sda, int scl, int touch, int light) {
  Profile p = prototype;
  p.i2c = {int8_t(sda), int8_t(scl)};
  p.touch.pin = int8_t(touch);
  p.lights[0].pin = int8_t(light);
  p.lights[1] = {};
  return p;
}

int main() {
  // The prototype must keep the wiring of every device already built.
  CHECK(prototype.i2c.sda == 4 && prototype.i2c.scl == 5);
  CHECK(prototype.display.address == 0x3c && prototype.display.rotation == 2);
  CHECK(prototype.touch.pin == 7 && prototype.touch.activeHigh && prototype.touch.pull == Pull::None);
  CHECK(lightCount(prototype) == 2);
  CHECK(prototype.lights[0].pin == 3 && prototype.lights[0].role == Role::Heart);
  CHECK(prototype.lights[1].pin == 6 && prototype.lights[1].role == Role::Ambient);
  CHECK(&board == &prototype);  // default selection

  for (const Profile *p : {&prototype, &minimal, &oled_only, &one_light, &multi_light, &headless})
    CHECK(valid(*p));
  CHECK(lightCount(minimal) == 0 && hasTouch(minimal) && hasDisplay(minimal));
  CHECK(!hasTouch(oled_only) && hasDisplay(oled_only));
  CHECK(lightCount(multi_light) == 4);
  CHECK(!hasDisplay(headless) && !hasTouch(headless) && !usesI2c(headless));

  for (int pin : {2, 8, 9, 11, 12, 13, 14, 15, 16, 17, 18, 19, 22, 40, -2})
    CHECK(!pinsUsable(withPins(4, 5, 7, pin)));
  for (int pin : {0, 1, 3, 6, 10, 20, 21}) CHECK(valid(withPins(4, 5, 7, pin)));
  CHECK(!pinsUnique(withPins(4, 5, 7, 7)));
  CHECK(!pinsUnique(withPins(4, 4, 7, 3)));
  CHECK(!busComplete(withPins(4, -1, 7, 3)));

  Profile p = prototype;
  p.display.address = 0x36;
  CHECK(!displaySupported(p));
  p = prototype;
  p.display.rotation = 4;
  CHECK(!displaySupported(p));
  p = prototype;
  p.lights[1].id = "heart";
  CHECK(!lightsNamed(p));  // duplicate id
  p.lights[1].id = "Bad\"id";
  CHECK(!lightsNamed(p));
  p = prototype;
  p.lights[1].name = "quote\"";
  CHECK(!lightsNamed(p));
  p = prototype;
  p.lights[2].pin = 10;  // wired but unnamed: would be skipped silently
  CHECK(!lightsNamed(p));
  p = prototype;
  p.lights[0].pin = noPin;
  CHECK(!lightsNamed(p));
  return report("hardware");
}
