#include "check.h"
#include "../../firmware/DeskBuddy/picker.h"
#include "../../firmware/DeskBuddy/profiles.h"
using namespace Hardware;
int main() {
  // The published touch guide numbers these 14 entries.
  const char *guide[] = {"Face", "Clock", "Music", "Note", "Status", "Weather", "Focus",
                         "Alerts", "Sleep", "OLED off", "Lights on", "Lights off",
                         "Heart LED", "Colour LED"};
  CHECK(pickerCount(prototype) == 14);
  for (int i = 0; i < 14; ++i) CHECK(std::string(pickerItem(prototype, i).label) == guide[i]);
  CHECK(pickerItem(prototype, 2).action == Pick::Page && pickerItem(prototype, 2).value == 6);
  CHECK(pickerItem(prototype, 13).action == Pick::Light && pickerItem(prototype, 13).value == 1);
  CHECK(pickerCount(minimal) == 10 && pickerItem(minimal, 9).action == Pick::DisplayOff);
  CHECK(pickerCount(one_light) == 11 && pickerItem(one_light, 10).action == Pick::Light);
  CHECK(pickerCount(multi_light) == 16 && pickerItem(multi_light, 15).value == 3);
  return report("picker");
}
