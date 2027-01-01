#pragma once
#include "hardware.h"
// The touch picker lists only what this board can do.
namespace Hardware {
enum class Pick : uint8_t { Page, Sleep, DisplayOff, LightsOn, LightsOff, Light };
struct PickerItem {
  const char *label;
  Pick action;
  int value = 0;
};
constexpr PickerItem fixedItems[] = {
    {"Face", Pick::Page, 0},   {"Clock", Pick::Page, 1},   {"Music", Pick::Page, 6},
    {"Note", Pick::Page, 2},   {"Status", Pick::Page, 3},  {"Weather", Pick::Page, 4},
    {"Focus", Pick::Page, 5},  {"Alerts", Pick::Page, 7},  {"Sleep", Pick::Sleep},
    {"OLED off", Pick::DisplayOff}, {"Lights on", Pick::LightsOn}, {"Lights off", Pick::LightsOff}};
// One light needs just its own toggle.
constexpr int fixedCount(const Profile &p) { return lightCount(p) > 1 ? 12 : 10; }
constexpr int pickerCount(const Profile &p) { return fixedCount(p) + lightCount(p); }
constexpr PickerItem pickerItem(const Profile &p, int i) {
  if (i < fixedCount(p)) return fixedItems[i];
  return {p.lights[i - fixedCount(p)].name, Pick::Light, i - fixedCount(p)};
}
}  // namespace Hardware
